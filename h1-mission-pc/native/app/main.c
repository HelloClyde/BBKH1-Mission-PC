#include "game/core/lifecycle.h"
#include "compat/data_layout.h"
#include "platform/runtime.h"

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

/** 把逻辑画布导出为不带透明通道的 BMP，供截图及回归检查使用。 */
static void write_frame_capture(const SdlGameRuntime *runtime, const char *capture_path)
{
    SDL_Surface *capture = SDL_CreateRGBSurfaceWithFormatFrom(runtime->active_pixels, 480, 272, 32,
                                                              480 * 4, SDL_PIXELFORMAT_RGB888);
    if (capture) {
        SDL_SaveBMP(capture, capture_path);
        SDL_FreeSurface(capture);
    }
}

/** 按依赖顺序关闭声音、文件、画布和 SDL 窗口。 */
static void shutdown_runtime(SdlGameRuntime *runtime)
{
    sdl_audio_shutdown(runtime);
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
    void *data_region = initialize_game_data();
    if (!data_region)
        return 1;

    SdlGameRuntime *runtime = &g_sdl_runtime;
    runtime->host = h1_pc_open("H1 Mission - Native C / SDL2", 2);
    if (!runtime->host) {
        fprintf(stderr, "%s\n", h1_pc_error());
        VirtualFree(data_region, 0, MEM_RELEASE);
        return 1;
    }
    runtime->trace_log = fopen("native-trace.log", "w");
    runtime->volume_percent = 99;
    runtime->active_pixels = runtime->canvas_pixels[0] = calloc(480 * 272, sizeof(uint32_t));
    for (unsigned canvas = 0; canvas < 64; ++canvas)
        runtime->canvas_fonts[canvas] = 12;
    if (argc > 1)
        runtime->execution_limit_ms = strtoull(argv[1], NULL, 10);
    if (argc > 3) {
        runtime->input_script = fopen(argv[3], "r");
        if (!runtime->input_script) {
            perror(argv[3]);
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
    fprintf(stderr, "Native C exit: ms=%llu failed=%d camera=%u,%u audio=%llu nonzero=%llu\n",
            (unsigned long long)h1_pc_ticks_ms(runtime->host), runtime->runtime_failed, g_camera_x,
            g_camera_y, (unsigned long long)runtime->mixed_pcm_samples,
            (unsigned long long)runtime->nonzero_pcm_samples);
    if (argc > 2)
        write_frame_capture(runtime, argv[2]);
    shutdown_runtime(runtime);
    VirtualFree(data_region, 0, MEM_RELEASE);
    return runtime->runtime_failed ? 1 : 0;
}
