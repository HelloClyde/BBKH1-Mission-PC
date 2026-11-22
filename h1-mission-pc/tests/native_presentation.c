/** 实际宿主计时与真实游戏记录的渲染插值回归；不替换玩法函数。 */
#include "platform/runtime.h"
#include "platform/actor_animation.h"
#include "game/world/presentation.h"
#include "compat/data_layout.h"
#include <SDL.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
#define CHECK(condition) do { if (!(condition)) { fprintf(stderr,"FAIL presentation %d: %s\n",__LINE__,#condition); return 1; } } while (0)

/** 在同一原生事件接口中分别统计逻辑步和显示帧，并确认菜单不收到显示事件。 */
static int verify_event_clocks(void)
{
    SdlGameRuntime *runtime = &g_sdl_runtime;
    runtime->host = h1_pc_open("Presentation clocks", 1); CHECK(runtime->host);
    runtime->trace_log = tmpfile(); CHECK(runtime->trace_log);
    runtime->active_pixels = runtime->canvas_pixels[0] = calloc(480 * 272, 4); CHECK(runtime->active_pixels);
    runtime->display.render_fps = 60;
    const uint32_t timer[12] = {1, 30};
    CHECK(sdl_api_dispatch(runtime, 0, 0x890, timer));
    unsigned logic = 0, displays = 0;
    runtime->world_polling = 1;
    uint64_t started = h1_pc_ticks_ms(runtime->host);
    do {
        uint32_t event[3], arguments[12] = {(uint32_t)(uintptr_t)event};
        if (sdl_api_dispatch(runtime, 0, 0x854, arguments)) {
            logic += event[0] == 0x144;
            displays += event[0] == 0x145;
        }
    } while (h1_pc_ticks_ms(runtime->host) - started < 1000);
    CHECK(logic >= 31 && logic <= 35); CHECK(displays >= 55 && displays <= 62);
    runtime->world_polling = 0;
    started = h1_pc_ticks_ms(runtime->host);
    do {
        uint32_t event[3], arguments[12] = {(uint32_t)(uintptr_t)event};
        if (sdl_api_dispatch(runtime, 0, 0x854, arguments)) CHECK(event[0] != 0x145);
    } while (h1_pc_ticks_ms(runtime->host) - started < 160);
    printf("PASS independent clocks: logic=%u display=%u per second; menus retain original timer\n",logic,displays);
    h1_pc_close(runtime->host); runtime->host = NULL;
    free(runtime->canvas_pixels[0]); runtime->canvas_pixels[0] = runtime->active_pixels = NULL;
    fclose(runtime->trace_log); runtime->trace_log = NULL;
    return 0;
}

/** 半步位置只用于画面，回到逻辑后坐标、血量和随机数保持真实状态。 */
static int verify_positions(void)
{
    world_presentation_reset();
    g_map_resource_id = 742; g_active_actor_slot = 0; g_actors_id = 1;
    g_actors_world_x = g_actors_world_y = 100;
    g_enemies_id = 7; g_enemies_world_x = g_enemies_world_y = 200; g_enemies_health = 57;
    g_npcs_id = 4; *(int16_t *)&g_npcs_world_x = 300; *(int16_t *)&g_npcs_world_y = 300;
    g_sdl_runtime.random_state = 12345;
    world_presentation_tick_begin(); world_presentation_tick_end(970);
    world_presentation_tick_begin();
    g_actors_world_x += 8; g_enemies_world_x += 8; *(int16_t *)&g_npcs_world_x += 8;
    world_presentation_tick_end(1000);
    world_presentation_prepare(1015);
    CHECK(g_actors_world_x == 104 && g_enemies_world_x == 204 && *(int16_t *)&g_npcs_world_x == 304);
    CHECK(!g_sdl_runtime.render_only); world_presentation_restore();
    CHECK(g_actors_world_x == 108 && g_enemies_world_x == 208 && *(int16_t *)&g_npcs_world_x == 308);
    int visible_x = 208, visible_y = 200;
    world_presentation_enemy_position(0, &visible_x, &visible_y); CHECK(visible_x == 204);
    world_presentation_prepare(1020); CHECK(g_sdl_runtime.render_only); CHECK(g_actors_world_x == 105);
    world_presentation_restore();
    CHECK(g_enemies_health == 57 && g_sdl_runtime.random_state == 12345 && g_sdl_runtime.timer_period_ms == 30);
    world_presentation_tick_begin(); g_actors_world_x = 1000; world_presentation_tick_end(1030);
    world_presentation_prepare(1045); CHECK(g_actors_world_x == 1000); world_presentation_restore();
    world_presentation_tick_begin(); g_enemies_id = 9; g_enemies_world_x = 224; world_presentation_tick_end(1060);
    world_presentation_prepare(1075); CHECK(g_enemies_world_x == 224); world_presentation_restore();
    world_presentation_tick_begin(); g_actors_world_x += 8; world_presentation_tick_end(1090);
    g_map_resource_id = 774;
    world_presentation_prepare(1105); CHECK(g_actors_world_x == 1008); world_presentation_restore();
    world_presentation_prepare(2000); CHECK(g_actors_world_x == 1008); world_presentation_restore();
    world_presentation_prepare(2010); g_enemies_id = 0; g_enemies_world_x = 0; world_presentation_restore();
    CHECK(g_enemies_world_x == 0);
    puts("PASS interpolation:actors/enemies/NPCs,real positions restored,visible picking,teleport/map/pause/spawn/removal snap;HP/RNG/timer unchanged");
    return 0;
}

/** Observe real render records and reject changes of action state even within one pose range. */
static int verify_actor_pose_capture(void)
{
    uint8_t object[20] = {0}, data[0x24] = {0};
    uint16_t descriptor[8] = {0}; descriptor[4] = 3001;
    int saved_objects = g_render_objects; short saved_count = g_render_object_count;
    object[10] = 2;
    *(uint16_t **)(object + 12) = descriptor;
    *(uint8_t **)(object + 16) = data;
    g_render_objects = (int)(uintptr_t)object; g_render_object_count = 1;
    data[0] = 6; data[1] = 3; data[0x22] = 2;
    world_presentation_reset(); world_presentation_tick_end(3000);
    data[1] = 4; world_presentation_tick_end(3030);
    world_presentation_prepare(3045);
    sdl_actor_animation_begin(&g_sdl_runtime,(uint32_t)(uintptr_t)data,3001,6*21+4);
    CHECK(g_sdl_runtime.animation_resource == 3001);
    CHECK(g_sdl_runtime.animation_before == 6*21+3 && g_sdl_runtime.animation_fraction == 32768);
    world_presentation_restore();
    data[1] = 5; data[0x22] = 4; world_presentation_tick_end(3060);
    world_presentation_prepare(3075);
    sdl_actor_animation_begin(&g_sdl_runtime,(uint32_t)(uintptr_t)data,3001,6*21+5);
    CHECK(!g_sdl_runtime.animation_resource); world_presentation_restore();
    data[0] = 7; data[1] = 6; world_presentation_tick_end(3090);
    world_presentation_prepare(3105);
    sdl_actor_animation_begin(&g_sdl_runtime,(uint32_t)(uintptr_t)data,3001,7*21+6);
    CHECK(!g_sdl_runtime.animation_resource); world_presentation_restore();
    /* The 17-column monster family shares pose ranges across actions, so real state flags matter. */
    object[10] = 6; descriptor[4] = 3590; memset(data,0,sizeof(data));
    data[0] = 2; data[1] = 3; data[9] = 2; data[0xb] = 3;
    world_presentation_reset(); world_presentation_tick_end(4000);
    data[1] = 4; world_presentation_tick_end(4030); world_presentation_prepare(4045);
    sdl_actor_animation_begin(&g_sdl_runtime,(uint32_t)(uintptr_t)data,3590,2*17+4);
    CHECK(g_sdl_runtime.animation_resource == 3590 && g_sdl_runtime.animation_before == 2*17+3);
    world_presentation_restore();
    data[1] = 5; data[9] = 4; world_presentation_tick_end(4060); world_presentation_prepare(4075);
    sdl_actor_animation_begin(&g_sdl_runtime,(uint32_t)(uintptr_t)data,3590,2*17+5);
    CHECK(!g_sdl_runtime.animation_resource); world_presentation_restore();
    g_render_objects = saved_objects; g_render_object_count = saved_count;
    world_presentation_reset();
    puts("PASS actual render-record capture:hero and17-column monster,intermediate pose,action-state/direction boundaries");
    return 0;
}

/** 使用原初始化数据地址和实际游戏对象代码执行上述检查。 */
int main(void)
{
    void *region = VirtualAlloc((void *)0x83c00000u, 0xe0000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    CHECK(region == (void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u, game_initial_data, game_initial_data_size);
    CHECK(!verify_event_clocks()); CHECK(!verify_positions()); CHECK(!verify_actor_pose_capture());
    VirtualFree(region, 0, MEM_RELEASE);
    return 0;
}
