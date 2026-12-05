/** Weather must be bounded, animated, climate-aware, and isolated from game state. */
#include "platform/runtime.h"
#include "platform/weather.h"
#include "platform/weather_ambient.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>
SdlGameRuntime g_sdl_runtime;
#define CHECK(c) do {if(!(c)){fprintf(stderr,"FAIL weather %d: %s (%s)\n",__LINE__,#c,SDL_GetError());return 1;}}while(0)

/** A nonuniform world reveals distortion and particles without relying on game art. */
static void paint(SDL_Renderer *renderer,SDL_Texture *world,int width,int height)
{
    SDL_SetRenderTarget(renderer,world);SDL_RenderSetLogicalSize(renderer,width,height);
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_NONE);
    for(int x=0;x<width;++x) {
        SDL_SetRenderDrawColor(renderer,x%255,(x*13)%255,60,255);
        SDL_RenderDrawLine(renderer,x,0,x,height-1);
    }
}

/** Default-strength ambient effects must be visible, animated, and fully disabled at zero. */
static int check_ambient_visibility(SDL_Renderer *renderer,SDL_Texture *world,int width,int height,
                                    uint32_t *before,uint32_t *after)
{
    const int kinds[]={WEATHER_LEAVES,WEATHER_MIST};
    for(unsigned mode=0;mode<2;++mode) {
        WeatherFrame frame={mode?408:714,kinds[mode],width,height,0,0,-180,-102,840,476,8,.7f};
        SDL_ClearError();CHECK(!SDL_SetRenderTarget(renderer,world));SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(renderer,48,65,39,255);SDL_RenderClear(renderer);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,before,width*4));
        weather_ambient_gpu(&g_sdl_runtime,renderer,&frame);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,after,width*4));
        unsigned changed=0,strong=0;uint64_t delta=0;
        for(size_t pixel=0;pixel<(size_t)width*height;++pixel) {
            unsigned difference=0;
            for(unsigned shift=0;shift<24;shift+=8)
                difference+=(unsigned)abs((int)(before[pixel]>>shift&255)-(int)(after[pixel]>>shift&255));
            changed+=difference>0;strong+=difference>80;delta+=difference;
        }
        double mean=(double)delta/((size_t)width*height*3);
        printf("ambient visibility kind=%d strong_pixels=%u changed=%u mean_rgb_delta=%.3f\n",frame.kind,strong,changed,mean);
        CHECK(mode ? mean>=20 && mean<=60 && changed>(unsigned)(width*height*.9) : strong>=1500);
        SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(renderer,48,65,39,255);SDL_RenderClear(renderer);
        frame.seconds+=1;weather_ambient_gpu(&g_sdl_runtime,renderer,&frame);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,before,width*4));
        CHECK(memcmp(before,after,(size_t)width*height*4));
        frame.strength=0;weather_ambient_gpu(&g_sdl_runtime,renderer,&frame);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,after,width*4));
        CHECK(!memcmp(before,after,(size_t)width*height*4));
    }
    return 0;
}

int main(void)
{
    CHECK(weather_map_kind(742)==WEATHER_RAIN && weather_map_kind(408)==WEATHER_MIST);
    CHECK(weather_map_kind(764)==WEATHER_SNOW && weather_map_kind(838)==WEATHER_SNOW);
    CHECK(weather_map_kind(774)==WEATHER_SAND && weather_map_kind(800)==WEATHER_SAND);
    CHECK(weather_map_kind(710)==WEATHER_LEAVES && weather_map_kind(714)==WEATHER_LEAVES);
    CHECK(weather_map_kind(835)==WEATHER_VOLCANIC && weather_map_kind(738)==WEATHER_CLEAR && weather_map_kind(0)==WEATHER_CLEAR);
    unsigned maps_all[]={408,710,714,718,723,732,738,742,746,754,758,764,768,774,782,788,792,796,798,800,
                         804,808,813,817,821,825,831,833,835,838};
    unsigned climates[8]={0};
    for(unsigned i=0;i<30;++i){int kind=weather_map_kind(maps_all[i]);CHECK(kind>=0 && kind<8);climates[kind]++;}
    CHECK(climates[WEATHER_VOLCANIC]==9 && climates[WEATHER_SAND]==7 && climates[WEATHER_SNOW]==7);
    CHECK(climates[WEATHER_LEAVES]==2 && climates[WEATHER_MIST]==1 && climates[WEATHER_RAIN]==3 && climates[WEATHER_CLEAR]==1);
    DisplaySettings settings;const char *path="weather-test.ini";
    FILE *file=fopen(path,"w");CHECK(file);fputs("[weather]\nmode=auto\nintensity=65\n",file);fclose(file);
    CHECK(display_settings_load(&settings,path,1) && settings.weather_mode==WEATHER_AUTO && settings.weather_intensity==65);
    const char *modes[]={"volcanic","sand","leaves","mist"};
    for(unsigned i=0;i<4;++i) {
        file=fopen(path,"w");CHECK(file);fprintf(file,"[weather]\nmode=%s\nintensity=65\n",modes[i]);fclose(file);
        CHECK(display_settings_load(&settings,path,1) && settings.weather_mode==(int)i+WEATHER_VOLCANIC);
    }
    file=fopen(path,"w");CHECK(file);fputs("[weather]\nmode=heat\nintensity=101\n",file);fclose(file);
    CHECK(!display_settings_load(&settings,path,1));CHECK(!remove(path));
    CHECK(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER)==0);
    const int width=960,height=544;size_t bytes=(size_t)width*height*4;
    SDL_Surface *surface=SDL_CreateRGBSurfaceWithFormat(0,width,height,32,SDL_PIXELFORMAT_ARGB8888);CHECK(surface);
    SDL_Renderer *renderer=SDL_CreateSoftwareRenderer(surface);CHECK(renderer);
    SDL_Texture *world=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,width,height);CHECK(world);
    uint32_t *before=malloc(bytes),*after=malloc(bytes);CHECK(before && after);
    SdlGameRuntime *r=&g_sdl_runtime;r->display.weather_mode=WEATHER_AUTO;r->display.weather_intensity=100;
    r->display.map_view_percent=175;r->display.render_width=width;r->display.render_height=height;
    r->random_state=0x11223344;r->timer_period_ms=30;r->next_timer_ms=12345;r->gpu_building=1;
    unsigned maps[]={742,764,774,408,800,838,835,714,774};
    for(unsigned i=0;i<sizeof(maps)/sizeof(maps[0]);++i) {
        r->display.weather_mode=i==8?WEATHER_HEAT:WEATHER_AUTO;
        weather_set_scene(r,maps[i],-100,200,0);paint(renderer,world,width,height);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,before,width*4));
        world=weather_draw_gpu(r,renderer,world,width,height,10000+i*10000);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,after,width*4));
        CHECK(!memcmp(before,after,bytes)); /* New climate starts with a smooth fade. */
        world=weather_draw_gpu(r,renderer,world,width,height,12000+i*10000);
        CHECK(!SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,after,width*4));
        unsigned changed=0;for(size_t j=0;j<bytes/4;++j)changed+=before[j]!=after[j];CHECK(changed>100);
        CHECK(r->random_state==0x11223344 && r->timer_period_ms==30 && r->next_timer_ms==12345);
    }
    r->display.weather_mode=WEATHER_CLEAR;weather_set_scene(r,774,0,0,0);paint(renderer,world,width,height);
    SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,before,width*4);
    CHECK(weather_draw_gpu(r,renderer,world,width,height,100000)==world);
    SDL_RenderReadPixels(renderer,NULL,SDL_PIXELFORMAT_ARGB8888,after,width*4);CHECK(!memcmp(before,after,bytes));
    r->display.weather_mode=WEATHER_SNOW;r->display.weather_intensity=0;weather_set_scene(r,774,0,0,0);
    CHECK(weather_draw_gpu(r,renderer,world,width,height,110000)==world);
    /* Exercise the legacy CPU fallback with guarded canvas storage. */
    r->gpu_building=0;r->display.weather_intensity=100;r->display.weather_mode=WEATHER_VOLCANIC;
    uint32_t *guard=malloc(bytes+8);CHECK(guard);guard[0]=0xcafebabe;guard[bytes/4+1]=0xdeadbeef;
    r->canvas_pixels[0]=guard+1;for(size_t i=0;i<bytes/4;++i)guard[i+1]=(uint32_t)i;
    weather_set_scene(r,835,0,0,0);SDL_Delay(1450);weather_set_scene(r,835,0,0,0);
    CHECK(guard[0]==0xcafebabe && guard[bytes/4+1]==0xdeadbeef);
    const unsigned ambient_maps[]={408,714,835};
    const int ambient_kinds[]={WEATHER_MIST,WEATHER_LEAVES,WEATHER_VOLCANIC};
    for(unsigned i=0;i<3;++i) {
        WeatherFrame frame={ambient_maps[i],ambient_kinds[i],width,height,-100,200,-180,-102,840,476,8,1};
        weather_ambient_cpu(r,guard+1,&frame);
        CHECK(guard[0]==0xcafebabe && guard[bytes/4+1]==0xdeadbeef);
    }
    r->canvas_pixels[0]=NULL;free(guard);
    SDL_SetRenderTarget(renderer,NULL);weather_shutdown(r);CHECK(!r->weather);
    CHECK(!check_ambient_visibility(renderer,world,width,height,before,after));
    SDL_DestroyTexture(world);SDL_DestroyRenderer(renderer);SDL_FreeSurface(surface);SDL_Quit();free(before);free(after);
    puts("PASS weather: 30-map routing, 7 effects/config modes, fade, target swaps, off/zero intensity, game-state isolation, visible animated leaves/mist at70, guarded mist/leaves/volcanic CPU fallback");
    return 0;
}
