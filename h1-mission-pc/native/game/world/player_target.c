/** @file player_target.c
 * world/player_target：按职责组织的原生 C 实现。
 */
#include "game/world/player_target.h"
#include "compat/data_layout.h"
#include "game/combat/player.h"
#include "runtime/float32.h"
#include "runtime/float64.h"
#include "runtime/math_functions.h"
#include "runtime/strings.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/movement.h"
#include "game/world/pathfinding.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"
#include "platform/map_view.h"

static int world_pick_entity(short world_x, short world_y);
static uint32_t player_move_to_selected_point(void);
static uint32_t player_move_to_blocked_point(void);
static uint32_t player_approach_selected_entity(char target_kind);
static uint32_t player_set_world_position(uint32_t actor_slot, char action, short x, short y);
static uint32_t player_steer_to_target(short source_x, short source_y, uint16_t target_x,
                                       uint16_t target_y);

/**
 * 将触屏位置解析为移动、角色或敌人目标。
 * 修改状态：g_world_player_target_state, g_actors_record_field_94, g_actors_record_field_96,
 * g_actors_record_field_98。
 */
uint32_t player_select_pointer_target(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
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
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 2, "local record offset");
    uint32_t tile_value;
    int masked_value;
    short *player_target_term;

    int target_x = g_camera_x + map_view_input_x(&g_sdl_runtime, g_core_session_state_previous);
    int target_y = g_camera_y + map_view_input_y(&g_sdl_runtime, g_core_session_state);
    if (target_x < 0 || target_x > 32767 || target_y < 0 || target_y > 32767)
        return 0;
    map_world_to_tile(target_x, target_y, &locals.tile_x_next, &locals.tile_y_next);
    if ((short)locals.tile_x_next < 0 || locals.tile_x_next >= FIELD2(g_map_dimensions_word, 2) ||
        (short)locals.tile_y_next < 0 || locals.tile_y_next >= g_map_rows)
        return 0;
    if (g_sdl_runtime.trace_log)
        fprintf(g_sdl_runtime.trace_log, "MAP_PICK screen=%u,%u world=%d,%d tile=%u,%u\n",
            g_core_session_state_previous, g_core_session_state, target_x, target_y,
            locals.tile_x_next, locals.tile_y_next);
    g_actors_record_field_98 = target_x;
    g_actors_health_regen_amount = target_y;
    g_actors_record_field_96 = g_actors_world_y;
    g_world_player_target_state = 1;
    g_actors_record_field_94 = g_actors_world_x;
    map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x, &locals.tile_y);
    if ((locals.tile_x == locals.tile_x_next) && (locals.tile_y == locals.tile_y_next)) {
        return 0;
    }
    tile_value = world_pick_entity(g_actors_record_field_98, g_actors_health_regen_amount);
    if ((tile_value & 0x10000) == 0) {
        if ((tile_value & 0x20000) == 0) {
            player_target_term = (short *)(((int)(short)locals.tile_y_next *
                                                (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                                            (int)(short)locals.tile_x_next) *
                                               4 +
                                           g_map_tiles);
            if (((-1 < *player_target_term) && (-1 < player_target_term[1])) &&
                ((player_target_term[1] & 0x4000U) == 0)) {
                g_actors_spirit_regen_amount = 1;
                g_actors_spirit_regen_period = 1;
                g_actors_record_field_a0 = 1;
                return 1;
            }
            g_actors_spirit_regen_amount = 4;
            g_actors_spirit_regen_period = 4;
            g_actors_record_field_a0 = 1;
            return 1;
        }
        g_actors_health_regen_amount = (&g_enemies_world_y)[(tile_value & 0xffff) * 0xd4];
        g_actors_record_field_98 = (&g_enemies_world_x)[(tile_value & 0xffff) * 0xd4];
        g_actors_spirit_regen_amount = 3;
    } else {
        masked_value = (tile_value & 0xffff) * 0x5c;
        g_actors_health_regen_amount = *(short *)(&g_npcs_world_y + masked_value);
        g_actors_record_field_98 = *(short *)(&g_npcs_world_x + masked_value);
        g_actors_spirit_regen_amount = 2;
    }
    g_actors_record_field_a0 = 1;
    g_actors_skill_regen_amount = (short)tile_value;
    g_actors_spirit_regen_period = 1;
    return 1;
}

/**
 * 按场景坐标命中检测角色和敌人，并编码返回类型。
 */
static int world_pick_entity(short world_x, short world_y)
{
    int shifted_value;
    uint32_t player_target_index;
    int world_position;
    int world_position_next;

    world_position = (int)world_x;
    world_position_next = (int)world_y;
    player_target_index = 0;
    shifted_value = 0;
    do {
        shifted_value = shifted_value * 0x10 + player_target_index * 0x15;
        if ((&g_enemies_id)[shifted_value * 4] != 0) {
            if (((((int)(((uint16_t)(&g_enemies_world_x)[shifted_value * 4] - 0x14) * 0x10000) >>
                   0x10 < world_position) &&
                  ((int)(((uint16_t)(&g_enemies_world_y)[shifted_value * 4] - 0x32) * 0x10000) >>
                   0x10 < world_position_next)) &&
                 (world_position <
                  (int)(((uint16_t)(&g_enemies_world_x)[shifted_value * 4] + 0x14) * 0x10000) >>
                  0x10)) &&
                (world_position_next <
                 (int)(((uint16_t)(&g_enemies_world_y)[shifted_value * 4] + 0x14) * 0x10000) >>
                 0x10)) {
                return player_target_index + 0x20000;
            }
        }
        player_target_index = player_target_index + 1 & 0xffff;
        shifted_value = player_target_index << 1;
        if (0x31 < player_target_index) {
            player_target_index = 0;
            do {
                shifted_value = player_target_index * 0x5c;
                if ((&g_npcs_id)[player_target_index * 0x2e] != 0) {
                    if ((((int)(((uint32_t)*(uint16_t *)(&g_npcs_world_x + shifted_value) -
                                 (uint32_t)(*(uint16_t *)(&g_npcs_record_field_28 +
                                                          shifted_value) >>
                                            1)) *
                                0x10000) >>
                          0x10 < world_position) &&
                         ((int)((((uint32_t)*(uint16_t *)(&g_npcs_world_y + shifted_value) -
                                  (uint32_t)*(uint16_t *)(&g_npcs_record_field_2a +
                                                          shifted_value)) +
                                 0x14) *
                                0x10000) >>
                          0x10 < world_position_next)) &&
                        ((world_position <
                              (int)(((uint32_t)*(uint16_t *)(&g_npcs_world_x + shifted_value) +
                                     (uint32_t)(*(uint16_t *)(&g_npcs_record_field_28 +
                                                              shifted_value) >>
                                                1)) *
                                    0x10000) >>
                              0x10 &&
                          (world_position_next <
                           (int)((*(uint16_t *)(&g_npcs_world_y + shifted_value) + 0x14) *
                                 0x10000) >>
                           0x10)))) {
                        return player_target_index + 0x10000;
                    }
                }
                player_target_index = player_target_index + 1 & 0xffff;
                if (0x13 < player_target_index) {
                    return 0;
                }
            } while (true);
        }
    } while (true);
}

/**
 * 按当前目标类型推进移动或交互动作。
 * 修改状态：g_actors_record_field_89, g_actors_record_field_aa, g_actors_record_field_ab。
 */
uint32_t player_update_selected_target(void)
{
    char target_kind;

    if ((g_actors_record_field_aa & 0x10) != 0) {
        if ('\0' < g_actors_record_field_ab) {
            g_actors_record_field_ab = g_actors_record_field_ab + -1;
            return 0;
        }
        g_actors_record_field_ab = '\n';
        g_actors_record_field_aa = 1;
        g_actors_record_field_89 = 0;
    }
    if (g_actors_spirit_regen_amount == 2) {
        target_kind = '\x03';
    } else {
        if (g_actors_spirit_regen_amount < 3) {
            if (g_actors_spirit_regen_amount == 1) {
                player_move_to_selected_point();
            }
            goto continue_player_target;
        }
        if (g_actors_spirit_regen_amount != 3) {
            if (g_actors_spirit_regen_amount == 4) {
                player_move_to_blocked_point();
            }
            goto continue_player_target;
        }
        target_kind = '\x02';
    }
    player_approach_selected_entity(target_kind);
continue_player_target:
    if (g_actors_selected_skill != '\0') {
        player_update_combat(0);
    }
    return 1;
}

/**
 * 向用户选择的场景坐标移动。
 * 修改状态：k_world_player_target_data_previous, g_world_player_target_state,
 * g_world_player_target_state_next, g_world_player_target_state_previous。
 */
static uint32_t player_move_to_selected_point(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_x[8];
            short signed_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_y[10];
            short signed_y[3];
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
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
    _Static_assert(offsetof(__typeof__(locals), signed_x) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), signed_y) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    short delta_x;
    uint32_t denominator_word;
    uint32_t right_word;
    uint32_t right_word_next;
    short *player_target_term;
    uint32_t numerator_word;
    int delta_y;
    int player_target_term_next;
    uint64_t value_low;

    if (g_world_player_target_state != 0) {
        k_world_player_target_data_previous = 1;
        g_world_player_target_state = 0;
        g_actors_record_field_7ab = '\0';
        map_world_to_tile(g_actors_record_field_98, g_actors_health_regen_amount,
                          (uint16_t *)&g_world_player_target_state_scaled,
                          (uint16_t *)&g_world_player_target_state_converted);
        numerator_word =
            player_steer_to_target(g_actors_record_field_94, g_actors_record_field_96,
                                   g_actors_record_field_98, g_actors_health_regen_amount);
        if (numerator_word == 0) {
            g_world_player_target_state_remaining = 1;
        } else {
            g_world_player_target_state_remaining = 0;
        }
    }
    if (g_world_player_target_state_remaining == 0) {
        delta_x = g_world_player_target_state_part;
        if (k_world_player_target_data_previous != 0) {
            g_world_player_target_state_remaining = 0;
            k_world_player_target_data_previous = 0;
            g_world_player_target_state_previous =
                angle_between_points(g_actors_record_field_94, g_actors_record_field_96,
                                     g_actors_record_field_98, g_actors_health_regen_amount);
            numerator_word = angle_to_facing(g_world_player_target_state_previous, '\x01');
            g_world_player_target_state_part = g_actors_record_field_98 - g_actors_record_field_94;
            g_world_player_target_state_candidate = (char)numerator_word;
            g_world_player_target_state_saved =
                g_actors_record_field_96 - g_actors_health_regen_amount;
            numerator_word = angle_to_facing(g_world_player_target_state_previous, '\x02');
            delta_x = g_world_player_target_state_part;
            denominator_word = (uint32_t)g_world_player_target_state_part;
            g_world_player_target_state_limit = (uint8_t)numerator_word;
            if (denominator_word != 0) {
                numerator_word = soft_i32_to_f32((int)g_world_player_target_state_saved);
                denominator_word = soft_i32_to_f32(denominator_word);
                g_world_player_target_state_next =
                    soft_f32_divide(numerator_word, denominator_word);
            }
        }
        delta_y = (uint32_t)g_actors_record_field_a0 * 4;
        player_target_term_next = (uint32_t)g_actors_record_field_a0 * 8;
        if (delta_x == 0) {
            delta_x = 0;
        } else {
            numerator_word = soft_i32_to_f32(player_target_term_next * delta_y);
            denominator_word = soft_i32_to_f32(delta_y * delta_y);
            right_word = soft_i32_to_f32(player_target_term_next * player_target_term_next);
            right_word_next = soft_f32_multiply(g_world_player_target_state_next,
                                                g_world_player_target_state_next);
            right_word = soft_f32_multiply(right_word, right_word_next);
            denominator_word = soft_f32_add(denominator_word, right_word);
            value_low = soft_f32_to_f64(denominator_word);
            value_low = math_sqrt_words((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            denominator_word = soft_f64_to_f32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            right_word = soft_f32_divide(numerator_word, denominator_word);
            value_low = soft_f32_to_f64(right_word);
            denominator_word = k_world_player_target_data_next;
            numerator_word = k_world_player_target_data;
            value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                     k_world_player_target_data, k_world_player_target_data_next);
            right_word_next = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            delta_y = integer_absolute((int)(short)right_word_next);
            delta_x = (short)delta_y;
            right_word = soft_f32_multiply(g_world_player_target_state_next, right_word);
            value_low = soft_f32_to_f64(right_word);
            value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                     numerator_word, denominator_word);
            numerator_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            delta_y = integer_absolute((int)(short)numerator_word);
            delta_y = (int)(short)delta_y;
        }
        direction_apply_signs(g_world_player_target_state_limit, delta_x, (short)delta_y,
                              &locals.signed_x, locals.signed_y);
        locals.signed_x = locals.signed_x + g_actors_record_field_94;
        locals.signed_y[0] = locals.signed_y[0] + g_actors_record_field_96;
        map_world_to_tile(locals.signed_x, locals.signed_y[0], &locals.tile_x, &locals.tile_y);
        map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x_next,
                          &locals.tile_y_next);
        if ((((int)(short)locals.tile_x_next != (int)(short)locals.tile_x) ||
             ((int)(short)locals.tile_y_next != (int)(short)locals.tile_y)) &&
            ((player_target_term = (short *)(((int)(short)locals.tile_x +
                                              (int)(short)locals.tile_y *
                                                  (uint32_t)FIELD2(g_map_dimensions_word, 2)) *
                                                 4 +
                                             g_map_tiles),
              *player_target_term < 0 ||
                  ((player_target_term[1] < 0 || ((player_target_term[1] & 0x6000U) != 0)))))) {
            g_world_player_target_state_remaining = 1;
        }
        if (g_world_player_target_state_remaining == 0) {
            player_set_world_position(0, g_world_player_target_state_candidate, locals.signed_x,
                                      locals.signed_y[0]);
            numerator_word = direction_target_reached(
                &g_world_player_target_state_previous, (short *)&g_actors_record_field_98,
                (short *)&g_actors_health_regen_amount, &locals.signed_x, locals.signed_y);
            if (numerator_word != 0) {
                k_world_player_target_data_previous = 1;
                g_world_player_target_state_next = 0;
                g_world_player_target_state_remaining = 0;
                g_actors_spirit_regen_amount = 0;
                g_actors_record_field_a0 = 1;
                g_actors_record_field_7ab = 0;
                return 1;
            }
            return 1;
        }
    }
    if (g_actors_record_field_7ab == '\0') {
        map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x_next,
                          &locals.tile_y_next);
        numerator_word =
            path_find(locals.tile_x_next, locals.tile_y_next, g_world_player_target_state_scaled,
                      g_world_player_target_state_converted, 0x83cc6dd0, 0x83cc6dcd, '\n');
        if (numerator_word == 0) {
            k_world_player_target_data_previous = 1;
            g_world_player_target_state_next = 0;
            g_world_player_target_state_remaining = 0;
            g_actors_spirit_regen_amount = 0;
            g_actors_record_field_a0 = 1;
            return 1;
        }
        g_actors_record_field_7ab = '\x01';
        g_actors_record_field_7ac = 0;
    }
    numerator_word = (uint32_t)g_actors_record_field_7ac;
    delta_y = numerator_word * 4;
    if (((&g_actors_record_field_7b4)[numerator_word * 2] != -1) &&
        (numerator_word < g_actors_record_field_7ad)) {
        numerator_word =
            direction_between_world_points(*(short *)(&g_actors_record_field_7b0 + delta_y),
                                           *(short *)(&g_actors_record_field_7b2 + delta_y),
                                           (&g_actors_record_field_7b4)[numerator_word * 2],
                                           *(short *)(&g_actors_record_field_7b6 + delta_y));
        g_world_player_target_state_candidate = (char)numerator_word;
    }
    numerator_word = player_move_step(0, g_world_player_target_state_candidate);
    if (numerator_word == 0xff) {
        g_actors_spirit_regen_amount = 0;
        g_world_player_target_state_next = 0;
    } else {
        numerator_word =
            player_steer_to_target(g_actors_world_x, g_actors_world_y, g_actors_record_field_98,
                                   g_actors_health_regen_amount);
        if (numerator_word == 0) {
            return 1;
        }
        g_actors_record_field_94 = g_actors_world_x;
        g_actors_record_field_96 = g_actors_world_y;
    }
    g_actors_record_field_7ab = 0;
    g_actors_record_field_a0 = 1;
    g_world_player_target_state_remaining = 0;
    k_world_player_target_data_previous = 1;
    return 1;
}

/**
 * 处理目标不可直接到达时的移动和方向。
 * 修改状态：g_world_player_target_state, g_world_player_target_state_2,
 * g_world_player_target_state_3, g_world_player_target_state_4。
 */
static uint32_t player_move_to_blocked_point(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_x[8];
            short signed_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_y[10];
            short signed_y[3];
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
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
    _Static_assert(offsetof(__typeof__(locals), signed_x) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), signed_y) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    short delta_x;
    uint32_t numerator_word;
    uint32_t denominator_word;
    uint32_t right_word;
    uint32_t right_word_next;
    short *player_target_term;
    int delta_y;
    int player_target_term_next;
    uint64_t value_low;

    delta_x = g_world_player_target_state_5;
    if (g_world_player_target_state != 0) {
        g_world_player_target_state = 0;
        g_world_player_target_state_3 =
            angle_between_points(g_actors_record_field_94, g_actors_record_field_96,
                                 g_actors_record_field_98, g_actors_health_regen_amount);
        numerator_word = angle_to_facing(g_world_player_target_state_3, '\x01');
        g_world_player_target_state_5 = g_actors_record_field_98 - g_actors_record_field_94;
        g_world_player_target_state_4 = (char)numerator_word;
        g_world_player_target_state_6 = g_actors_record_field_96 - g_actors_health_regen_amount;
        numerator_word = angle_to_facing(g_world_player_target_state_3, '\x02');
        delta_x = g_world_player_target_state_5;
        denominator_word = (uint32_t)g_world_player_target_state_5;
        g_world_player_target_state_7 = (uint8_t)numerator_word;
        if (denominator_word != 0) {
            numerator_word = soft_i32_to_f32((int)g_world_player_target_state_6);
            denominator_word = soft_i32_to_f32(denominator_word);
            g_world_player_target_state_2 = soft_f32_divide(numerator_word, denominator_word);
        }
    }
    delta_y = (uint32_t)g_actors_record_field_a0 * 4;
    player_target_term_next = (uint32_t)g_actors_record_field_a0 * 8;
    if (delta_x == 0) {
        delta_x = 0;
    } else {
        numerator_word = soft_i32_to_f32(player_target_term_next * delta_y);
        denominator_word = soft_i32_to_f32(delta_y * delta_y);
        right_word = soft_i32_to_f32(player_target_term_next * player_target_term_next);
        right_word_next =
            soft_f32_multiply(g_world_player_target_state_2, g_world_player_target_state_2);
        right_word = soft_f32_multiply(right_word, right_word_next);
        denominator_word = soft_f32_add(denominator_word, right_word);
        value_low = soft_f32_to_f64(denominator_word);
        value_low = math_sqrt_words((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
        denominator_word = soft_f64_to_f32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
        right_word = soft_f32_divide(numerator_word, denominator_word);
        value_low = soft_f32_to_f64(right_word);
        denominator_word = k_world_player_target_data_next;
        numerator_word = k_world_player_target_data;
        value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                 k_world_player_target_data, k_world_player_target_data_next);
        right_word_next = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
        delta_y = integer_absolute((int)(short)right_word_next);
        delta_x = (short)delta_y;
        right_word = soft_f32_multiply(g_world_player_target_state_2, right_word);
        value_low = soft_f32_to_f64(right_word);
        value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20), numerator_word,
                                 denominator_word);
        numerator_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
        delta_y = integer_absolute((int)(short)numerator_word);
        delta_y = (int)(short)delta_y;
    }
    direction_apply_signs(g_world_player_target_state_7, delta_x, (short)delta_y, &locals.signed_x,
                          locals.signed_y);
    locals.signed_x = locals.signed_x + g_actors_record_field_94;
    locals.signed_y[0] = locals.signed_y[0] + g_actors_record_field_96;
    map_world_to_tile(locals.signed_x, locals.signed_y[0], &locals.tile_x, &locals.tile_y);
    map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x_next, &locals.tile_y_next);
    if ((((int)(short)locals.tile_x_next == (int)(short)locals.tile_x) &&
         ((int)(short)locals.tile_y_next == (int)(short)locals.tile_y)) ||
        ((player_target_term =
              (short *)(((int)(short)locals.tile_x +
                         (int)(short)locals.tile_y * (uint32_t)FIELD2(g_map_dimensions_word, 2)) *
                            4 +
                        g_map_tiles),
          -1 < *player_target_term &&
              ((-1 < player_target_term[1] && ((player_target_term[1] & 0x6000U) == 0)))))) {
        player_set_world_position(0, g_world_player_target_state_4, locals.signed_x,
                                  locals.signed_y[0]);
        numerator_word = direction_target_reached(
            &g_world_player_target_state_3, &g_actors_record_field_98,
            &g_actors_health_regen_amount, &locals.signed_x, locals.signed_y);
        if (numerator_word != 0) {
            g_actors_record_field_a0 = 1;
            g_actors_spirit_regen_amount = 0;
        }
    } else {
        g_actors_record_field_a0 = 1;
        g_actors_spirit_regen_amount = 0;
    }
    return 1;
}

/**
 * 向选中角色或敌人靠近并触发交互。
 * 修改状态：k_world_player_target_data_candidate, g_world_player_target_state,
 * g_world_player_target_state_8, g_world_player_target_state_9。
 */
static uint32_t player_approach_selected_entity(char target_kind)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x[4];
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[6];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_x[8];
            short signed_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_y[10];
            short signed_y[3];
        };
        struct __attribute__((packed)) {
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[2];
            uint16_t tile_y_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[20];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[16];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[24];
            uint32_t saved_value_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), signed_x) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), signed_y) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 24, "local record offset");
    short delta_x;
    H1GuiApi_event_post_Fn *tile_value;
    uint32_t denominator_word;
    uint32_t right_word;
    uint32_t right_word_next;
    short *player_target_term;
    uint32_t numerator_word;
    int delta_y;
    int player_target_term_next;
    uint64_t value_low;

    if (target_kind == '\x03') {
        map_world_to_tile(
            *(short *)(&g_npcs_world_x + (uint32_t)g_actors_skill_regen_amount * 0x5c),
            *(short *)(&g_npcs_world_y + (uint32_t)g_actors_skill_regen_amount * 0x5c),
            &locals.tile_x, &locals.tile_y);
        map_world_to_tile(g_actors_record_field_98, g_actors_health_regen_amount,
                          &g_world_player_target_state_14, &g_world_player_target_state_15);
        if ((locals.tile_x != g_world_player_target_state_14) ||
            (locals.tile_y != g_world_player_target_state_15)) {
            g_actors_health_regen_amount =
                *(uint16_t *)(&g_npcs_world_y + (uint32_t)g_actors_skill_regen_amount * 0x5c);
            g_actors_record_field_98 =
                *(uint16_t *)(&g_npcs_world_x + (uint32_t)g_actors_skill_regen_amount * 0x5c);
        continue_player_target:
            g_actors_record_field_96 = g_actors_world_y;
            g_actors_record_field_94 = g_actors_world_x;
            g_actors_record_field_a0 = 1;
            g_actors_record_field_7ab = '\0';
        }
    } else if (target_kind == '\x02') {
        numerator_word = (uint32_t)g_actors_skill_regen_amount;
        if (((&g_enemies_id)[numerator_word * 0xd4] == 0) ||
            ((&g_enemies_health)[numerator_word * 0xd4] == 0)) {
            g_actors_record_field_a0 = 1;
            k_world_player_target_data_candidate = 1;
            g_actors_record_field_7ab = '\0';
            g_actors_spirit_regen_amount = 0;
            g_world_player_target_state_8 = 0;
            g_world_player_target_state_16 = 0;
        }
        map_world_to_tile((&g_enemies_world_x)[numerator_word * 0xd4],
                          (&g_enemies_world_y)[numerator_word * 0xd4], &locals.tile_x,
                          &locals.tile_y);
        map_world_to_tile(g_actors_record_field_98, g_actors_health_regen_amount,
                          &g_world_player_target_state_14, &g_world_player_target_state_15);
        if ((locals.tile_x != g_world_player_target_state_14) ||
            (locals.tile_y != g_world_player_target_state_15)) {
            g_actors_health_regen_amount =
                (&g_enemies_world_y)[(uint32_t)g_actors_skill_regen_amount * 0xd4];
            g_actors_record_field_98 =
                (&g_enemies_world_x)[(uint32_t)g_actors_skill_regen_amount * 0xd4];
            goto continue_player_target;
        }
    }
    if (g_world_player_target_state != 0) {
        k_world_player_target_data_candidate = 1;
        g_world_player_target_state = 0;
        g_actors_record_field_7ab = '\0';
        map_world_to_tile(g_actors_record_field_98, g_actors_health_regen_amount,
                          &g_world_player_target_state_14, &g_world_player_target_state_15);
        numerator_word =
            player_steer_to_target(g_actors_record_field_94, g_actors_record_field_96,
                                   g_actors_record_field_98, g_actors_health_regen_amount);
        if (numerator_word == 0) {
            g_world_player_target_state_16 = 1;
        } else {
            g_world_player_target_state_16 = 0;
        }
    }
    if (g_world_player_target_state_16 == 0) {
        delta_x = g_world_player_target_state_12;
        if (k_world_player_target_data_candidate != 0) {
            g_world_player_target_state_16 = 0;
            k_world_player_target_data_candidate = 0;
            g_world_player_target_state_9 =
                angle_between_points(g_actors_record_field_94, g_actors_record_field_96,
                                     g_actors_record_field_98, g_actors_health_regen_amount);
            numerator_word = angle_to_facing(g_world_player_target_state_9, '\x01');
            g_world_player_target_state_12 = g_actors_record_field_98 - g_actors_record_field_94;
            g_world_player_target_state_10 = (char)numerator_word;
            g_world_player_target_state_13 =
                g_actors_record_field_96 - g_actors_health_regen_amount;
            numerator_word = angle_to_facing(g_world_player_target_state_9, '\x02');
            delta_x = g_world_player_target_state_12;
            denominator_word = (uint32_t)g_world_player_target_state_12;
            g_world_player_target_state_11 = (uint8_t)numerator_word;
            if (denominator_word != 0) {
                numerator_word = soft_i32_to_f32((int)g_world_player_target_state_13);
                denominator_word = soft_i32_to_f32(denominator_word);
                g_world_player_target_state_8 = soft_f32_divide(numerator_word, denominator_word);
            }
        }
        delta_y = (uint32_t)g_actors_record_field_a0 * 4;
        player_target_term_next = (uint32_t)g_actors_record_field_a0 * 8;
        if (delta_x == 0) {
            delta_x = 0;
        } else {
            numerator_word = soft_i32_to_f32(player_target_term_next * delta_y);
            denominator_word = soft_i32_to_f32(delta_y * delta_y);
            right_word = soft_i32_to_f32(player_target_term_next * player_target_term_next);
            right_word_next =
                soft_f32_multiply(g_world_player_target_state_8, g_world_player_target_state_8);
            right_word = soft_f32_multiply(right_word, right_word_next);
            denominator_word = soft_f32_add(denominator_word, right_word);
            value_low = soft_f32_to_f64(denominator_word);
            value_low = math_sqrt_words((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            denominator_word = soft_f64_to_f32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            right_word = soft_f32_divide(numerator_word, denominator_word);
            value_low = soft_f32_to_f64(right_word);
            denominator_word = k_world_player_target_data_next;
            numerator_word = k_world_player_target_data;
            value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                     k_world_player_target_data, k_world_player_target_data_next);
            right_word_next = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            delta_y = integer_absolute((int)(short)right_word_next);
            delta_x = (short)delta_y;
            right_word = soft_f32_multiply(g_world_player_target_state_8, right_word);
            value_low = soft_f32_to_f64(right_word);
            value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                     numerator_word, denominator_word);
            numerator_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            delta_y = integer_absolute((int)(short)numerator_word);
            delta_y = (int)(short)delta_y;
        }
        direction_apply_signs(g_world_player_target_state_11, delta_x, (short)delta_y,
                              &locals.signed_x, locals.signed_y);
        locals.signed_x = locals.signed_x + g_actors_record_field_94;
        locals.signed_y[0] = locals.signed_y[0] + g_actors_record_field_96;
        map_world_to_tile(locals.signed_x, locals.signed_y[0], &locals.tile_x_next,
                          &locals.tile_y_next);
        map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x, &locals.tile_y);
        if ((((int)(short)locals.tile_x != (int)(short)locals.tile_x_next) ||
             ((int)(short)locals.tile_y != (int)(short)locals.tile_y_next)) &&
            ((player_target_term = (short *)(((int)(short)locals.tile_x_next +
                                              (int)(short)locals.tile_y_next *
                                                  (uint32_t)FIELD2(g_map_dimensions_word, 2)) *
                                                 4 +
                                             g_map_tiles),
              *player_target_term < 0 ||
                  ((player_target_term[1] < 0 || ((player_target_term[1] & 0x6000U) != 0)))))) {
            g_world_player_target_state_16 = 1;
        }
        if (g_world_player_target_state_16 == 0) {
            player_set_world_position(0, g_world_player_target_state_10, locals.signed_x,
                                      locals.signed_y[0]);
            goto continue_player_target_next;
        }
    }
    if (g_actors_record_field_7ab == '\0') {
        map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x, &locals.tile_y);
        numerator_word = path_find(locals.tile_x, locals.tile_y, g_world_player_target_state_14,
                                   g_world_player_target_state_15, 0x83cc6dd0, 0x83cc6dcd, '\n');
        if (numerator_word == 0) {
            k_world_player_target_data_candidate = 1;
            g_world_player_target_state_8 = 0;
            g_world_player_target_state_16 = 0;
            g_actors_spirit_regen_amount = 0;
            g_actors_record_field_a0 = 1;
            return 1;
        }
        g_actors_record_field_7ab = '\x01';
        g_actors_record_field_7ac = 0;
    }
    numerator_word = (uint32_t)g_actors_record_field_7ac;
    delta_y = numerator_word * 4;
    if (((&g_actors_record_field_7b4)[numerator_word * 2] != -1) &&
        (numerator_word < g_actors_record_field_7ad)) {
        numerator_word =
            direction_between_world_points(*(short *)(&g_actors_record_field_7b0 + delta_y),
                                           *(short *)(&g_actors_record_field_7b2 + delta_y),
                                           (&g_actors_record_field_7b4)[numerator_word * 2],
                                           *(short *)(&g_actors_record_field_7b6 + delta_y));
        g_world_player_target_state_10 = (char)numerator_word;
    }
    numerator_word = player_move_step(0, g_world_player_target_state_10);
    if (numerator_word == 0xff) {
        k_world_player_target_data_candidate = 1;
        g_world_player_target_state_8 = 0;
        g_world_player_target_state_16 = 0;
        g_actors_spirit_regen_amount = 0;
        g_actors_record_field_a0 = 1;
        g_actors_record_field_7ab = 0;
        return 1;
    }
    numerator_word = player_steer_to_target(g_actors_world_x, g_actors_world_y,
                                            g_actors_record_field_98, g_actors_health_regen_amount);
    if (numerator_word != 0) {
        g_actors_record_field_a0 = 1;
        g_actors_record_field_94 = g_actors_world_x;
        k_world_player_target_data_candidate = 1;
        g_actors_record_field_96 = g_actors_world_y;
        g_actors_record_field_7ab = '\0';
        g_world_player_target_state_16 = 0;
    }
continue_player_target_next:
    numerator_word = map_positions_adjacent(g_actors_world_x, g_actors_world_y,
                                            g_actors_record_field_98, g_actors_health_regen_amount);
    if (numerator_word == 0) {
        return 1;
    }
    if (target_kind == '\x03') {
        tile_value = h1_gui->event_post;
        locals.saved_value = 0x1c;
    } else {
        if (target_kind != '\x02') {
            k_world_player_target_data_candidate = 1;
            g_world_player_target_state_8 = 0;
            g_world_player_target_state_16 = 0;
            g_actors_spirit_regen_amount = 0;
            g_actors_record_field_a0 = 1;
            g_actors_record_field_7ab = 0;
            return 1;
        }
        locals.saved_value = (uint32_t)g_core_session_state_remaining;
        tile_value = h1_gui->event_post;
    }
    locals.saved_value_next = 0x10;
    (*tile_value)(0x10, locals.saved_value, locals.saved_value_previous);
    g_actors_record_field_7ab = 0;
    g_actors_record_field_a0 = 1;
    g_actors_spirit_regen_amount = 0;
    g_world_player_target_state_16 = 0;
    g_world_player_target_state_8 = 0;
    k_world_player_target_data_candidate = 1;
    return 1;
}

/**
 * 移动指定玩家到新坐标，更新占用和绘制对象。
 * 修改状态：g_actors_record_field_92。
 */
static uint32_t player_set_world_position(uint32_t actor_slot, char action, short x, short y)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x[4];
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[6];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint16_t column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[2];
            uint16_t row;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 2, "local record offset");
    char player_target_flag;
    int player_target_term;
    int player_target_term_next;
    uint32_t player_target_result;
    uint32_t sprite_descriptor;

    sprite_descriptor = actor_slot & 0xff;
    player_target_term_next = sprite_descriptor * 0x7d8;
    player_target_term =
        player_target_term_next +
        (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_target_term_next] * 0x48;
    if ((((&g_actors_record_field_20a)[player_target_term] != '\0') &&
         ((&g_actors_record_field_235)[player_target_term] == '\x01')) &&
        (action != -1)) {
        (&g_actors_record_field_20a)[player_target_term] = 0;
        (&g_actors_animation_frame)[player_target_term_next] = action;
    }
    player_target_term_next = sprite_descriptor * 0x7d8;
    player_target_term =
        player_target_term_next +
        (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_target_term_next] * 0x48;
    if (((&g_actors_record_field_20a)[player_target_term] == '\0') ||
        ((&g_actors_record_field_235)[player_target_term] != '\x02')) {
        player_target_term = sprite_descriptor * 0x7d8;
        player_target_result = 0;
        if ((char)(&g_actors_record_field_89)[player_target_term] < '\v') {
            if (*(uint16_t *)(&g_actors_movement_rate + player_target_term) / 0x14 < 7) {
                if ((int)(uint32_t)(uint8_t)(&g_actors_record_field_8b)[player_target_term] <
                    (int)(6 - *(uint16_t *)(&g_actors_movement_rate + player_target_term) / 0x14)) {
                    (&g_actors_record_field_8b)[player_target_term] =
                        (&g_actors_record_field_8b)[player_target_term] + 1;
                    return 0;
                }
                (&g_actors_record_field_8b)[player_target_term] = 1;
            }
            player_target_term = sprite_descriptor * 0x7d8;
            if (((&g_actors_record_field_aa)[player_target_term] & 2) == 0) {
                (&g_actors_record_field_aa)[player_target_term] = 2;
                (&g_actors_record_field_89)[player_target_term] = 3;
            }
            if ((sprite_descriptor == 0) && (g_actors_animation_frame != action)) {
                g_actors_record_field_92 = '\0';
            }
            player_target_term = sprite_descriptor * 0x7d8;
            (&g_actors_animation_frame)[player_target_term] = action;
            if (sprite_descriptor == 0) {
                g_actors_record_field_92 = g_actors_record_field_92 + '\x01';
            }
            player_target_flag = (&g_actors_record_field_89)[player_target_term];
            (&g_actors_record_field_a0)[player_target_term] =
                (&g_actors_record_field_a0)[player_target_term] + '\x01';
            (&g_actors_record_field_91)[player_target_term] = 1;
            (&g_actors_record_field_89)[player_target_term] = player_target_flag + '\x01';
            if ('\n' < (char)(player_target_flag + '\x01')) {
                (&g_actors_record_field_89)[player_target_term] = 3;
                (&g_actors_selected_skill)[player_target_term] = 0;
            }
            map_world_to_tile((&g_actors_world_x)[sprite_descriptor * 0x3ec],
                              (&g_actors_world_y)[sprite_descriptor * 0x3ec], &locals.tile_x,
                              &locals.tile_y);
            (&g_actors_world_x)[sprite_descriptor * 0x3ec] = x;
            (&g_actors_world_y)[sprite_descriptor * 0x3ec] = y;
            map_world_to_tile(x, y, &locals.column, &locals.row);
            if ((locals.tile_x == locals.column) && (locals.tile_y == locals.row)) {
                player_target_result = 1;
            } else {
                world_trigger_tile_script(locals.tile_x, locals.tile_y, locals.column, locals.row,
                                          0, '\x01');
                world_clear_entity_tile(locals.tile_x, locals.tile_y);
                render_order_remove_object(
                    *(short *)(&g_actors_record_field_ac + player_target_term));
                sprite_descriptor =
                    entity_descriptor_get((&g_actors_sprite_id)[sprite_descriptor * 0x3ec]);
                player_target_term_next = render_order_add_object(
                    '\x02', locals.column, locals.row, sprite_descriptor,
                    (uint32_t)(&g_actors_animation_frame + player_target_term));
                *(short *)(&g_actors_record_field_ac + player_target_term) =
                    (short)player_target_term_next;
                world_mark_entity_tile(locals.column, locals.row);
                player_target_result = 1;
            }
        }
    } else {
        if (action != -1) {
            (&g_actors_animation_frame)[player_target_term_next] = action;
        }
        player_target_result = 0;
        (&g_actors_record_field_8d)[player_target_term_next] =
            (&g_actors_animation_frame)[player_target_term_next] * '\t';
    }
    return player_target_result;
}

/**
 * 根据当前位置和目标角度推进玩家移动。
 */
static uint32_t player_steer_to_target(short source_x, short source_y, uint16_t target_x,
                                       uint16_t target_y)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint16_t current_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_current_y[2];
            uint16_t current_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_angle[4];
            uint16_t angle;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value[24];
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_direction[32];
            uint32_t direction;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_word[28];
            uint32_t left_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x[14];
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[16];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_x[18];
            uint16_t signed_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_signed_y[20];
            uint16_t signed_y[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x_next[6];
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[8];
            uint16_t tile_y_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x_previous[10];
            uint16_t tile_x_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_previous[12];
            uint16_t tile_y_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), current_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), current_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), angle) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), direction) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_word) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 14, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), signed_x) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), signed_y) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_previous) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_previous) == 12, "local record offset");
    uint16_t world_x;
    uint16_t world_y;
    short delta_x;
    uint32_t denominator_word;
    uint32_t left_word;
    uint32_t right_word;
    short *player_target_term;
    int delta_y;
    uint32_t numerator_word;
    int shifted_value;
    uint32_t player_target_index;
    int world_y_next;
    int world_x_next;
    int world_position;
    int world_position_next;
    uint64_t value_low;

    world_position_next = (int)source_x;
    world_position = (int)source_y;
    locals.current_x = target_x;
    locals.current_y = target_y;
    locals.angle = angle_between_points(source_x, source_y, target_x, target_y);
    world_y = locals.current_y;
    world_x = locals.current_x;
    numerator_word = (uint32_t)locals.current_y;
    locals.value = (int)(((uint32_t)locals.current_x - world_position_next) * 0x10000) >> 0x10;
    locals.direction = angle_to_facing(locals.angle, '\x02');
    player_target_index = 1;
    if (locals.value != 0) {
        numerator_word =
            soft_i32_to_f32((int)((world_position - numerator_word) * 0x10000) >> 0x10);
        denominator_word = soft_i32_to_f32(locals.value);
        locals.left_word = soft_f32_divide(numerator_word, denominator_word);
    }
    map_world_to_tile(world_x, world_y, &locals.tile_x, &locals.tile_y);
    world_y_next = world_position;
    world_x_next = world_position_next;
    do {
        delta_y = (int)(player_target_index << 0x12) >> 0x10;
        shifted_value = (int)(player_target_index << 0x13) >> 0x10;
        if (locals.value == 0) {
            delta_x = 0;
        } else {
            numerator_word = soft_i32_to_f32(shifted_value * delta_y);
            denominator_word = soft_i32_to_f32(delta_y * delta_y);
            left_word = soft_i32_to_f32(shifted_value * shifted_value);
            right_word = soft_f32_multiply(locals.left_word, locals.left_word);
            left_word = soft_f32_multiply(left_word, right_word);
            denominator_word = soft_f32_add(denominator_word, left_word);
            value_low = soft_f32_to_f64(denominator_word);
            value_low = math_sqrt_words((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            denominator_word = soft_f64_to_f32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            numerator_word = soft_f32_divide(numerator_word, denominator_word);
            value_low = soft_f32_to_f64(numerator_word);
            value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                     k_world_player_target_data, k_world_player_target_data_next);
            denominator_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            delta_y = integer_absolute((int)(short)denominator_word);
            delta_x = (short)delta_y;
            numerator_word = soft_f32_multiply(locals.left_word, numerator_word);
            value_low = soft_f32_to_f64(numerator_word);
            value_low = soft_f64_add((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                     k_world_player_target_data, k_world_player_target_data_next);
            numerator_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
            delta_y = integer_absolute((int)(short)numerator_word);
            delta_y = (int)(short)delta_y;
        }
        direction_apply_signs((uint8_t)locals.direction, delta_x, (short)delta_y,
                              (short *)&locals.signed_x, (short *)locals.signed_y);
        denominator_word = (uint32_t)locals.signed_x;
        numerator_word = (uint32_t)locals.signed_y[0];
        locals.signed_y[0] = (uint16_t)(world_position + numerator_word);
        locals.signed_x = (uint16_t)(world_position_next + denominator_word);
        map_world_to_tile((short)((world_position_next + denominator_word) * 0x10000 >> 0x10),
                          (short)((world_position + numerator_word) * 0x10000 >> 0x10),
                          &locals.tile_x_next, &locals.tile_y_next);
        map_world_to_tile((short)world_x_next, (short)world_y_next, &locals.tile_x_previous,
                          &locals.tile_y_previous);
        if ((locals.tile_x_previous != locals.tile_x_next) ||
            (locals.tile_y_previous != locals.tile_y_next)) {
            if ((locals.tile_x == locals.tile_x_next) && (locals.tile_y == locals.tile_y_next)) {
                return 1;
            }
            player_target_term = (short *)(((int)(short)locals.tile_y_next *
                                                (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                                            (int)(short)locals.tile_x_next) *
                                               4 +
                                           g_map_tiles);
            if (((*player_target_term < 0) || (player_target_term[1] < 0)) ||
                ((player_target_term[1] & 0x6000U) != 0)) {
                return 0;
            }
        }
        player_target_index = player_target_index + 1 & 0xffff;
        numerator_word = direction_target_reached(
            &locals.angle, (short *)&locals.current_x, (short *)&locals.current_y,
            (short *)&locals.signed_x, (short *)locals.signed_y);
        world_x_next = (int)(short)locals.signed_x;
        world_y_next = (int)(short)locals.signed_y[0];
        if (numerator_word != 0) {
            return 1;
        }
    } while (true);
}
