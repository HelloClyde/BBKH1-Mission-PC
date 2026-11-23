#include "platform/map_view_skin.h"
#include "platform/runtime.h"
#include "platform/textures.h"
#include "platform/bitmap.h"
#include "game/ui/settings_layout.h"
#include <stdio.h>
#include <string.h>

/* 15000 is outside the original manifest (maximum original ID12091).
 * Only the host texture registry uses this ID; no game resource tables change.
 * All drawing is backed by the H1TX: the header is never used as raw pixels. */
static const uint8_t skin_descriptor[12]={60,0,120,0,32,0,0,0,60,0,120,0};

/** The host skin uses a game-visible descriptor offset on a native 64-bit build. */
static uint32_t skin_address(SdlGameRuntime *runtime)
{
#ifdef H1_PORTABLE_NATIVE
    if (!runtime->skin_descriptor_address) {
        runtime->skin_descriptor_address = native_allocate(runtime, sizeof(skin_descriptor));
        if (runtime->skin_descriptor_address)
            memcpy(native_pointer(runtime, runtime->skin_descriptor_address, sizeof(skin_descriptor)),
                   skin_descriptor, sizeof(skin_descriptor));
    }
    return runtime->skin_descriptor_address;
#else
    (void)runtime;
    return (uint32_t)(uintptr_t)skin_descriptor;
#endif
}

/** 通过现有高分辨率位图合成器绘制独立图格，保持模型生成的 alpha。 */
static void skin_sprite(int x,int y,int source_x,int source_y,int width,int height)
{
    sdl_draw_bitmap(&g_sdl_runtime,x,y-DISPLAY_SETTINGS_RISE,width,height,source_x,source_y,
                    skin_address(&g_sdl_runtime),1,100);
}

/** 与显示页共同上移控件，绘制坐标和点击范围使用同一个布局偏移。 */
int map_view_skin_draw(uint32_t canvas,int percent,int pressed)
{
    SdlGameRuntime *runtime=&g_sdl_runtime;
    if(canvas>=64 || !runtime->canvas_pixels[canvas] || percent<100 || percent>300)return 0;
    uint32_t address=skin_address(runtime);
    if (!address) return 0;
    sdl_texture_source_register(15000,address);
    sdl_texture_bind_decoded(runtime,address,address);
    if(!sdl_texture_tile(runtime,address,0,60,120))return 0;
    uint32_t *previous=runtime->active_pixels;
    int projection=runtime->world_projection;
    runtime->world_projection=0;
    runtime->active_pixels=runtime->canvas_pixels[canvas];
    skin_sprite(178,136,0,0,54,12);
    skin_sprite(278,131,0,16,51,23);
    skin_sprite(253,132,0,pressed==1?64:40,23,21);
    skin_sprite(331,132,24,pressed==2?64:40,23,21);
    char digits[4];snprintf(digits,sizeof(digits),"%d",percent);
    int x=282;
    for(int index=0;index<3;++index) {
        unsigned digit=(unsigned)(digits[index]-'0');
        skin_sprite(x,135,(digit%6)*10,88+(digit/6)*16,10,14);
        x+=10;
    }
    skin_sprite(x,135,40,104,12,14);
    runtime->world_projection=projection;
    runtime->active_pixels=previous;
    return 1;
}
