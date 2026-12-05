#include "game/world/minimap_markers.h"
#include "compat/data_layout.h"
#include "platform/runtime.h"
#include "platform/minimap.h"

/** 传送台的未激活与激活描述符；阴影是同一实体的子图，不能再标一次。 */
static int is_portal(unsigned id)
{
    return id==1126 || id==8343;
}

/** 使用原敌人记录的活动中心和半径；交错格子的世界边界留出半格。 */
static void add_boss_marker(const uint8_t *enemy)
{
    int x=*(const int16_t *)(enemy+0x40),y=*(const int16_t *)(enemy+0x42);
    int left=x,top=y,right=x,bottom=y;
    unsigned range_x=enemy[0x4a],range_y=enemy[0x4b];
    if(range_x || range_y) {
        int column=*(const uint16_t *)(enemy+0x46),row=*(const uint16_t *)(enemy+0x48);
        left=(column-(int)range_x)*32;
        right=(column+(int)range_x)*32+48;
        top=(row-(int)range_y)*8;
        bottom=(row+(int)range_y)*8+16;
    }
    minimap_add_marker(&g_sdl_runtime,MINIMAP_BOSS,x,y,left,top,right,bottom);
}

/** kind=1 为原版首领，kind=3 为最终魔君；kind=2 普通怪不进入 Boss 范围层。 */
void world_update_minimap_markers(void)
{
    minimap_begin_markers(&g_sdl_runtime);
    for(unsigned slot=0;slot<20;++slot) {
        const uint8_t *npc=(const uint8_t *)&g_npcs_id+slot*0x5c;
        unsigned id=*(const uint16_t *)npc,descriptor=*(const uint16_t *)(npc+0x1e);
        if(id && (is_portal(id) || is_portal(descriptor))) {
            int x=*(const int16_t *)(npc+0x1a),y=*(const int16_t *)(npc+0x1c);
            minimap_add_marker(&g_sdl_runtime,MINIMAP_PORTAL,x,y,x,y,x,y);
        }
    }
    for(unsigned slot=0;slot<50;++slot) {
        const uint8_t *enemy=(const uint8_t *)&g_enemies_id+slot*0x1a8;
        if(*(const uint16_t *)enemy && *(const uint16_t *)(enemy+0x18) &&
           (enemy[8]==1 || enemy[8]==3))add_boss_marker(enemy);
    }
}
