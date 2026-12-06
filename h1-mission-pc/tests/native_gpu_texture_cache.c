/** 验证原SDL取样、无像素缓存命中、身份隔离和有界淘汰。 */
#define SDL_MAIN_HANDLED
#include "platform/gpu_texture_cache.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(v) do { if (!(v)) { fprintf(stderr,"FAIL GPU cache %d: %s (%s)\n",__LINE__,#v,SDL_GetError()); return 1; } } while (0)

/** 同一renderer内比较原整图复制和缓存纹理，不用模拟函数替代SDL绘制。 */
static int compare_draw(SDL_Renderer *renderer, GpuTextureCache *cache, const uint32_t *pixels,
    unsigned id, const SDL_Rect *source, const SDL_FRect *destination, int transparent,
    unsigned opacity, int color_key, int cached_only)
{
    uint32_t reference[96*80], actual[96*80], converted[32*32];
    for (unsigned i=0;i<32*32;++i) converted[i]=!transparent && opacity<100 ? pixels[i]|0xff000000u :
        (color_key && (pixels[i]&0xffffff)==0xff00ff ? pixels[i]&0xffffff : pixels[i]);
    SDL_Texture *texture=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STATIC,32,32);
    CHECK(texture && SDL_UpdateTexture(texture,NULL,converted,32*4)==0);
    SDL_SetTextureScaleMode(texture,SDL_ScaleModeNearest);
    SDL_SetTextureBlendMode(texture,transparent || opacity<100 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetTextureAlphaMod(texture,opacity*255/100);
    SDL_SetRenderDrawColor(renderer,32,64,96,255);CHECK(SDL_RenderClear(renderer)==0);
    CHECK(SDL_RenderCopyF(renderer,texture,source,destination)==0);
    CHECK(SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,reference,96*4)==0);
    CHECK(SDL_RenderClear(renderer)==0);
    CHECK(gpu_texture_cache_draw(cache,2,id,0,1,cached_only?NULL:pixels,32,32,color_key,source,destination,transparent,opacity));
    CHECK(SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,actual,96*4)==0);
    for (unsigned i=0;i<96*80;++i) {
        if (reference[i]!=actual[i]) {
            fprintf(stderr,"mapping source=%d,%d,%d,%d destination=%.3f,%.3f,%.3f,%.3f pixel=%u,%u expected=%08x actual=%08x\n",
                source->x,source->y,source->w,source->h,destination->x,destination->y,destination->w,destination->h,
                i%96,i/96,reference[i],actual[i]);
            CHECK(0);
        }
    }
    SDL_DestroyTexture(texture);return 0;
}

int main(int argc, char **argv)
{
    CHECK(SDL_Init(SDL_INIT_VIDEO)==0);
    int hardware=argc>1 && !strcmp(argv[1],"--hardware");
    SDL_Surface *surface=NULL;SDL_Window *window=NULL;SDL_Renderer *renderer=NULL;SDL_Texture *target=NULL;
    if (hardware) {
        window=SDL_CreateWindow("GPU texture cache verification",0,0,96,80,SDL_WINDOW_HIDDEN);
        if (window) renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_TARGETTEXTURE);
        if (!renderer) { puts("SKIP no accelerated target-texture renderer");SDL_DestroyWindow(window);SDL_Quit();return 77; }
        target=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,96,80);
        CHECK(target && SDL_SetRenderTarget(renderer,target)==0);
    } else {
        surface=SDL_CreateRGBSurfaceWithFormat(0,96,80,32,SDL_PIXELFORMAT_ARGB8888);CHECK(surface);
        renderer=SDL_CreateSoftwareRenderer(surface);CHECK(renderer);
    }
    GpuTextureCache *cache=gpu_texture_cache_create(renderer,4096);CHECK(cache);
    uint32_t pixels[32*32];
    for (unsigned i=0;i<32*32;++i) pixels[i]=0x00123456; /* 透明区域的RGB也必须在不透明复制时保留。 */
    for (unsigned y=10;y<20;++y)
        for (unsigned x=9;x<17;++x) pixels[y*32+x]=(x+y)%3 ? 0x80d04020 : 0xff30c050;
    pixels[12*32+12]=0xffff00ff;
    SDL_FRect destinations[]={{0,0,32,32},{-12,-8,64,64},{8,9,48,40},{3,5,21,27},{1.25f,2.5f,45.5f,39.25f}};
    SDL_Rect sources[]={{0,0,32,32},{5,6,17,19},{0,0,4,4}};
    for (unsigned d=0;d<sizeof(destinations)/sizeof(*destinations);++d) {
        for (unsigned s=0;s<sizeof(sources)/sizeof(*sources);++s) {
            CHECK(compare_draw(renderer,cache,pixels,100,&sources[s],&destinations[d],1,100,1,0)==0);
            CHECK(compare_draw(renderer,cache,pixels,100,&sources[s],&destinations[d],1,70,1,1)==0);
        }
    }
    GpuTextureCacheStats stats=gpu_texture_cache_stats(cache);
    CHECK(stats.bytes==(32*32*4) && stats.uploads==1 && stats.hits==29);
    /* 不透明状态不得误用同一资源的透明版本；新帧/版本也不能复用旧图。 */
    SDL_FRect destination={1,2,64,64};
    CHECK(compare_draw(renderer,cache,pixels,100,&sources[0],&destination,0,100,1,0)==0);
    CHECK(compare_draw(renderer,cache,pixels,100,&sources[0],&destination,0,50,1,0)==0);
    CHECK(!gpu_texture_cache_draw(cache,2,100,1,1,NULL,32,32,1,NULL,&destination,1,100));
    CHECK(!gpu_texture_cache_draw(cache,2,100,0,2,NULL,32,32,1,NULL,&destination,1,100));
    /* 淘汰后立即复用同尺寸纹理，前一条尚未回读的绘制仍必须显示旧像素。 */
    SDL_SetRenderDrawColor(renderer,0,0,0,255);CHECK(SDL_RenderClear(renderer)==0);
    SDL_FRect left={0,0,32,32},right={32,0,32,32};
    for(unsigned i=0;i<32*32;++i)pixels[i]=0xffff0000;
    CHECK(gpu_texture_cache_draw(cache,2,700,0,0,pixels,32,32,0,NULL,&left,1,100));
    for(unsigned i=0;i<32*32;++i)pixels[i]=0xff0000ff;
    CHECK(gpu_texture_cache_draw(cache,2,701,0,0,pixels,32,32,0,NULL,&right,1,100));
    uint32_t batch[96*80];CHECK(SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,batch,96*4)==0);
    CHECK(batch[5*96+5]==0xffff0000 && batch[5*96+37]==0xff0000ff);
    CHECK(gpu_texture_cache_stats(cache).reuses>0);
    memset(pixels,0,sizeof(pixels));
    CHECK(gpu_texture_cache_draw(cache,2,200,0,0,pixels,32,32,0,NULL,&destination,1,100));
    CHECK(gpu_texture_cache_draw(cache,2,200,0,0,NULL,32,32,0,NULL,&destination,1,100));
    /* 零字节透明帧仍有条目上限，避免空帧元数据无界增长。 */
    for (unsigned i=0;i<4200;++i)
        CHECK(gpu_texture_cache_draw(cache,2,300+i,0,0,pixels,32,32,0,NULL,&destination,1,100));
    stats=gpu_texture_cache_stats(cache);CHECK(stats.entries<=4096 && stats.peak_bytes<=4096 && stats.evictions>0);
    CHECK(!gpu_texture_cache_draw(cache,2,100,0,1,NULL,32,32,1,NULL,&destination,1,100));
    gpu_texture_cache_destroy(cache);SDL_DestroyTexture(target);SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);SDL_FreeSurface(surface);SDL_Quit();
    puts("PASS exact SDL scale/clipping/alpha/key/opaque pixels,decode-free hits,identity isolation,bounded VRAM and empty-frame metadata");
    return 0;
}
