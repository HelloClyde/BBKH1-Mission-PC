#include "platform/gpu_scene.h"
#include "platform/gpu_texture_cache.h"
#include "platform/runtime.h"
#include "platform/weather.h"
#include <stdlib.h>
#include <string.h>

typedef struct GpuScene {
    SDL_Renderer *renderer;
    SDL_Texture *target, *overlay;
    GpuTextureCache *cache;
    unsigned map_canvas, scene_canvas;
    int width, height, available, ready;
} GpuScene;

/** 硬件能力检查及全分辨率目标分配失败时，整帧从软件路径重新绘制。 */
int sdl_gpu_scene_begin(SdlGameRuntime *runtime, unsigned map_canvas, unsigned scene_canvas)
{
    if (!runtime->host || runtime->display.render_fps <= 0 || map_canvas >= 64)
        return 0;
    GpuScene *scene = runtime->gpu_scene;
    if (!scene) {
        scene = runtime->gpu_scene = calloc(1, sizeof(*scene));
        if (!scene)
            return 0;
        scene->renderer = h1_pc_renderer(runtime->host);
        SDL_RendererInfo info = {0};
        if (!scene->renderer || SDL_GetRendererInfo(scene->renderer, &info) < 0 ||
            !(info.flags & SDL_RENDERER_ACCELERATED) || !(info.flags & SDL_RENDERER_TARGETTEXTURE))
            return 0;
        size_t budget = runtime->display.gpu_cache_bytes ? runtime->display.gpu_cache_bytes : DISPLAY_DEFAULT_GPU_CACHE_BYTES;
        scene->cache = gpu_texture_cache_create(scene->renderer, budget);
        if (!scene->cache) return 0;
        gpu_texture_cache_profile(scene->cache,runtime->profile.output!=NULL);
        scene->available = 1;
        if (runtime->trace_log)
            fprintf(runtime->trace_log, "GPU_SCENE renderer=%s budget_mb=%zu\n", info.name, budget/(1024u*1024u));
    }
    if (!scene->available)
        return 0;
    int width = display_width(runtime), height = display_height(runtime);
    if (!scene->target || scene->width != width || scene->height != height) {
        SDL_DestroyTexture(scene->target); SDL_DestroyTexture(scene->overlay);
        scene->target = SDL_CreateTexture(scene->renderer, SDL_PIXELFORMAT_ARGB8888,
                                           SDL_TEXTUREACCESS_TARGET, width, height);
        scene->overlay = SDL_CreateTexture(scene->renderer, SDL_PIXELFORMAT_ARGB8888,
                                            SDL_TEXTUREACCESS_STREAMING, width, height);
        scene->width = width; scene->height = height;
        SDL_BlendMode premultiplied = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD);
        if (!scene->target || !scene->overlay ||
            SDL_SetTextureBlendMode(scene->overlay, premultiplied) < 0) {
            scene->available = scene->ready = 0;
            return 0;
        }
        SDL_SetTextureBlendMode(scene->target, SDL_BLENDMODE_NONE);
    }
    if (SDL_SetRenderTarget(scene->renderer, scene->target) < 0)
        return 0;
    SDL_RenderSetLogicalSize(scene->renderer, width, height);
    SDL_SetRenderDrawColor(scene->renderer, 0, 0, 0, 255);
    SDL_RenderClear(scene->renderer);
    scene->map_canvas = map_canvas; scene->scene_canvas = scene_canvas; scene->ready = 0;
    memset(runtime->canvas_pixels[map_canvas], 0, display_canvas_bytes(runtime));
    runtime->gpu_building = runtime->gpu_overlay = 1;
    return 1;
}

/** 世界地表和精灵共用不可变纹理缓存，图格采样采用 nearest 保持原素材。 */
int sdl_gpu_scene_image(SdlGameRuntime *runtime, unsigned kind, uint32_t resource,
                        uint32_t frame, uint32_t revision, const uint32_t *pixels,
                        int width, int height, int color_key, const SDL_Rect *source,
                        const SDL_FRect *destination, int transparent, unsigned opacity)
{
    GpuScene *scene = runtime->gpu_scene;
    if (!runtime->gpu_building || !scene)
        return 0;
    int drawn = gpu_texture_cache_draw(scene->cache,kind,resource,frame,revision,pixels,width,height,
        color_key,source,destination,transparent,opacity);
    if (!drawn && pixels) runtime_fail(runtime, 0, "GPU texture upload/draw failed");
    return drawn;
}

/** CPU 界面只上传一次；透明图和字形使用预乘颜色以避免金边/字体暗边。 */
void sdl_gpu_scene_finish(SdlGameRuntime *runtime, unsigned map_canvas)
{
    if (!runtime->gpu_building)
        return;
    GpuScene *scene = runtime->gpu_scene;
    scene->target=weather_draw_gpu(runtime,scene->renderer,scene->target,scene->width,scene->height,
                                  h1_pc_ticks_ms(runtime->host));
    if (SDL_UpdateTexture(scene->overlay, NULL, runtime->canvas_pixels[map_canvas], scene->width * 4) < 0 ||
        SDL_RenderCopy(scene->renderer, scene->overlay, NULL, NULL) < 0)
        runtime_fail(runtime, 0, "GPU interface composition failed");
    SDL_SetRenderTarget(scene->renderer, NULL);
    scene->ready = 1;
    runtime->gpu_building = runtime->gpu_overlay = 0;
}

/** 同一完整场景呈现到原窗口，逻辑输入坐标继续由原 SDL 视口处理。 */
int sdl_gpu_scene_present(SdlGameRuntime *runtime)
{
    GpuScene *scene = runtime->gpu_scene;
    if (!scene || !scene->ready)
        return 0;
    SDL_RenderSetLogicalSize(scene->renderer, scene->width, scene->height);
    SDL_SetTextureScaleMode(scene->target, runtime->display.linear_filter ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
    if (SDL_RenderClear(scene->renderer) < 0 || SDL_RenderCopy(scene->renderer, scene->target, NULL, NULL) < 0)
        runtime_fail(runtime, 0, "GPU scene presentation failed");
    SDL_RenderPresent(scene->renderer);
    return 1;
}

/** 菜单/截图只在边界回读；正常 60FPS 世界帧不执行 ReadPixels。 */
void sdl_gpu_scene_materialize(SdlGameRuntime *runtime)
{
    GpuScene *scene = runtime->gpu_scene;
    if (!scene || !scene->ready || runtime->gpu_building)
        return;
    SDL_SetRenderTarget(scene->renderer, scene->target);
    uint32_t *pixels = runtime->canvas_pixels[0];
    if (SDL_RenderReadPixels(scene->renderer, NULL, SDL_PIXELFORMAT_ARGB8888, pixels, scene->width * 4) < 0)
        runtime_fail(runtime, 0, "GPU scene readback failed");
    for (size_t index = 0; index < (size_t)scene->width * scene->height; ++index)
        pixels[index] &= 0xffffff;
    if (scene->map_canvas && runtime->canvas_pixels[scene->map_canvas])
        memcpy(runtime->canvas_pixels[scene->map_canvas], pixels, display_canvas_bytes(runtime));
    SDL_SetRenderTarget(scene->renderer, NULL);
    scene->ready = 0;
}

/** 原世界背景/成品的全屏 CPU 拷贝在 GPU 帧中无需执行。 */
int sdl_gpu_scene_copy(SdlGameRuntime *runtime, unsigned destination, unsigned source)
{
    GpuScene *scene = runtime->gpu_scene;
    return runtime->gpu_building && scene &&
           ((destination == scene->map_canvas && source == scene->scene_canvas) ||
            (!destination && source == scene->map_canvas));
}

/** 关闭场景时在销毁窗口之前释放所有 SDL 纹理。 */
void sdl_gpu_scene_shutdown(SdlGameRuntime *runtime)
{
    weather_shutdown(runtime);
    GpuScene *scene = runtime->gpu_scene;
    if (!scene)
        return;
    if (runtime->profile.frequency && runtime->trace_log) {
        GpuTextureCacheStats stats = gpu_texture_cache_stats(scene->cache);
        fprintf(runtime->trace_log,"GPU_CACHE,%zu,%zu,%zu,%llu,%llu,%llu,%llu,%llu\n",
            stats.bytes,stats.peak_bytes,stats.entries,(unsigned long long)stats.hits,
            (unsigned long long)stats.misses,(unsigned long long)stats.uploads,
            (unsigned long long)stats.evictions,(unsigned long long)stats.reuses);
        fprintf(runtime->trace_log,"GPU_TIMING,%.6f,%.6f\n",
            stats.upload_ticks*1000.0/runtime->profile.frequency,stats.draw_ticks*1000.0/runtime->profile.frequency);
    }
    gpu_texture_cache_destroy(scene->cache);
    SDL_DestroyTexture(scene->target); SDL_DestroyTexture(scene->overlay);
    free(scene); runtime->gpu_scene = NULL;
}
