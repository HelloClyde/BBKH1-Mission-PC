#include "platform/runtime.h"
#include "platform/minimap.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            fprintf(stderr, "FAIL game controller line %d: %s (%s)\n", __LINE__, #condition,       \
                    SDL_GetError());                                                               \
            return 1;                                                                              \
        }                                                                                          \
    } while (0)

/* 通过和游戏包装器相同的事件接口读取三个原生字段。 */
static uint32_t game_event(SdlGameRuntime *runtime, uint32_t event[3])
{
    const uint32_t arguments[12] = {(uint32_t)(uintptr_t)event};
    return sdl_api_dispatch(runtime, 0, 0x854, arguments);
}

/* 游戏接口允许一轮轮询暂时无事件，和主循环一样继续消费后续 SDL 批次。 */
static uint32_t wait_game_event(SdlGameRuntime *runtime, uint32_t event[3])
{
    Uint64 started = SDL_GetTicks64();
    do {
        uint32_t result = game_event(runtime, event);
        if (result)
            return result;
    } while (SDL_GetTicks64() - started < 1000);
    return 0;
}

/* 把文字编辑键送入真实窗口队列，覆盖退格连发而不伪造编辑结果。 */
static int editing_key(Uint32 window, Uint32 type, Uint8 repeat)
{
    SDL_Event event = {0};
    event.type = type;
    event.key.windowID = window;
    event.key.repeat = repeat;
    event.key.keysym.scancode = SDL_SCANCODE_BACKSPACE;
    return SDL_PushEvent(&event);
}

/* 验证虚拟手柄到原游戏 ABI、按住查询和真实姓名输入框的完整平台路径。 */
int main(void)
{
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SdlGameRuntime *runtime = &g_sdl_runtime;
    runtime->host = h1_pc_open("Mission controller integration", 1);
    CHECK(runtime->host);
    runtime->trace_log = tmpfile();
    CHECK(runtime->trace_log);
    runtime->active_pixels = runtime->canvas_pixels[0] = calloc(480 * 272, sizeof(uint32_t));
    CHECK(runtime->active_pixels);
    runtime->canvas_fonts[0] = runtime->font_height = 16;

    int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER, 6, 15, 0);
    CHECK(index >= 0);
    SDL_Joystick *joystick = SDL_JoystickOpen(index);
    CHECK(joystick);
    char guid[33], mapping[320];
    SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(index), guid, sizeof(guid));
    snprintf(mapping, sizeof(mapping),
             "%s,Mission virtual gamepad,a:b0,b:b1,dpdown:b12,"
             "leftx:a0,lefty:a1,righty:a3,lefttrigger:a4,righttrigger:a5,",
             guid);
    CHECK(SDL_GameControllerAddMapping(mapping) >= 0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 4, -32768) == 0);
    CHECK(SDL_JoystickSetVirtualAxis(joystick, 5, -32768) == 0);
    SDL_JoystickUpdate();
    uint32_t event[3];
    for (int count = 0; count < 32 && game_event(runtime, event); ++count) {
    }

    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 1) == 0);
    SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime, event) && event[0] == 0x10 && event[1] == 28);
    const uint32_t held[12] = {28};
    CHECK(sdl_api_dispatch(runtime, 0, 0x9d8, held) == 1);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 0) == 0);
    SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime, event) && event[0] == 0x12 && event[1] == 28);
    CHECK(sdl_api_dispatch(runtime, 0, 0x9d8, held) == 0);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 12, 1) == 0);
    SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime, event) && event[0] == 0x10 && event[1] == 108);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 12, 0) == 0);
    SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime, event) && event[0] == 0x12 && event[1] == 108);
    puts("PASS controller -> SDL -> native game event ABI and held-key query");

    uint32_t navigation_cells[16*16];for(unsigned i=0;i<16*16;++i)navigation_cells[i]=1;
    minimap_set_map(runtime,1,1,16,16,navigation_cells);
    minimap_draw(runtime,0,272,80,4,32,16);
    int probe_x,probe_y;CHECK(minimap_project(runtime,100,80,&probe_x,&probe_y));
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,-18000)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x10 && event[1]==240);
    CHECK(minimap_handle_event(runtime,event));
    for(unsigned i=0;i<480*272;++i)runtime->active_pixels[i]=0x0b1020;
    minimap_draw(runtime,0,272,80,4,32,16);CHECK(runtime->active_pixels[probe_y*480+probe_x]==0x0b1020);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,0)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x12 && event[1]==240);CHECK(minimap_handle_event(runtime,event));
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,-18000)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x10 && event[1]==240);CHECK(minimap_handle_event(runtime,event));
    for(unsigned i=0;i<480*272;++i)runtime->active_pixels[i]=0x0b1020;
    minimap_draw(runtime,0,272,80,4,32,16);CHECK(runtime->active_pixels[probe_y*480+probe_x]!=0x0b1020);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,0)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x12 && event[1]==240);CHECK(minimap_handle_event(runtime,event));
    minimap_shutdown(runtime);
    puts("PASS right-stick-up -> SDL -> native240 -> actual minimap collapse/restore pixels");

    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,18000)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x10 && event[1]==44);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,12000)==0);SDL_JoystickUpdate();
    CHECK(!wait_game_event(runtime,event));
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,0)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x12 && event[1]==44);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,18000)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x10 && event[1]==44);
    CHECK(SDL_JoystickSetVirtualAxis(joystick,3,0)==0);SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime,event) && event[0]==0x12 && event[1]==44);
    puts("PASS right-stick-down -> SDL -> native44 loot toggle,held threshold and release/repress");

    const char title[] = "Name";
    char name[32] = "ABCD";
    Uint32 window = SDL_GetWindowID(SDL_GetWindowFromID(1));
    CHECK(editing_key(window, SDL_KEYDOWN, 0) == 1);
    CHECK(editing_key(window, SDL_KEYDOWN, 1) == 1);
    CHECK(editing_key(window, SDL_KEYUP, 0) == 1);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 1) == 0);
    SDL_JoystickUpdate();
    CHECK(sdl_text_input_dialog(runtime, (uint32_t)(uintptr_t)title, (uint32_t)(uintptr_t)name,
                                sizeof(name) - 1) == 1);
    CHECK(!strcmp(name, "AB"));
    CHECK(SDL_JoystickSetVirtualButton(joystick, 0, 0) == 0);
    SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime, event) && event[0] == 0x12 && event[1] == 28);

    CHECK(editing_key(window, SDL_KEYDOWN, 0) == 1);
    CHECK(editing_key(window, SDL_KEYUP, 0) == 1);
    CHECK(SDL_JoystickSetVirtualButton(joystick, 1, 1) == 0);
    SDL_JoystickUpdate();
    CHECK(sdl_text_input_dialog(runtime, (uint32_t)(uintptr_t)title, (uint32_t)(uintptr_t)name,
                                sizeof(name) - 1) == 0);
    CHECK(!strcmp(name, "AB"));
    CHECK(SDL_JoystickSetVirtualButton(joystick, 1, 0) == 0);
    SDL_JoystickUpdate();
    CHECK(wait_game_event(runtime, event) && event[0] == 0x12 && event[1] == 1);
    CHECK(!runtime->runtime_failed);
    puts("PASS real name dialog: gamepad A accepts, B cancels, keyboard backspace repeats");
    SDL_JoystickClose(joystick);
    h1_pc_close(runtime->host);
    free(runtime->canvas_pixels[0]);
    fclose(runtime->trace_log);
    return 0;
}
