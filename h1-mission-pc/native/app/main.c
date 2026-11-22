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
#include <windows.h>

#define GAME_DATA_BASE 0x83c00000u
#define GAME_DATA_BYTES 0xe0000u
#define GAME_INITIAL_DATA_BASE 0x83c6a2d0u

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;

/** 将无法恢复的系统异常记录到日志，避免进程被崩溃对话框挂起。 */
static LONG WINAPI report_unhandled_exception(EXCEPTION_POINTERS *exception)
{
    fprintf(stderr, "Native exception %08lx at %p\n", exception->ExceptionRecord->ExceptionCode,
            exception->ExceptionRecord->ExceptionAddress);
    fflush(NULL);
    ExitProcess(1);
    return EXCEPTION_EXECUTE_HANDLER;
}

/** 保留原存档与资源需要的数据地址，载入常量并绑定命名的 C 接口表。 */
static void *initialize_game_data(void)
{
    void *data_region = VirtualAlloc((void *)GAME_DATA_BASE, GAME_DATA_BYTES,
                                     MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (data_region != (void *)GAME_DATA_BASE) {
        fprintf(stderr, "Unable to reserve original data layout: %lu\n", GetLastError());
        return NULL;
    }
    memcpy((void *)GAME_INITIAL_DATA_BASE, game_initial_data, game_initial_data_size);
    loader_gui_api = &native_gui;
    loader_file_api = &native_files;
    loader_system_api = &native_sys;
    loader_resource_api = &native_resources;
    return data_region;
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
            fclose(runtime->open_files[slot]);
        free(runtime->canvas_pixels[slot]);
    }
    h1_pc_close(runtime->host);
}

/** 建立 SDL 宿主，直接调用 C 游戏入口，并在退出后集中释放资源。 */
int main(int argc, char **argv)
{
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SetUnhandledExceptionFilter(report_unhandled_exception);
    const char *config_path = "mission-pc.ini";
    const char *positional[3] = {0};
    unsigned positional_count = 0;
    int explicit_config = 0;
    for (int argument = 1; argument < argc; ++argument) {
        if (!strcmp(argv[argument], "--config") && argument + 1 < argc) {
            config_path = argv[++argument];
            explicit_config = 1;
        } else if (argv[argument][0] == '-' || positional_count == 3) {
            fprintf(
                stderr,
                "Usage: h1_mission [duration-ms] [capture.bmp] [input-script] [--config FILE]\n");
            return 1;
        } else
            positional[positional_count++] = argv[argument];
    }
    SdlGameRuntime *runtime = &g_sdl_runtime;
    if (!display_settings_load(&runtime->display, config_path, explicit_config))
        return 1;
    if (strlen(config_path) >= sizeof(runtime->display_config_path))
        return 1;
    strcpy(runtime->display_config_path, config_path);
    void *data_region = initialize_game_data();
    if (!data_region)
        return 1;

    runtime->host = h1_pc_open_window("H1 Mission - Native C / SDL2", runtime->display.window_width,
                                      runtime->display.window_height);
    if (!runtime->host) {
        fprintf(stderr, "%s\n", h1_pc_error());
        VirtualFree(data_region, 0, MEM_RELEASE);
        return 1;
    }
    runtime->trace_log = fopen("native-trace.log", "w");
    sdl_profile_init(runtime);
    runtime->volume_percent = 99;
    runtime->active_pixels = runtime->canvas_pixels[0] = calloc(1, display_canvas_bytes(runtime));
    if (!runtime->active_pixels) {
        fprintf(stderr, "Unable to allocate configured render resolution\n");
        shutdown_runtime(runtime);
        VirtualFree(data_region, 0, MEM_RELEASE);
        return 1;
    }
    if (h1_pc_present_rgb(runtime->host, runtime->active_pixels, display_width(runtime),
                          display_height(runtime), runtime->display.linear_filter) < 0) {
        fprintf(stderr, "%s\n", h1_pc_error());
        shutdown_runtime(runtime);
        VirtualFree(data_region, 0, MEM_RELEASE);
        return 1;
    }
    for (unsigned canvas = 0; canvas < 64; ++canvas)
        runtime->canvas_fonts[canvas] = 12;
    if (positional[0])
        runtime->execution_limit_ms = strtoull(positional[0], NULL, 10);
    if (positional[2]) {
        runtime->input_script = fopen(positional[2], "r");
        if (!runtime->input_script) {
            perror(positional[2]);
            shutdown_runtime(runtime);
            VirtualFree(data_region, 0, MEM_RELEASE);
            return 1;
        }
    }
    if (!setjmp(runtime->exit_point))
        game_entry();

    sdl_audio_shutdown(runtime);
    fprintf(stderr, "SDL video=%s audio=%s\n", SDL_GetCurrentVideoDriver(),
            SDL_GetCurrentAudioDriver());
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
    VirtualFree(data_region, 0, MEM_RELEASE);
    return runtime->runtime_failed ? 1 : 0;
}
