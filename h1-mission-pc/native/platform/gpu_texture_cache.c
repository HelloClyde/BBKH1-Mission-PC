#include "platform/gpu_texture_cache.h"
#include <stdlib.h>
#include <string.h>

#define CACHE_BUCKETS 1024u
#define CACHE_MAX_ENTRIES 4096u

typedef struct GpuTextureEntry {
    unsigned kind, flags, bucket;
    uint32_t resource, frame, revision;
    int width, height;
    SDL_Texture *texture;
    size_t bytes;
    struct GpuTextureEntry *hash_next, *previous, *next;
} GpuTextureEntry;

struct GpuTextureCache {
    SDL_Renderer *renderer;
    size_t budget;
    int profiling;
    GpuTextureCacheStats stats;
    GpuTextureEntry *buckets[CACHE_BUCKETS], *first, *last;
};

/** 常数时间维护最近使用顺序；空帧也受条目数量上限约束。 */
static void touch(GpuTextureCache *cache, GpuTextureEntry *entry)
{
    if (entry == cache->first) return;
    if (entry->previous) entry->previous->next = entry->next;
    if (entry->next) entry->next->previous = entry->previous;
    if (entry == cache->last) cache->last = entry->previous;
    entry->previous = NULL; entry->next = cache->first;
    if (cache->first) cache->first->previous = entry;
    else cache->last = entry;
    cache->first = entry;
}

/** 从哈希索引及LRU同时移除，显存预算按实际上传矩形计算。 */
static SDL_Texture *remove_entry(GpuTextureCache *cache, GpuTextureEntry *entry,
    int reuse_width, int reuse_height)
{
    GpuTextureEntry **link = &cache->buckets[entry->bucket];
    while (*link != entry) link = &(*link)->hash_next;
    *link = entry->hash_next;
    if (entry->previous) entry->previous->next=entry->next;
    else cache->first=entry->next;
    if (entry->next) entry->next->previous=entry->previous;
    else cache->last=entry->previous;
    cache->stats.bytes -= entry->bytes; cache->stats.entries--;
    cache->stats.evictions++;
    SDL_Texture *texture=entry->texture;
    if (entry->width!=reuse_width || entry->height!=reuse_height) { SDL_DestroyTexture(texture);texture=NULL; }
    free(entry);return texture;
}

/** 完全透明帧作为有界空条目缓存，不为透明像素创建GPU纹理。 */
static int has_visible_pixels(const uint32_t *pixels, int width, int height, int color_key)
{
    for (size_t i=0;i<(size_t)width*height;++i) {
        uint32_t color=pixels[i];
        if ((color>>24) && (!color_key || (color&0xffffff)!=0xff00ff)) return 1;
    }
    return 0;
}

/** 保留未命名动态位图的内容指纹，不能把重用地址当成不可变素材身份。 */
static unsigned bucket_for(unsigned kind, uint32_t resource, uint32_t frame,
    uint32_t revision, unsigned flags, int width, int height)
{
    uint32_t hash = 2166136261u;
    const uint32_t words[] = {kind,resource,frame,revision,flags,(uint32_t)width,(uint32_t)height};
    for (unsigned i = 0; i < sizeof(words)/sizeof(*words); ++i) hash = (hash ^ words[i]) * 16777619u;
    return hash & (CACHE_BUCKETS-1);
}

/** 直接使用原SDL源/目标矩形，保留任意缩放比例下的精确取样相位。 */
static int draw_entry(GpuTextureCache *cache, GpuTextureEntry *entry, const SDL_Rect *source,
    const SDL_FRect *destination, int transparent, unsigned opacity)
{
    if (!entry->texture) return 1;
    uint64_t start=cache->profiling ? SDL_GetPerformanceCounter() : 0;
    SDL_SetTextureBlendMode(entry->texture, transparent || opacity < 100 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetTextureAlphaMod(entry->texture, opacity * 255 / 100);
    int result=SDL_RenderCopyF(cache->renderer,entry->texture,source,destination)==0;
    if (start) cache->stats.draw_ticks+=SDL_GetPerformanceCounter()-start;
    return result;
}

GpuTextureCache *gpu_texture_cache_create(SDL_Renderer *renderer, size_t budget)
{
    GpuTextureCache *cache = calloc(1,sizeof(*cache));
    if (cache) { cache->renderer=renderer; cache->budget=budget; }
    return cache;
}

int gpu_texture_cache_draw(GpuTextureCache *cache, unsigned kind, uint32_t resource,
    uint32_t frame, uint32_t revision, const uint32_t *pixels, int width, int height,
    int color_key, const SDL_Rect *source, const SDL_FRect *destination,
    int transparent, unsigned opacity)
{
    if (!cache || !destination || width <= 0 || height <= 0) return 0;
    if (!opacity || destination->w <= 0 || destination->h <= 0) return 1;
    if (kind == 2 && !resource) {
        if (!pixels) return 0;
        uint32_t hash = 2166136261u;
        for (size_t i = 0; i < (size_t)width * height; ++i) hash = (hash ^ pixels[i]) * 16777619u;
        revision ^= hash;
    }
    int force_opaque = !transparent && opacity < 100;
    unsigned flags = !!color_key | (!!transparent << 1) | (!!force_opaque << 2);
    unsigned bucket = bucket_for(kind,resource,frame,revision,flags,width,height);
    for (GpuTextureEntry *entry = cache->buckets[bucket]; entry; entry = entry->hash_next) {
        if (entry->kind == kind && entry->resource == resource && entry->frame == frame &&
            entry->revision == revision && entry->flags == flags &&
            entry->width == width && entry->height == height) {
            cache->stats.hits++; touch(cache,entry);
            return draw_entry(cache,entry,source,destination,transparent,opacity);
        }
    }
    if (!pixels) { cache->stats.misses++; return 0; }
    uint64_t start=cache->profiling ? SDL_GetPerformanceCounter() : 0;
    int empty=transparent && !has_visible_pixels(pixels,width,height,color_key);
    size_t bytes=empty ? 0 : (size_t)width*height*4;
    if (bytes > cache->budget) return 0;
    SDL_Texture *reused=NULL;
    while (cache->last && (cache->stats.bytes + bytes > cache->budget || cache->stats.entries >= CACHE_MAX_ENTRIES)) {
        GpuTextureEntry *victim=cache->last;
        /* 在最旧的一小段条目中优先复用同尺寸分配，不挤掉刚绘制的热帧。 */
        if (bytes && !reused) {
            GpuTextureEntry *candidate=cache->last;
            for (unsigned scan=0;candidate && scan<64;candidate=candidate->previous,++scan) {
                if (candidate->texture && candidate->width==width && candidate->height==height) {
                    victim=candidate;break;
                }
            }
        }
        SDL_Texture *texture=remove_entry(cache,victim,bytes && !reused ? width : 0,bytes && !reused ? height : 0);
        if (texture) reused=texture;
    }
    GpuTextureEntry *entry = calloc(1,sizeof(*entry));
    if (!entry) { SDL_DestroyTexture(reused);return 0; }
    if (bytes) {
        entry->texture = reused ? reused : SDL_CreateTexture(cache->renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STATIC,width,height);
        if (reused) cache->stats.reuses++;
        uint32_t *converted = NULL;
        const uint32_t *data = pixels;
        int pitch = width * 4;
        if (color_key || force_opaque) {
            converted = malloc(bytes);
            if (converted) {
                for (int y = 0; y < height; ++y) {
                    for (int x = 0; x < width; ++x) {
                        uint32_t color = data[(size_t)y * width + x];
                        converted[(size_t)y * width + x] = force_opaque ? color | 0xff000000u :
                            ((color & 0xffffff) == 0xff00ff ? color & 0xffffff : color);
                    }
                }
                data = converted; pitch = width * 4;
            }
        }
        int failed = !entry->texture || ((color_key || force_opaque) && !converted) ||
            SDL_UpdateTexture(entry->texture,NULL,data,pitch) < 0;
        free(converted);
        if (failed) { SDL_DestroyTexture(entry->texture); free(entry); return 0; }
        SDL_SetTextureScaleMode(entry->texture,SDL_ScaleModeNearest);
    }
    entry->kind=kind; entry->resource=resource; entry->frame=frame; entry->revision=revision;
    entry->flags=flags; entry->bucket=bucket; entry->width=width; entry->height=height;
    entry->bytes=bytes;
    entry->hash_next=cache->buckets[bucket]; cache->buckets[bucket]=entry;
    touch(cache,entry); cache->stats.bytes+=bytes; cache->stats.entries++; cache->stats.uploads++;
    if (cache->stats.bytes > cache->stats.peak_bytes) cache->stats.peak_bytes=cache->stats.bytes;
    if (start) cache->stats.upload_ticks+=SDL_GetPerformanceCounter()-start;
    return draw_entry(cache,entry,source,destination,transparent,opacity);
}

void gpu_texture_cache_profile(GpuTextureCache *cache,int enabled)
{
    if (cache) cache->profiling=enabled;
}

GpuTextureCacheStats gpu_texture_cache_stats(const GpuTextureCache *cache)
{
    return cache ? cache->stats : (GpuTextureCacheStats){0};
}

void gpu_texture_cache_destroy(GpuTextureCache *cache)
{
    if (!cache) return;
    while (cache->last) remove_entry(cache,cache->last,0,0);
    free(cache);
}
