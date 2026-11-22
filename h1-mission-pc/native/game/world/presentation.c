#include "game/world/presentation.h"
#include "compat/data_layout.h"
#include "platform/runtime.h"
#include "platform/actor_animation.h"
#include "platform/textures.h"
#include <stdlib.h>
#include <string.h>

typedef struct PresentedEntity {
    uint16_t id;
    int16_t x, y;
} PresentedEntity;
typedef struct WorldPositions {
    PresentedEntity actors[5], enemies[50], npcs[20];
} WorldPositions;
static struct {
    WorldPositions previous, current, saved, displayed;
    uint64_t tick_ms, serial, drawn_serial;
    unsigned map, view, actor;
    int valid, prepared, displayed_valid;
} presentation;

/** Observe only real actor poses; direction and action changes start a fresh visual interval. */
static void actor_poses_capture(uint64_t time_ms)
{
    if (!g_render_objects || g_render_object_count <= 0) return;
    for (int index = 0; index < g_render_object_count; ++index) {
        const uint8_t *object = (const uint8_t *)(uintptr_t)(g_render_objects + index * 0x14);
        unsigned kind = object[10], columns, direction, pose, action, state;
        if (kind != 2 && kind != 5 && kind != 6) continue;
        const uint16_t *descriptor = *(const uint16_t **)(object + 12);
        const uint8_t *data = *(const uint8_t **)(object + 16);
        if (!descriptor || !data || descriptor[4] < 3000 || descriptor[4] >= 4000) continue;
        if (kind == 2) { columns = 21; direction = data[0]; pose = (uint8_t)data[1]; state = data[0x22] & 0x1e; }
        else if (kind == 6) { columns = data[0xb] == 3 ? 17 : 8; direction = data[0]; pose = data[1]; state = data[9] & 0x0e; }
        else { columns = sdl_texture_columns(&g_sdl_runtime, descriptor[4]); direction = data[0xc]; pose = data[0xd]; state = data[0x14]; }
        if (!columns || pose >= columns) continue;
        if (columns == 21) action = pose < 3 ? 0 : pose < 11 ? 1 : pose < 17 ? 2 : pose < 19 ? 3 : pose + 4;
        else if (columns == 11) action = pose < 3 ? 0 : 1;
        else if (columns == 8) action = pose < 4 ? 0 : pose < 7 ? 1 : 2;
        else if (columns == 17) action = pose < 8 ? 0 : pose < 16 ? 1 : 2;
        else action = 0;
        sdl_actor_animation_observe(&g_sdl_runtime, (uint32_t)(uintptr_t)data,
            descriptor[4], direction * columns + pose, direction * 65536 + action * 256 + state, time_ms);
    }
}

/** 只复制玩法记录中的位置与身份，不复制血量、动画、碰撞或随机数状态。 */
static void positions_read(WorldPositions *positions)
{
    for (unsigned slot = 0; slot < 5; ++slot)
        positions->actors[slot] = (PresentedEntity){(&g_actors_id)[slot * 0x3ec],
            (&g_actors_world_x)[slot * 0x3ec], (&g_actors_world_y)[slot * 0x3ec]};
    for (unsigned slot = 0; slot < 50; ++slot)
        positions->enemies[slot] = (PresentedEntity){(&g_enemies_id)[slot * 0xd4],
            (&g_enemies_world_x)[slot * 0xd4], (&g_enemies_world_y)[slot * 0xd4]};
    for (unsigned slot = 0; slot < 20; ++slot)
        positions->npcs[slot] = (PresentedEntity){(&g_npcs_id)[slot * 0x2e],
            *(int16_t *)(&g_npcs_world_x + slot * 0x5c), *(int16_t *)(&g_npcs_world_y + slot * 0x5c)};
}

/** 渲染期间仅覆盖仍然属于同一实体的坐标；已清理/更换的记录保持原样。 */
static void positions_write(const WorldPositions *positions)
{
    for (unsigned slot = 0; slot < 5; ++slot)
        if ((&g_actors_id)[slot * 0x3ec] == positions->actors[slot].id) {
            (&g_actors_world_x)[slot * 0x3ec] = positions->actors[slot].x;
            (&g_actors_world_y)[slot * 0x3ec] = positions->actors[slot].y;
        }
    for (unsigned slot = 0; slot < 50; ++slot)
        if ((&g_enemies_id)[slot * 0xd4] == positions->enemies[slot].id) {
            (&g_enemies_world_x)[slot * 0xd4] = positions->enemies[slot].x;
            (&g_enemies_world_y)[slot * 0xd4] = positions->enemies[slot].y;
        }
    for (unsigned slot = 0; slot < 20; ++slot)
        if ((&g_npcs_id)[slot * 0x2e] == positions->npcs[slot].id) {
            *(int16_t *)(&g_npcs_world_x + slot * 0x5c) = positions->npcs[slot].x;
            *(int16_t *)(&g_npcs_world_y + slot * 0x5c) = positions->npcs[slot].y;
        }
}

/** 换地图、瞬移、生成/替换实体时直接显示新位置，不跨场景拉出残影。 */
static PresentedEntity position_between(PresentedEntity before, PresentedEntity after, unsigned elapsed, unsigned period)
{
    if (!after.id || before.id != after.id || abs(after.x - before.x) > 64 || abs(after.y - before.y) > 64)
        return after;
    after.x = before.x + (after.x - before.x) * (int)elapsed / (int)period;
    after.y = before.y + (after.y - before.y) * (int)elapsed / (int)period;
    return after;
}

/** 重置画面历史，不修改任何原版游戏记录。 */
void world_presentation_reset(void)
{
    memset(&presentation, 0, sizeof(presentation));
    sdl_actor_animation_reset(&g_sdl_runtime);
}

/** 记录本次真实逻辑更新开始前的位置。 */
void world_presentation_tick_begin(void)
{
    positions_read(&presentation.previous);
}

/** 更新后的真实位置构成插值终点，额外显示帧不再调用逻辑更新。 */
void world_presentation_tick_end(uint64_t time_ms)
{
    positions_read(&presentation.current);
    if (!presentation.valid || presentation.map != g_map_resource_id ||
        time_ms - presentation.tick_ms > 120) {
        presentation.previous = presentation.current;
        sdl_actor_animation_reset(&g_sdl_runtime);
    }
    actor_poses_capture(time_ms);
    presentation.map = g_map_resource_id;
    presentation.view = g_sdl_runtime.display.map_view_percent;
    presentation.actor = g_active_actor_slot;
    presentation.tick_ms = time_ms;
    ++presentation.serial;
    presentation.valid = 1;
}

/** 使用一个逻辑步的延迟插值，不预测碰撞结果，不修改实际移动速度。 */
void world_presentation_prepare(uint64_t time_ms)
{
    g_sdl_runtime.animation_time_ms = time_ms;
    positions_read(&presentation.saved);
    if (!presentation.valid || presentation.map != g_map_resource_id ||
        presentation.view != (unsigned)g_sdl_runtime.display.map_view_percent ||
        presentation.actor != g_active_actor_slot || time_ms - presentation.tick_ms > 120) {
        presentation.current = presentation.previous = presentation.saved;
        presentation.map = g_map_resource_id;
        presentation.view = g_sdl_runtime.display.map_view_percent;
        presentation.actor = g_active_actor_slot;
        presentation.tick_ms = time_ms;
        presentation.valid = 1;
        sdl_actor_animation_reset(&g_sdl_runtime);
        actor_poses_capture(time_ms);
    }
    unsigned period = g_sdl_runtime.timer_period_ms ? g_sdl_runtime.timer_period_ms : 30;
    unsigned elapsed = time_ms > presentation.tick_ms + period ? period : time_ms - presentation.tick_ms;
    for (unsigned slot = 0; slot < 5; ++slot)
        presentation.displayed.actors[slot] = position_between(presentation.previous.actors[slot], presentation.saved.actors[slot], elapsed, period);
    for (unsigned slot = 0; slot < 50; ++slot)
        presentation.displayed.enemies[slot] = position_between(presentation.previous.enemies[slot], presentation.saved.enemies[slot], elapsed, period);
    for (unsigned slot = 0; slot < 20; ++slot)
        presentation.displayed.npcs[slot] = position_between(presentation.previous.npcs[slot], presentation.saved.npcs[slot], elapsed, period);
    positions_write(&presentation.displayed);
    if (g_sdl_runtime.profile.output) {
        unsigned slot = g_active_actor_slot < 5 ? g_active_actor_slot : 0;
        fprintf(g_sdl_runtime.profile.output, "POSE,%llu,%llu,%d,%d,%d,%d,%u\n",
                (unsigned long long)time_ms, (unsigned long long)presentation.serial,
                presentation.saved.actors[slot].x, presentation.saved.actors[slot].y,
                presentation.displayed.actors[slot].x, presentation.displayed.actors[slot].y, elapsed);
    }
    presentation.prepared = presentation.displayed_valid = 1;
    g_sdl_runtime.render_only = presentation.drawn_serial == presentation.serial;
    presentation.drawn_serial = presentation.serial;
}

/** 还原真实坐标，确保寻路、命中、触发器和存档不会读到显示插值。 */
void world_presentation_restore(void)
{
    sdl_actor_animation_end(&g_sdl_runtime);
    if (presentation.prepared)
        positions_write(&presentation.saved);
    presentation.prepared = 0;
    g_sdl_runtime.render_only = 0;
}

/** 点击轮廓与最后显示的位置保持一致，选中后寻路仍使用真实目标坐标。 */
void world_presentation_enemy_position(unsigned slot, int *x, int *y)
{
    if (slot < 50 && presentation.displayed_valid && presentation.map == g_map_resource_id &&
        presentation.displayed.enemies[slot].id == (&g_enemies_id)[slot * 0xd4]) {
        *x = presentation.displayed.enemies[slot].x;
        *y = presentation.displayed.enemies[slot].y;
    }
}
