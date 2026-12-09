#include "internal.h"

#include <string.h>

/* 使用 SDL 标准布局；字母快捷键与使命默认控制设置一致。 */
static const H1PcKey button_keys[SDL_CONTROLLER_BUTTON_MAX] = {
    [SDL_CONTROLLER_BUTTON_A] = H1_PC_KEY_ENTER,
    [SDL_CONTROLLER_BUTTON_B] = H1_PC_KEY_ESCAPE,
    [SDL_CONTROLLER_BUTTON_X] = H1_PC_KEY_A,
    [SDL_CONTROLLER_BUTTON_Y] = H1_PC_KEY_S,
    [SDL_CONTROLLER_BUTTON_BACK] = H1_PC_KEY_P,
    [SDL_CONTROLLER_BUTTON_START] = H1_PC_KEY_ESCAPE,
    [SDL_CONTROLLER_BUTTON_LEFTSTICK] = H1_PC_KEY_I,
    [SDL_CONTROLLER_BUTTON_RIGHTSTICK] = H1_PC_KEY_Y,
    [SDL_CONTROLLER_BUTTON_LEFTSHOULDER] = H1_PC_KEY_PAGE_UP,
    [SDL_CONTROLLER_BUTTON_RIGHTSHOULDER] = H1_PC_KEY_PAGE_DOWN,
    [SDL_CONTROLLER_BUTTON_DPAD_UP] = H1_PC_KEY_UP,
    [SDL_CONTROLLER_BUTTON_DPAD_DOWN] = H1_PC_KEY_DOWN,
    [SDL_CONTROLLER_BUTTON_DPAD_LEFT] = H1_PC_KEY_LEFT,
    [SDL_CONTROLLER_BUTTON_DPAD_RIGHT] = H1_PC_KEY_RIGHT,
};

/* 区分按入和释放阈值，避免摇杆在死区边缘反复触发按键。 */
static int stick_direction(int previous, int value)
{
    if (value <= -11000)
        return -1;
    if (value >= 11000)
        return 1;
    if (previous < 0 && value < -8000)
        return -1;
    if (previous > 0 && value > 8000)
        return 1;
    return 0;
}

/* 将同一手柄的十字键、摇杆和按钮合并，释放其中一种来源不影响另一种。 */
static void update_controller_keys(H1Pc *pc, H1Controller *controller)
{
    memset(controller->keys, 0, sizeof(controller->keys));
    for (int button = 0; button < SDL_CONTROLLER_BUTTON_MAX; ++button) {
        H1PcKey key = button_keys[button];
        if (button == SDL_CONTROLLER_BUTTON_X) key = h1_action_key(pc, 0);
        if (button == SDL_CONTROLLER_BUTTON_Y) key = h1_action_key(pc, 1);
        if (key != H1_PC_KEY_NONE && controller->buttons[button])
            controller->keys[key] = true;
    }
    if (controller->stick_x < 0)
        controller->keys[H1_PC_KEY_LEFT] = true;
    if (controller->stick_x > 0)
        controller->keys[H1_PC_KEY_RIGHT] = true;
    if (controller->stick_y < 0)
        controller->keys[H1_PC_KEY_UP] = true;
    if (controller->stick_y > 0)
        controller->keys[H1_PC_KEY_DOWN] = true;
    controller->keys[h1_action_key(pc, 2)] |= controller->trigger_left;
    controller->keys[h1_action_key(pc, 3)] |= controller->trigger_right;
    /* 右摇杆上推折叠小地图；右摇杆按下仍保留原来的技能快捷键。 */
    controller->keys[H1_PC_KEY_TAB] = controller->right_stick_y < 0;
    /* 右摇杆下推对应原版 Z：打开物品整理，回中后可再次按入关闭。 */
    controller->keys[H1_PC_KEY_Z] = controller->right_stick_y > 0;
}

/* Rebuild held sources too, so changing a binding cannot leave its old key stuck. */
void h1_pc_set_action_keys(H1Pc *pc, const unsigned native_codes[4])
{
    int changed = 0;
    for (unsigned action = 0; action < 4; ++action) {
        H1PcKey key = h1_key_for_native_code(native_codes[action]);
        changed |= pc->action_keys[action] != key;
        pc->action_keys[action] = key;
    }
    if (changed) {
        for (unsigned slot = 0; slot < H1_PC_CONTROLLERS; ++slot)
            update_controller_keys(pc, &pc->controllers[slot]);
        h1_input_merge_keys(pc);
    }
}

/* SDL 添加事件携带设备下标，后续输入与拔出事件使用稳定的 instance ID。 */
static void open_controller(H1Pc *pc, int device_index)
{
    if (!SDL_IsGameController(device_index))
        return;
    SDL_JoystickID instance = SDL_JoystickGetDeviceInstanceID(device_index);
    if (instance < 0)
        return;
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot)
        if (pc->controllers[slot].handle && pc->controllers[slot].instance == instance)
            return;
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot) {
        H1Controller *controller = &pc->controllers[slot];
        if (controller->handle)
            continue;
        controller->handle = SDL_GameControllerOpen(device_index);
        if (controller->handle) {
            controller->instance = instance;
            SDL_Log("Controller connected: %s", SDL_GameControllerName(controller->handle));
        }
        return;
    }
}

/* 手柄初始化失败时保留键盘游戏能力，并报告具体 SDL 原因。 */
void h1_controllers_open(H1Pc *pc)
{
    if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) < 0) {
        SDL_LogWarn(SDL_LOG_CATEGORY_INPUT, "Controller initialization failed: %s", SDL_GetError());
        return;
    }
    pc->controllers_initialized = true;
    SDL_RWops *mappings = SDL_RWFromFile("gamecontrollerdb.txt", "rb");
    if (mappings) {
        if (SDL_GameControllerAddMappingsFromRW(mappings, 1) < 0)
            SDL_LogWarn(SDL_LOG_CATEGORY_INPUT, "Controller mappings: %s", SDL_GetError());
    } else
        SDL_ClearError(); /* 可选映射文件不存在不是运行错误。 */
    SDL_GameControllerEventState(SDL_ENABLE);
    for (int index = 0; index < SDL_NumJoysticks(); ++index)
        open_controller(pc, index);
}

/* 失焦时清空所有手柄的状态，不自动恢复仍按住的旧输入。 */
void h1_controllers_clear(H1Pc *pc)
{
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot) {
        H1Controller *controller = &pc->controllers[slot];
        memset(controller->buttons, 0, sizeof(controller->buttons));
        memset(controller->keys, 0, sizeof(controller->keys));
        controller->stick_x = controller->stick_y = controller->right_stick_y = 0;
        controller->trigger_left = controller->trigger_right = false;
    }
}

/* 处理热插拔、按钮和带死区的模拟轴；忽略不属于已打开设备的事件。 */
void h1_controllers_event(H1Pc *pc, const SDL_Event *event)
{
    if (!pc->controllers_initialized)
        return;
    if (event->type == SDL_CONTROLLERDEVICEADDED) {
        open_controller(pc, event->cdevice.which);
        return;
    }
    if (event->type == SDL_CONTROLLERDEVICEREMOVED) {
        for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot) {
            H1Controller *controller = &pc->controllers[slot];
            if (controller->handle && controller->instance == event->cdevice.which) {
                SDL_GameControllerClose(controller->handle);
                memset(controller, 0, sizeof(*controller));
            }
        }
        for (int index = 0; index < SDL_NumJoysticks(); ++index)
            open_controller(pc, index);
        return;
    }
    if (!pc->input_focused ||
        (event->type != SDL_CONTROLLERBUTTONDOWN && event->type != SDL_CONTROLLERBUTTONUP &&
         event->type != SDL_CONTROLLERAXISMOTION))
        return;
    SDL_JoystickID instance =
        event->type == SDL_CONTROLLERAXISMOTION ? event->caxis.which : event->cbutton.which;
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot) {
        H1Controller *controller = &pc->controllers[slot];
        if (!controller->handle || controller->instance != instance)
            continue;
        if (event->type == SDL_CONTROLLERAXISMOTION) {
            int value = event->caxis.value;
            switch (event->caxis.axis) {
            case SDL_CONTROLLER_AXIS_LEFTX:
                controller->stick_x = stick_direction(controller->stick_x, value);
                break;
            case SDL_CONTROLLER_AXIS_LEFTY:
                controller->stick_y = stick_direction(controller->stick_y, value);
                break;
            case SDL_CONTROLLER_AXIS_RIGHTY:
                controller->right_stick_y = stick_direction(controller->right_stick_y, value);
                break;
            case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
                controller->trigger_left = value >= (controller->trigger_left ? 8000 : 11000);
                break;
            case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
                controller->trigger_right = value >= (controller->trigger_right ? 8000 : 11000);
                break;
            default:
                break;
            }
        } else if (event->cbutton.button < SDL_CONTROLLER_BUTTON_MAX) {
            controller->buttons[event->cbutton.button] = event->type == SDL_CONTROLLERBUTTONDOWN;
        }
        update_controller_keys(pc, controller);
        return;
    }
}

/* 先关闭全部句柄，再释放本运行时初始化的手柄子系统引用。 */
void h1_controllers_close(H1Pc *pc)
{
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot)
        if (pc->controllers[slot].handle)
            SDL_GameControllerClose(pc->controllers[slot].handle);
    if (pc->controllers_initialized)
        SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER);
}
