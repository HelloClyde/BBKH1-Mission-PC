/** 覆盖剧情入口、传送热区、技能表初始化和旧档兼容。 */
#include "platform/runtime.h"
#include "compat/data_layout.h"
#include "game/script/execution.h"
#include "game/script/opcodes_world.h"
#include "game/skills/learning.h"
#include "game/ui/dialogs.h"
#include "game/world/movement.h"
#include "game/world/rendering.h"
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
#define CHECK(v) do {if(!(v)){fprintf(stderr,"FAIL scenario entries %d: %s\n",__LINE__,#v);return 1;}}while(0)
static uint8_t flags[400];
static uint32_t cells[8*20];
static uint8_t instructions[]={3, 0,0,0,0, 4,0,0,0, 8,0,0,0,
    5,7,0,3, 5,8,0,3, 5,9,0,3};

/** 默认正文设 flag7，两个已定义事件分别设 flag8/9；可识别是否误跑了初始化。 */
static void reset_script(void)
{
    memset(flags,0,sizeof(flags));
    g_story_flag_bits=flags;
    g_scenario_script_data=instructions;
    g_scenario_script_cursor=123;
    g_scenario_script_running=17;
    g_script_error=0;
}

/** 空入口保留游标和运行状态；正常入口与非法下标保持原有行为。 */
static int check_script_entries(void)
{
    reset_script();
    CHECK(!script_scenario_entry_is_defined(1));
    CHECK(script_scenario_entry_is_defined(2) && script_scenario_entry_is_defined(3));
    CHECK(!script_scenario_entry_is_defined(0) && !script_scenario_entry_is_defined(4));
    CHECK(!script_run_scenario_entry(1));
    CHECK(!g_script_error && g_scenario_script_cursor==123 && g_scenario_script_running==17);
    CHECK(!flags[0] && !flags[1]);
    CHECK(script_run_scenario_entry(2));
    CHECK(!flags[0] && flags[1]==1 && !g_script_error);
    CHECK(script_run_scenario_entry(3));
    CHECK(!flags[0] && flags[1]==3 && !g_script_error);
    CHECK(!script_run_scenario_entry(0) && g_script_error==5);
    g_script_error=0;
    CHECK(!script_run_scenario_entry(4) && g_script_error==5);
    g_script_error=0;g_scenario_script_data=NULL;
    CHECK(!script_scenario_entry_is_defined(1));
    CHECK(!script_run_scenario_entry(1) && g_script_error==5);
    return 0;
}

/** 只提供地图、玩家位置与 NPC 元数据，不打开资源文件或玩家存档。 */
static uint8_t *reset_trigger(unsigned entry,unsigned descriptor)
{
    reset_script();
    memset(&g_actors_id,0,0x7d8*5);memset(&g_npcs_id,0,0x5c*20);
    for(unsigned i=0;i<8*20;++i)cells[i]=((0x400|entry)<<16)|1;
    FIELD2(g_map_dimensions_word,2)=8;g_map_rows=20;g_map_tiles=(int)(uintptr_t)cells;
    short x,y;map_tile_to_world(3,8,&x,&y);
    g_actors_world_x=x;g_actors_world_y=y;g_actors_animation_frame=2;g_active_actor_slot=0;
    uint8_t *npc=(uint8_t *)&g_npcs_id;
    *(uint16_t *)npc=descriptor;*(uint16_t *)(npc+2)=2;
    *(uint16_t *)(npc+0x1e)=descriptor;
    *(int16_t *)(npc+0x1a)=x;*(int16_t *)(npc+0x1c)=y+32;
    *(uint16_t *)(npc+0x28)=146;*(uint16_t *)(npc+0x2a)=113;
    return npc;
}

/** 空区仅恢复本地传送台；不覆盖非空剧情，也不把普通 NPC 或远处传送台接进来。 */
static int check_portal_fallback(void)
{
    const unsigned portals[]={1126,8343};
    for(unsigned i=0;i<2;++i) {
        reset_trigger(1,portals[i]);
        CHECK(world_interact_target());CHECK(!flags[0] && flags[1]==1 && !g_script_error);
    }
    reset_trigger(3,1126);
    CHECK(world_interact_target());CHECK(!flags[0] && flags[1]==2);
    reset_trigger(1,3100);
    CHECK(!world_interact_target());CHECK(!flags[0] && !flags[1] && !g_script_error);
    uint8_t *npc=reset_trigger(1,1126);*(uint16_t *)(npc+2)=1;
    CHECK(!world_interact_target());CHECK(!flags[0] && !flags[1]);
    npc=reset_trigger(1,1126);*(int16_t *)(npc+0x1a)+=500;
    CHECK(!world_interact_target());CHECK(!flags[0] && !flags[1]);
    return 0;
}

/** 同一层先解析五位数，再读取实际技能指令的开头，不能把 5701 当作 57015。 */
static int check_skill_script(void)
{
    char previous[] = "=12345";
    char script[] = "=5701 5702 5703 5704,\t5705 5706 5707 5708";
    int cursor = 0;
    script_op_format_text_state((int)(uintptr_t)previous, &cursor);
    cursor = 0;
    script_op_format_text_state((int)(uintptr_t)script, &cursor);
    CHECK(cursor == sizeof(script));
    uint16_t expected[60] = {5701, 5702, 5703, 5704, 0, 5705, 5706, 5707, 5708, 0};
    CHECK(!memcmp(&g_skills_learning_state, expected, sizeof(expected)));

    uint32_t values[4] = {0};
    CHECK(text_replace_tokens(" ;\t-12,  0x10;7", (int)(uintptr_t)values) == 7);
    CHECK((int32_t)values[0] == -12 && values[1] == 16 && values[2] == 7 && !values[3]);
    CHECK(text_replace_tokens("5, ", (int)(uintptr_t)values) == 1 && values[0] == 5);
    return 0;
}

/** 只修补未学习、后三级完整的空首项，保留其他技能的进度及自定义条目。 */
static int check_dart_recovery(void)
{
    uint16_t *skills = &g_skills_learning_state;
    uint16_t expected[60] = {5701, 5702, 5703, 5704, 0, 5705, 5706, 5707, 5708, 3};
    memcpy(skills, expected, sizeof(expected));
    skills[0] = 0;
    skills_restore_missing_dart();
    CHECK(!memcmp(skills, expected, sizeof(expected)));
    skills_restore_missing_dart();
    CHECK(!memcmp(skills, expected, sizeof(expected)));
    for (unsigned i = 0; i < 5; ++i) {
        uint16_t custom[60];
        memcpy(custom, expected, sizeof(custom));
        custom[0] = 0;
        custom[i] = i == 4 ? 1 : 5801;
        memcpy(skills, custom, sizeof(custom));
        skills_restore_missing_dart();
        CHECK(!memcmp(skills, custom, sizeof(custom)));
    }
    return 0;
}

int main(void)
{
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    void *region=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    CHECK(region==(void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);h1_gui=&native_gui;
    CHECK(!check_script_entries());CHECK(!check_portal_fallback());
    CHECK(!check_skill_script());CHECK(!check_dart_recovery());
    VirtualFree(region,0,MEM_RELEASE);
    puts("PASS scenario entries, portal fallback, script numbers and scoped dart recovery");
    return 0;
}
