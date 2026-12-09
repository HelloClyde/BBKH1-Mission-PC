/** @file movement.c
 * world/movement：按职责组织的原生 C 实现。
 */
#include "game/world/movement.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/combat/player.h"
#include "game/core/control_bindings.h"
#include "game/script/execution.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"
#include <math.h>

static uint32_t player_update_move_target(uint32_t actor_slot, uint16_t *target_x_out,
                                          uint16_t *target_y_out);
static uint32_t player_read_movement_keys(void);
static uint32_t player_follow_move_target(uint8_t actor_slot, short target_column, short target_row,
                                          uint8_t direction);

typedef struct PlayerStepRemainder {
    float x, y;
    int16_t expected_x, expected_y;
    uint16_t actor_id, map_id;
    int8_t sign_x, sign_y;
    uint8_t valid;
} PlayerStepRemainder;
static PlayerStepRemainder player_step_remainders[5];

/** Round symmetrically so opposite headings accumulate equal subpixel distances. */
static int player_round_step(float value)
{
    return (int)(value < 0 ? value - 0.5f : value + 0.5f);
}

/** Limit ground speed to eight units; projected Y is half-height, and fractions never enter saves. */
static void player_normalize_step(unsigned slot, uint16_t *delta_x, uint16_t *delta_y)
{
    if (slot >= 5) return;
    ActorRecord *actor = actor_record((uint32_t)(uintptr_t)&g_actors_id + slot * sizeof(ActorRecord));
    PlayerStepRemainder *remainder = &player_step_remainders[slot];
    int dx = (int16_t)*delta_x, dy = (int16_t)*delta_y;
    int sign_x = (dx > 0) - (dx < 0), sign_y = (dy > 0) - (dy < 0);
    if (!remainder->valid || remainder->actor_id != actor->id || remainder->map_id != g_map_resource_id ||
        remainder->expected_x != (int16_t)actor->world_x || remainder->expected_y != (int16_t)actor->world_y ||
        remainder->sign_x != sign_x || remainder->sign_y != sign_y) {
        remainder->x = remainder->y = 0;
    }
    int distance_squared = dx * dx + 4 * dy * dy;
    if (distance_squared > 64) {
        float scale = 8.0f / sqrtf((float)distance_squared);
        float x = dx * scale + remainder->x, y = dy * scale + remainder->y;
        int step_x = player_round_step(x), step_y = player_round_step(y);
        remainder->x = x - step_x; remainder->y = y - step_y;
        dx = step_x; dy = step_y;
    } else {
        remainder->x = remainder->y = 0;
    }
    remainder->expected_x = (int16_t)actor->world_x + dx;
    remainder->expected_y = (int16_t)actor->world_y + dy;
    remainder->actor_id = actor->id; remainder->map_id = g_map_resource_id;
    remainder->sign_x = sign_x; remainder->sign_y = sign_y; remainder->valid = 1;
    *delta_x = (uint16_t)dx; *delta_y = (uint16_t)dy;
}

/** Advance a route only after the actual, normalized step has reached its current waypoint. */
static void player_complete_waypoint(unsigned slot)
{
    uint8_t *record = (uint8_t *)&g_actors_id + slot * sizeof(ActorRecord);
    unsigned index = record[0x7ac];
    if (!record[0x7ab] || index >= record[0x7ad]) return;
    const uint16_t *target = (const uint16_t *)(record + 0x7b4 + index * 4);
    ActorRecord *actor = (ActorRecord *)record;
    if (actor->world_x == target[0] && actor->world_y == target[1]) ++record[0x7ac];
}

/**
 * 依据目标与输入推进玩家移动，处理碰撞及触发点。
 * 修改状态：k_world_movement_data, g_actors_record_field_92。
 */
uint32_t player_move_step(uint32_t actor_slot, char movement_mode)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_column_delta[8];
            uint16_t column_delta;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row_delta[10];
            uint16_t row_delta[3];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x[4];
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[6];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[2];
            uint16_t tile_y_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), column_delta) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row_delta) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 2, "local record offset");
    short movement_term;
    short movement_term_next;
    char movement_flag;
    uint32_t movement_term_previous;
    int movement_term_candidate;
    int movement_term_limit;
    uint32_t movement_result;
    short *movement_term_part;
    uint32_t actor_slot_next;

    actor_slot_next = actor_slot & 0xff;
    movement_term_limit = actor_slot_next * 0x7d8;
    movement_term_candidate =
        movement_term_limit +
        (uint32_t)(uint8_t)(&g_actors_selected_weapon)[movement_term_limit] * 0x48;
    if ((((&g_actors_record_field_20a)[movement_term_candidate] != '\0') &&
         ((&g_actors_record_field_235)[movement_term_candidate] == '\x01')) &&
        (movement_mode != -1)) {
        (&g_actors_record_field_20a)[movement_term_candidate] = 0;
        (&g_actors_animation_frame)[movement_term_limit] = movement_mode;
    }
    movement_term_limit = actor_slot_next * 0x7d8;
    movement_term_candidate =
        movement_term_limit +
        (uint32_t)(uint8_t)(&g_actors_selected_weapon)[movement_term_limit] * 0x48;
    if (((&g_actors_record_field_20a)[movement_term_candidate] != '\0') &&
        ((&g_actors_record_field_235)[movement_term_candidate] == '\x02')) {
        if (movement_mode != -1) {
            (&g_actors_animation_frame)[movement_term_limit] = movement_mode;
        }
        (&g_actors_record_field_8d)[movement_term_limit] =
            (&g_actors_animation_frame)[movement_term_limit] * '\t';
        return 0;
    }
    movement_term_candidate = actor_slot_next * 0x7d8;
    if ('\n' < (char)(&g_actors_record_field_89)[movement_term_candidate]) {
        return 0;
    }
    if (*(uint16_t *)(&g_actors_movement_rate + movement_term_candidate) / 0x14 < 7) {
        if ((int)(uint32_t)(uint8_t)(&g_actors_record_field_8b)[movement_term_candidate] <
            (int)(6 - *(uint16_t *)(&g_actors_movement_rate + movement_term_candidate) / 0x14)) {
            (&g_actors_record_field_8b)[movement_term_candidate] =
                (&g_actors_record_field_8b)[movement_term_candidate] + 1;
            return 0;
        }
        (&g_actors_record_field_8b)[movement_term_candidate] = 1;
    }
    if (movement_mode == -1) {
        movement_term_candidate = actor_slot_next * 0x7d8;
        if (((&g_actors_record_field_aa)[movement_term_candidate] & 1) == 0) {
            (&g_actors_record_field_aa)[movement_term_candidate] = 1;
            (&g_actors_record_field_ab)[movement_term_candidate] = 10;
            (&g_actors_record_field_89)[movement_term_candidate] = 0;
            k_world_movement_data = '\x01';
        }
        if ((char)(&g_actors_record_field_ab)[movement_term_candidate] < '\x01') {
            if (k_world_movement_data == '\x01') {
                if ('\x01' < (char)(&g_actors_record_field_89)[movement_term_candidate]) {
                    k_world_movement_data = 2;
                    return 0;
                }
                movement_flag = (&g_actors_record_field_89)[movement_term_candidate] + '\x01';
            } else {
                if ((char)(&g_actors_record_field_89)[movement_term_candidate] < '\x01') {
                    k_world_movement_data = 1;
                    return 0;
                }
                movement_flag = (&g_actors_record_field_89)[movement_term_candidate] + -1;
            }
            (&g_actors_record_field_89)[movement_term_candidate] = movement_flag;
            (&g_actors_record_field_ab)[movement_term_candidate] = 10;
            return 0;
        }
        (&g_actors_record_field_ab)[movement_term_candidate] =
            (&g_actors_record_field_ab)[movement_term_candidate] + -1;
        return 0;
    }
    movement_term_candidate = actor_slot_next * 0x7d8;
    if (((&g_actors_record_field_aa)[movement_term_candidate] & 2) == 0) {
        (&g_actors_record_field_aa)[movement_term_candidate] = 2;
        (&g_actors_record_field_89)[movement_term_candidate] = 3;
    }
    if ((actor_slot_next == 0) && (g_actors_animation_frame != movement_mode)) {
        g_actors_record_field_92 = '\0';
    }
    movement_term_candidate = actor_slot_next * 0x7d8;
    (&g_actors_animation_frame)[movement_term_candidate] = movement_mode;
    if (actor_slot_next == 0) {
        g_actors_record_field_92 = g_actors_record_field_92 + '\x01';
    }
    movement_flag = (&g_actors_record_field_89)[movement_term_candidate];
    (&g_actors_record_field_91)[movement_term_candidate] = 1;
    (&g_actors_record_field_89)[movement_term_candidate] = movement_flag + '\x01';
    if ('\n' < (char)(movement_flag + '\x01')) {
        (&g_actors_record_field_89)[movement_term_candidate] = 3;
        (&g_actors_selected_skill)[movement_term_candidate] = 0;
    }
    if ((&g_actors_record_field_7ab)[movement_term_candidate] == '\0') {
        movement_term_previous =
            player_follow_move_target(movement_mode, (&g_actors_world_x)[actor_slot_next * 0x3ec],
                                      (&g_actors_world_y)[actor_slot_next * 0x3ec],
                                      (&g_actors_record_field_3)[movement_term_candidate]);
        if (movement_term_previous == 0) {
            return 0xff;
        }
        if (movement_term_previous == 1) {
            direction_to_tile_delta(movement_mode, &locals.column_delta, locals.row_delta);
        } else {
            direction_to_pixel_step(movement_mode, &locals.column_delta, locals.row_delta,
                                    (char)movement_term_previous + -1);
        }
        player_normalize_step(actor_slot_next, &locals.column_delta, locals.row_delta);
        movement_term_part = &g_actors_world_y + actor_slot_next * 0x3ec;
        map_world_to_tile((&g_actors_world_x)[actor_slot_next * 0x3ec], *movement_term_part,
                          &locals.tile_x, &locals.tile_y);
        movement_term = (&g_actors_world_x)[actor_slot_next * 0x3ec];
        movement_term_next = *movement_term_part;
        (&g_actors_world_x)[actor_slot_next * 0x3ec] = movement_term + locals.column_delta;
        *movement_term_part = movement_term_next + locals.row_delta[0];
        map_world_to_tile(movement_term + locals.column_delta,
                          movement_term_next + locals.row_delta[0], &locals.tile_x_next,
                          &locals.tile_y_next);
    } else {
        movement_term_previous =
            player_update_move_target(actor_slot_next, &locals.column_delta, locals.row_delta);
        if (movement_term_previous == 0) {
            movement_term_previous = player_follow_move_target(
                movement_mode, (&g_actors_world_x)[actor_slot_next * 0x3ec],
                (&g_actors_world_y)[actor_slot_next * 0x3ec],
                (&g_actors_record_field_3)[movement_term_candidate]);
            movement_result = 0xff;
            if (movement_term_previous == 0)
                goto continue_movement;
            if (movement_term_previous == 1) {
                direction_to_tile_delta(movement_mode, &locals.column_delta, locals.row_delta);
            } else {
                direction_to_pixel_step(movement_mode, &locals.column_delta, locals.row_delta,
                                        (char)movement_term_previous + -1);
            }
            (&g_actors_record_field_7ab)[actor_slot_next * 0x7d8] = 0;
        } else if (movement_term_previous == 2) {
            movement_result = 1;
        continue_movement:
            (&g_actors_record_field_7ab)[movement_term_candidate] = 0;
            return movement_result;
        }
        player_normalize_step(actor_slot_next, &locals.column_delta, locals.row_delta);
        movement_term_part = &g_actors_world_y + actor_slot_next * 0x3ec;
        map_world_to_tile((&g_actors_world_x)[actor_slot_next * 0x3ec], *movement_term_part,
                          &locals.tile_x, &locals.tile_y);
        movement_term = (&g_actors_world_x)[actor_slot_next * 0x3ec];
        movement_term_next = *movement_term_part;
        (&g_actors_world_x)[actor_slot_next * 0x3ec] = movement_term + locals.column_delta;
        *movement_term_part = movement_term_next + locals.row_delta[0];
        map_world_to_tile(movement_term + locals.column_delta,
                          movement_term_next + locals.row_delta[0], &locals.tile_x_next,
                          &locals.tile_y_next);
        player_complete_waypoint(actor_slot_next);
        if ((locals.tile_x != locals.tile_x_next) || (locals.tile_y != locals.tile_y_next)) {
            world_trigger_tile_script(locals.tile_x, locals.tile_y, locals.tile_x_next,
                                      locals.tile_y_next, 0, '\x01');
        }
    }
    if ((locals.tile_x_next != locals.tile_x) || (locals.tile_y != locals.tile_y_next)) {
        movement_term_limit = actor_slot_next * 0x7d8;
        world_clear_entity_tile(locals.tile_x, locals.tile_y);
        render_order_remove_object(*(short *)(&g_actors_record_field_ac + movement_term_limit));
        actor_slot_next = entity_descriptor_get((&g_actors_sprite_id)[actor_slot_next * 0x3ec]);
        movement_term_candidate =
            render_order_add_object('\x02', locals.tile_x_next, locals.tile_y_next, actor_slot_next,
                                    (uint32_t)(&g_actors_animation_frame + movement_term_limit));
        *(short *)(&g_actors_record_field_ac + movement_term_limit) =
            (short)movement_term_candidate;
        world_mark_entity_tile(locals.tile_x_next, locals.tile_y_next);
    }
    return 1;
}

/** Read the next route displacement, clamp both signs at the endpoint, and preserve collision checks. */
static uint32_t player_update_move_target(uint32_t actor_slot, uint16_t *target_x_out,
                                          uint16_t *target_y_out)
{
    uint8_t *record = (uint8_t *)&g_actors_id + (actor_slot & 0xffff) * sizeof(ActorRecord);
    ActorRecord *actor = (ActorRecord *)record;
    unsigned index = record[0x7ac];
    if (index >= record[0x7ad] || *(int16_t *)(record + 0x7b0 + index * 4) == -1) return 2;
    const int16_t *target = (const int16_t *)(record + 0x7b4 + index * 4);
    int dx = target[0] - (int16_t)actor->world_x, dy = target[1] - (int16_t)actor->world_y;
    *target_x_out = (uint16_t)(dx < -8 ? -8 : dx > 8 ? 8 : dx);
    *target_y_out = (uint16_t)(dy < -4 ? -4 : dy > 4 ? 4 : dy);
    uint16_t source_column, source_row, next_column, next_row;
    map_world_to_tile(actor->world_x, actor->world_y, &source_column, &source_row);
    map_world_to_tile(actor->world_x + (int16_t)*target_x_out,
        actor->world_y + (int16_t)*target_y_out, &next_column, &next_row);
    if (next_column != source_column || next_row != source_row) {
        if (next_column >= FIELD2(g_map_dimensions_word, 2) || next_row >= g_map_rows) return 0;
        const uint32_t *tiles = (const uint32_t *)(uintptr_t)g_map_tiles;
        if (tiles[next_row * FIELD2(g_map_dimensions_word, 2) + next_column] & 0xa0008000u) return 0;
    }
    return 1;
}

/**
 * 把当前方向键状态转换为原游戏的移动方向。
 */
static uint32_t player_read_movement_keys(void)
{
    uint32_t movement_term;
    uint32_t movement_term_next;
    uint8_t movement_flag;
    int wasd = controls_wasd_available((const uint16_t *)&g_core_session_state_saved);

    movement_term = (*h1_gui->key_is_down)(0x67);
    if (wasd) movement_term |= (*h1_gui->key_is_down)(17); /* W: up */
    movement_term_next = (*h1_gui->key_is_down)(0x69);
    if (wasd) movement_term_next |= (*h1_gui->key_is_down)(30); /* A: left */
    movement_flag = movement_term != 0;
    if (movement_term_next != 0) {
        movement_flag = movement_term != 0 | 2;
    }
    movement_term = (*h1_gui->key_is_down)(0x6c);
    if (wasd) movement_term |= (*h1_gui->key_is_down)(31); /* S: down */
    if (movement_term != 0) {
        movement_flag = movement_flag | 4;
    }
    movement_term = (*h1_gui->key_is_down)(0x6a);
    if (wasd) movement_term |= (*h1_gui->key_is_down)(32); /* D: right */
    if (movement_term != 0) {
        movement_flag = movement_flag | 8;
    }
    movement_term_next = 0xff;
    movement_term = 0xff;
    switch (movement_flag) {
    case 0:
    case 5:
    case 7:
    case 10:
    case 0xb:
        break;
    case 1:
        movement_term = 4;
        break;
    case 2:
        movement_term = 2;
        break;
    case 3:
        movement_term = 3;
        break;
    case 4:
        movement_term = 0;
        break;
    case 6:
        movement_term = 1;
        break;
    case 8:
        movement_term = 6;
        break;
    case 9:
        movement_term = 5;
        break;
    case 0xc:
        movement_term = 7;
        break;
    default:
        goto continue_movement;
    }
    movement_term_next = movement_term;
continue_movement:
    return movement_term_next;
}

/**
 * 按目标位置选取下一步，并检查场景触发条件。
 */
static uint32_t player_follow_move_target(uint8_t actor_slot, short target_column, short target_row,
                                          uint8_t direction)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint8_t padding_before_source_column[4];
            uint16_t source_column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_source_row[6];
            uint16_t source_row;
        };
        struct __attribute__((packed)) {
            uint16_t world_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_y[2];
            uint16_t world_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x[8];
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[10];
            uint16_t tile_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), source_column) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), source_row) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 10, "local record offset");
    uint32_t movement_term;
    uint32_t movement_term_next;

    map_world_to_tile(target_column, target_row, &locals.source_column, &locals.source_row);
    direction_to_tile_delta(actor_slot, &locals.world_x, &locals.world_y);
    locals.world_y = target_row + locals.world_y;
    locals.world_x = target_column + locals.world_x;
    map_world_to_tile(locals.world_x, locals.world_y - 4, &locals.tile_x, locals.tile_y);
    movement_term_next = 1;
    if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
        movement_term_next = world_trigger_tile_script(
            locals.source_column, locals.source_row, locals.tile_x, locals.tile_y[0], 1, direction);
        movement_term_next = movement_term_next & 1;
    }
    map_world_to_tile(locals.world_x, locals.world_y + 4, &locals.tile_x, locals.tile_y);
    if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
        movement_term = world_trigger_tile_script(locals.source_column, locals.source_row,
                                                  locals.tile_x, locals.tile_y[0], 1, direction);
        movement_term_next = movement_term_next & movement_term;
    }
    map_world_to_tile(locals.world_x - 8, locals.world_y, &locals.tile_x, locals.tile_y);
    if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
        movement_term = world_trigger_tile_script(locals.source_column, locals.source_row,
                                                  locals.tile_x, locals.tile_y[0], 1, direction);
        movement_term_next = movement_term_next & movement_term;
    }
    map_world_to_tile(locals.world_x + 8, locals.world_y, &locals.tile_x, locals.tile_y);
    if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
        movement_term = world_trigger_tile_script(locals.source_column, locals.source_row,
                                                  locals.tile_x, locals.tile_y[0], 1, direction);
        movement_term_next = movement_term_next & movement_term;
    }
    if (movement_term_next != 0) {
        return 1;
    }
    if ((actor_slot & 1) == 0) {
        direction_to_pixel_step(actor_slot, &locals.world_x, &locals.world_y, '\x01');
        locals.world_y = target_row + locals.world_y;
        locals.world_x = target_column + locals.world_x;
        map_world_to_tile(locals.world_x, locals.world_y - 4, &locals.tile_x, locals.tile_y);
        movement_term_next = 1;
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term_next =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & 1;
        }
        map_world_to_tile(locals.world_x, locals.world_y + 4, &locals.tile_x, locals.tile_y);
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & movement_term;
        }
        map_world_to_tile(locals.world_x - 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & movement_term;
        }
        map_world_to_tile(locals.world_x + 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & movement_term;
        }
        if (movement_term_next != 0) {
            return 2;
        }
        direction_to_pixel_step(actor_slot, &locals.world_x, &locals.world_y, '\x02');
        locals.world_y = target_row + locals.world_y;
        locals.world_x = target_column + locals.world_x;
        map_world_to_tile(locals.world_x, locals.world_y - 4, &locals.tile_x, locals.tile_y);
        movement_term_next = 1;
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term_next =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & 1;
        }
        map_world_to_tile(locals.world_x, locals.world_y + 4, &locals.tile_x, locals.tile_y);
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & movement_term;
        }
        map_world_to_tile(locals.world_x - 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & movement_term;
        }
        map_world_to_tile(locals.world_x + 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if ((locals.source_column != locals.tile_x) || (locals.source_row != locals.tile_y[0])) {
            movement_term =
                world_trigger_tile_script(locals.source_column, locals.source_row, locals.tile_x,
                                          locals.tile_y[0], 1, direction);
            movement_term_next = movement_term_next & movement_term;
        }
        movement_term = 3;
    } else {
        if (actor_slot == '\x03') {
            movement_term_next =
                map_tile_is_trigger(0, 0, locals.source_column - 1, locals.source_row);
            if (movement_term_next != 0) {
                return 4;
            }
            locals.source_row = locals.source_row - 2;
        } else if (actor_slot == '\x01') {
            movement_term_next =
                map_tile_is_trigger(0, 0, locals.source_column, locals.source_row + 2);
            if (movement_term_next != 0) {
                return 4;
            }
            locals.source_column = locals.source_column - 1;
        } else if (actor_slot == '\x05') {
            movement_term_next =
                map_tile_is_trigger(0, 0, locals.source_column, locals.source_row - 2);
            if (movement_term_next != 0) {
                return 4;
            }
            locals.source_column = locals.source_column + 1;
        } else {
            if (actor_slot != '\a') {
                return 0;
            }
            movement_term_next =
                map_tile_is_trigger(0, 0, locals.source_column + 1, locals.source_row);
            if (movement_term_next != 0) {
                return 4;
            }
            locals.source_row = locals.source_row + 2;
        }
        movement_term_next = map_tile_is_trigger(0, 0, locals.source_column, locals.source_row);
        movement_term = 5;
    }
    if (movement_term_next == 0) {
        return 0;
    }
    return movement_term;
}

/**
 * 检测当前位置的触发区域并运行对应场景脚本。
 */
uint32_t world_trigger_tile_script(short source_column, short source_row, short target_column,
                                   short target_row, int entity_slot, char entity_kind)
{
    uint32_t entry_index;
    int masked_value;
    int masked_value_next;

    masked_value_next =
        (int)target_row * (uint32_t)FIELD2(g_map_dimensions_word, 2) + (int)target_column;
    entry_index = 0;
    if (-1 < masked_value_next) {
        if ((entity_slot != 0) &&
            (entry_index = map_tile_is_trigger((int)source_column, (int)source_row, target_column,
                                               target_row),
             entry_index == 0)) {
            return 0;
        }
        entry_index = 1;
        if (entity_kind == '\x01') {
            masked_value =
                (int)source_row * (uint32_t)FIELD2(g_map_dimensions_word, 2) + (int)source_column;
            if ((((masked_value < 0) || (masked_value = masked_value * 4 + g_map_tiles,
                                         (*(uint16_t *)(masked_value + 2) & 0x1000) == 0)) ||
                 (entry_index = (uint32_t)*(uint8_t *)(masked_value + 2), entry_index == 0)) &&
                ((masked_value_next = masked_value_next * 4 + g_map_tiles,
                  (*(uint16_t *)(masked_value_next + 2) & 0x800) == 0 ||
                      (entry_index = (uint32_t)*(uint8_t *)(masked_value_next + 2),
                       entry_index == 0)))) {
                entry_index = 1;
            } else {
                script_run_scenario_entry(entry_index);
                entry_index = 1;
            }
        }
    }
    return entry_index;
}

/**
 * 设置地图实体占用标志。
 */
uint32_t world_mark_entity_tile(short column, short row)
{
    int movement_term;
    int world_position;
    uint32_t movement_result;

    movement_term = (int)column;
    movement_result = 0;
    world_position = (int)row;
    if ((((-1 < movement_term) && (-1 < world_position)) &&
         (movement_term <= (int)(FIELD2(g_map_dimensions_word, 2) - 1))) &&
        (world_position <= (int)(g_map_rows - 1))) {
        movement_result = 1;
        movement_term =
            (world_position * (uint32_t)FIELD2(g_map_dimensions_word, 2) + movement_term) * 4 +
            g_map_tiles;
        *(uint16_t *)(movement_term + 2) = *(uint16_t *)(movement_term + 2) | 0x2000;
    }
    return movement_result;
}

/**
 * 清除地图实体占用标志。
 */
uint32_t world_clear_entity_tile(short column, short row)
{
    int movement_term;
    int world_position;
    uint32_t movement_result;

    movement_term = (int)column;
    movement_result = 0;
    world_position = (int)row;
    if ((((-1 < movement_term) && (-1 < world_position)) &&
         (movement_term <= (int)(FIELD2(g_map_dimensions_word, 2) - 1))) &&
        (world_position <= (int)(g_map_rows - 1))) {
        movement_result = 1;
        movement_term =
            (world_position * (uint32_t)FIELD2(g_map_dimensions_word, 2) + movement_term) * 4 +
            g_map_tiles;
        *(uint16_t *)(movement_term + 2) = *(uint16_t *)(movement_term + 2) & 0xdfff;
    }
    return movement_result;
}

/**
 * 检查玩家附近可交互实体并执行其脚本。
 */
uint32_t world_interact_nearby(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_column[8];
            short column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[10];
            short saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[12];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[14];
            short saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x_next[4];
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[6];
            uint16_t tile_y_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), column) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 14, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    int movement_term;
    short movement_index;
    int movement_term_next;
    int movement_term_previous;
    int movement_term_candidate;
    uint32_t tile_value;
    uint8_t *tile_value_next;
    uint8_t *tile_value_previous;

    map_world_to_tile((&g_actors_world_x)[(uint32_t)g_active_actor_slot * 0x3ec],
                      (&g_actors_world_y)[(uint32_t)g_active_actor_slot * 0x3ec], &locals.tile_x,
                      &locals.tile_y);
    world_find_entity_at_tile((int *)&locals.column,
                              (&g_actors_animation_frame)[(uint32_t)g_active_actor_slot * 0x7d8],
                              locals.tile_y);
    locals.tile_x = locals.tile_x + locals.column;
    movement_term_candidate = (int)(short)locals.tile_x;
    locals.tile_y = locals.tile_y + locals.saved_value;
    if (-1 < movement_term_candidate) {
        movement_term_next = (int)(short)locals.tile_y;
        if (movement_term_next < 0) {
            return 0;
        }
        tile_value = (uint32_t)FIELD2(g_map_dimensions_word, 2);
        if ((int)(tile_value - 1) < movement_term_candidate) {
            return 0;
        }
        if ((int)(g_map_rows - 1) < movement_term_next) {
            return 0;
        }
        movement_term_candidate = movement_term_next * tile_value + movement_term_candidate;
        if ((*(uint16_t *)(movement_term_candidate * 4 + g_map_tiles + 2) & 0x2000) == 0) {
            movement_term_next = movement_term_candidate + locals.saved_value_next;
            if (movement_term_next < 1) {
                return 0;
            }
            movement_term = tile_value * g_map_rows;
            if (movement_term <= movement_term_next) {
                return 0;
            }
            movement_term_previous = movement_term_candidate + locals.saved_value_previous;
            movement_term_candidate = -1;
            if ((*(uint16_t *)(movement_term_next * 4 + g_map_tiles + 2) & 0x2000) != 0) {
                movement_term_candidate = movement_term_next;
            }
            if (((0 < movement_term_previous) && (movement_term_previous < movement_term)) &&
                ((*(uint16_t *)(movement_term_previous * 4 + g_map_tiles + 2) & 0x2000) != 0)) {
                movement_term_candidate = movement_term_previous;
            }
        }
        movement_index = 0;
        if (-1 < movement_term_candidate) {
            tile_value_next = &g_npcs_record_field_2;
            tile_value_previous = tile_value_next;
            do {
                if (((*(short *)(tile_value_next + -2) != 0) &&
                     (map_world_to_tile(*(short *)(tile_value_next + 0x18),
                                        *(short *)(tile_value_next + 0x1a), &locals.tile_x_next,
                                        &locals.tile_y_next),
                      movement_term_candidate ==
                          (int)(short)locals.tile_y_next *
                                  (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                              (int)(short)locals.tile_x_next)) &&
                    (*(short *)tile_value_next != 0)) {
                    script_run_scenario_entry((uint32_t)*tile_value_previous);
                    return 1;
                }
                movement_index = movement_index + 1;
                tile_value_next = tile_value_next + 0x5c;
                tile_value_previous = tile_value_previous + 0x5c;
            } while (movement_index < 0x14);
        }
    }
    return 0;
}

/**
 * 优先执行地图热区正文。旧传送热区未定义时，只转交覆盖该格的传送台。
 * 普通 NPC、已有剧情热区和其他空区域均不改写，不依赖特定地图或入口编号。
 */
static uint32_t world_interact_scripted_tile(int cell_address)
{
    unsigned entry = *(uint8_t *)(cell_address + 2);
    if (script_scenario_entry_is_defined(entry))
        return script_run_scenario_entry(entry);

    unsigned columns = FIELD2(g_map_dimensions_word, 2);
    if (!columns)
        return 0;
    unsigned cell = (cell_address - g_map_tiles) / 4;
    short world_x, world_y;
    map_tile_to_world(cell % columns, cell / columns, &world_x, &world_y);
    for (unsigned slot = 0; slot < 20; ++slot) {
        const uint8_t *npc = (const uint8_t *)&g_npcs_id + slot * 0x5c;
        unsigned id = *(const uint16_t *)npc, descriptor = *(const uint16_t *)(npc + 0x1e);
        if (!id || (id != 1126 && id != 8343 && descriptor != 1126 && descriptor != 8343))
            continue;
        unsigned npc_entry = *(const uint16_t *)(npc + 2);
        if (!script_scenario_entry_is_defined(npc_entry))
            continue;
        int x = *(const int16_t *)(npc + 0x1a), y = *(const int16_t *)(npc + 0x1c);
        int half_width = *(const uint16_t *)(npc + 0x28) / 2;
        int height = *(const uint16_t *)(npc + 0x2a);
        if ((int16_t)world_x > x - half_width && (int16_t)world_x < x + half_width &&
            (int16_t)world_y > y - height + 20 && (int16_t)world_y < y + 20)
            return script_run_scenario_entry(npc_entry);
    }
    return 0;
}

/**
 * 对选定位置或实体执行场景交互。
 */
uint32_t world_interact_target(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_column[8];
            short column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[10];
            short saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[12];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[14];
            short saved_value_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), column) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 14, "local record offset");
    uint16_t movement_term;
    int movement_term_next;
    int movement_term_previous;
    uint32_t tile_value;
    uint32_t tile_value_next;

    map_world_to_tile((&g_actors_world_x)[(uint32_t)g_active_actor_slot * 0x3ec],
                      (&g_actors_world_y)[(uint32_t)g_active_actor_slot * 0x3ec], &locals.tile_x,
                      locals.tile_y);
    world_find_entity_at_tile((int *)&locals.column,
                              (&g_actors_animation_frame)[(uint32_t)g_active_actor_slot * 0x7d8],
                              locals.tile_y[0]);
    locals.tile_x = locals.tile_x + locals.column;
    locals.tile_y[0] = locals.tile_y[0] + locals.saved_value;
    movement_term_previous = (int)(short)locals.tile_x;
    if (movement_term_previous < 0) {
        return 0;
    }
    movement_term_next = (int)(short)locals.tile_y[0];
    if (movement_term_next < 0) {
        return 0;
    }
    tile_value = (uint32_t)FIELD2(g_map_dimensions_word, 2);
    if ((int)(tile_value - 1) < movement_term_previous) {
        return 0;
    }
    tile_value_next = (uint32_t)g_map_rows;
    if ((int)(tile_value_next - 1) < movement_term_next) {
        return 0;
    }
    movement_term_previous = movement_term_next * tile_value + movement_term_previous;
    movement_term_next = movement_term_previous * 4 + g_map_tiles;
    if (((*(uint16_t *)(movement_term_next + 2) & 0x2000) == 0) &&
        ((*(uint16_t *)(movement_term_next + 2) & 0x400) != 0)) {
    continue_movement:
        return world_interact_scripted_tile(movement_term_next);
    }
    movement_term_next = movement_term_previous + locals.saved_value_next;
    if ((0 < movement_term_next) && (movement_term_next < (int)(tile_value * tile_value_next))) {
        movement_term_next = movement_term_next * 4 + g_map_tiles;
        if (((*(uint16_t *)(movement_term_next + 2) & 0x2000) == 0) &&
            ((*(uint16_t *)(movement_term_next + 2) & 0x400) != 0))
            goto continue_movement;
    }
    movement_term_previous = movement_term_previous + locals.saved_value_previous;
    if (0 < movement_term_previous) {
        if ((int)(tile_value * tile_value_next) <= movement_term_previous) {
            return 0;
        }
        movement_term_previous = movement_term_previous * 4 + g_map_tiles;
        movement_term = *(uint16_t *)(movement_term_previous + 2);
        if ((movement_term & 0x2000) != 0) {
            return 0;
        }
        if ((movement_term & 0x400) != 0) {
            movement_term_next = movement_term_previous;
            goto continue_movement;
        }
    }
    return 0;
}

/**
 * 检查瓦片是否携带场景触发标志。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t map_tile_is_trigger(uint32_t reserved, uint32_t reserved_2, short column, short row)
{
    short *movement_term;
    uint32_t movement_result;
    int world_position;
    int world_position_next;

    world_position = (int)column;
    movement_result = 0;
    world_position_next = (int)row;
    if ((((-1 < world_position) && (-1 < world_position_next)) &&
         (world_position <= (int)(FIELD2(g_map_dimensions_word, 2) - 1))) &&
        (world_position_next <= (int)(g_map_rows - 1))) {
        movement_term =
            (short *)((world_position_next * (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                       world_position) *
                          4 +
                      g_map_tiles);
        movement_result = 1;
        if (((*movement_term < 0) || (movement_term[1] < 0)) ||
            ((movement_term[1] & 0x6000U) != 0)) {
            movement_result = 0;
        }
    }
    return movement_result;
}

/**
 * 按瓦片坐标查找角色、敌人或场景物件。
 */
int *world_find_entity_at_tile(int *column, uint8_t row, short entity_kind)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[24];
        struct __attribute__((packed)) {
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[4];
            uint32_t saved_value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 4, "local record offset");
    short movement_term;
    uint16_t world_position;
    uint16_t world_position_next;
    uint16_t world_position_previous;
    uint32_t tile_value;

    tile_value = (uint32_t)entity_kind;
    locals.saved_value = 0;
    locals.saved_value_next = 0;
    switch (row) {
    case '\0':
        FIELD2(locals.saved_value_next, 0) = -FIELD2(g_map_dimensions_word, 2);
        locals.saved_value = 0x20000;
        if ((tile_value & 1) == 0) {
            movement_term = 1 - FIELD2(g_map_dimensions_word, 2);
        } else {
            movement_term = (uint16_t)locals.saved_value_next - 1;
        }
        break;
    case '\x01':
        world_position_previous = 1;
        goto continue_movement_next;
    case '\x02':
        locals.saved_value = 0xffff;
        if ((tile_value & 1) == 0) {
            world_position_next = 1 - FIELD2(g_map_dimensions_word, 2);
            world_position_previous = FIELD2(g_map_dimensions_word, 2) + 1;
        } else {
        continue_movement:
            world_position_next = -FIELD2(g_map_dimensions_word, 2);
            world_position_previous = FIELD2(g_map_dimensions_word, 2);
        }
        goto continue_movement_candidate;
    case '\x03':
        world_position_previous = 0xffff;
    continue_movement_next:
        locals.saved_value = (uint32_t)world_position_previous << 0x10;
        if ((tile_value + (int)(short)world_position_previous & 1) == 0) {
            world_position = 0xffff;
        continue_movement_previous:
            locals.saved_value = CONCAT22(FIELD2(locals.saved_value, 2), world_position);
        }
        goto continue_movement_part;
    case '\x04':
        locals.saved_value = -0x20000;
        FIELD2(locals.saved_value_next, 0) = FIELD2(g_map_dimensions_word, 2);
        movement_term = FIELD2(g_map_dimensions_word, 2) + 1;
        if ((tile_value & 1) != 0) {
            movement_term = FIELD2(g_map_dimensions_word, 2) - 1;
        }
        break;
    case '\x05':
        world_position_previous = 0xffff;
        goto continue_movement_limit;
    case '\x06':
        locals.saved_value = 1;
        if ((tile_value & 1) == 0)
            goto continue_movement;
        world_position_next = ~FIELD2(g_map_dimensions_word, 2);
        world_position_previous = FIELD2(g_map_dimensions_word, 2) - 1;
    continue_movement_candidate:
        locals.saved_value_next = CONCAT22(world_position_previous, world_position_next);
        goto continue_movement_part;
    case '\a':
        world_position_previous = 1;
    continue_movement_limit:
        locals.saved_value = (uint32_t)world_position_previous << 0x10;
        if ((tile_value + (int)(short)world_position_previous & 1) == 0)
            goto continue_movement_part;
        world_position = 1;
        goto continue_movement_previous;
    default:
        goto continue_movement_part;
    }
    locals.saved_value_next = CONCAT22(movement_term, (uint16_t)locals.saved_value_next);
continue_movement_part:
    *column = locals.saved_value;
    column[1] = locals.saved_value_next;
    return column;
}

/**
 * 读取方向输入，推进移动并同步攻击状态。
 */
uint32_t player_update_movement(void)
{
    uint32_t movement_mode;
    uint32_t tile_value;
    int movement_term;

    movement_term = (uint32_t)g_active_actor_slot * 0x7d8;
    if (((&g_actors_record_field_aa)[movement_term] & 0x10) != 0) {
        if ('\0' < (char)(&g_actors_record_field_ab)[movement_term]) {
            (&g_actors_record_field_ab)[movement_term] =
                (&g_actors_record_field_ab)[movement_term] + -1;
            return 0;
        }
        (&g_actors_record_field_ab)[movement_term] = 10;
        (&g_actors_record_field_aa)[movement_term] = 1;
        (&g_actors_record_field_89)[movement_term] = 0;
    }
    movement_mode = player_read_movement_keys();
    movement_mode = player_move_step(0, (char)movement_mode);
    if ((&g_actors_selected_skill)[(uint32_t)g_active_actor_slot * 0x7d8] != '\0') {
        tile_value = player_update_combat((uint32_t)g_active_actor_slot);
        movement_mode = movement_mode | tile_value;
    }
    return movement_mode;
}
