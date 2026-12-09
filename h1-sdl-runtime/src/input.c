#include "internal.h"

#include <string.h>

static const SDL_Scancode pc_scancode[H1_PC_KEY_COUNT] = {
    [H1_PC_KEY_Q] = SDL_SCANCODE_Q,
    [H1_PC_KEY_W] = SDL_SCANCODE_W,
    [H1_PC_KEY_E] = SDL_SCANCODE_E,
    [H1_PC_KEY_R] = SDL_SCANCODE_R,
    [H1_PC_KEY_T] = SDL_SCANCODE_T,
    [H1_PC_KEY_Y] = SDL_SCANCODE_Y,
    [H1_PC_KEY_U] = SDL_SCANCODE_U,
    [H1_PC_KEY_A] = SDL_SCANCODE_A,
    [H1_PC_KEY_S] = SDL_SCANCODE_S,
    [H1_PC_KEY_D] = SDL_SCANCODE_D,
    [H1_PC_KEY_F] = SDL_SCANCODE_F,
    [H1_PC_KEY_G] = SDL_SCANCODE_G,
    [H1_PC_KEY_H] = SDL_SCANCODE_H,
    [H1_PC_KEY_J] = SDL_SCANCODE_J,
    [H1_PC_KEY_PAGE_UP] = SDL_SCANCODE_PAGEUP,
    [H1_PC_KEY_Z] = SDL_SCANCODE_Z,
    [H1_PC_KEY_X] = SDL_SCANCODE_X,
    [H1_PC_KEY_C] = SDL_SCANCODE_C,
    [H1_PC_KEY_V] = SDL_SCANCODE_V,
    [H1_PC_KEY_B] = SDL_SCANCODE_B,
    [H1_PC_KEY_N] = SDL_SCANCODE_N,
    [H1_PC_KEY_PAGE_DOWN] = SDL_SCANCODE_PAGEDOWN,
    [H1_PC_KEY_SPACE] = SDL_SCANCODE_SPACE,
    [H1_PC_KEY_ESCAPE] = SDL_SCANCODE_ESCAPE,
    [H1_PC_KEY_ENTER] = SDL_SCANCODE_RETURN,
    [H1_PC_KEY_LEFT_ALT] = SDL_SCANCODE_LALT,
    [H1_PC_KEY_DOWN] = SDL_SCANCODE_DOWN,
    [H1_PC_KEY_RIGHT_ALT] = SDL_SCANCODE_RALT,
    [H1_PC_KEY_I] = SDL_SCANCODE_I,
    [H1_PC_KEY_O] = SDL_SCANCODE_O,
    [H1_PC_KEY_P] = SDL_SCANCODE_P,
    [H1_PC_KEY_K] = SDL_SCANCODE_K,
    [H1_PC_KEY_L] = SDL_SCANCODE_L,
    [H1_PC_KEY_SYMBOL] = SDL_SCANCODE_RCTRL,
    [H1_PC_KEY_RIGHT] = SDL_SCANCODE_RIGHT,
    [H1_PC_KEY_M] = SDL_SCANCODE_M,
    [H1_PC_KEY_UP] = SDL_SCANCODE_UP,
    [H1_PC_KEY_DELETE] = SDL_SCANCODE_DELETE,
    [H1_PC_KEY_CONFIRM] = SDL_SCANCODE_KP_ENTER,
    [H1_PC_KEY_LEFT] = SDL_SCANCODE_LEFT,
    [H1_PC_KEY_BACK] = SDL_SCANCODE_BACKSPACE,
    [H1_PC_KEY_SHIFT] = SDL_SCANCODE_LSHIFT,
    [H1_PC_KEY_FN] = SDL_SCANCODE_LCTRL,
    [H1_PC_KEY_POWER] = SDL_SCANCODE_POWER,
    [H1_PC_KEY_TAB] = SDL_SCANCODE_TAB};

/* H1 V1.41 的矩阵编号到游戏键码表。来源见 README。 */
static const uint8_t native_code[H1_PC_KEY_COUNT] = {
    0,   16, 17, 18, 19,  20,  21,  22, 30, 31, 32, 33, 34, 35,  36, 104, 44,  45, 46,  47, 48, 49,
    109, 57, 1,  28, 105, 108, 106, 23, 24, 25, 37, 38, 86, 106, 50, 103, 111, 28, 105, 1,  42,
    [H1_PC_KEY_TAB] = 240};

/* Convert configurable game shortcuts without depending on SDL physical scancodes. */
H1PcKey h1_key_for_native_code(unsigned code)
{
    for (unsigned key = 1; key < H1_PC_KEY_COUNT; ++key)
        if (native_code[key] == code) return (H1PcKey)key;
    return H1_PC_KEY_NONE;
}

/* 从 SDL 的物理键位查到 H1 事件矩阵编号。 */
static H1PcKey map_scancode(SDL_Scancode scancode)
{
    for (int key = 1; key < H1_PC_KEY_COUNT; ++key) {
        if (pc_scancode[key] == scancode) {
            return (H1PcKey)key;
        }
    }
    return H1_PC_KEY_NONE;
}

/* 按来源合并按住状态；手柄松开时不覆盖键盘，同一设备的别名也保持独立。 */
void h1_input_merge_keys(H1Pc *pc)
{
    memcpy(pc->keys, pc->keyboard_keys, sizeof(pc->keys));
    h1_touch_merge(pc);
    for (int slot = 0; slot < H1_PC_CONTROLLERS; ++slot)
        for (int key = 1; key < H1_PC_KEY_COUNT; ++key)
            pc->keys[key] |= pc->controllers[slot].keys[key];
}

/* 先派发释放，再派发按入；轴反向和拔出设备产生的多条变化不会丢失。 */
static bool next_key_event(H1Pc *pc, H1PcEvent *event)
{
    for (int down = 0; down <= 1; ++down)
        for (int key = 1; key < H1_PC_KEY_COUNT; ++key)
            if (pc->keys[key] == down && pc->keys[key] != pc->reported_keys[key]) {
                pc->reported_keys[key] = pc->keys[key];
                *event =
                    (H1PcEvent){down ? H1_PC_EVENT_KEY_DOWN : H1_PC_EVENT_KEY_UP, (H1PcKey)key};
                return true;
            }
    return false;
}

/* 统一处理普通窗口与文字输入框的 SDL 事件，保留各界面对文本事件的访问。 */
bool h1_pc_handle_event(H1Pc *pc, const SDL_Event *input, H1PcEvent *event)
{
    const Uint32 window = SDL_GetWindowID(pc->window);
    if (input->type == SDL_QUIT ||
        (input->type == SDL_WINDOWEVENT && input->window.windowID == window &&
         input->window.event == SDL_WINDOWEVENT_CLOSE)) {
        *event = (H1PcEvent){H1_PC_EVENT_QUIT, H1_PC_KEY_NONE};
        return true;
    }
    if (input->type == SDL_WINDOWEVENT && input->window.windowID == window) {
        if (input->window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            pc->input_focused = false;
            memset(pc->keyboard_keys, 0, sizeof(pc->keyboard_keys));
            memset(pc->reported_keys, 0, sizeof(pc->reported_keys));
            h1_controllers_clear(pc);
            h1_touch_clear(pc);
        } else if (input->window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
            pc->input_focused = true;
        }
    }
    h1_controllers_event(pc, input);
    h1_touch_event(pc, input);
    if ((input->type == SDL_KEYDOWN || input->type == SDL_KEYUP) && input->key.windowID == window &&
        !input->key.repeat) {
        H1PcKey key = map_scancode(input->key.keysym.scancode);
        if (key != H1_PC_KEY_NONE && (pc->input_focused || input->type == SDL_KEYUP))
            pc->keyboard_keys[key] = input->type == SDL_KEYDOWN;
    }
    h1_input_merge_keys(pc);
    return next_key_event(pc, event);
}

/* 消费已合并的变化和 SDL 队列，重复事件不会重复触发游戏操作。 */
bool h1_pc_poll_event(H1Pc *pc, H1PcEvent *event)
{
    if (next_key_event(pc, event))
        return true;
    SDL_Event input;
    while (SDL_PollEvent(&input))
        if (h1_pc_handle_event(pc, &input, event))
            return true;
    return false;
}

/* 检查一个物理键在最近一次事件轮询后是否仍按住。 */
bool h1_pc_key_down(const H1Pc *pc, H1PcKey key)
{
    return key > H1_PC_KEY_NONE && key < H1_PC_KEY_COUNT && pc->keys[key];
}

/* 任一使用相同原生键码的矩阵键按住时，返回 true。 */
bool h1_pc_native_key_down(const H1Pc *pc, unsigned code)
{
    if (code == 0) {
        return false;
    }
    for (int key = 1; key < H1_PC_KEY_COUNT; ++key) {
        if (native_code[key] == code && pc->keys[key]) {
            return true;
        }
    }
    return false;
}
