#include "internal.h"

#include <stdio.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s (%s)\n", __FILE__, __LINE__, #condition, h1_pc_error()); \
        return false; \
    } \
} while (0)

/* 校验局部提交的 SDL 纹理像素、未提交区域和绘制边界。 */
static bool verify_video(H1Pc *pc)
{
    const uint16_t src[] = {0xf800, 0x07e0, 0x001f, 0xffff};
    uint16_t pixels[4] = {0};
    uint16_t outside = 0xffff;
    CHECK(h1_pc_blit(pc, 10, 20, 2, 2, src) == 0);
    CHECK(h1_pc_blit(pc, 12, 20, 1, 1, src) == 0);
    CHECK(h1_pc_read(pc, 10, 20, 2, 2, pixels) == 0);
    CHECK(memcmp(src, pixels, sizeof(src)) == 0);
    CHECK(h1_pc_present(pc, 10, 20, 11, 21) == 0);

    const SDL_Rect updated = {10, 20, 2, 2};
    const SDL_Rect untouched = {12, 20, 1, 1};
    CHECK(SDL_RenderCopy(pc->renderer, pc->texture, NULL, NULL) == 0);
    memset(pixels, 0, sizeof(pixels));
    CHECK(SDL_RenderReadPixels(pc->renderer, &updated, SDL_PIXELFORMAT_RGB565, pixels, 4) == 0);
    CHECK(memcmp(src, pixels, sizeof(src)) == 0);
    CHECK(SDL_RenderReadPixels(pc->renderer, &untouched, SDL_PIXELFORMAT_RGB565, &outside, 2) == 0);
    CHECK(outside == 0);
    CHECK(h1_pc_blit(pc, H1_PC_WIDTH - 1, 0, 2, 1, src) < 0);
    CHECK(h1_pc_present(pc, 11, 20, 10, 21) < 0);
    puts("PASS RGB565 transfer, partial SDL texture updates and bounds");
    return true;
}

/* 将测试键盘事件送入 SDL 的真实事件队列。 */
static bool push_key(H1Pc *pc, Uint32 type, SDL_Scancode key, Uint8 repeat)
{
    SDL_Event event = {0};
    event.type = type;
    event.key.windowID = SDL_GetWindowID(pc->window);
    event.key.repeat = repeat;
    event.key.keysym.scancode = key;
    return SDL_PushEvent(&event) == 1;
}

/* 验证多个键独立松开、共享键码、重复键和失焦清理。 */
static bool verify_input(H1Pc *pc)
{
    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);
    SDL_ClearError();
    H1PcEvent result;
    CHECK(push_key(pc, SDL_KEYDOWN, SDL_SCANCODE_RIGHT, 0));
    CHECK(push_key(pc, SDL_KEYDOWN, SDL_SCANCODE_K, 0));
    CHECK(push_key(pc, SDL_KEYDOWN, SDL_SCANCODE_RALT, 0));
    CHECK(push_key(pc, SDL_KEYDOWN, SDL_SCANCODE_K, 1));
    CHECK(h1_pc_poll_event(pc, &result) && result.type == H1_PC_EVENT_KEY_DOWN && result.key == H1_PC_KEY_RIGHT);
    CHECK(h1_pc_poll_event(pc, &result) && result.key == H1_PC_KEY_K);
    CHECK(h1_pc_poll_event(pc, &result) && result.key == H1_PC_KEY_RIGHT_ALT);
    CHECK(!h1_pc_poll_event(pc, &result));
    CHECK(h1_pc_native_key_down(pc, 106) && h1_pc_native_key_down(pc, 37));

    CHECK(push_key(pc, SDL_KEYUP, SDL_SCANCODE_RIGHT, 0));
    CHECK(h1_pc_poll_event(pc, &result) && result.type == H1_PC_EVENT_KEY_UP && result.key == H1_PC_KEY_RIGHT);
    CHECK(!h1_pc_key_down(pc, H1_PC_KEY_RIGHT) && h1_pc_native_key_down(pc, 106));
    CHECK(!h1_pc_poll_event(pc, &result));

    SDL_Event focus = {0};
    focus.type = SDL_WINDOWEVENT;
    focus.window.windowID = SDL_GetWindowID(pc->window);
    focus.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
    /* 同一帧注入松键与失焦，再将 SDL 的本轮事件取完。 */
    CHECK(push_key(pc, SDL_KEYUP, SDL_SCANCODE_RALT, 0));
    CHECK(SDL_PushEvent(&focus) == 1);
    CHECK(h1_pc_poll_event(pc, &result) && result.key == H1_PC_KEY_RIGHT_ALT);
    CHECK(!h1_pc_native_key_down(pc, 106) && h1_pc_key_down(pc, H1_PC_KEY_K));
    CHECK(!h1_pc_poll_event(pc, &result) && !h1_pc_key_down(pc, H1_PC_KEY_K));
    SDL_Event quit = {0};
    quit.type = SDL_QUIT;
    CHECK(SDL_PushEvent(&quit) == 1);
    CHECK(h1_pc_poll_event(pc, &result) && result.type == H1_PC_EVENT_QUIT);
    puts("PASS independent keys, H1 native aliases, repeat, focus and quit");
    return true;
}

/* 验证单调计时以及真实 SDL 设备的 PCM 帧队列。 */
static bool verify_time_and_audio(H1Pc *pc)
{
    uint64_t ms = h1_pc_ticks_ms(pc);
    uint32_t tick = h1_pc_ticks_80hz(pc);
    h1_pc_delay(30);
    CHECK(h1_pc_ticks_ms(pc) - ms >= 25);
    CHECK(h1_pc_ticks_80hz(pc) - tick >= 2);

    const int16_t silence[128 * 2] = {0};
    CHECK(h1_pc_audio_open(pc, 22050, 2) == 0);
    SDL_PauseAudioDevice(pc->audio, 1);
    CHECK(h1_pc_audio_queue(pc, silence, 128) == 0);
    CHECK(h1_pc_audio_queued(pc) == 128);
    h1_pc_audio_clear(pc);
    CHECK(h1_pc_audio_queued(pc) == 0);
    puts("PASS monotonic timer, 80 Hz conversion and stereo PCM queue");
    return true;
}

/* 检查文件写入、相对定位、读回和关闭，并清理测试文件。 */
static bool verify_files(void)
{
    char path[80];
    snprintf(path, sizeof(path), "h1-sdl-probe-%llu.bin",
        (unsigned long long)SDL_GetPerformanceCounter());
    H1PcFile *file = h1_pc_file_open(path, "w+b");
    CHECK(file != NULL);

    const uint8_t src[] = {3, 1, 4, 1, 5};
    uint8_t dst[3] = {0};
    bool ok = h1_pc_file_write(file, src, 1, sizeof(src)) == sizeof(src) &&
        h1_pc_file_seek(file, -3, H1_PC_SEEK_END) == 2 &&
        h1_pc_file_read(file, dst, 1, sizeof(dst)) == sizeof(dst) &&
        memcmp(dst, src + 2, sizeof(dst)) == 0;
    int closed = h1_pc_file_close(file);
    int removed = remove(path);
    CHECK(ok && closed == 0 && removed == 0);
    puts("PASS host binary file write, seek and readback");
    return true;
}

/* 从普通 SDL 启动路径执行全部运行时检查。 */
int main(void)
{
    H1Pc *pc = h1_pc_open("H1 SDL runtime probe", 1);
    if (!pc) {
        fprintf(stderr, "%s\n", h1_pc_error());
        return 1;
    }
    printf("SDL video driver: %s\n", SDL_GetCurrentVideoDriver());
    bool result = verify_video(pc) && verify_input(pc) && verify_time_and_audio(pc) && verify_files();
    h1_pc_close(pc);
    return result ? 0 : 1;
}
