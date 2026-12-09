#include "platform/runtime.h"
#include "platform/textures.h"
#include "platform/paths.h"
#include "platform/text_encoding.h"
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#ifdef _WIN32
#include <windows.h>
#endif
/** 将游戏 GBK 字符串转换为 SDL 使用的 UTF-8；调用方释放返回值。 */
static char *text_gbk_to_utf8(const char *input_gbk)
{
#ifdef _WIN32
    int converted_length = MultiByteToWideChar(936, 0, input_gbk, -1, NULL, 0);
    wchar_t *wide_text = malloc(converted_length * sizeof(*wide_text));
    MultiByteToWideChar(936, 0, input_gbk, -1, wide_text, converted_length);
    converted_length = WideCharToMultiByte(CP_UTF8, 0, wide_text, -1, NULL, 0, NULL, NULL);
    char *utf8_text = malloc(converted_length);
    WideCharToMultiByte(CP_UTF8, 0, wide_text, -1, utf8_text, converted_length, NULL, NULL);
    free(wide_text);
    return utf8_text;
#else
    return mission_gbk_to_utf8(input_gbk);
#endif
}
/** 将 SDL 输入的 UTF-8 转为原游戏使用的 GBK；调用方释放返回值。 */
char *text_utf8_to_gbk(const char *input)
{
#ifdef _WIN32
    int converted_length = MultiByteToWideChar(CP_UTF8, 0, input, -1, NULL, 0);
    wchar_t *wide_text = malloc(converted_length * sizeof(*wide_text));
    MultiByteToWideChar(CP_UTF8, 0, input, -1, wide_text, converted_length);
    converted_length = WideCharToMultiByte(936, 0, wide_text, -1, NULL, 0, NULL, NULL);
    char *gbk_text = malloc(converted_length);
    WideCharToMultiByte(936, 0, wide_text, -1, gbk_text, converted_length, NULL, NULL);
    free(wide_text);
    return gbk_text;
#else
    return mission_utf8_to_gbk(input);
#endif
}
/** 取得原数据布局中的零结尾字符串视图。 */
static char *native_string(SdlGameRuntime *runtime, uint32_t address)
{
    return (char *)native_pointer(runtime, address, 1);
}
/** 在本地 data 目录打开文件，返回宿主文件槽编号。 */
static uint32_t data_file_open(SdlGameRuntime *runtime, uint32_t path_address,
                               uint32_t mode_address)
{
    char path[512];
    const char *original_path = native_string(runtime, path_address), *basename = original_path;
    for (const char *cursor = original_path; *cursor; cursor++)
        if (*cursor == '/' || *cursor == '\\')
            basename = cursor + 1;
    if (!paths_game_file(runtime, basename, path, sizeof(path))) return 0;
    for (unsigned file_slot = 1; file_slot < 64; file_slot++)
        if (!runtime->open_files[file_slot]) {
            runtime->open_files[file_slot] = game_file_open(path, native_string(runtime, mode_address));
            if (runtime->trace_log) {
                fprintf(runtime->trace_log, "FILE %s %s -> %u\n", path,
                        native_string(runtime, mode_address),
                        runtime->open_files[file_slot] ? file_slot : 0);
                fflush(runtime->trace_log);
            }
            return runtime->open_files[file_slot] ? file_slot : 0;
        }
    return 0;
}
/** 将 SDL 宿主按键映射为游戏原键码。 */
static uint32_t h1_key_code_from_sdl(unsigned host_key)
{
    static const uint8_t h1_key_codes[H1_PC_KEY_COUNT] = {
        0,   16, 17, 18, 19, 20,  21, 22,  30,  31, 32,  33,  34,  35,  36,
        104, 44, 45, 46, 47, 48,  49, 109, 57,  1,  28,  105, 108, 106, 23,
        24,  25, 37, 38, 86, 106, 50, 103, 111, 28, 105, 1,   42,
        [H1_PC_KEY_TAB] = 240};
    return host_key < H1_PC_KEY_COUNT ? h1_key_codes[host_key] : 0;
}
/** 检查自动退出时间，并把定时测试输入注入 SDL 事件队列。 */
void sdl_pump_events(SdlGameRuntime *runtime)
{
    uint32_t elapsed_ms = (uint32_t)h1_pc_ticks_ms(runtime->host);
    if (runtime->execution_limit_ms && elapsed_ms >= runtime->execution_limit_ms)
        runtime->quit_requested = 1;
    while (runtime->input_script && elapsed_ms >= runtime->input_time_ms + runtime->input_script_lag_ms) {
        /* Optional CLI replay retains each original gap after slow HD drawing.
         * Interactive input and normal absolute-time replays are unchanged. */
        if (runtime->input_script_paced)
            runtime->input_script_lag_ms = elapsed_ms - runtime->input_time_ms;
        if (runtime->input_scancode) {
            /* Scripted tests represent input to this window even when desktop
             * focus moves to another app between cases. Normal interactive
             * input still follows the host's real focus-loss handling. */
            if (runtime->input_pressed) {
                SDL_Event focus_event;
                SDL_zero(focus_event);
                focus_event.type = SDL_WINDOWEVENT;
                focus_event.window.windowID = SDL_GetWindowID(SDL_GetWindowFromID(h1_pc_window_id(runtime->host)));
                focus_event.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
                SDL_PushEvent(&focus_event);
            }
            SDL_Event key_event;
            SDL_zero(key_event);
            key_event.type = runtime->input_pressed ? SDL_KEYDOWN : SDL_KEYUP;
            key_event.key.windowID = SDL_GetWindowID(SDL_GetWindowFromID(h1_pc_window_id(runtime->host)));
            key_event.key.keysym.scancode = (SDL_Scancode)runtime->input_scancode;
            SDL_PushEvent(&key_event);
            fprintf(runtime->trace_log, "INPUT %u %u %u\n", elapsed_ms, runtime->input_scancode,
                    runtime->input_pressed);
            fflush(runtime->trace_log);
        } else if (runtime->input_pressed & 0x80000000u) {
            /* Existing three-column replay remains compatible. Scancode0 with
             * marker bit31 carries a pointer: bit30=down,x=low16,y=bits16..29.
             * Inject SDL events directly so OS focus/async mouse state cannot
             * discard a synthetic button-up intended for this test window. */
            int x=runtime->input_pressed & 0xffff, y=(runtime->input_pressed>>16)&0x3fff;
            if(x>=H1_PC_WIDTH || y>=H1_PC_HEIGHT) {
                runtime_fail(runtime,0,"scripted pointer outside game coordinates");
                runtime->quit_requested=1;
                break;
            }
            SDL_Window *window=SDL_GetWindowFromID(h1_pc_window_id(runtime->host));
            SDL_Renderer *renderer=SDL_GetRenderer(window);
            SDL_Event pointer;SDL_zero(pointer);
            int down=(runtime->input_pressed & 0x40000000u)!=0;
            pointer.type=down?SDL_MOUSEBUTTONDOWN:SDL_MOUSEBUTTONUP;
            pointer.button.windowID=SDL_GetWindowID(window);pointer.button.button=SDL_BUTTON_LEFT;
            pointer.button.state=down?SDL_PRESSED:SDL_RELEASED;
            SDL_RenderLogicalToWindow(renderer,(x+.5f)*display_width(runtime)/H1_PC_WIDTH,
                (y+.5f)*display_height(runtime)/H1_PC_HEIGHT,&pointer.button.x,&pointer.button.y);
            if(SDL_PushEvent(&pointer)!=1)runtime_fail(runtime,0,"scripted SDL pointer enqueue");
            if(runtime->trace_log) {
                fprintf(runtime->trace_log,"POINTER_SCRIPT %u %s %d,%d\n",elapsed_ms,down?"down":"up",x,y);
                fflush(runtime->trace_log);
            }
        }
        if (fscanf(runtime->input_script, "%u %u %u", &runtime->input_time_ms,
                   &runtime->input_scancode, &runtime->input_pressed) != 3) {
            fclose(runtime->input_script);
            runtime->input_script = NULL;
        }
    }
}
/** 按接口表和槽偏移分派事件、计时、内存、文件和对话框服务。 */
uint32_t sdl_api_dispatch(SdlGameRuntime *runtime, unsigned table, unsigned offset,
                          const uint32_t *arguments)
{
    runtime->service_arguments = arguments;
    uint32_t first_argument = arguments[0], second_argument = arguments[1],
             third_argument = arguments[2], fourth_argument = arguments[3], return_value = 0;
    if (!runtime->service_call_counts[table][offset / 4]++ && runtime->trace_log) {
        fprintf(runtime->trace_log, "API %u+%03x args=%08x %08x %08x %08x more=%08x %08x\n", table,
                offset, first_argument, second_argument, third_argument, fourth_argument,
                arguments[4], arguments[5]);
        fflush(runtime->trace_log);
    }
    if (table == 4 && offset == 0x94) { /* Original diagnostic logger. */
    } else if (table == 2 && sdl_audio_dispatch(runtime, offset, &return_value)) {
    } else if (table == 2 && offset == 0x8c)
        return_value = 0;
    else if (table == 2 && offset == 0x90)
        return_value = 0x80008000;
    else if (table == 0 && (offset == 0x6e0 || offset == 0x6a8 || offset == 0xaa4 ||
                            offset == 0x84c || offset == 0x850 || offset == 0xaa8))
        return_value = 1;
    else if (table == 0 && offset == 0xadc)
        return_value = 0;
    else if (table == 0 && offset == 0x9d8)
        return_value = h1_pc_native_key_down(runtime->host, first_argument);
    else if (table == 0 && offset == 0x890) {
        runtime->timer_period_ms = second_argument ? second_argument : 30;
        runtime->next_timer_ms = (uint32_t)h1_pc_ticks_ms(runtime->host) + runtime->timer_period_ms;
        return_value = 1;
    } else if (table == 0 && offset == 0x888)
        runtime->random_state = first_argument;
    else if (table == 0 && offset == 0x88c) {
        runtime->random_state = runtime->random_state * 0x41c64e6du + 0x3039u;
        return_value = runtime->random_state / 0xffffu & 0x7fff;
    } else if (table == 0 && offset == 0x894)
        return_value = 1;
    else if (table == 0 && (offset == 0x998 || offset == 0xad8))
        return_value = 1;
    /* The physical CC2500 network has no peers on a standalone PC. */
    else if (table == 0 && (offset == 0x99c || offset == 0x9a0 || offset == 0x9a4))
        return_value = 1;
    else if (table == 0 && offset == 0x9bc)
        return_value = 0;
    else if (table == 0 && offset == 0x9c0)
        return_value = 0xffffffffu;
    else if (table == 0 && offset == 0x9c4)
        return_value = 1;
    else if (table == 0 && offset == 0x9e8)
        return_value =
            sdl_text_input_dialog(runtime, first_argument, second_argument, third_argument);
    else if (table == 0 && (offset == 0x9dc || offset == 0x2b8)) {
        char *message = text_gbk_to_utf8(
                 native_string(runtime, offset == 0x2b8 ? second_argument : first_argument)),
             *title = text_gbk_to_utf8(
                 native_string(runtime, offset == 0x2b8 ? third_argument : second_argument));
        SDL_MessageBoxButtonData buttons[2] = {
            {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "OK"},
            {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 2, "Cancel"}};
        unsigned flags = offset == 0x2b8 ? fourth_argument : third_argument;
        int kind = flags & 15;
        if (kind == 4) {
            buttons[0].buttonid = 6;
            buttons[0].text = "Yes";
            buttons[1].buttonid = 7;
            buttons[1].text = "No";
        }
        SDL_MessageBoxData box = {SDL_MESSAGEBOX_INFORMATION,
                                  SDL_GetWindowFromID(h1_pc_window_id(runtime->host)),
                                  title,
                                  message,
                                  kind ? 2 : 1,
                                  buttons,
                                  NULL};
        int choice = 2;
        SDL_ShowMessageBox(&box, &choice);
        return_value = (uint32_t)choice;
        free(message);
        free(title);
    } else if (table == 0 && offset == 0x85c)
        runtime->event_read = runtime->event_write = 0;
    else if (table == 0 && offset == 0x858) {
        unsigned entry_index = runtime->event_write++ % 64;
        runtime->queued_events[entry_index][0] = first_argument;
        runtime->queued_events[entry_index][1] = second_argument;
        runtime->queued_events[entry_index][2] = third_argument;
        return_value = 1;
    } else if (table == 0 && offset == 0x884) {
        uint16_t screen_geometry[8] = {480, 272, 0, 0, 480, 272, 0, 0};
        for (int entry_index = 0; entry_index < 8; entry_index++)
            native_write_u16(runtime, first_argument + entry_index * 2,
                             screen_geometry[entry_index]);
    } else if ((table == 0 && offset == 0x860) || (table == 3 && offset == 8))
        return_value = native_allocate(runtime, first_argument);
    else if ((table == 0 && offset == 0x864) || (table == 3 && offset == 12))
        native_release(runtime, first_argument);
    else if (table == 0 && offset == 0x878) {
        memmove(native_pointer(runtime, first_argument, third_argument),
                native_pointer(runtime, second_argument, third_argument), third_argument);
        return_value = first_argument;
    } else if (table == 0 && offset == 0x87c) {
        memset(native_pointer(runtime, first_argument, third_argument), (int)second_argument,
               third_argument);
        return_value = first_argument;
    } else if (table == 0 && offset == 0x86c) {
        return_value = first_argument;
        strcpy(native_string(runtime, first_argument), native_string(runtime, second_argument));
    } else if (table == 0 && offset == 0x870)
        return_value = (uint32_t)strlen(native_string(runtime, first_argument));
    else if (table == 0 && offset == 0x874)
        return_value = (uint32_t)strcmp(native_string(runtime, first_argument),
                                        native_string(runtime, second_argument));
    else if (table == 0 && offset == 0x880) {
        snprintf(native_string(runtime, second_argument), 40,
                 third_argument == 16  ? "%x"
                 : third_argument == 8 ? "%o"
                                       : "%d",
                 first_argument);
        return_value = second_argument;
    } else if (table == 0 && (offset == 0x98c || offset == 0x988)) {
        uint32_t byte_count = offset == 0x98c
                                  ? fourth_argument
                                  : ((uint32_t)native_read_u16(runtime, second_argument + 8) *
                                     native_read_u8(runtime, second_argument + 4) / 8) *
                                            native_read_u16(runtime, second_argument + 10) +
                                        12;
        uint32_t allocation_address = native_allocate(runtime, byte_count + 22);
        native_write_u32(runtime, first_argument, allocation_address);
        if (allocation_address) {
            memcpy(native_pointer(runtime, allocation_address, byte_count),
                   native_pointer(runtime, second_argument, byte_count), byte_count);
            native_write_u32(runtime, first_argument + 8,
                             native_read_u8(runtime, second_argument + 5) && third_argument ? 1
                                                                                            : 0);
            sdl_texture_bind_decoded(runtime, second_argument, allocation_address);
            return_value = 1;
        }
    } else if (table == 0 && offset == 0x990) {
        sdl_texture_unbind_decoded(runtime, native_read_u32(runtime, first_argument));
        native_release(runtime, native_read_u32(runtime, first_argument));
        return_value = 1;
    } else if (table == 0 && (offset == 0x994 || offset == 0x9f4)) {
        uint32_t allocation_address = native_read_u32(runtime, second_argument);
        if (allocation_address) {
            native_write_u16(runtime, first_argument + 2,
                             native_read_u16(runtime, allocation_address + 8));
            native_write_u16(runtime, first_argument + 4,
                             native_read_u16(runtime, allocation_address + 10));
            native_write_u16(runtime, first_argument + 10,
                             native_read_u8(runtime, allocation_address + 4));
            native_write_u16(runtime, first_argument + 6,
                             native_read_u16(runtime, allocation_address + 8) *
                                 native_read_u8(runtime, allocation_address + 4) / 8);
            return_value = allocation_address + 12;
        }
    } else if (table == 0 && offset == 0x934)
        return_value = data_file_open(runtime, first_argument, second_argument);
    else if (table == 0 && offset == 0x91c) {
        const char *name = native_string(runtime, first_argument);
        for (const char *s = name; *s; s++)
            if (*s == '/' || *s == '\\')
                name = s + 1;
        char path[512];
        if (!paths_game_file(runtime, name, path, sizeof(path))) return UINT32_MAX;
        return_value = (uint32_t)remove(path);
    } else if (table == 0 && offset == 0x938) {
        return_value =
            second_argument < 64 && runtime->open_files[second_argument]
                ? (uint32_t)game_file_putc((int)first_argument, runtime->open_files[second_argument])
                : 0xffffffffu;
    } else if (table == 0 && offset == 0x940) {
        if (fourth_argument < 64 && runtime->open_files[fourth_argument])
            return_value = (uint32_t)game_file_read(
                native_pointer(runtime, first_argument, second_argument * third_argument),
                second_argument, third_argument, runtime->open_files[fourth_argument]);
        if (first_argument == 0x83cc1030u && second_argument == 2 &&
            third_argument == 17 && return_value == 17)
            runtime->controls_loaded = 1;
    } else if (table == 0 && offset == 0x944) {
        if (first_argument < 64 && runtime->open_files[first_argument]) {
            int seek_result = game_file_seek(runtime->open_files[first_argument], (int32_t)second_argument,
                                    third_argument);
            return_value =
                seek_result ? 0xffffffffu : (uint32_t)game_file_tell(runtime->open_files[first_argument]);
        } else
            return_value = 0xffffffffu;
    } else if (table == 0 && offset == 0x924) {
        if (first_argument < 64 && runtime->open_files[first_argument]) {
            return_value = game_file_close(runtime->open_files[first_argument]);
            runtime->open_files[first_argument] = NULL;
        }
    } else if (table == 0 && offset == 0x948) {
        return_value = first_argument < 64 && runtime->open_files[first_argument]
                           ? (uint32_t)game_file_tell(runtime->open_files[first_argument])
                           : 0xffffffffu;
    } else if (table == 0 && offset == 0x94c) {
        if (runtime->service_call_counts[table][offset / 4] == 1) {
            fprintf(runtime->trace_log, "WORLD save camera=%u,%u\n",
                    native_read_u16(runtime, 0x83c7941c), native_read_u16(runtime, 0x83c7946a));
            fflush(runtime->trace_log);
        }
        if (fourth_argument < 64 && runtime->open_files[fourth_argument])
            return_value = (uint32_t)game_file_write(
                native_pointer(runtime, first_argument, second_argument * third_argument),
                second_argument, third_argument, runtime->open_files[fourth_argument]);
    } else if (table == 0 && offset == 0x854) {
        if (runtime->controls_loaded) {
            const unsigned actions[] = {
                native_read_u16(runtime, 0x83cc1036u), native_read_u16(runtime, 0x83cc1038u),
                native_read_u16(runtime, 0x83cc103eu), native_read_u16(runtime, 0x83cc1040u)
            };
            h1_pc_set_action_keys(runtime->host, actions);
        }
        sdl_pump_events(runtime);
        native_write_u32(runtime, first_argument, 0);
        native_write_u32(runtime, first_argument + 4, 0);
        native_write_u32(runtime, first_argument + 8, 0);
        H1PcEvent host_event;
        if (runtime->event_read != runtime->event_write) {
            unsigned entry_index = runtime->event_read++ % 64;
            for (unsigned word_index = 0; word_index < 3; word_index++)
                native_write_u32(runtime, first_argument + word_index * 4,
                                 runtime->queued_events[entry_index][word_index]);
            return_value = 1;
        }
        SDL_Event pointer_event;
        SDL_PumpEvents();
        if (!return_value &&
            SDL_PeepEvents(&pointer_event, 1, SDL_GETEVENT, SDL_MOUSEBUTTONDOWN,
                           SDL_MOUSEBUTTONUP) == 1 &&
            pointer_event.button.button == SDL_BUTTON_LEFT) {
            /* SDL_RenderSetLogicalSize 已把事件缩放到实际画布；这里只做游戏坐标逆映射。 */
            int game_x, game_y;
            if (display_input_coordinates(runtime, pointer_event.button.x, pointer_event.button.y,
                                          &game_x, &game_y)) {
                if (runtime->trace_log && getenv("H1_TRACE_POINTER")) {
                    fprintf(runtime->trace_log,"POINTER %u %s %d,%d\n",
                        (unsigned)h1_pc_ticks_ms(runtime->host),
                        pointer_event.type==SDL_MOUSEBUTTONDOWN?"down":"up",game_x,game_y);
                    fflush(runtime->trace_log);
                }
                native_write_u32(runtime, first_argument,
                                 pointer_event.type == SDL_MOUSEBUTTONDOWN ? 1 : 2);
                native_write_u32(runtime, first_argument + 4, 0);
                native_write_u32(runtime, first_argument + 8,
                                 ((uint32_t)(uint16_t)game_y << 16) | (uint16_t)game_x);
                return_value = 1;
            }
        }
        while (!return_value && h1_pc_poll_event(runtime->host, &host_event)) {
            if (host_event.type == H1_PC_EVENT_QUIT) {
                runtime->quit_requested = 1;
                break;
            }
            native_write_u32(runtime, first_argument,
                             host_event.type == H1_PC_EVENT_KEY_DOWN ? 0x10 : 0x12);
            native_write_u32(runtime, first_argument + 4, h1_key_code_from_sdl(host_event.key));
            native_write_u32(runtime, first_argument + 8, 0);
            return_value = 1;
            break;
        }
        uint32_t now = (uint32_t)h1_pc_ticks_ms(runtime->host);
        if (!return_value && runtime->timer_period_ms &&
            (int32_t)(now - runtime->next_timer_ms) >= 0) {
            native_write_u32(runtime, first_argument, 0x144);
            native_write_u32(runtime, first_argument + 4, 1);
            native_write_u32(runtime, first_argument + 8, 0);
            runtime->next_timer_ms += runtime->timer_period_ms;
            if ((int32_t)(now - runtime->next_timer_ms) > (int32_t)(runtime->timer_period_ms * 4))
                runtime->next_timer_ms = now + runtime->timer_period_ms;
            sdl_profile_frame(runtime);
            return_value = 1;
            if (!runtime->world_polling)
                sdl_present_frame(runtime);
        }
        if (!runtime->world_polling)
            runtime->next_render_counter = 0;
        if (!return_value && runtime->world_polling && runtime->display.render_fps > 0) {
            uint64_t counter = SDL_GetPerformanceCounter();
            uint64_t period = SDL_GetPerformanceFrequency() / runtime->display.render_fps;
            if (!runtime->next_render_counter || counter >= runtime->next_render_counter) {
                if (!runtime->next_render_counter || counter - runtime->next_render_counter > period * 4)
                    runtime->next_render_counter = counter;
                runtime->next_render_counter += period;
                native_write_u32(runtime, first_argument, 0x145);
                native_write_u32(runtime, first_argument + 4, 0);
                native_write_u32(runtime, first_argument + 8, 0);
                return_value = 1;
            }
        }
        if (!return_value)
            h1_pc_delay(1);
    } else if (table == 1 && offset == 0x48) {
        native_write_u32(runtime, second_argument, 65536);
        native_write_u32(runtime, second_argument + 4, 65536);
        native_write_u32(runtime, second_argument + 8, 1);
        native_write_u32(runtime, second_argument + 12, 512);
    } else if (table == 0 && sdl_graphics_dispatch(runtime, offset, &return_value)) {
    } else
        return runtime_fail(runtime, 0, "unimplemented service");
    return return_value;
}

/** Trace decoded state before map_enter deliberately centers it on the original tile grid. */
void sdl_trace_save_restore(SdlGameRuntime *runtime, unsigned x, unsigned y)
{
    if (runtime->trace_log) {
        fprintf(runtime->trace_log, "WORLD load camera=%u,%u\n", x, y);
        fflush(runtime->trace_log);
    }
}
