#ifndef MISSION_GPU_TEXTURE_CACHE_H
#define MISSION_GPU_TEXTURE_CACHE_H
#include <SDL.h>
#include <stddef.h>
#include <stdint.h>

typedef struct GpuTextureCache GpuTextureCache;
typedef struct GpuTextureCacheStats {
    size_t bytes, peak_bytes, entries;
    uint64_t hits, misses, uploads, evictions, reuses, upload_ticks, draw_ticks;
} GpuTextureCacheStats;

/** 有界显存缓存；保留原像素和绘制矩形，避免CPU重复解码。 */
GpuTextureCache *gpu_texture_cache_create(SDL_Renderer *renderer, size_t budget);
/** pixels=NULL 只复用已有纹理，未命中返回0，调用方随后按需解码。 */
int gpu_texture_cache_draw(GpuTextureCache *cache, unsigned kind, uint32_t resource,
    uint32_t frame, uint32_t revision, const uint32_t *pixels, int width, int height,
    int color_key, const SDL_Rect *source, const SDL_FRect *destination,
    int transparent, unsigned opacity);
/** 仅诊断时启用上传/绘制计时，正常运行不读取时钟。 */
void gpu_texture_cache_profile(GpuTextureCache *cache, int enabled);
/** 读取预算和命中统计，不触发回读或同步。 */
GpuTextureCacheStats gpu_texture_cache_stats(const GpuTextureCache *cache);
/** 释放所有由同一renderer持有的纹理。 */
void gpu_texture_cache_destroy(GpuTextureCache *cache);
#endif
