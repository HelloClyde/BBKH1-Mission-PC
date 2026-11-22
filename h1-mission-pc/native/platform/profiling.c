#include "platform/runtime.h"
#include <SDL.h>
#include <stdlib.h>

/** 仅在显式请求时打开诊断 CSV，记录真实高精度墙钟频率。 */
void sdl_profile_init(SdlGameRuntime *runtime)
{
    const char *path = getenv("H1_PROFILE_FRAMES");
    if (!path || !*path) return;
    FrameProfile *p = &runtime->profile;
    p->output = fopen(path, "w");
    if (!p->output) return;
    p->frequency = SDL_GetPerformanceFrequency();
    p->start = p->last_frame = SDL_GetPerformanceCounter();
    fprintf(p->output,"CLOCK,%llu\n",(unsigned long long)p->frequency);
    fputs("FRAME_HEADER,index,time_ms,interval_ms,bitmap_ms,texture_read_ms,present_ms,terrain_ms,presents,texture_hits,texture_misses,evictions,texture_bytes\n",p->output);
}

/** 禁用时返回零，避免在逐位图路径中产生时钟测量开销。 */
uint64_t sdl_profile_clock(SdlGameRuntime *runtime)
{
    return runtime->profile.output ? SDL_GetPerformanceCounter() : 0;
}

/** 汇总实际工作段的耗时，API 总计与其子工作段分别记录。 */
void sdl_profile_section(SdlGameRuntime *runtime, ProfileSection section, uint64_t start)
{
    if (!start) return;
    runtime->profile.ticks[section] += SDL_GetPerformanceCounter() - start;
    runtime->profile.calls[section]++;
}

/** 按原 API 号归集宿主耗时；事件等待单独保留，不冒充绘制工作。 */
void sdl_profile_api(SdlGameRuntime *runtime, unsigned table, unsigned offset, uint64_t start)
{
    if (!start || table >= 5 || offset / 4 >= 1024) return;
    runtime->profile.api_ticks[table][offset / 4] += SDL_GetPerformanceCounter() - start;
    runtime->profile.api_calls[table][offset / 4]++;
}

/** 在真实游戏计时事件的交付边界记录一帧，保留每帧间隔供分位数分析。 */
void sdl_profile_frame(SdlGameRuntime *runtime)
{
    FrameProfile *p = &runtime->profile;
    if (!p->output) return;
    uint64_t now = SDL_GetPerformanceCounter();
    double unit = 1000.0 / p->frequency;
    fprintf(p->output,"FRAME,%llu,%.6f,%.6f",(unsigned long long)++p->frame_number,
            (now - p->start) * unit,(now - p->last_frame) * unit);
    for (unsigned i = 0; i < PROFILE_SECTION_COUNT; ++i) {
        fprintf(p->output,",%.6f",(p->ticks[i] - p->previous_ticks[i]) * unit);
        p->previous_ticks[i] = p->ticks[i];
    }
    fprintf(p->output,",%llu,%llu,%llu,%llu,%llu\n",
            (unsigned long long)(p->calls[PROFILE_PRESENT] - p->previous_presents),
            (unsigned long long)p->texture_hits,(unsigned long long)p->texture_misses,
            (unsigned long long)p->texture_evictions,(unsigned long long)p->texture_bytes);
    p->previous_presents = p->calls[PROFILE_PRESENT]; p->last_frame = now;
}

/** 记录真正完成的窗口提交，与逻辑事件计数分开，禁止把重复逻辑帧当作显示 FPS。 */
void sdl_profile_display(SdlGameRuntime *runtime)
{
    FrameProfile *profile = &runtime->profile;
    if (!profile->output) return;
    uint64_t now = SDL_GetPerformanceCounter();
    double unit = 1000.0 / profile->frequency;
    fprintf(profile->output, "DISPLAY,%llu,%.6f,%.6f,%d\n",
            (unsigned long long)++profile->present_number, (now - profile->start) * unit,
            profile->last_present ? (now - profile->last_present) * unit : 0,
            runtime->presenting_world);
    profile->last_present = now;
}

/** 退出时写出完整宿主调用统计，不在正常游戏运行中频繁刷盘。 */
void sdl_profile_shutdown(SdlGameRuntime *runtime)
{
    FrameProfile *p = &runtime->profile;
    if (!p->output) return;
    double unit = 1000.0 / p->frequency;
    for (unsigned table = 0; table < 5; ++table)
        for (unsigned slot = 0; slot < 1024; ++slot)
            if (p->api_calls[table][slot])
                fprintf(p->output,"API,%u,%03x,%llu,%.6f\n",table,slot * 4,
                        (unsigned long long)p->api_calls[table][slot],p->api_ticks[table][slot] * unit);
    fclose(p->output); p->output = NULL;
}
