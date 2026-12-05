/** 原生寻路回归：使用真实光明城碰撞格与截图中的点击目标。 */
#include "platform/runtime.h"
#include "platform/map_view.h"
#include "game/world/rendering.h"
#include "game/world/pathfinding.h"
#include "game/world/player_target.h"
#include "compat/data_layout.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
#define CHECK(v) do { if(!(v)){fprintf(stderr,"FAIL navigation %d: %s\n",__LINE__,#v);return 1;} } while(0)

/** 逐像素验收完整分段路线，节点可站立不等于节点之间可通行。 */
static int check_route(uint32_t *cells,unsigned columns,unsigned rows,short source_x,short source_y,short target_x,short target_y)
{
    uint16_t sx,sy,tx,ty;map_world_to_tile(source_x,source_y,&sx,&sy);map_world_to_tile(target_x,target_y,&tx,&ty);
    unsigned segments=0;
    for(unsigned chunk=0;chunk<64 && (sx!=tx || sy!=ty);++chunk) {
        uint16_t route[20];memset(route,0xff,sizeof(route));uint8_t count=0;
        CHECK(path_find(sx,sy,tx,ty,(uint32_t)(uintptr_t)route,(uint32_t)(uintptr_t)&count,10));
        CHECK(count>0 && count<10);
        for(unsigned i=1;i<=count;++i) {
            int ax=(int16_t)route[(i-1)*2],ay=(int16_t)route[(i-1)*2+1];
            int dx=(int16_t)route[i*2]-ax,dy=(int16_t)route[i*2+1]-ay;
            int steps=abs(dx)>abs(dy)?abs(dx):abs(dy);
            for(int step=1;step<=steps;++step) {
                uint16_t cx,cy;map_world_to_tile(ax+dx*step/steps,ay+dy*step/steps,&cx,&cy);
                CHECK(cx<columns && cy<rows);
                uint32_t flags=cells[cy*columns+cx]&0xa0008000u;
                if(cx==sx && cy==sy)flags&=~0x20000000u;
                if(flags)fprintf(stderr,"route crosses blocked cell=%u,%u at=%d,%d\n",cx,cy,ax+dx*step/steps,ay+dy*step/steps);
                CHECK(!flags);
            }
            ++segments;
        }
        uint16_t next_x,next_y;map_world_to_tile(route[count*2],route[count*2+1],&next_x,&next_y);
        CHECK(next_x!=sx || next_y!=sy);sx=next_x;sy=next_y;
    }
    CHECK(sx==tx && sy==ty);CHECK(segments>0);return 0;
}

/** 仅装入原地图碰撞数据，不改动任何原始素材或玩家存档。 */
int main(int argc,char **argv)
{
    CHECK(argc==2);
    void *data=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    CHECK(data==(void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);
    FILE *file=fopen(argv[1],"rb");CHECK(file);
    uint8_t header[36];CHECK(fread(header,1,36,file)==36);
    uint16_t columns,rows;memcpy(&columns,header+6,2);memcpy(&rows,header+8,2);
    uint32_t *cells=malloc((size_t)columns*rows*4);CHECK(cells);
    CHECK(fread(cells,4,(size_t)columns*rows,file)==(size_t)columns*rows);fclose(file);
    FIELD2(g_map_dimensions_word,2)=columns;g_map_rows=rows;g_map_tiles=(int)(uintptr_t)cells;
    memset(&g_actors_id,0,0x2738);memset(&g_enemies_id,0,0x52d0);memset(&g_npcs_id,0,0x730);
    g_sdl_runtime.display.map_view_percent=175;g_camera_x=1672;g_camera_y=1198;
    g_actors_id=1;g_actors_world_x=1912;g_actors_world_y=1344;
    g_core_session_state_previous=270;g_core_session_state=238;
    CHECK(player_select_pointer_target());
    uint16_t sx,sy,tx,ty;map_world_to_tile(g_actors_world_x,g_actors_world_y,&sx,&sy);
    map_world_to_tile(g_actors_record_field_98,g_actors_health_regen_amount,&tx,&ty);
    printf("click world=%u,%u tile=%u,%u flags=%08x source=%u,%u tile=%u,%u flags=%08x mode=%u\n",
        g_actors_record_field_98,g_actors_health_regen_amount,tx,ty,cells[ty*columns+tx],
        g_actors_world_x,g_actors_world_y,sx,sy,cells[sy*columns+sx],g_actors_spirit_regen_amount);
    uint32_t *original=malloc((size_t)columns*rows*4);CHECK(original);memcpy(original,cells,(size_t)columns*rows*4);
    CHECK(!check_route(cells,columns,rows,1912,1344,1964,1512));
    CHECK(!check_route(cells,columns,rows,1964,1512,1912,1344));
    CHECK(!check_route(cells,columns,rows,1904,1344,1956,1512));
    cells[sy*columns+sx]|=0x20000000u; /* 自己的占位不能阻断离开起点。 */
    CHECK(!check_route(cells,columns,rows,1912,1344,1964,1512));cells[sy*columns+sx]=original[sy*columns+sx];
    LARGE_INTEGER frequency,start,end;QueryPerformanceFrequency(&frequency);QueryPerformanceCounter(&start);
    for(unsigned i=0;i<20;++i)CHECK(!check_route(cells,columns,rows,1912,1344,1964,1512));
    QueryPerformanceCounter(&end);
    CHECK(!memcmp(cells,original,(size_t)columns*rows*4));
    /* 完全封闭的起点仍然不得穿墙；目标保持可站立。 */
    memset(cells,0x80,(size_t)columns*rows*4);cells[sy*columns+sx]=1;cells[ty*columns+tx]=1;
    uint16_t route[20];uint8_t count=0;CHECK(!path_find(sx,sy,tx,ty,(uint32_t)(uintptr_t)route,(uint32_t)(uintptr_t)&count,10));
    printf("PASS gate navigation: full forward/reverse routes, off-center source, own occupancy, repeated search, sealed walls; 20 full routes %.3f ms\n",(end.QuadPart-start.QuadPart)*1000.0/frequency.QuadPart);
    free(original);
    free(cells);VirtualFree(data,0,MEM_RELEASE);return 0;
}
