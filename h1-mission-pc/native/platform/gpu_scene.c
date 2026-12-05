#include "platform/gpu_scene.h"
#include "platform/runtime.h"
#include "platform/weather.h"
#include <stdlib.h>
#include <string.h>

#define GPU_CACHE_LIMIT (256u * 1024u * 1024u)
typedef struct GpuImage {
    unsigned kind;
    uint32_t resource, frame, revision;
    int width, height;
    size_t bytes;
    SDL_Texture *texture;
    struct GpuImage *next;
} GpuImage;
typedef struct GpuScene {
    SDL_Renderer *renderer;
    SDL_Texture *target, *overlay;
    GpuImage *images;
    size_t bytes;
    unsigned map_canvas, scene_canvas;
    int width, height, available, ready;
} GpuScene;

/** 只淘汰最久未绘制的纹理，限制显存；SDL 命令队列保留本帧资源依赖。 */
static void gpu_trim(GpuScene *scene, size_t needed)
{
    while (scene->images && scene->bytes + needed > GPU_CACHE_LIMIT) {
        GpuImage **last = &scene->images;
        while ((*last)->next)
            last = &(*last)->next;
        GpuImage *image = *last;
        scene->bytes -= image->bytes;
        SDL_DestroyTexture(image->texture);
        free(image);
        *last = NULL;
    }
}

/** 相同资源/帧/版本使用同一纹理，避免每个显示帧重复上传高清像素。 */
static SDL_Texture *gpu_image(GpuScene *scene, unsigned kind, uint32_t resource,
                               uint32_t frame, uint32_t revision, const uint32_t *pixels,
                               int width, int height, int color_key, int force_opaque)
{
    if (kind == 2 && !resource && pixels) {
        uint32_t hash = 2166136261u;
        for (size_t index = 0; index < (size_t)width * height; ++index)
            hash = (hash ^ pixels[index]) * 16777619u;
        revision ^= hash;
    }
    revision ^= force_opaque ? 0x80000000u : 0;
    GpuImage **link = &scene->images;
    while (*link) {
        GpuImage *image = *link;
        if (image->kind == kind && image->resource == resource && image->frame == frame &&
            image->revision == revision && image->width == width && image->height == height) {
            *link = image->next;
            image->next = scene->images;
            scene->images = image;
            return image->texture;
        }
        link = &image->next;
    }
    size_t bytes = (size_t)width * height * 4;
    if (!pixels || bytes > GPU_CACHE_LIMIT)
        return NULL;
    gpu_trim(scene, bytes);
    GpuImage *image = calloc(1, sizeof(*image));
    if (!image)
        return NULL;
    image->texture = SDL_CreateTexture(scene->renderer, SDL_PIXELFORMAT_ARGB8888,
                                       SDL_TEXTUREACCESS_STATIC, width, height);
    uint32_t *keyed = NULL;
    if (color_key || force_opaque) {
        keyed = malloc(bytes);
        if (!keyed) {
            SDL_DestroyTexture(image->texture);
            free(image);
            return NULL;
        }
        for (size_t index = 0; index < bytes / 4; ++index)
            keyed[index] = force_opaque ? pixels[index] | 0xff000000u :
                (pixels[index] & 0xffffff) == 0xff00ff ? pixels[index] & 0xffffff : pixels[index];
    }
    int failed = !image->texture ||
                 SDL_UpdateTexture(image->texture, NULL, keyed ? keyed : pixels, width * 4) < 0;
    free(keyed);
    if (failed) {
        SDL_DestroyTexture(image->texture);
        free(image);
        return NULL;
    }
    SDL_SetTextureScaleMode(image->texture, SDL_ScaleModeNearest);
    image->kind = kind; image->resource = resource; image->frame = frame;
    image->revision = revision; image->width = width; image->height = height; image->bytes = bytes;
    image->next = scene->images; scene->images = image; scene->bytes += bytes;
    return image->texture;
}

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
        scene->available = 1;
        if (runtime->trace_log)
            fprintf(runtime->trace_log, "GPU_SCENE renderer=%s budget_mb=256\n", info.name);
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
    SDL_Texture *texture = gpu_image(scene, kind, resource, frame, revision, pixels, width, height,
                                      color_key, !transparent && opacity < 100);
    if (!texture) {
        runtime_fail(runtime, 0, "GPU texture upload failed");
        return 0;
    }
    SDL_SetTextureBlendMode(texture, transparent || opacity < 100 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetTextureAlphaMod(texture, opacity * 255 / 100);
    if (SDL_RenderCopyF(scene->renderer, texture, source, destination) < 0)
        runtime_fail(runtime, 0, "GPU scene draw failed");
    return 1;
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
    gpu_trim(scene, GPU_CACHE_LIMIT + 1);
    SDL_DestroyTexture(scene->target); SDL_DestroyTexture(scene->overlay);
    free(scene); runtime->gpu_scene = NULL;
}
