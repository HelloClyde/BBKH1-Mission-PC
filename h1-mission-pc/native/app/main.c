#include "game/core/lifecycle.h"
#include "compat/data_layout.h"
#include "platform/runtime.h"
#include "platform/minimap.h"
#include "platform/textures.h"
#include "platform/fonts.h"
#include "platform/terrain.h"
#include "platform/gpu_scene.h"

#include <SDL.h>
#include <stdlib.h>
#include <string.h>
#include "platform/process.h"
#include "platform/paths.h"
#ifdef H1_PORTABLE_NATIVE
#include "portable/core.h"
#endif

#define GAME_DATA_BASE 0x83c00000u
#define GAME_DATA_BYTES 0xe0000u
#define GAME_INITIAL_DATA_BASE 0x83c6a2d0u

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;

/** 保留原存档与资源需要的数据地址，载入常量并绑定命名的 C 接口表。 */
static void *initialize_game_data(void)
{
#ifdef H1_PORTABLE_NATIVE
    if (!portable_core_initialize()) return NULL;
    return portable_core_pointer(GAME_DATA_BASE, GAME_DATA_BYTES);
#else
    void *data_region = platform_reserve_data((void *)GAME_DATA_BASE, GAME_DATA_BYTES);
    if (!data_region) return NULL;
    memcpy((void *)GAME_INITIAL_DATA_BASE, game_initial_data, game_initial_data_size);
    loader_gui_api = &native_gui;
    loader_file_api = &native_files;
    loader_system_api = &native_sys;
    loader_resource_api = &native_resources;
    return data_region;
#endif
}

/** Release the data ABI through its owner after all native host users have stopped. */
static void release_game_data(void *data_region)
{
#ifdef H1_PORTABLE_NATIVE
    (void)data_region;
    portable_core_shutdown();
#else
    platform_release_data(data_region, GAME_DATA_BYTES);
#endif
}

/** 导出完整实际分辨率画布，截图不经过原逻辑分辨率的中间缩图。 */
static void write_frame_capture(SdlGameRuntime *runtime, const char *capture_path)
{
    sdl_gpu_scene_materialize(runtime);
    int width = display_width(runtime), height = display_height(runtime);
    SDL_Surface *capture = SDL_CreateRGBSurfaceWithFormatFrom(
        runtime->canvas_pixels[0], width, height, 32, width * 4, SDL_PIXELFORMAT_RGB888);
    if (capture) {
        SDL_SaveBMP(capture, capture_path);
        SDL_FreeSurface(capture);
    }
}

/** 按依赖顺序关闭声音、文件、画布和 SDL 窗口。 */
static void shutdown_runtime(SdlGameRuntime *runtime)
{
    sdl_profile_shutdown(runtime);
    sdl_gpu_scene_shutdown(runtime);
    minimap_shutdown(runtime);
    sdl_audio_shutdown(runtime);
    sdl_textures_shutdown(runtime);
    sdl_fonts_shutdown(runtime);
    sdl_terrain_shutdown(runtime);
    free(runtime->legacy_pixels);
    if (runtime->trace_log)
        fclose(runtime->trace_log);
    if (runtime->input_script)
        fclose(runtime->input_script);
    for (unsigned slot = 0; slot < 64; ++slot) {
        if (runtime->open_files[slot])
            game_file_close(runtime->open_files[slot]);
        free(runtime->canvas_pixels[slot]);
    }
    h1_pc_close(runtime->host);
}

/** 建立 SDL 宿主，直接调用 C 游戏入口，并在退出后集中释放资源。 */
int main(int argc, char **argv)
{
    /* SDLActivity can invoke main again without unloading the native library. */
    memset(&g_sdl_runtime, 0, sizeof(g_sdl_runtime));
    platform_process_initialize();
    const char *config_path = "mission-pc.ini";
    const char *data_root = NULL;
    const char *positional[3] = {0};
    unsigned positional_count = 0;
    int explicit_config = 0;
    for (int argument = 1; argument < argc; ++argument) {
        if (!strcmp(argv[argument], "--config") && argument + 1 < argc) {
            config_path = argv[++argument];
            explicit_config = 1;
        } else if (!strcmp(argv[argument], "--data-root") && argument + 1 < argc) {
            data_root = argv[++argument];
        } else if (argv[argument][0] == '-' || positional_count == 3) {
            fprintf(
                stderr,
                "Usage: h1_mission [duration-ms] [capture.bmp] [input-script] [--config FILE] [--data-root DIR]\n");
            return 1;
        } else
            positional[positional_count++] = argv[argument];
    }
    SdlGameRuntime *runtime = &g_sdl_runtime;
    if (!paths_initialize(runtime, data_root, config_path, explicit_config)) return 1;
    if (!display_settings_load(&runtime->display, runtime->display_config_path, explicit_config))
        return 1;
    void *data_region = initialize_game_data();
    if (!data_region)
        return 1;

#ifdef _WIN32
    /* Use the executable's multi-size application icon for both SDL title-bar sizes. */
    SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON, "101");
    SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON_SMALL, "101");
#endif
    runtime->host = h1_pc_open_window("H1 Mission HD", runtime->display.window_width,
                                      runtime->display.window_height);
    if (!runtime->host) {
        fprintf(stderr, "%s\n", h1_pc_error());
        release_game_data(data_region);
        return 1;
    }
    char trace_path[sizeof(runtime->save_directory) + 32];
    snprintf(trace_path, sizeof(trace_path), "%s%s", runtime->save_directory,
             runtime->save_directory[0] ? "/../native-trace.log" : "native-trace.log");
    runtime->trace_log = fopen(trace_path, "w");
    sdl_profile_init(runtime);
    runtime->volume_percent = 99;
    runtime->active_pixels = runtime->canvas_pixels[0] = calloc(1, display_canvas_bytes(runtime));
    if (!runtime->active_pixels) {
        fprintf(stderr, "Unable to allocate configured render resolution\n");
        shutdown_runtime(runtime);
        release_game_data(data_region);
        return 1;
    }
    if (h1_pc_present_rgb(runtime->host, runtime->active_pixels, display_width(runtime),
                          display_height(runtime), runtime->display.linear_filter) < 0) {
        fprintf(stderr, "%s\n", h1_pc_error());
        shutdown_runtime(runtime);
        release_game_data(data_region);
        return 1;
    }
    for (unsigned canvas = 0; canvas < 64; ++canvas)
        runtime->canvas_fonts[canvas] = 12;
    if (positional[0])
        runtime->execution_limit_ms = strtoull(positional[0], NULL, 10);
    if (positional[2]) {
        /* Test-only replay can preserve key holds across slow HD menu draws. */
        const char *paced = getenv("H1_SCRIPT_PACED");
        runtime->input_script_paced = paced && !strcmp(paced, "1");
        runtime->input_script = fopen(positional[2], "r");
        if (!runtime->input_script) {
            perror(positional[2]);
            shutdown_runtime(runtime);
            release_game_data(data_region);
            return 1;
        }
    }
    if (!setjmp(runtime->exit_point))
        game_entry();

    const char *video_driver = SDL_GetCurrentVideoDriver(), *audio_driver = SDL_GetCurrentAudioDriver();
    fprintf(stderr, "SDL video=%s audio=%s\n", video_driver ? video_driver : "none",
            audio_driver ? audio_driver : "none");
    sdl_audio_shutdown(runtime);
    fprintf(stderr, "Display: window=%dx%d render=%dx%d logical=%dx%d\n",
            runtime->display.window_width, runtime->display.window_height, display_width(runtime),
            display_height(runtime), H1_PC_WIDTH, H1_PC_HEIGHT);
    fprintf(stderr, "Native C exit: ms=%llu failed=%d camera=%u,%u audio=%llu nonzero=%llu\n",
            (unsigned long long)h1_pc_ticks_ms(runtime->host), runtime->runtime_failed, g_camera_x,
            g_camera_y, (unsigned long long)runtime->mixed_pcm_samples,
            (unsigned long long)runtime->nonzero_pcm_samples);
    if (positional[1])
        write_frame_capture(runtime, positional[1]);
    shutdown_runtime(runtime);
    release_game_data(data_region);
    return runtime->runtime_failed ? 1 : 0;
}
