#include "internal.h"

#include <stdio.h>
#include <string.h>

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            fprintf(stderr, "FAIL controller line %d: %s (%s)\n", __LINE__, #condition,            \
                    SDL_GetError());                                                               \
            return false;                                                                          \
        }                                                                                          \
    } while (0)

/* SDL 虚拟设备通过真实 joystick/controller 更新路径产生事件，不直接写游戏状态。 */
static SDL_Joystick *attach_controller(void)
{
    int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6, 15, 0);
    if (index < 0)
        return NULL;
    char guid[33], mapping[768];
    SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(index), guid, sizeof(guid));
    snprintf(mapping, sizeof(mapping),
             "%s,H1 virtual gamepad,a:b0,b:b1,x:b2,y:b3,back:b4,guide:b5,start:b6,"
             "leftstick:b7,rightstick:b8,leftshoulder:b9,rightshoulder:b10,"
             "dpup:b11,dpdown:b12,dpleft:b13,dpright:b14,leftx:a0,lefty:a1,"
             "rightx:a2,righty:a3,lefttrigger:a4,righttrigger:a5,",
             guid);
    if (SDL_GameControllerAddMapping(mapping) < 0)
        return NULL;
    SDL_Joystick *joystick = SDL_JoystickOpen(index);
    if (joystick) {
        SDL_JoystickSetVirtualAxis(joystick, 4, -32768);
        SDL_JoystickSetVirtualAxis(joystick, 5, -32768);
        SDL_JoystickUpdate();
    }
    return joystick;
}

/* 取完本轮真实事件，记录变化数量；防止队列卡住导致测试无限等待。 */
static int drain_events(H1Pc *pc, H1PcEvent *events)
{
    SDL_JoystickUpdate();
    H1PcEvent event;
    int count = 0;
    while (h1_pc_poll_event(pc, &event)) {
        if (count == 32)
            return -1;
        if (events)
            events[count] = event;
        ++count;
    }
    return count;
}

/* 使用本窗口的键盘事件验证键盘与手柄对同一游戏键的独立持有。 */
static bool keyboard(H1Pc *pc, bool down, SDL_Scancode scancode)
{
    SDL_Event event; SDL_zero(event);
    event.type = down ? SDL_KEYDOWN : SDL_KEYUP;
    event.key.windowID = SDL_GetWindowID(pc->window);
    event.key.keysym.scancode = scancode;
    return SDL_PushEvent(&event) == 1;
}

/* 检查全部游戏按钮、扳机、共享菜单键及不受支持的 Guide 按钮。 */
static bool verify_buttons(H1Pc *pc, SDL_Joystick *joystick)
{
    const struct {
        int button;
        H1PcKey key;
    } cases[] = {{0, H1_PC_KEY_ENTER},      {1, H1_PC_KEY_ESCAPE}, {2, H1_PC_KEY_A},
                 {3, H1_PC_KEY_S},          {4, H1_PC_KEY_P},      {6, H1_PC_KEY_ESCAPE},
                 {7, H1_PC_KEY_I},          {8, H1_PC_KEY_Y},      {9, H1_PC_KEY_PAGE_UP},
                 {10, H1_PC_KEY_PAGE_DOWN}, {11, H1_PC_KEY_UP},    {12, H1_PC_KEY_DOWN},
                 {13, H1_PC_KEY_LEFT},      {14, H1_PC_KEY_RIGHT}};
    H1PcEvent events[32];
    for (unsigned test = 0; test < sizeof(cases) / sizeof(cases[0]); ++test) {
        CHECK(SDL_JoystickSetVirtualButton(joystick, cases[test].button, 1) == 0);
        CHECK(drain_events(pc, events) == 1);
        CHECK(events[0].type == H1_PC_EVENT_KEY_DOWN && events[0].key == cases[test].key);
        CHECK(h1_pc_key_down(pc, cases[test].key));
        CHECK(SDL_JoystickSetVirtualButton(joystick, cases[test].button, 0) == 0);
        CHECK(drain_events(pc, events) == 1);
        CHECK(events[0].type == H1_PC_EVENT_KEY_UP && !h1_pc_key_down(pc, cases[test].key));
    }
    CHECK(SDL_JoystickSetVirtualButton(joystick, 1, 1) == 0);
    CHECK(drain_events(pc, NULL) == 1);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 6, 1) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 1, 0) == 0);
    CHECK(drain_events(pc, NULL) == 0 && h1_pc_key_down(pc, H1_PC_KEY_ESCAPE));
    CHECK(SDL_JoystickSetVirtualButton(joystick, 6, 0) == 0);
    CHECK(drain_events(pc, NULL) == 1);
    for (int axis = 4; axis <= 5; ++axis) {
        H1PcKey key = axis == 4 ? H1_PC_KEY_D : H1_PC_KEY_F;
        CHECK(SDL_JoystickSetVirtualAxis(joystick, axis, 24000) == 0);
        CHECK(drain_events(pc, NULL) == 1 && h1_pc_key_down(pc, key));
        CHECK(SDL_JoystickSetVirtualAxis(joystick, axis, -32768) == 0);
        CHECK(drain_events(pc, NULL) == 1 && !h1_pc_key_down(pc, key));
    }
    CHECK(SDL_JoystickSetVirtualButton(joystick, 5, 1) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 5, 0) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    puts("PASS 14 mapped buttons, shared Escape and both triggers");
    return true;
}

/* 验证摇杆死区、回差、直接反向、对角线以及键盘/十字键混用。 */
static bool verify_axes(H1Pc *pc, SDL_Joystick *joystick)
{
    H1PcEvent events[32];
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, 4000) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, 12000) == 0);
    CHECK(drain_events(pc, NULL) == 1 && h1_pc_native_key_down(pc, 106));
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, 9000) == 0);
    CHECK(drain_events(pc, NULL) == 0 && h1_pc_native_key_down(pc, 106));
    CHECK(SDL_JoystickSetVirtualButton(joystick, 14, 1) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, 0) == 0);
    CHECK(drain_events(pc, NULL) == 0 && h1_pc_native_key_down(pc, 106));
    CHECK(keyboard(pc, true, SDL_SCANCODE_RIGHT));
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 14, 0) == 0);
    CHECK(drain_events(pc, NULL) == 0 && h1_pc_native_key_down(pc, 106));
    CHECK(keyboard(pc, false, SDL_SCANCODE_RIGHT));
    CHECK(drain_events(pc, NULL) == 1 && !h1_pc_native_key_down(pc, 106));
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, -20000) == 0);
    CHECK(drain_events(pc, NULL) == 1);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, 20000) == 0);
    CHECK(drain_events(pc, events) == 2);
    CHECK(events[0].type == H1_PC_EVENT_KEY_UP && events[0].key == H1_PC_KEY_LEFT);
    CHECK(events[1].type == H1_PC_EVENT_KEY_DOWN && events[1].key == H1_PC_KEY_RIGHT);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 1, -20000) == 0);
    CHECK(drain_events(pc, NULL) == 1 && h1_pc_native_key_down(pc, 103));
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 0, 0) == 0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 1, 0) == 0);
    CHECK(drain_events(pc, NULL) == 2);
    puts("PASS deadzone, hysteresis, reversal, diagonals and mixed input ownership");
    return true;
}

/* 右摇杆上下分别切换小地图/整理；反向释放前一个键，技能按键保持独立。 */
static bool verify_minimap_stick(H1Pc *pc,SDL_Joystick *joystick)
{
    H1PcEvent events[32];
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,-7000)==0);CHECK(drain_events(pc,NULL)==0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,-16000)==0);CHECK(drain_events(pc,events)==1);
    CHECK(events[0].key==H1_PC_KEY_TAB && events[0].type==H1_PC_EVENT_KEY_DOWN && h1_pc_native_key_down(pc,240));
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,-9500)==0);CHECK(drain_events(pc,NULL)==0);
    CHECK(keyboard(pc,true,SDL_SCANCODE_TAB));CHECK(drain_events(pc,NULL)==0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,0)==0);CHECK(drain_events(pc,NULL)==0 && h1_pc_native_key_down(pc,240));
    CHECK(keyboard(pc,false,SDL_SCANCODE_TAB));CHECK(drain_events(pc,events)==1 && events[0].type==H1_PC_EVENT_KEY_UP);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,18000)==0);CHECK(drain_events(pc,events)==1);
    CHECK(events[0].key==H1_PC_KEY_Z && events[0].type==H1_PC_EVENT_KEY_DOWN && h1_pc_native_key_down(pc,44));
    CHECK(SDL_JoystickSetVirtualButton(joystick,8,1)==0);CHECK(drain_events(pc,events)==1 && events[0].key==H1_PC_KEY_Y);
    CHECK(SDL_JoystickSetVirtualButton(joystick,8,0)==0);CHECK(drain_events(pc,NULL)==1);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,-18000)==0);CHECK(drain_events(pc,events)==2);
    CHECK(!h1_pc_native_key_down(pc,44) && h1_pc_native_key_down(pc,240));
    h1_controllers_clear(pc);CHECK(!pc->controllers[0].keys[H1_PC_KEY_TAB]);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,0)==0);drain_events(pc,NULL);
    puts("PASS minimap/loot stick,deadzone,hysteresis,keyboard ownership and unchanged stick-click skill");return true;
}

/* 使用真实设备热插拔确认多手柄共用按键及拔出后的释放事件。 */
static bool verify_hotplug(H1Pc *pc, SDL_Joystick *first)
{
    SDL_Joystick *second = attach_controller();
    CHECK(second);
    CHECK(drain_events(pc, NULL) == 0);
    int opened = 0;
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot)
        opened += pc->controllers[slot].handle &&
                  (pc->controllers[slot].instance == SDL_JoystickInstanceID(first) ||
                   pc->controllers[slot].instance == SDL_JoystickInstanceID(second));
    CHECK(opened == 2);
    CHECK(SDL_JoystickSetVirtualButton(first, 0, 1) == 0);
    CHECK(drain_events(pc, NULL) == 1);
    CHECK(SDL_JoystickSetVirtualButton(second, 0, 1) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualButton(first, 0, 0) == 0);
    CHECK(drain_events(pc, NULL) == 0 && h1_pc_native_key_down(pc, 28));
    SDL_JoystickID instance = SDL_JoystickInstanceID(second);
    for (int index = 0; index < SDL_NumJoysticks(); ++index)
        if (SDL_JoystickGetDeviceInstanceID(index) == instance) {
            CHECK(SDL_JoystickDetachVirtual(index) == 0);
            break;
        }
    SDL_JoystickClose(second);
    CHECK(drain_events(pc, NULL) == 1 && !h1_pc_native_key_down(pc, 28));
    puts("PASS hotplug, two-controller ownership and unplug release");
    return true;
}

/* 失焦期间忽略手柄输入，重新聚焦后允许新按入，并覆盖模态对话框的事件入口。 */
static bool verify_focus_and_modal(H1Pc *pc, SDL_Joystick *joystick)
{
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 1) == 0);
    CHECK(drain_events(pc, NULL) == 1);
    SDL_Event focus; SDL_zero(focus);
    focus.type = SDL_WINDOWEVENT;
    focus.window.windowID = SDL_GetWindowID(pc->window);
    focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
    CHECK(SDL_PushEvent(&focus) == 1);
    CHECK(drain_events(pc, NULL) == 0 && !h1_pc_native_key_down(pc, 28));
    CHECK(SDL_JoystickSetVirtualButton(joystick, 1, 1) == 0);
    CHECK(drain_events(pc, NULL) == 0 && !h1_pc_native_key_down(pc, 1));
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 0) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 1, 0) == 0);
    CHECK(drain_events(pc, NULL) == 0);
    focus.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
    CHECK(SDL_PushEvent(&focus) == 1);
    CHECK(drain_events(pc, NULL) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 1) == 0);
    SDL_JoystickUpdate();
    SDL_Event raw;
    H1PcEvent event;
    int presses = 0;
    while (SDL_PollEvent(&raw))
        if (h1_pc_handle_event(pc, &raw, &event) && event.type == H1_PC_EVENT_KEY_DOWN) {
            CHECK(event.key == H1_PC_KEY_ENTER);
            ++presses;
        }
    CHECK(presses == 1);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 0) == 0);
    CHECK(drain_events(pc, NULL) == 1 && !h1_pc_native_key_down(pc, 28));
    puts("PASS focus cleanup, background suppression and modal input translation");
    return true;
}

/* Gameplay rebinding follows held sources, without moving via old A/S/D/F keys. */
static bool verify_action_bindings(H1Pc *pc, SDL_Joystick *joystick)
{
    const unsigned modern[]={36,37,16,18}, custom[]={34,35,46,47}, legacy[]={30,31,32,33};
    h1_pc_set_action_keys(pc,modern);
    CHECK(!SDL_JoystickSetVirtualButton(joystick,2,1));drain_events(pc,NULL);
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_J) && !h1_pc_key_down(pc,H1_PC_KEY_A));
    h1_pc_set_action_keys(pc,custom);drain_events(pc,NULL);
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_J) && h1_pc_key_down(pc,H1_PC_KEY_G));
    CHECK(!SDL_JoystickSetVirtualButton(joystick,2,0));drain_events(pc,NULL);
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_G));h1_pc_set_action_keys(pc,modern);
    CHECK(!SDL_JoystickSetVirtualButton(joystick,3,1));
    CHECK(!SDL_JoystickSetVirtualAxis(joystick,4,32767));
    CHECK(!SDL_JoystickSetVirtualAxis(joystick,5,32767));drain_events(pc,NULL);
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_K) && h1_pc_key_down(pc,H1_PC_KEY_Q) && h1_pc_key_down(pc,H1_PC_KEY_E));
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_S) && !h1_pc_key_down(pc,H1_PC_KEY_D) && !h1_pc_key_down(pc,H1_PC_KEY_F));
    CHECK(!SDL_JoystickSetVirtualButton(joystick,3,0));
    CHECK(!SDL_JoystickSetVirtualAxis(joystick,4,-32768));
    CHECK(!SDL_JoystickSetVirtualAxis(joystick,5,-32768));drain_events(pc,NULL);
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_K) && !h1_pc_key_down(pc,H1_PC_KEY_Q) && !h1_pc_key_down(pc,H1_PC_KEY_E));
    h1_pc_set_action_keys(pc,legacy);drain_events(pc,NULL);
    puts("PASS controller modern/custom action bindings, held rebinding and trigger releases");return true;
}

/* 分别验证启动前已插入和运行后热插入的 SDL 标准手柄。 */
int main(void)
{
    SDL_SetMainReady();
    /* Only the zero-vendor/product virtual devices belong to this test. */
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT,"0x0000/0x0000");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_GAMECONTROLLER) < 0)
        return 1;
    printf("Physical joysticks before virtual devices: %d\n", SDL_NumJoysticks());
    SDL_Joystick *joystick = attach_controller();
    H1Pc *pc = joystick ? h1_pc_open("H1 controller probe", 1) : NULL;
    if (!pc) {
        fprintf(stderr, "%s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    bool result = pc->controllers[0].handle && drain_events(pc, NULL) == 0 &&
                  verify_buttons(pc, joystick) && verify_axes(pc, joystick) && verify_minimap_stick(pc,joystick) &&
                  verify_action_bindings(pc, joystick) && verify_hotplug(pc, joystick) && verify_focus_and_modal(pc, joystick);
    h1_pc_close(pc);
    SDL_JoystickClose(joystick);
    SDL_Quit();
    return result ? 0 : 1;
}
