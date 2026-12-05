#include "platform/weather.h"
#include "platform/runtime.h"
#include "platform/weather_ambient.h"
#include <SDL.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef struct WeatherState {
    unsigned map_id;
    int kind, camera_x, camera_y, started;
    int view_left,view_top,view_width,view_height;
    uint64_t epoch_ms, frames;
    SDL_Texture *heat_target;
    int heat_width, heat_height, row_width;
    uint32_t *row;
} WeatherState;

typedef struct WeatherParticle { float x,y,depth,phase; } WeatherParticle;

/** These outdoor climates were checked against all thirty original map overviews. */
int weather_map_kind(unsigned map_id)
{
    switch(map_id) {
    case 718:case 723:case 742:return WEATHER_RAIN;
    case 408:return WEATHER_MIST;
    case 710:case 714:return WEATHER_LEAVES;
    case 732:case 746:case 754:case 758:case 764:case 768:case 838:return WEATHER_SNOW;
    case 774:case 782:case 788:case 792:case 796:case 798:case 800:return WEATHER_SAND;
    case 804:case 808:case 813:case 817:case 821:case 825:case 831:case 833:case 835:return WEATHER_VOLCANIC;
    default:return WEATHER_CLEAR;
    }
}

/** A private, stateless particle seed never advances the game's random generator. */
static uint32_t weather_hash(uint32_t value)
{
    value ^= value>>16;value *= 0x7feb352du;value ^= value>>15;
    value *= 0x846ca68bu;return value^(value>>16);
}

/** Wrap both negative camera motion and positive fall time into a bounded field. */
static float weather_wrap(float value,float limit)
{ value=fmodf(value,limit);return value<0?value+limit:value; }

/** Freeze the projection before HUD drawing switches back to interface coordinates. */
static WeatherFrame weather_frame(SdlGameRuntime *runtime,int width,int height,double seconds,float strength)
{
    WeatherState *state=runtime->weather;
    return (WeatherFrame){state->map_id,state->kind,width,height,state->camera_x,state->camera_y,
        state->view_left,state->view_top,state->view_width,state->view_height,seconds,strength};
}

/** Smoothly introduce the new climate after a map transition, independent of FPS. */
static float weather_strength(SdlGameRuntime *runtime,uint64_t now,double *seconds)
{
    WeatherState *state=runtime->weather;
    if(!state || state->kind==WEATHER_CLEAR || runtime->display.weather_intensity<=0)return 0;
    if(!state->started || now<state->epoch_ms){state->epoch_ms=now;state->started=1;}
    uint64_t elapsed=now-state->epoch_ms;
    *seconds=(double)elapsed/1000;
    float fade=elapsed>=1400?1:(float)elapsed/1400;
    return fminf(100,runtime->display.weather_intensity)*.01f*fade;
}

/** Give each depth layer its own fall speed, drift and camera parallax. */
static WeatherParticle weather_particle(const SdlGameRuntime *runtime,unsigned index,double seconds)
{
    const WeatherState *state=runtime->weather;
    uint32_t seed=weather_hash(index+state->map_id*97u+17u),other=weather_hash(seed);
    float depth=.25f+(seed&255)/340.0f;
    float phase=(other&65535)*.000095875f;
    float view=runtime->display.map_view_percent>=100?runtime->display.map_view_percent/100.0f:1;
    int rain=state->kind==WEATHER_RAIN;
    float speed=rain?140+depth*150:14+depth*27;
    float wind=rain?-seconds*(32+depth*25):seconds*(9+depth*8)+sinf((float)seconds*.8f+phase)*7;
    float x=weather_wrap((seed>>8)*.0000305176f+wind-state->camera_x/view*depth*.45f,544)-32;
    float y=weather_wrap((other>>8)*.0000202656f+(float)seconds*speed-state->camera_y/view*depth*.35f,320)-24;
    return (WeatherParticle){x,y,depth,phase};
}

/** Write one clipped alpha pixel without touching interface areas outside the canvas. */
static void weather_pixel(uint32_t *pixels,int width,int height,int x,int y,uint32_t color,unsigned alpha)
{
    if(x<0 || x>=width || y<0 || y>=height)return;
    uint32_t old=pixels[(size_t)y*width+x],result=0;
    for(unsigned shift=0;shift<24;shift+=8)
        result|=((((old>>shift)&255)*(255-alpha)+((color>>shift)&255)*alpha+127)/255)<<shift;
    pixels[(size_t)y*width+x]=(old&0xff000000u)|result;
}

/** Software fallback keeps the same climate and timing; its heat uses a single row buffer. */
static void weather_draw_cpu(SdlGameRuntime *runtime,uint32_t *pixels,int width,int height,uint64_t now)
{
    WeatherState *state=runtime->weather;double seconds=0;
    float strength=weather_strength(runtime,now,&seconds);if(strength<=0)return;
    if(state->kind==WEATHER_HEAT || state->kind==WEATHER_SAND || state->kind==WEATHER_VOLCANIC) {
        if(state->row_width!=width) {
            uint32_t *row=realloc(state->row,(size_t)width*4);if(!row)return;
            state->row=row;state->row_width=width;
        }
        for(int y=0;y<height;++y) {
            memcpy(state->row,pixels+(size_t)y*width,(size_t)width*4);
            int delta=(int)lrintf(sinf(y*.045f+(float)seconds*2.1f)*strength*width/640.0f);
            for(int x=0;x<width;++x) {
                int source=x+delta;if(source<0)source=0;if(source>=width)source=width-1;
                pixels[(size_t)y*width+x]=state->row[source];
            }
        }
        if(state->kind==WEATHER_HEAT)return;
    }
    if(state->kind>=WEATHER_VOLCANIC) {
        WeatherFrame frame=weather_frame(runtime,width,height,seconds,strength);
        weather_ambient_cpu(runtime,pixels,&frame);return;
    }
    unsigned count=(unsigned)((state->kind==WEATHER_RAIN?230:140)*strength);
    for(unsigned i=0;i<count;++i) {
        WeatherParticle p=weather_particle(runtime,i,seconds);
        int x=(int)(p.x*width/480),y=(int)(p.y*height/272);
        if(state->kind==WEATHER_RAIN) {
            int length=(int)((4+p.depth*6)*height/272),drift=(int)(length*.24f);
            for(int step=0;step<length;++step)
                weather_pixel(pixels,width,height,x-drift*step/length,y+step,0xbcd8ee,(unsigned)(65+p.depth*80));
        } else {
            int radius=(int)(width/1280.0f*(.5f+p.depth));
            for(int dy=-radius;dy<=radius;++dy)for(int dx=-radius;dx<=radius;++dx)
                weather_pixel(pixels,width,height,x+dx,y+dy,0xf3f7ff,(unsigned)(70+p.depth*130));
        }
    }
}

/** The explicit world hook precedes the HUD in both native rendering paths. */
void weather_set_scene(SdlGameRuntime *runtime,unsigned map_id,int camera_x,int camera_y,unsigned canvas)
{
    int kind=runtime->display.weather_mode;
    if(kind==WEATHER_AUTO)kind=weather_map_kind(map_id);
    if(!map_id || kind<WEATHER_CLEAR || kind>WEATHER_MIST)kind=WEATHER_CLEAR;
    if(!runtime->weather && kind==WEATHER_CLEAR)return;
    if(!runtime->weather)runtime->weather=calloc(1,sizeof(WeatherState));
    WeatherState *state=runtime->weather;if(!state)return;
    if(state->map_id!=map_id || state->kind!=kind) {
        state->started=0;state->map_id=map_id;state->kind=kind;
        if(runtime->trace_log)fprintf(runtime->trace_log,"WEATHER map=%u kind=%d intensity=%d\n",map_id,kind,runtime->display.weather_intensity);
    }
    state->camera_x=camera_x;state->camera_y=camera_y;
    state->view_left=display_left(runtime);state->view_top=display_top(runtime);
    state->view_width=display_logical_width(runtime);state->view_height=display_logical_height(runtime);
    if(!runtime->gpu_building && canvas<64 && runtime->canvas_pixels[canvas])
        weather_draw_cpu(runtime,runtime->canvas_pixels[canvas],display_width(runtime),display_height(runtime),
                         runtime->host?h1_pc_ticks_ms(runtime->host):SDL_GetTicks64());
}

/** Two triangles form one soft particle layer, allowing one draw call for the field. */
static void weather_quad(SDL_Vertex *vertices,unsigned *count,float x,float y,float width,float height,SDL_Color color)
{
    const float points[6][2]={{0,0},{1,0},{1,1},{0,0},{1,1},{0,1}};
    for(unsigned i=0;i<6;++i)vertices[(*count)++]=(SDL_Vertex){{x+points[i][0]*width,y+points[i][1]*height},color,{0,0}};
}

/** Low-amplitude continuous mesh distortion models hot air without resampling UI pixels. */
static SDL_Texture *weather_heat(SdlGameRuntime *runtime,SDL_Renderer *renderer,SDL_Texture *world,
                                 int width,int height,double seconds,float strength)
{
    WeatherState *state=runtime->weather;
    if(!state->heat_target || state->heat_width!=width || state->heat_height!=height) {
        SDL_DestroyTexture(state->heat_target);
        state->heat_target=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,width,height);
        state->heat_width=width;state->heat_height=height;
        if(!state->heat_target)return world;
        SDL_SetTextureBlendMode(state->heat_target,SDL_BLENDMODE_NONE);
    }
    if(SDL_SetRenderTarget(renderer,state->heat_target)<0)return world;
    SDL_SetTextureBlendMode(world,SDL_BLENDMODE_NONE);
    SDL_SetTextureScaleMode(world,SDL_ScaleModeLinear);
    SDL_RenderCopy(renderer,world,NULL,NULL);
    enum { COLUMNS=32,ROWS=18 };
    SDL_Vertex vertices[(COLUMNS+1)*(ROWS+1)];int indices[COLUMNS*ROWS*6];unsigned count=0;
    for(int y=0;y<=ROWS;++y)for(int x=0;x<=COLUMNS;++x) {
        float u=(float)x/COLUMNS,v=(float)y/ROWS;
        float envelope=sinf(u*3.14159265f)*sinf(v*3.14159265f);
        float wave=sinf(v*83+(float)seconds*2.3f+u*7)+.35f*sinf(v*151-(float)seconds*1.7f);
        float offset=wave*envelope*strength*width/900.0f;
        vertices[y*(COLUMNS+1)+x]=(SDL_Vertex){{u*width+offset,v*height},{255,255,255,255},{u,v}};
    }
    for(int y=0;y<ROWS;++y)for(int x=0;x<COLUMNS;++x) {
        int a=y*(COLUMNS+1)+x,b=a+1,c=a+COLUMNS+1,d=c+1;
        indices[count++]=a;indices[count++]=b;indices[count++]=d;
        indices[count++]=a;indices[count++]=d;indices[count++]=c;
    }
    if(SDL_RenderGeometry(renderer,world,vertices,(COLUMNS+1)*(ROWS+1),indices,count)<0) {
        /* Older backends still get a bounded strip-based shimmer. */
        for(int y=0;y<height;y+=6) {
            int rows=height-y<6?height-y:6;SDL_Rect source={0,y,width,rows};
            float offset=sinf(y*.045f+(float)seconds*2.1f)*strength*width/900.0f;
            SDL_FRect destination={offset,(float)y,(float)width,(float)rows};
            SDL_RenderCopyF(renderer,world,&source,&destination);
        }
    }
    SDL_Texture *result=state->heat_target;state->heat_target=world;
    return result;
}

/** Render weather only into the world target; the caller composites its HUD afterward. */
SDL_Texture *weather_draw_gpu(SdlGameRuntime *runtime,SDL_Renderer *renderer,SDL_Texture *world,
                             int width,int height,uint64_t now)
{
    double seconds=0;float strength=weather_strength(runtime,now,&seconds);
    if(strength<=0)return world;
    uint64_t start=runtime->profile.output?SDL_GetPerformanceCounter():0;
    WeatherState *state=runtime->weather;SDL_BlendMode blend;Uint8 r,g,b,a;
    SDL_GetRenderDrawBlendMode(renderer,&blend);SDL_GetRenderDrawColor(renderer,&r,&g,&b,&a);
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
    if(state->kind==WEATHER_HEAT || state->kind==WEATHER_SAND || state->kind==WEATHER_VOLCANIC)
        world=weather_heat(runtime,renderer,world,width,height,seconds,strength);
    if(state->kind>=WEATHER_VOLCANIC) {
        WeatherFrame frame=weather_frame(runtime,width,height,seconds,strength);
        weather_ambient_gpu(runtime,renderer,&frame);
    }
    if(state->kind==WEATHER_RAIN) {
        SDL_SetRenderDrawColor(renderer,19,34,51,(Uint8)(32*strength));SDL_RenderFillRect(renderer,NULL);
    } else if(state->kind==WEATHER_SNOW) {
        SDL_SetRenderDrawColor(renderer,210,230,255,(Uint8)(10*strength));SDL_RenderFillRect(renderer,NULL);
    }
    if(state->kind==WEATHER_RAIN || state->kind==WEATHER_SNOW) {
        SDL_Vertex vertices[140*18+230*6];unsigned used=0;
        unsigned count=(unsigned)((state->kind==WEATHER_RAIN?230:140)*strength);
        for(unsigned i=0;i<count;++i) {
            WeatherParticle p=weather_particle(runtime,i,seconds);
            float x=p.x*width/480,y=p.y*height/272;
            if(state->kind==WEATHER_RAIN) {
                float length=(4+p.depth*6)*height/272,thickness=fmaxf(1,width/1280.0f*(.7f+p.depth*.45f)),lean=length*.24f;
                SDL_Color color={184,212,237,(Uint8)(65+p.depth*80)};
                SDL_FPoint points[6]={{x,y},{x+thickness,y},{x-lean+thickness,y+length},
                                     {x,y},{x-lean+thickness,y+length},{x-lean,y+length}};
                for(unsigned k=0;k<6;++k)vertices[used++]=(SDL_Vertex){points[k],color,{0,0}};
            } else {
                float size=width/1280.0f*(1+p.depth*2);
                weather_quad(vertices,&used,x-size*.55f,y-size*.55f,size*2.1f,size*2.1f,(SDL_Color){123,160,197,55});
                weather_quad(vertices,&used,x,y,size,size,(SDL_Color){246,250,255,(Uint8)(140+p.depth*100)});
            }
        }
        if(used)SDL_RenderGeometry(renderer,NULL,vertices,used,NULL,0);
        if(state->kind==WEATHER_RAIN)for(unsigned i=0;i<14;++i) {
            uint32_t seed=weather_hash(i+state->map_id*37);float phase=weather_wrap((float)seconds*.7f+i*.31f,1);
            float cx=(seed&65535)/65535.0f*width,cy=(.23f+(seed>>16)/65535.0f*.74f)*height;
            float radius=(1+phase*3)*width/480;SDL_FPoint ring[13];
            for(unsigned k=0;k<=12;++k) {
                float angle=k*6.2831853f/12;ring[k]=(SDL_FPoint){cx+cosf(angle)*radius,cy+sinf(angle)*radius*.35f};
            }
            SDL_SetRenderDrawColor(renderer,173,205,221,(Uint8)((1-phase)*22*strength));SDL_RenderDrawLinesF(renderer,ring,13);
        }
    }
    SDL_SetRenderDrawBlendMode(renderer,blend);SDL_SetRenderDrawColor(renderer,r,g,b,a);
    if(start && ++state->frames%120==0)fprintf(runtime->profile.output,"WEATHER,%llu,%u,%d,%.6f\n",
        (unsigned long long)state->frames,state->map_id,state->kind,
        (double)(SDL_GetPerformanceCounter()-start)*1000/SDL_GetPerformanceFrequency());
    return world;
}

/** The swapped heat target and the scene target always have separate owners. */
void weather_shutdown(SdlGameRuntime *runtime)
{
    WeatherState *state=runtime->weather;if(!state)return;
    SDL_DestroyTexture(state->heat_target);free(state->row);free(state);runtime->weather=NULL;
}
