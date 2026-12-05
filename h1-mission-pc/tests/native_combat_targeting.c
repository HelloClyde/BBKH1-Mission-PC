/** 实际游戏对象代码验证：只设置合法战斗前置状态，不写入命中结果。 */
#include "platform/runtime.h"
#include "platform/textures.h"
#include "platform/bitmap.h"
#include "platform/map_view.h"
#include "game/combat/player.h"
#include "game/combat/targeting.h"
#include "game/world/rendering.h"
#include "game/world/movement.h"
#include "game/world/player_target.h"
#include "game/character/actor_record.h"
#include "game/world/minimap_markers.h"
#include "platform/minimap.h"
#include "compat/data_layout.h"
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
#define CHECK(v) do {if(!(v)){fprintf(stderr,"FAIL combat %d: %s\n",__LINE__,#v);return 1;}}while(0)
enum { COLUMNS=100,ROWS=200,BODY_WIDTH=80,BODY_HEIGHT=120 };
static uint32_t cells[COLUMNS*ROWS];
static uint16_t descriptor[10]={20,100,BODY_WIDTH,BODY_HEIGHT,80};
static unsigned cases;

/** 奇数行的绘图锚点可能落在格边，按真实碰撞分类选合法内部点作为测试前置。 */
static void tile_interior(int column,int row,short *x,short *y)
{
    short center_x,center_y;map_tile_to_world(column,row,&center_x,&center_y);
    int best=100000;short best_x=0,best_y=0;
    for(int dy=-16;dy<=16;++dy)for(int dx=-32;dx<=32;++dx) {
        uint16_t cx,cy;map_world_to_tile(center_x+dx,center_y+dy,&cx,&cy);
        int score=dx*dx+4*dy*dy;
        if((int16_t)cx==column && (int16_t)cy==row && score<best) {
            best=score;best_x=center_x+dx;best_y=center_y+dy;
        }
    }
    if(best==100000){fprintf(stderr,"No legal interior for %d,%d\n",column,row);exit(2);}
    *x=best_x;*y=best_y;
}

/** 重置角色、怪物和地面占位；命中率、伤害和动画帧随后走生产代码。 */
static void reset_battle(int column,int row,unsigned facing)
{
    memset(&g_actors_id,0,0x7d8*5);memset(&g_enemies_id,0,0x1a8*50);
    memset(&g_npcs_id,0,0x5c*20);
    for(unsigned i=0;i<COLUMNS*ROWS;++i)cells[i]=1;
    FIELD2(g_map_dimensions_word,2)=COLUMNS;g_map_rows=ROWS;g_map_tiles=(int)(uintptr_t)cells;
    ActorRecord *actor=actor_record((uint32_t)(uintptr_t)&g_actors_id);
    short x,y;tile_interior(column,row,&x,&y);actor->world_x=x;actor->world_y=y;
    actor->id=1;actor->hit_rating=100;actor->attack_min=actor->attack_max=5;
    actor->spirit_attack_min=actor->spirit_attack_max=1;actor->skill_attack_min=actor->skill_attack_max=1;
    actor->agility_rating=140;g_actors_facing=facing;g_actors_selected_skill=1;
    g_actors_record_field_aa=4;g_actors_record_field_89=15;g_actors_record_field_ab=0;
    g_actors_direction=6;g_active_actor_slot=0;g_sdl_runtime.random_state=42;
}

/** 世界坐标由原版逆投影生成，使用真实敌人记录和地图占位格式。 */
static void place_enemy(unsigned slot,int column,int row,unsigned health)
{
    uint8_t *record=(uint8_t *)&g_enemies_id+slot*0x1a8;memset(record,0,0x1a8);
    short x,y;tile_interior(column,row,&x,&y);
    (&g_enemies_id)[slot*0xd4]=1;(&g_enemies_health)[slot*0xd4]=health;
    (&g_enemies_world_x)[slot*0xd4]=x;(&g_enemies_world_y)[slot*0xd4]=y;
    *(uint16_t *)(record+0x44)=9000;
    if(column>=0 && column<COLUMNS && row>=0 && row<ROWS)cells[row*COLUMNS+column]|=0x20000000;
}

/** 原版偏移只用于合法输入构造；结果由真实选择和实际伤害路径独立断言。 */
static void front_cells(int column,int row,unsigned direction,int output[3][2])
{
    FIELD2(g_map_dimensions_word,2)=COLUMNS;g_map_rows=ROWS;
    union {int words[2];int16_t values[4];} offsets;
    world_find_entity_at_tile(offsets.words,direction,row);
    for(unsigned i=0;i<3;++i) {
        int delta=i?offsets.values[i+1]:0;
        int dy=!i?0:direction==0?-1:direction==4?1:(direction==2 || direction==6)?(i==1?-1:1):0;
        output[i][0]=column+offsets.values[0]+delta-dy*COLUMNS;
        output[i][1]=row+offsets.values[1]+dy;
    }
}

/** 发起真实普通攻击的命中帧；不直接扣血，也不跳过原命中概率/伤害计算。 */
static int expect_strike(unsigned enemy,unsigned remaining)
{
    CHECK(player_update_combat(0)==1);
    CHECK((&g_enemies_health)[enemy*0xd4]==remaining);CHECK(!g_sdl_runtime.runtime_failed);++cases;return 0;
}

/** 八方向、两种行奇偶、尸体/其他占位、远处和身后拒绝，以及自动转向。 */
static int check_melee(void)
{
    for(int parity=0;parity<2;++parity)for(unsigned direction=0;direction<8;++direction) {
        int points[3][2];front_cells(50,100+parity,direction,points);
        reset_battle(50,100+parity,direction);place_enemy(0,points[0][0],points[0][1],100);
        CHECK(player_find_attack_target(0)==0);CHECK(!expect_strike(0,95));
        for(unsigned side=1;side<3;++side) {
            if(points[side][0]==points[0][0] && points[side][1]==points[0][1])continue;
            reset_battle(50,100+parity,direction);
            place_enemy(0,points[0][0],points[0][1],0);place_enemy(1,points[side][0],points[side][1],100);
            CHECK(player_find_attack_target(0)==1);CHECK(!expect_strike(1,95));CHECK(g_enemies_health==0);
            reset_battle(50,100+parity,direction);
            cells[points[0][1]*COLUMNS+points[0][0]]|=0x20000000; // NPC/other occupied primary cell.
            place_enemy(1,points[side][0],points[side][1],100);
            CHECK(player_find_attack_target(0)==1);CHECK(!expect_strike(1,95));
        }
        reset_battle(50,100+parity,(direction+4)%8);place_enemy(0,points[0][0],points[0][1],100);
        CHECK(player_find_attack_target(0)==0xffff);CHECK(!expect_strike(0,100));
        g_actors_record_field_89=15;g_actors_record_field_ab=0;
        CHECK(combat_face_melee_target(0,0));CHECK(player_find_attack_target(0)==0);CHECK(!expect_strike(0,95));
    }
    reset_battle(50,100,0);place_enemy(0,50,110,100);
    CHECK(player_find_attack_target(0)==0xffff);CHECK(!expect_strike(0,100));CHECK(!combat_face_melee_target(0,0));
    reset_battle(0,41,0);place_enemy(0,99,41,100);CHECK(player_find_attack_target(0)==0xffff);CHECK(!expect_strike(0,100));
    reset_battle(50,100,0);place_enemy(0,50,102,100);cells[102*COLUMNS+50]&=~0x20000000u;
    CHECK(player_find_attack_target(0)==0);CHECK(!expect_strike(0,95));
    reset_battle(50,100,0);place_enemy(0,50,102,100);
    actor_record((uint32_t)(uintptr_t)&g_actors_id)->hit_rating=0;
    *(uint16_t *)((uint8_t *)&g_enemies_id+0x16)=100;CHECK(player_find_attack_target(0)==0);CHECK(!expect_strike(0,100));
    return 0;
}

/** 从真实鼠标目标更新入口走接近/转向/发事件，再执行原版攻击伤害。 */
static int check_approach(void)
{
    for (unsigned direction = 0; direction < 8; ++direction) {
        int points[3][2];
        front_cells(50, 100, direction, points);
        reset_battle(50, 100, (direction + 4) % 8);
        place_enemy(0, points[0][0], points[0][1], 100);
        g_actors_record_field_98 = g_enemies_world_x;
        g_actors_health_regen_amount = g_enemies_world_y;
        g_actors_record_field_94 = g_actors_world_x;
        g_actors_record_field_96 = g_actors_world_y;
        g_actors_spirit_regen_amount = 3;
        g_actors_skill_regen_amount = 0;
        g_actors_selected_skill = 0;
        g_world_player_target_state = g_world_player_target_state_16 = 0;
        g_world_player_target_state_12 = 0;
        k_world_player_target_data_candidate = 0;
        g_core_session_state_remaining = 30; /* 原版 A 攻击键。 */
        g_sdl_runtime.event_read = g_sdl_runtime.event_write = 0;
        CHECK(player_update_selected_target() == 1);
        CHECK(g_sdl_runtime.event_write == 1);
        CHECK(g_sdl_runtime.queued_events[0][0] == 0x10);
        CHECK(g_sdl_runtime.queued_events[0][1] == 30);
        CHECK(g_actors_spirit_regen_amount == 0);
        CHECK(player_find_attack_target(0) == 0);
        g_actors_selected_skill = 1;
        g_actors_record_field_aa = 4;
        g_actors_record_field_89 = 15;
        CHECK(!expect_strike(0, 95));
    }
    return 0;
}

/** 使用真实原图解码和 H1TX 读取，不为选怪接口伪造命中返回值。 */
static uint8_t *make_body(void)
{
    uint8_t *image=calloc(1,12+BODY_WIDTH*BODY_HEIGHT*4);
    *(uint16_t *)image=BODY_WIDTH;*(uint16_t *)(image+2)=BODY_HEIGHT;image[4]=32;
    for(unsigned y=10;y<110;++y)for(unsigned x=10;x<70;++x)
        ((uint32_t *)(image+12))[y*BODY_WIDTH+x]=0xff0088cc;
    (&g_image_is_decoded)[80]=1;*(uint32_t *)(&g_decoded_images+80*12)=(uint32_t)(uintptr_t)image;
    sdl_texture_source_register(80,(uint32_t)(uintptr_t)image);
    sdl_texture_bind_decoded(&g_sdl_runtime,(uint32_t)(uintptr_t)image,(uint32_t)(uintptr_t)image);
    g_world_map_loading_state_previous=1;g_world_map_loading_state_3=9000;
    g_world_map_loading_state_2=(uint32_t)(uintptr_t)descriptor;
    return image;
}

/** 四分辨率、三视野的实际鼠标逆投影，覆盖旧框外头部、透明边和近身同格。 */
static int check_pointer(void)
{
    const int sizes[][2]={{480,272},{997,563},{1280,720},{2560,1440}};
    const int views[]={100,175,300};
    for(unsigned size=0;size<4;++size)for(unsigned view=0;view<3;++view) {
        reset_battle(50,100,4);place_enemy(0,50,102,100);
        g_sdl_runtime.display.render_width=sizes[size][0];g_sdl_runtime.display.render_height=sizes[size][1];
        g_sdl_runtime.display.map_view_percent=views[view];
        int ex=g_enemies_world_x,ey=g_enemies_world_y;g_camera_x=ex-240;g_camera_y=ey-146;
        int x=ex,y=ey-80; // Visible head; outside the old fixed y>foot-50 rectangle.
        g_core_session_state_previous=(x-(int16_t)g_camera_x-map_view_left(&g_sdl_runtime))*100/views[view];
        g_core_session_state=(y-(int16_t)g_camera_y-map_view_top(&g_sdl_runtime))*100/views[view];
        CHECK(player_select_pointer_target()==1);CHECK(g_actors_spirit_regen_amount==3 && g_actors_skill_regen_amount==0);
        /* 实际合成同一精灵，证明选中的旧框外位置确实显示为角色像素。 */
        size_t area=(size_t)sizes[size][0]*sizes[size][1];uint32_t *canvas=malloc(area*4);CHECK(canvas);
        for(size_t pixel=0;pixel<area;++pixel)canvas[pixel]=0x112233;
        g_sdl_runtime.active_pixels=g_sdl_runtime.canvas_pixels[0]=canvas;g_sdl_runtime.world_projection=1;
        uint32_t image=*(uint32_t *)(&g_decoded_images+80*12);
        sdl_draw_bitmap(&g_sdl_runtime,ex-36-(int16_t)g_camera_x,ey-108-(int16_t)g_camera_y,80,120,0,0,image,1,100);
        int px=g_core_session_state_previous*sizes[size][0]/480,py=g_core_session_state*sizes[size][1]/272;
        CHECK(canvas[(size_t)py*sizes[size][0]+px]!=0x112233);
        free(canvas);g_sdl_runtime.active_pixels=g_sdl_runtime.canvas_pixels[0]=NULL;g_sdl_runtime.world_projection=0;
        CHECK(combat_pick_enemy_sprite(ex-35,ey-105)==-1); // Transparent margin, including one-pixel tolerance.
        CHECK(combat_pick_enemy_sprite(ex,ey-80)==0);
        g_enemies_health=0;CHECK(combat_pick_enemy_sprite(ex,ey-80)==-1);++cases;
    }
    reset_battle(50,100,0);place_enemy(0,50,102,100);
    g_sdl_runtime.display.map_view_percent=100;g_camera_x=g_actors_world_x-240;g_camera_y=g_actors_world_y-146;
    g_core_session_state_previous=240;g_core_session_state=146;
    CHECK(player_select_pointer_target()==1 && g_actors_spirit_regen_amount==3);++cases;
    reset_battle(30,10,0);place_enemy(0,30,2,100);
    g_camera_x=g_enemies_world_x-240;g_camera_y=0;g_sdl_runtime.display.map_view_percent=175;
    int head_y=(int)g_enemies_world_y-80;CHECK(head_y<0);
    g_core_session_state_previous=240;g_core_session_state=(head_y-map_view_top(&g_sdl_runtime))*100/175;
    CHECK(player_select_pointer_target()==1 && g_actors_spirit_regen_amount==3);++cases;
    return 0;
}

/** 使用真实命中/扣血路径，覆盖存档越过有符号边界、暴击及穿透。 */
static int check_large_damage(void)
{
    const unsigned tests[][5]={{5,1,0,0,4},{32767,0,0,0,32767},{32897,80,0,0,32767},
        {20000,0,100,0,32767},{16000,100,100,0,31800},{65535,60000,0,100,32767},{40,100,0,0,0}};
    for(unsigned i=0;i<sizeof(tests)/sizeof(tests[0]);++i) {
        reset_battle(50,100,0);place_enemy(0,50,102,60000);
        ActorRecord *actor=actor_record((uint32_t)(uintptr_t)&g_actors_id);
        actor->attack_min=actor->attack_max=tests[i][0];
        *(uint16_t *)((uint8_t *)&g_enemies_id+0x14)=tests[i][1];
        g_actors_record_field_84=tests[i][2];g_actors_record_field_83=tests[i][3];
        player_resolve_hit((uint32_t)(uintptr_t)&g_actors_id,(uint32_t)(uintptr_t)&g_enemies_id,0);
        CHECK(g_enemies_health==60000-tests[i][4]);++cases;
    }
    for(unsigned type=1;type<=2;++type) {
        reset_battle(50,100,0);place_enemy(0,50,102,60000);
        ActorRecord *actor=actor_record((uint32_t)(uintptr_t)&g_actors_id);
        *((uint8_t *)actor+0x210)=type;actor->selected_equipment_slot=0;
        actor->spirit_attack_min=actor->spirit_attack_max=32897;
        actor->skill_attack_min=actor->skill_attack_max=32897;
        player_resolve_hit((uint32_t)(uintptr_t)actor,(uint32_t)(uintptr_t)&g_enemies_id,1);
        CHECK(g_enemies_health==27233);++cases;
    }
    const char *fixture=getenv("H1_COMBAT_SAVE_FIXTURE");
    if(fixture) {
        reset_battle(50,100,0);place_enemy(0,50,102,60000);
        FILE *file=fopen(fixture,"rb");CHECK(file);
        CHECK(fread(&g_actors_id,1,0x7d8,file)==0x7d8);fclose(file);
        *(uint16_t *)((uint8_t *)&g_enemies_id+0x14)=100;
        player_resolve_hit((uint32_t)(uintptr_t)&g_actors_id,(uint32_t)(uintptr_t)&g_enemies_id,0);
        CHECK(g_enemies_health<60000 && g_enemies_health>=27233);++cases;
    }
    return 0;
}

/** 原始场景槽位决定标记，不把普通怪、死亡 Boss、传送台阴影重复标成实体。 */
static int check_minimap_sources(void)
{
    reset_battle(50,100,0);
    minimap_set_map(&g_sdl_runtime,742,741,COLUMNS,ROWS,cells);
    uint8_t *npc=(uint8_t *)&g_npcs_id;
    *(uint16_t *)npc=1126;*(uint16_t *)(npc+0x1e)=8343;
    *(uint16_t *)(npc+0x1a)=200;*(uint16_t *)(npc+0x1c)=100;
    place_enemy(0,20,40,100);place_enemy(1,21,40,100);place_enemy(2,22,40,0);
    uint8_t *boss=(uint8_t *)&g_enemies_id;boss[8]=1;boss[0x4a]=10;boss[0x4b]=20;
    *(uint16_t *)(boss+0x46)=20;*(uint16_t *)(boss+0x48)=40;
    boss[0x1a8+8]=2;boss[2*0x1a8+8]=3;
    world_update_minimap_markers();
    CHECK(minimap_marker_count(&g_sdl_runtime,MINIMAP_PORTAL)==1);
    CHECK(minimap_marker_count(&g_sdl_runtime,MINIMAP_BOSS)==1);
    boss[8]=3;world_update_minimap_markers();CHECK(minimap_marker_count(&g_sdl_runtime,MINIMAP_BOSS)==1);
    *(uint16_t *)(boss+0x18)=0;*(uint16_t *)npc=0;world_update_minimap_markers();
    CHECK(!minimap_marker_count(&g_sdl_runtime,MINIMAP_PORTAL));CHECK(!minimap_marker_count(&g_sdl_runtime,MINIMAP_BOSS));
    minimap_clear_map(&g_sdl_runtime);minimap_shutdown(&g_sdl_runtime);++cases;return 0;
}

int main(void)
{
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    void *region=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);CHECK(region==(void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);h1_gui=&native_gui;
    CHECK(!check_melee());CHECK(!check_approach());CHECK(!check_large_damage());CHECK(!check_minimap_sources());
    char root[128],textures[160],path[190];snprintf(root,sizeof(root),"combat-probe-%lu",GetCurrentProcessId());CHECK(!_mkdir(root));
    snprintf(textures,sizeof(textures),"%s/textures",root);CHECK(!_mkdir(textures));strcpy(g_sdl_runtime.display.texture_directory,textures);
    uint8_t *body=make_body();CHECK(!check_pointer());sdl_textures_shutdown(&g_sdl_runtime);
    snprintf(path,sizeof(path),"%s/00080.h1tx",textures);FILE *stream=fopen(path,"wb");CHECK(stream);
    uint32_t header[8]={0,1,80,120,160,360,1,1};memcpy(header,"H1TX",4);CHECK(fwrite(header,4,8,stream)==8);
    for(unsigned y=0;y<360;++y)for(unsigned x=0;x<160;++x) {
        uint32_t pixel=x>=20 && x<140 && y>=30 && y<330?0xff44aa11:0;
        CHECK(fwrite(&pixel,4,1,stream)==1);
    }fclose(stream);
    free(body);body=make_body();CHECK(!check_pointer());sdl_textures_shutdown(&g_sdl_runtime);free(body);
    CHECK(!_unlink(path));CHECK(!_rmdir(textures));CHECK(!_rmdir(root));
    VirtualFree(region,0,MEM_RELEASE);
    printf("PASS combat: %u cases,original3-cell range,actual HP changes,8 headings,parity,crowds,corpses,edges,hit chance,actual mouse approach/event,4 resolutions/3 views,original+HD alpha\n",cases);
    return 0;
}
