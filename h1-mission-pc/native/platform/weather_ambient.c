#include "platform/weather_ambient.h"
#include "platform/weather.h"
#include "platform/terrain.h"
#include "platform/runtime.h"
#include <math.h>

typedef struct AmbientParticle { float x,y,origin_x,origin_y,depth,age,angle; unsigned seed; } AmbientParticle;
typedef struct AmbientMist { unsigned bands; float opacity,radius,wave,veil; } AmbientMist;
enum { MAX_EMBERS=576, MAX_LEAVES=168, MAX_ASH=140, AMBIENT_VERTEX_CAPACITY=4096 };

/** Independent deterministic seeds preserve gameplay RNG and do not depend on frame rate. */
static unsigned ambient_hash(unsigned value)
{ value^=value>>16;value*=0x7feb352du;value^=value>>15;value*=0x846ca68bu;return value^(value>>16); }
static float ambient_wrap(float value,float limit)
{ value=fmodf(value,limit);return value<0?value+limit:value; }

/** Keep ember birth positions separate from their upward trajectories for ground masking. */
static AmbientParticle ambient_particle(const WeatherFrame *frame,unsigned index,int glowing)
{
    unsigned seed=ambient_hash(index+frame->map_id*131u+53),other=ambient_hash(seed);
    float depth=.25f+(seed&255)/340.0f,phase=(other&65535)/65535.0f;
    float sx=frame->view_width>0?480.0f/frame->view_width:1;
    float sy=frame->view_height>0?272.0f/frame->view_height:1;
    float x=ambient_wrap((seed>>8)*.0000305176f-frame->camera_x*sx*depth*.45f,544)-32;
    float y=ambient_wrap((other>>8)*.0000202656f-frame->camera_y*sy*depth*.35f,320)-24;
    AmbientParticle p={x,y,x,y,depth,ambient_wrap((float)frame->seconds*.23f+phase,1),phase*6.2831853f,seed};
    if(frame->kind==WEATHER_VOLCANIC && glowing) {
        p.x+=sinf((float)frame->seconds*1.4f+p.angle)*7;
        p.y-=p.age*(52+depth*85);
    } else if(frame->kind==WEATHER_SAND) {
        p.x=ambient_wrap(x+32+(float)frame->seconds*(42+depth*42),544)-32;
        p.y+=sinf((float)frame->seconds*.8f+p.angle)*3;
    } else {
        int leaves=frame->kind==WEATHER_LEAVES;
        p.x=ambient_wrap(x+32+(float)frame->seconds*(leaves?10+depth*16:8+depth*12)+sinf((float)frame->seconds+p.angle)*(leaves?10:7),544)-32;
        p.y=ambient_wrap(y+24+(float)frame->seconds*(leaves?18+depth*15:8+depth*10),320)-24;
        p.angle+=(float)frame->seconds*(leaves?1.25f:.8f);
    }
    return p;
}

/** Sample accepted terrain at particle origins, without a GPU readback or a duplicate map. */
static int ambient_ground(SdlGameRuntime *runtime,const WeatherFrame *frame,float x,float y,uint32_t *rgb)
{
    return sdl_terrain_color_at(runtime,frame->camera_x+frame->view_left+x*frame->view_width/480,
                               frame->camera_y+frame->view_top+y*frame->view_height/272,rgb);
}

/** Embers originate on hot orange/red lava; ash remains atmospheric above stone and ruins. */
static int ambient_allowed(SdlGameRuntime *runtime,const WeatherFrame *frame,const AmbientParticle *p,int glowing)
{
    uint32_t rgb;
    if(frame->kind==WEATHER_VOLCANIC && glowing) {
        if(!ambient_ground(runtime,frame,p->origin_x,p->origin_y,&rgb))return 0;
        int r=rgb>>16&255,g=rgb>>8&255,b=rgb&255;
        return r>120 && r>g+40 && g>b+15;
    }
    if(frame->kind==WEATHER_SAND && ambient_ground(runtime,frame,p->x,p->y,&rgb)) {
        int r=rgb>>16&255,g=rgb>>8&255,b=rgb&255;
        if(b>r+20 && g>r+8)return 0;
    }
    return 1;
}

/** Oasis maps use lighter dust, leaving water and vegetation easy to read. */
static float ambient_density(const WeatherFrame *frame)
{ return frame->kind==WEATHER_SAND && (frame->map_id==788 || frame->map_id==792)?.45f:1; }

/** Share bounded budgets between renderers; intensity zero still removes every particle. */
static unsigned ambient_particle_count(const WeatherFrame *frame,int glowing)
{
    unsigned maximum=frame->kind==WEATHER_LEAVES?MAX_LEAVES:
                     frame->kind==WEATHER_SAND?170:glowing?MAX_EMBERS:MAX_ASH;
    return (unsigned)(maximum*fminf(1,fmaxf(0,frame->strength))*ambient_density(frame));
}

/** Increase the three subtle climates without thickening desert dust. */
static AmbientMist ambient_mist_profile(const WeatherFrame *frame)
{
    if(frame->kind==WEATHER_MIST)return (AmbientMist){4,180,.18f,.055f,18};
    if(frame->kind==WEATHER_LEAVES)return (AmbientMist){3,72,.135f,.04f,4};
    if(frame->kind==WEATHER_VOLCANIC)return (AmbientMist){3,68,.14f,.04f,4};
    return (AmbientMist){3,10,.075f,.025f,0};
}

/** Cool mist stands out against warm grass; volcanic smoke keeps its dark ash tint. */
static SDL_Color ambient_mist_color(const WeatherFrame *frame)
{
    if(frame->kind==WEATHER_SAND)return (SDL_Color){199,161,105,0};
    if(frame->kind==WEATHER_VOLCANIC)return (SDL_Color){76,68,63,0};
    return frame->kind==WEATHER_MIST?(SDL_Color){215,229,237,0}:(SDL_Color){209,224,226,0};
}

/** Distinct moving banks keep visible density across the entire viewport. */
static float ambient_mist_edge(const WeatherFrame *frame,float u,unsigned band)
{
    float edge=sinf(u*3.14159265f);
    if(frame->kind==WEATHER_SAND)return edge;
    float cloud=.8f+.2f*sinf(u*13-(float)frame->seconds*.35f+band*2);
    return (.45f+.55f*edge)*cloud;
}

/** Larger near leaves and ember cores remain readable at ordinary window sizes. */
static float ambient_particle_size(const WeatherFrame *frame,const AmbientParticle *p,int glowing)
{
    float size=frame->kind==WEATHER_LEAVES?.5f+p->depth:
               glowing?.5f+p->depth*.95f:.25f+p->depth*.5f;
    return size*frame->width/480;
}

/** Small translucent geometry needs no generated textures or per-frame allocations. */
static void ambient_quad(SDL_Vertex *vertices,unsigned *count,float x,float y,float width,float height,SDL_Color color)
{
    const float points[6][2]={{0,0},{1,0},{1,1},{0,0},{1,1},{0,1}};
    for(unsigned k=0;k<6;++k)vertices[(*count)++]=(SDL_Vertex){{x+points[k][0]*width,y+points[k][1]*height},color,{0,0}};
}

/** Fade ember light radially to zero instead of enlarging a solid orange rectangle. */
static void ambient_glow(SDL_Vertex *vertices,unsigned *count,float x,float y,float radius,float life)
{
    static const float circle[8][2]={{1,0},{.7071f,.7071f},{0,1},{-.7071f,.7071f},
                                    {-1,0},{-.7071f,-.7071f},{0,-1},{.7071f,-.7071f}};
    SDL_Color center={255,91,18,(Uint8)(life*84)},edge={255,91,18,0};
    for(unsigned i=0;i<8;++i) {
        unsigned next=(i+1)%8;
        vertices[(*count)++]=(SDL_Vertex){{x,y},center,{0,0}};
        vertices[(*count)++]=(SDL_Vertex){{x+circle[i][0]*radius,y+circle[i][1]*radius},edge,{0,0}};
        vertices[(*count)++]=(SDL_Vertex){{x+circle[next][0]*radius,y+circle[next][1]*radius},edge,{0,0}};
    }
}

/** Layer wider rolling banks over a light veil, before particles and the opaque HUD. */
static void ambient_mist_gpu(SDL_Renderer *renderer,const WeatherFrame *frame)
{
    SDL_Color color=ambient_mist_color(frame);
    AmbientMist mist=ambient_mist_profile(frame);
    float opacity=mist.opacity*frame->strength*ambient_density(frame);
    if(mist.veil>0) {
        SDL_SetRenderDrawColor(renderer,color.r,color.g,color.b,(Uint8)(mist.veil*frame->strength));
        SDL_RenderFillRect(renderer,NULL);
    }
    for(unsigned band=0;band<mist.bands;++band) {
        SDL_Vertex vertices[32*12];unsigned count=0;
        for(unsigned x=0;x<32;++x)for(unsigned row=0;row<2;++row) {
            SDL_Vertex corners[4];
            for(unsigned k=0;k<4;++k) {
                unsigned column=x+(k==1 || k==3),level=row+(k>=2);
                float u=column/32.0f;
                float speed=frame->kind==WEATHER_SAND?.2f:.4f;
                float center=(band+.5f)*frame->height/mist.bands+sinf(u*8+(float)frame->seconds*speed+band)*frame->height*mist.wave;
                float edge=ambient_mist_edge(frame,u,band);SDL_Color tint=color;
                tint.a=level==1?(Uint8)(opacity*edge):0;
                corners[k]=(SDL_Vertex){{u*frame->width,center+((int)level-1)*frame->height*mist.radius},tint,{0,0}};
            }
            const unsigned order[6]={0,1,3,0,3,2};
            for(unsigned k=0;k<6;++k)vertices[count++]=corners[order[k]];
        }
        SDL_RenderGeometry(renderer,NULL,vertices,count,NULL,0);
    }
}

/** Draw a rotating tapered leaf with a slightly darker second half. */
static void ambient_leaf(SDL_Vertex *vertices,unsigned *count,float x,float y,float size,const AmbientParticle *p)
{
    static const SDL_Color palette[]={{193,148,58,220},{134,158,69,220},{184,103,57,220}};
    float dx=cosf(p->angle),dy=sinf(p->angle),thin=.45f+.55f*fabsf(cosf(p->angle*1.7f));
    SDL_FPoint points[4]={{x+dx*size,y+dy*size},{x-dy*size*.45f*thin,y+dx*size*.45f*thin},
                         {x-dx*size,y-dy*size},{x+dy*size*.45f*thin,y-dx*size*.45f*thin}};
    const unsigned order[6]={0,1,2,0,2,3};
    for(unsigned k=0;k<6;++k) {
        SDL_Color color=palette[p->seed%3];if(k>=3){color.r-=18;color.g-=12;}
        vertices[(*count)++]=(SDL_Vertex){points[order[k]],color,{0,0}};
    }
}

/** Volcanic embers use additive glow while ash/dust/leaves use ordinary alpha blending. */
void weather_ambient_gpu(SdlGameRuntime *runtime,SDL_Renderer *renderer,const WeatherFrame *frame)
{
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
    ambient_mist_gpu(renderer,frame);
    if(frame->kind==WEATHER_MIST)return;
    unsigned accepted=0,culled=0;
    for(int glowing=0;glowing<=(frame->kind==WEATHER_VOLCANIC);++glowing) {
        SDL_Vertex vertices[AMBIENT_VERTEX_CAPACITY];unsigned used=0;
        unsigned count=ambient_particle_count(frame,glowing);
        SDL_SetRenderDrawBlendMode(renderer,glowing?SDL_BLENDMODE_ADD:SDL_BLENDMODE_BLEND);
        for(unsigned i=0;i<count;++i) {
            AmbientParticle p=ambient_particle(frame,i,glowing);
            if(!ambient_allowed(runtime,frame,&p,glowing)){++culled;continue;}++accepted;
            unsigned needed=glowing?36:6;
            if(used+needed>AMBIENT_VERTEX_CAPACITY) {
                SDL_RenderGeometry(renderer,NULL,vertices,used,NULL,0);used=0;
            }
            float x=p.x*frame->width/480,y=p.y*frame->height/272;
            float size=ambient_particle_size(frame,&p,glowing);
            if(frame->kind==WEATHER_LEAVES)ambient_leaf(vertices,&used,x,y,size*2.4f,&p);
            else if(glowing) {
                float life=sinf(p.age*3.14159265f);
                ambient_glow(vertices,&used,x+size*.5f,y+size*.5f,size*2.4f,life);
                ambient_quad(vertices,&used,x+size*.3f,y+size*.5f,size*.5f,size*(3+p.depth),(SDL_Color){255,137,35,(Uint8)(life*110)});
                ambient_quad(vertices,&used,x,y,size,size,(SDL_Color){255,211,105,(Uint8)(life*235)});
            } else if(frame->kind==WEATHER_SAND)
                ambient_quad(vertices,&used,x,y,size*2.5f,fmaxf(1,size*.35f),(SDL_Color){171,130,69,70});
            else ambient_quad(vertices,&used,x,y,size,size*.65f,(SDL_Color){112,103,91,110});
        }
        if(used)SDL_RenderGeometry(renderer,NULL,vertices,used,NULL,0);
    }
    if(runtime->profile.output && runtime->profile.present_number%120==0)
        fprintf(runtime->profile.output,"AMBIENT,%u,%d,%u,%u\n",frame->map_id,frame->kind,accepted,culled);
}

/** Clip every software particle and fog pixel to its supplied world canvas. */
static void ambient_pixel(uint32_t *pixels,const WeatherFrame *frame,int x,int y,SDL_Color color)
{
    if(x<0 || x>=frame->width || y<0 || y>=frame->height)return;
    uint32_t old=pixels[(size_t)y*frame->width+x],result=old&0xff000000u;
    unsigned rgb=(unsigned)color.r<<16 | (unsigned)color.g<<8 | color.b;
    for(unsigned shift=0;shift<24;shift+=8)
        result|=((((old>>shift)&255)*(255-color.a)+((rgb>>shift)&255)*color.a+127)/255)<<shift;
    pixels[(size_t)y*frame->width+x]=result;
}

/** The fallback uses bounded row wisps and small clipped particle clusters. */
void weather_ambient_cpu(SdlGameRuntime *runtime,uint32_t *pixels,const WeatherFrame *frame)
{
    SDL_Color fog=ambient_mist_color(frame);
    AmbientMist mist=ambient_mist_profile(frame);
    float opacity=(frame->kind==WEATHER_SAND?8:mist.opacity)*frame->strength*ambient_density(frame);
    if(mist.veil>0) {
        fog.a=(Uint8)(mist.veil*frame->strength);
        for(int y=0;y<frame->height;++y)for(int x=0;x<frame->width;++x)ambient_pixel(pixels,frame,x,y,fog);
    }
    for(unsigned band=0;band<mist.bands;++band) {
        int center=(int)((band+.5f)*frame->height/mist.bands+sinf((float)frame->seconds*.2f+band)*frame->height*mist.wave);
        int radius=(int)(frame->height*mist.radius);if(radius<1)radius=1;
        for(int y=center-radius;y<=center+radius;++y) {
            fog.a=(Uint8)(opacity*(1-fabsf((float)(y-center)/radius)));
            for(int x=0;x<frame->width;++x)ambient_pixel(pixels,frame,x,y,fog);
        }
    }
    if(frame->kind==WEATHER_MIST)return;
    for(int glowing=0;glowing<=(frame->kind==WEATHER_VOLCANIC);++glowing) {
        unsigned count=ambient_particle_count(frame,glowing);
        for(unsigned i=0;i<count;++i) {
            AmbientParticle p=ambient_particle(frame,i,glowing);if(!ambient_allowed(runtime,frame,&p,glowing))continue;
            int x=(int)(p.x*frame->width/480),y=(int)(p.y*frame->height/272);
            float scale=ambient_particle_size(frame,&p,glowing);
            int size=(int)(scale*(frame->kind==WEATHER_LEAVES?2.4f:1));if(size<1)size=1;
            SDL_Color color=glowing?(SDL_Color){255,194,78,(Uint8)(sinf(p.age*3.14159265f)*235)}:
                frame->kind==WEATHER_LEAVES?(SDL_Color){180,142,58,220}:
                frame->kind==WEATHER_SAND?(SDL_Color){171,130,69,70}:(SDL_Color){112,103,91,110};
            for(int dy=0;dy<size;++dy)for(int dx=0;dx<size;++dx)ambient_pixel(pixels,frame,x+dx,y+dy,color);
        }
    }
}
