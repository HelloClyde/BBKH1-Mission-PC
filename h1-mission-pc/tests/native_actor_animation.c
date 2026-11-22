#include "platform/runtime.h"
#include "platform/actor_animation.h"
#include "platform/animation_pack.h"
#include "platform/textures.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <direct.h>
#include <process.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(value) do { if (!(value)) { fprintf(stderr,"FAIL animation line %d: %s\n",__LINE__,#value); return 1; } } while (0)

/** Distinct known RGBA values verify endpoints, cache identities and lossless sparse decoding. */
static int verify_pack_and_cache(void)
{
    char directory[120], animations[140], path[160], base[160];
    snprintf(directory,sizeof(directory),"actor-animation-probe-%d",_getpid());
    snprintf(animations,sizeof(animations),"%s/animations",directory);
    CHECK(!_mkdir(directory)); CHECK(!_mkdir(animations));
    snprintf(path,sizeof(path),"%s/03311.h1an",animations);
    snprintf(base,sizeof(base),"%s/03311.h1tx",directory);
    uint32_t texture_header[7]={1,1,1,1,1,2,1};
    FILE *file=fopen(base,"wb"); CHECK(file); fwrite("H1TX",1,4,file); fwrite(texture_header,4,7,file);
    uint32_t source[2]={0xff111111,0xffeeeeee};
    fwrite(source,4,2,file); fclose(file);
    uint32_t header[10]={1,1,1,2,2,2,1,4,1,3};
    uint32_t edge[2]={0,1};
    uint32_t frames[6]={76,20,96,20,116,20};
    file=fopen(path,"wb"); CHECK(file); fwrite("H1AN",1,4,file); fwrite(header,4,10,file);
    fwrite(edge,4,2,file); fwrite(frames,4,6,file);
    for(unsigned step=0;step<3;++step){
        uint32_t payload[5]={0x80000001,2,0xff112233+step,0x80445566+step,0x80000001};
        fwrite(payload,4,5,file);
    }
    fclose(file);
    SdlGameRuntime *runtime=&g_sdl_runtime;
    AnimationPack *pack=animation_pack_open(runtime,path,1,1,2,1); CHECK(pack);
    unsigned physical_width,physical_height; animation_pack_dimensions(pack,&physical_width,&physical_height);
    CHECK(physical_width==2&&physical_height==2);
    unsigned frame; CHECK(animation_pack_frame(pack,0,1,0,&frame)&&frame==UINT32_MAX);
    CHECK(animation_pack_frame(pack,0,1,16384,&frame)&&frame==0);
    CHECK(animation_pack_frame(pack,0,1,32768,&frame)&&frame==1);
    CHECK(animation_pack_frame(pack,0,1,65535,&frame)&&frame==2);
    CHECK(!animation_pack_frame(pack,0,1,65536,&frame));
    CHECK(!animation_pack_frame(pack,1,0,32768,&frame));
    uint32_t decoded[4]={1,1,1,1}; CHECK(animation_pack_decode(pack,1,decoded));
    CHECK(decoded[0]==0&&decoded[1]==0xff112234&&decoded[2]==0x80445567&&decoded[3]==0);
    CHECK(!animation_pack_decode(pack,3,decoded));
    file=fopen(path,"r+b"); CHECK(file); CHECK(!fseek(file,76,SEEK_SET));
    uint32_t oversized_run=0x80000005; fwrite(&oversized_run,4,1,file); fclose(file);
    uint32_t guarded[6]={0x13579bdf,0,0,0,0,0x2468ace0};
    CHECK(!animation_pack_decode(pack,0,guarded+1));
    CHECK(guarded[0]==0x13579bdf&&guarded[5]==0x2468ace0);
    animation_pack_close(pack);
    strcpy(runtime->display.texture_directory,directory); runtime->display.texture_cache_bytes=4096;
    sdl_texture_source_register(3311,1000); sdl_texture_bind_decoded(runtime,1000,2000);
    const TextureTile *tile=sdl_texture_tile(runtime,2000,1,1,1); CHECK(tile&&tile->tile_index==1&&tile->pixels[0]==0xffeeeeee);
    CHECK(tile->width==1&&tile->height==1);
    runtime->animation_resource=3311; runtime->animation_before=0; runtime->animation_after=1;
    runtime->animation_fraction=0;
    tile=sdl_texture_tile(runtime,2000,1,1,1); CHECK(tile&&tile->tile_index==0&&tile->pixels[0]==0xff111111);
    runtime->animation_fraction=32768;
    tile=sdl_texture_tile(runtime,2000,1,1,1); CHECK(tile&&tile->tile_index==0x80000001&&tile->pixels[1]==0xff112234);
    CHECK(tile->width==2&&tile->height==2);
    CHECK(tile->alpha_rows&&tile->alpha_rows[0].first==1&&tile->alpha_rows[0].past_last==2);
    runtime->animation_fraction=49152;
    tile=sdl_texture_tile(runtime,2000,1,1,1); CHECK(tile&&tile->tile_index==0x80000002&&tile->pixels[1]==0xff112235);
    sdl_actor_animation_end(runtime);
    tile=sdl_texture_tile(runtime,2000,1,1,1); CHECK(tile&&tile->tile_index==1&&tile->pixels[0]==0xffeeeeee);
    sdl_textures_shutdown(runtime);
    // A syntactically valid header must still reject a directory pointing past EOF.
    file=fopen(path,"r+b"); CHECK(file); CHECK(!fseek(file,52,SEEK_SET)); uint32_t bad_offset=9999;
    fwrite(&bad_offset,4,1,file); fclose(file);
    if(!setjmp(runtime->exit_point)){
        animation_pack_open(runtime,path,1,1,2,1); CHECK(0);
    }
    CHECK(runtime->runtime_failed); runtime->runtime_failed=0;
    CHECK(!remove(path)); CHECK(!remove(base)); CHECK(!_rmdir(animations)); CHECK(!_rmdir(directory));
    puts("PASS actor pack: ARGB/alpha roundtrip,original endpoints,distinct subframe cache keys,scoped fallback,corrupt range rejection");
    return 0;
}

/** Pose display duration follows real source changes, including multi-tick held attack frames. */
static int verify_clocks(void)
{
    SdlGameRuntime *runtime=&g_sdl_runtime; runtime->timer_period_ms=30;
    runtime->random_state=12345;
    sdl_actor_animation_observe(runtime,100,3311,0,0,1000);
    sdl_actor_animation_observe(runtime,100,3311,1,0,1030);
    runtime->animation_time_ms=1045; sdl_actor_animation_begin(runtime,100,3311,1);
    CHECK(runtime->animation_resource==3311&&runtime->animation_before==0&&runtime->animation_fraction==32768);
    sdl_actor_animation_end(runtime); CHECK(!runtime->animation_resource);
    sdl_actor_animation_observe(runtime,100,3311,1,0,1060);
    sdl_actor_animation_observe(runtime,100,3311,2,0,1090);
    runtime->animation_time_ms=1105; sdl_actor_animation_begin(runtime,100,3311,2);
    CHECK(runtime->animation_before==1&&runtime->animation_fraction==16384);
    runtime->animation_time_ms=1120; sdl_actor_animation_begin(runtime,100,3311,2);
    CHECK(runtime->animation_fraction==32768);
    sdl_actor_animation_observe(runtime,100,3311,4,1,1120);
    runtime->animation_time_ms=1135; sdl_actor_animation_begin(runtime,100,3311,4); CHECK(!runtime->animation_resource);
    sdl_actor_animation_observe(runtime,100,3311,5,1,1180);
    runtime->animation_time_ms=1195; sdl_actor_animation_begin(runtime,100,3311,5); CHECK(runtime->animation_resource);
    sdl_actor_animation_observe(runtime,100,3311,6,1,2000);
    runtime->animation_time_ms=2015; sdl_actor_animation_begin(runtime,100,3311,6); CHECK(!runtime->animation_resource);
    sdl_actor_animation_reset(runtime); sdl_actor_animation_begin(runtime,100,3311,6); CHECK(!runtime->animation_resource);
    CHECK(runtime->timer_period_ms==30&&runtime->random_state==12345);
    sdl_actor_animation_shutdown(runtime);
    puts("PASS actor clock:30ms walk,60ms held poses,action/direction/pause/reset snap,no gameplay timer or RNG changes");
    return 0;
}

int main(void){ CHECK(!verify_pack_and_cache()); CHECK(!verify_clocks()); return 0; }
