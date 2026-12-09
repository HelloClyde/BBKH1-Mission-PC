#ifndef H1_PC_INTERNAL_H
#define H1_PC_INTERNAL_H

#include "h1_pc.h"
#include <SDL.h>

#define H1_PC_CONTROLLERS 4

/* 每个手柄独立记录输入来源，合并时不覆盖键盘或其他手柄。 */
typedef struct H1Controller {
    SDL_GameController *handle;
    SDL_JoystickID instance;
    bool buttons[SDL_CONTROLLER_BUTTON_MAX];
    int stick_x, stick_y, right_stick_y;
    bool trigger_left, trigger_right;
    bool keys[H1_PC_KEY_COUNT];
} H1Controller;

struct H1Pc {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Texture *rgb_texture;
    int rgb_width, rgb_height;
    SDL_AudioDeviceID audio;
    unsigned audio_channels;
    uint64_t start_ms;
    bool keys[H1_PC_KEY_COUNT];
    bool keyboard_keys[H1_PC_KEY_COUNT];
    bool reported_keys[H1_PC_KEY_COUNT];
    bool input_focused;
    uint32_t touch_event_type, touch_mask;
    bool controllers_initialized;
    H1Controller controllers[H1_PC_CONTROLLERS];
    H1PcKey action_keys[4];
    uint16_t pixels[H1_PC_HEIGHT * H1_PC_WIDTH];
};

/* 手柄设备与输入状态由独立模块维护，键盘模块统一输出 H1 事件。 */
void h1_controllers_open(H1Pc *pc);
void h1_controllers_close(H1Pc *pc);
void h1_controllers_event(H1Pc *pc, const SDL_Event *event);
void h1_controllers_clear(H1Pc *pc);
H1PcKey h1_key_for_native_code(unsigned code);
void h1_input_merge_keys(H1Pc *pc);
/* Hosts that do not opt in retain the original A/S/D/F action layout. */
static inline H1PcKey h1_action_key(const H1Pc *pc, unsigned action)
{
    static const H1PcKey original[] = {H1_PC_KEY_A, H1_PC_KEY_S, H1_PC_KEY_D, H1_PC_KEY_F};
    return pc->action_keys[action] ? pc->action_keys[action] : original[action];
}
int h1_touch_bind(H1Pc *pc);
void h1_touch_unbind(H1Pc *pc);
void h1_touch_clear(H1Pc *pc);
void h1_touch_event(H1Pc *pc,const SDL_Event *event);
void h1_touch_merge(H1Pc *pc);

#endif
