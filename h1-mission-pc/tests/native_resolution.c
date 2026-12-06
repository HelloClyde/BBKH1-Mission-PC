#include "platform/runtime.h"
#include "platform/textures.h"
#include "platform/bitmap.h"
#include "platform/api_tables.h"
#include <SDL.h>
#include <direct.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <winioctl.h>
#include <io.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(test)                                                                                \
    do {                                                                                           \
        if (!(test)) {                                                                             \
            fprintf(stderr, "FAIL resolution line %d: %s\n", __LINE__, #test);                     \
            return 1;                                                                              \
        }                                                                                          \
    } while (0)

/** 以和真实 GUI 包装器相同的显式参数调用图形接口。 */
static uint32_t graphics_call(SdlGameRuntime *runtime, unsigned offset, const uint32_t *arguments)
{
    uint32_t result = 0;
    runtime->service_arguments = arguments;
    if (!sdl_graphics_dispatch(runtime, offset, &result))
        runtime->runtime_failed = 1;
    return result;
}

/** 检查配置解析、独立分辨率、图格裁剪、真彩色呈现及窗口输入逆映射。 */
int main(void)
{
    SdlGameRuntime *runtime = &g_sdl_runtime;
    const char *config_path = "resolution-probe.ini";
    FILE *config = fopen(config_path, "w");
    CHECK(config);
    fputs("\xef\xbb\xbf[display]\nwindow_width=1280\nwindow_height=720\nrender_width=960\nrender_"
          "height=544\nfilter=nearest\n[assets]\ncache_mb=1\ntexture_directory=resolution-probe-"
          "textures\n",
          config);
    fclose(config);
    CHECK(display_settings_load(&runtime->display, config_path, 1));
    CHECK(runtime->display.window_width == 1280 && display_width(runtime) == 960);
    CHECK(runtime->display.render_fps == 60);
    config = fopen(config_path, "w");
    fputs("[display]\nrender_fps=30\n", config);
    fclose(config);
    DisplaySettings frame_rate;
    CHECK(display_settings_load(&frame_rate, config_path, 1) && frame_rate.render_fps == 30);
    CHECK(frame_rate.gpu_cache_bytes == DISPLAY_DEFAULT_GPU_CACHE_BYTES);
    config = fopen(config_path, "w");
    fputs("[assets]\ngpu_cache_mb=96\n", config); fclose(config);
    CHECK(display_settings_load(&frame_rate, config_path, 1) && frame_rate.gpu_cache_bytes == 96u*1024u*1024u);
    CHECK(frame_rate.texture_cache_bytes == 64u*1024u*1024u);
    config = fopen(config_path, "w");
    fputs("[assets]\ngpu_cache_mb=0\n", config); fclose(config);
    CHECK(!display_settings_load(&frame_rate, config_path, 1));
    config = fopen(config_path, "w");
    fputs("[assets]\ngpu_cache_mb=1025\n", config); fclose(config);
    CHECK(!display_settings_load(&frame_rate, config_path, 1));
    config = fopen(config_path, "w");
    fputs("[display]\nrender_fps=61\n", config);
    fclose(config);
    CHECK(!display_settings_load(&frame_rate, config_path, 1));
    config = fopen(config_path, "w");
    fputs("[display]\nrender_width=0\n", config);
    fclose(config);
    DisplaySettings invalid;
    CHECK(!display_settings_load(&invalid, config_path, 1));
    config = fopen(config_path, "w");
    fputs("[display]\nrender_width=8192\nrender_height=8192\n", config);
    fclose(config);
    CHECK(!display_settings_load(&invalid, config_path, 1));
    remove(config_path);
    CHECK(!display_settings_load(&invalid, config_path, 1));
    runtime->active_pixels = runtime->canvas_pixels[0] = calloc(1, display_canvas_bytes(runtime));
    CHECK(runtime->active_pixels);
    uint32_t no_arguments[12] = {0};
    uint32_t canvas = graphics_call(runtime, 0x898, no_arguments);
    CHECK(canvas);

    /* A 4x2 logical atlas contains two 2x2 logical tiles. */
    uint8_t original[] = {2, 0,  2, 0, 24, 6, 2, 0, 4, 0,   2, 0, 20, 0,   0,
                          0, 25, 0, 0, 0,  4, 0, 0, 0, 255, 4, 0, 0,  255, 0};
    _mkdir("resolution-probe-textures");
    FILE *texture = fopen("resolution-probe-textures/00007.h1tx", "wb");
    CHECK(texture);
    uint32_t header[] = {1, 2, 2, 4, 4, 2, 1};
    fwrite("H1TX", 1, 4, texture);
    fwrite(header, sizeof(uint32_t), 7, texture);
    uint32_t first[16], second[16];
    for (unsigned index = 0; index < 16; ++index) {
        first[index] = index % 2 ? 0xffabcdef : 0xff123456;
        second[index] = index % 2 ? 0xffef1256 : 0xff34cd78;
    }
    second[15] = 0xffff00ff; /* An RGBA replacement can contain opaque magenta. */
    fwrite(first, 4, 16, texture);
    fwrite(second, 4, 16, texture);
    fclose(texture);
    sdl_texture_source_register(7, (uint32_t)(uintptr_t)original);
    uint32_t descriptor[3] = {0};
    CHECK(native_gui.image_decode((uint32_t)(uintptr_t)descriptor, (uint32_t)(uintptr_t)original, 1,
                                  sizeof(original)));
    runtime->display.texture_cache_bytes = 64; /* One tile: force eviction between atlas frames. */
    uint32_t arguments[12] = {20, 10, 4, 2, 0, 0, descriptor[0], 0, 0, 0, 1, 100};
    graphics_call(runtime, 0x8c4, arguments);
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 8; ++column)
            CHECK(
                runtime->canvas_pixels[0][(20 + row) * 960 + 40 + column] ==
                ((column < 4 ? first[row * 4 + column] : second[row * 4 + column - 4]) & 0xffffff));
    /* Cropping a logical half-tile retains the two distinct physical subpixels. */
    arguments[0] = 30;
    arguments[2] = 1;
    arguments[4] = 1;
    graphics_call(runtime, 0x8c4, arguments);
    CHECK(runtime->canvas_pixels[0][20 * 960 + 60] == 0x123456);
    CHECK(runtime->canvas_pixels[0][20 * 960 + 61] == 0xabcdef);
    uint32_t copy_arguments[12] = {50, 30, 4, 2, 20, 10, canvas, 0};
    graphics_call(runtime, 0x8a8, copy_arguments);
    CHECK(runtime->canvas_pixels[canvas][60 * 960 + 100] == 0x123456);
    CHECK(runtime->canvas_pixels[canvas][60 * 960 + 101] == 0xabcdef);
    uint8_t legacy_descriptor[16] = {0};
    uint32_t read_arguments[12] = {(uint32_t)(uintptr_t)legacy_descriptor, canvas};
    uint32_t legacy = graphics_call(runtime, 0x8f4, read_arguments);
    CHECK(native_read_u16(runtime, (uint32_t)(uintptr_t)legacy_descriptor + 2) == 480);
    CHECK(((uint32_t *)(uintptr_t)legacy)[30 * 480 + 50] == 0x123456);

    /* 32-bit source alpha is also retained in the original-image fallback. */
    uint8_t alpha_image[] = {1, 0, 1, 0, 32, 2, 1, 0, 1, 0, 1, 0, 1, 128, 0, 0, 255, 128};
    sdl_draw_bitmap(runtime, 0, 0, 1, 1, 0, 0, (uint32_t)(uintptr_t)alpha_image, 1, 100);
    CHECK(runtime->canvas_pixels[0][0] == 0x800000);
    runtime->host = h1_pc_open_window("Resolution probe", 960, 544);
    CHECK(runtime->host);
    CHECK(h1_pc_present_rgb(runtime->host, runtime->canvas_pixels[0], 960, 544, 0) == 0);
    SDL_Window *window = SDL_GetWindowFromID(1);
    CHECK(window);
    SDL_Renderer *renderer = SDL_GetRenderer(window);
    uint32_t presented[2];
    SDL_Rect rect = {40, 20, 2, 1};
    CHECK(SDL_RenderReadPixels(renderer, &rect, SDL_PIXELFORMAT_RGB888, presented, 8) == 0);
    CHECK((presented[0] & 0xffffff) == 0x123456 && (presented[1] & 0xffffff) == 0xabcdef);
    SDL_SetWindowSize(window, 1000, 800);
    SDL_PumpEvents();
    SDL_FlushEvents(SDL_MOUSEBUTTONDOWN, SDL_MOUSEBUTTONUP);
    SDL_Event click;
    SDL_zero(click);
    click.type = SDL_MOUSEBUTTONDOWN;
    click.button.windowID = SDL_GetWindowID(window);
    click.button.button = SDL_BUTTON_LEFT;
    click.button.state = SDL_PRESSED;
    click.button.x = 500;
    click.button.y = 400;
    CHECK(SDL_PushEvent(&click) == 1);
    uint32_t game_event[3] = {0};
    CHECK(native_gui.event_poll((uint32_t)(uintptr_t)game_event) == 1);
    int game_x = game_event[2] & 0xffff, game_y = game_event[2] >> 16;
    printf("Resized window click -> game %d, %d\n", game_x, game_y);
    CHECK(game_event[0] == 1 && abs(game_x - 240) <= 1 && abs(game_y - 136) <= 1);
    click.button.y = 20; /* Outside the letterboxed canvas. */
    CHECK(SDL_PushEvent(&click) == 1);
    CHECK(native_gui.event_poll((uint32_t)(uintptr_t)game_event) == 0);
    CHECK(game_event[0] == 0);

    /* Timed SDL replay must deliver both edges, including in a letterboxed
     * resized window, without depending on the desktop's physical mouse. */
    runtime->input_script=tmpfile();CHECK(runtime->input_script);
    fprintf(runtime->input_script,"0 0 %u\n",0x80000000u|(190u<<16)|280u);
    rewind(runtime->input_script);runtime->input_time_ms=0;runtime->input_scancode=0;
    runtime->input_pressed=0xc0000000u|(190u<<16)|280u;
    CHECK(native_gui.event_poll((uint32_t)(uintptr_t)game_event)==1);
    CHECK(game_event[0]==1 && abs((int)(game_event[2]&0xffff)-280)<=1 && abs((int)(game_event[2]>>16)-190)<=1);
    CHECK(native_gui.event_poll((uint32_t)(uintptr_t)game_event)==1);
    CHECK(game_event[0]==2 && abs((int)(game_event[2]&0xffff)-280)<=1 && abs((int)(game_event[2]>>16)-190)<=1);

    /* A 2K version of the largest logical animation exceeds the old 256 MP cap. */
    texture = fopen("resolution-probe-textures/00008.h1tx", "wb");
    CHECK(texture);
    HANDLE sparse = (HANDLE)_get_osfhandle(_fileno(texture));
    DWORD returned;
    CHECK(DeviceIoControl(sparse, FSCTL_SET_SPARSE, NULL, 0, NULL, 0, &returned, NULL));
    uint32_t large_header[] = {1, 300, 300, 1600, 1588, 17, 8};
    fwrite("H1TX", 1, 4, texture);
    fwrite(large_header, 4, 7, texture);
    long large_length = 32 + 1600L * 1588 * 4 * 17 * 8;
    CHECK(!fseek(texture, large_length - 1, SEEK_SET));
    CHECK(fputc(0, texture) != EOF);
    fclose(texture);
    uint32_t source_marker = 0;
    sdl_texture_source_register(8, (uint32_t)(uintptr_t)&source_marker);
    sdl_texture_bind_decoded(runtime, (uint32_t)(uintptr_t)&source_marker, 0x1234);
    runtime->display.texture_cache_bytes = 16 * 1024 * 1024;
    const TextureTile *large_tile = sdl_texture_tile(runtime, 0x1234, 0, 300, 300);
    CHECK(large_tile && large_tile->width == 1600 && large_tile->height == 1588);
    native_gui.image_release((uint32_t)(uintptr_t)descriptor);
    h1_pc_close(runtime->host);
    sdl_textures_shutdown(runtime);
    for (unsigned slot = 0; slot < 64; ++slot)
        free(runtime->canvas_pixels[slot]);
    free(runtime->legacy_pixels);
    remove("resolution-probe-textures/00007.h1tx");
    remove("resolution-probe-textures/00008.h1tx");
    _rmdir("resolution-probe-textures");
    puts("PASS dynamic canvas, native detail, atlas clipping, LRU eviction, RGB888, legacy "
         "readback, resize/input mapping");
    return 0;
}
