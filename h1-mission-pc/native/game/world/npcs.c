/** @file npcs.c
 * world/npcs：按职责组织的原生 C 实现。
 */
#include "game/world/npcs.h"
#include "compat/data_layout.h"
#include "platform/map_view.h"
#include "game/combat/enemies.h"
#include "game/combat/player.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/movement.h"
#include "game/world/pathfinding.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"

static uint32_t npc_update_action(uint32_t npc_slot);
static uint32_t npc_update_idle(uint32_t npc_slot);
static uint32_t npc_update_path_movement(uint32_t npc_slot);
static uint32_t npc_update_target_movement(uint32_t npc_slot);
static uint32_t npc_update_combat(uint8_t npc_slot);
static uint32_t npc_update_animation(uint32_t npc_slot);
static uint32_t npc_update_walk_frame(uint32_t npc_slot);
static uint32_t npc_update_idle_frame(uint32_t npc_slot);
static uint32_t npc_update_sprite_descriptor(uint32_t npc_slot);

/**
 * 按场景障碍和活动范围为角色选择生成位置。
 */
uint32_t npc_choose_spawn_position(int npc_address, short tile_column, short tile_row)
{
    uint16_t npc_term;
    int shifted_value;
    uint32_t npc_term_next;
    uint32_t random_value;
    int remainder;
    uint32_t random_value_next;
    uint8_t *npc_term_previous;
    uint32_t sprite_descriptor;

    if ((uint16_t)(*(short *)(npc_address + 0x22) - 1U) < 15000) {
        sprite_descriptor = 0;
        shifted_value = 0;
        do {
            if ((&g_actors_id)[(shifted_value * 4 + sprite_descriptor * -5) * 4] == 0) {
                if (4 < sprite_descriptor) {
                    return 0;
                }
                shifted_value = sprite_descriptor * 0x7d8;
                bytes_fill((uint8_t *)(&g_actors_id + sprite_descriptor * 0x3ec), '\0', 0x7d8);
                npc_term = *(uint16_t *)(npc_address + 0x22);
                (&g_actors_record_field_3)[shifted_value] = 2;
                (&g_actors_id)[sprite_descriptor * 0x3ec] = npc_term;
                (&g_actors_record_field_2)[shifted_value] = 1;
                (&g_actors_level)[sprite_descriptor * 0x3ec] =
                    (uint16_t)*(uint8_t *)(npc_address + 0x21);
                npc_term = *(uint16_t *)(npc_address + 0x28);
                *(uint32_t *)(&g_actors_experience + shifted_value) =
                    (uint32_t)*(uint16_t *)(npc_address + 0x24);
                (&g_actors_spirit)[sprite_descriptor * 0x3ec] = npc_term;
                (&g_actors_record_field_87)[shifted_value] = *(uint8_t *)(npc_address + 0x2a);
                npc_term_next = resource_data_get((uint32_t)*(uint16_t *)(npc_address + 0x22));
                if (npc_term_next != 0xfffffff0) {
                    *(uint16_t *)(&g_actors_attack_rating + shifted_value) =
                        *(uint16_t *)(npc_term_next + 0x16);
                    *(uint16_t *)(&g_actors_record_field_4e + shifted_value) =
                        *(uint16_t *)(npc_term_next + 0x18);
                    *(uint16_t *)(&g_actors_movement_rate + shifted_value) =
                        *(uint16_t *)(npc_term_next + 0x1a);
                    *(uint16_t *)(&g_actors_defense + shifted_value) =
                        *(uint16_t *)(npc_term_next + 0x1c);
                    *(uint16_t *)(&g_actors_defense_rating + shifted_value) =
                        *(uint16_t *)(npc_term_next + 0x1e);
                    (&g_actors_max_health)[sprite_descriptor * 0x3ec] =
                        *(uint16_t *)(npc_term_next + 0x20);
                    (&g_actors_health)[sprite_descriptor * 0x3ec] =
                        *(uint16_t *)(npc_term_next + 0x20);
                    *(uint16_t *)(&g_actors_attack_min + shifted_value) =
                        *(uint16_t *)(npc_term_next + 0x14);
                    (&g_actors_sprite_id)[sprite_descriptor * 0x3ec] =
                        *(uint16_t *)(npc_term_next + 0x26);
                    if ((*(uint16_t *)(npc_term_next + 0x2c) != 0) &&
                        (npc_term_previous = (uint8_t *)resource_data_get(
                             (uint32_t)*(uint16_t *)(npc_term_next + 0x2c)),
                         npc_term_previous != (uint8_t *)0x0)) {
                        bytes_copy_forward(&g_actors_skills + shifted_value, npc_term_previous,
                                           0x3c);
                        (&g_actors_record_field_204)[sprite_descriptor * 0x3ec] =
                            *(uint16_t *)(npc_term_next + 0x2c);
                        (&g_actors_record_field_20b)[shifted_value] = 0;
                        *(uint16_t *)(&g_actors_record_field_20e + shifted_value) = 0;
                        (&g_actors_record_field_206)[sprite_descriptor * 0x3ec] = 0;
                        (&g_actors_record_field_208)[shifted_value] = 0;
                        (&g_actors_record_field_209)[shifted_value] = 0;
                        *(uint16_t *)(&g_actors_record_field_20c + shifted_value) = 0;
                    }
                    shifted_value = sprite_descriptor * 0x7d8;
                    random_value = (*h1_gui->random_next)();
                    random_value_next = random_value + 7;
                    if (-1 < (int)random_value) {
                        random_value_next = random_value;
                    }
                    remainder = integer_absolute(random_value + ((int)random_value_next >> 3) * -8);
                    (&g_actors_animation_frame)[shifted_value] = (char)remainder;
                    (&g_actors_record_field_8a)[shifted_value] = 0;
                    (&g_actors_record_field_8b)[shifted_value] = 0;
                    (&g_actors_direction)[shifted_value] = 0;
                    (&g_actors_record_field_a2)[shifted_value] = 1;
                    random_value_next = (*h1_gui->random_next)();
                    remainder = integer_absolute((int)random_value_next % 5);
                    (&g_actors_record_field_a3)[shifted_value] = (char)remainder + '\n';
                    (&g_actors_record_field_aa)[shifted_value] =
                        (&g_actors_record_field_aa)[shifted_value] | 1;
                    *(uint16_t *)(&g_actors_record_field_a4 + shifted_value) =
                        *(uint16_t *)(&g_actors_experience + shifted_value);
                    (&g_actors_record_field_a9)[shifted_value] = 1;
                    *(uint16_t *)(&g_actors_record_field_a6 + shifted_value) = 0;
                    (&g_actors_action)[shifted_value] = 0;
                    (&g_actors_record_field_ab)[shifted_value] = 0;
                    (&g_actors_record_field_89)[shifted_value] = 0;
                    map_tile_to_world((int)tile_column, tile_row,
                                      &g_actors_world_x + sprite_descriptor * 0x3ec,
                                      &g_actors_world_y + sprite_descriptor * 0x3ec);
                    sprite_descriptor =
                        entity_descriptor_get((&g_actors_sprite_id)[sprite_descriptor * 0x3ec]);
                    if (sprite_descriptor == 0) {
                        return 0;
                    }
                    world_mark_entity_tile(tile_column, tile_row);
                    remainder = render_order_add_object(
                        '\x02', tile_column, tile_row, sprite_descriptor,
                        (uint32_t)(&g_actors_animation_frame + shifted_value));
                    *(short *)(&g_actors_record_field_ac + shifted_value) = (short)remainder;
                    resource_release((uint32_t)*(uint16_t *)(npc_term_next + 0x2c));
                    resource_release((uint32_t)*(uint16_t *)(npc_address + 0x22));
                    return 1;
                }
                return 0;
            }
            sprite_descriptor = sprite_descriptor + 1 & 0xff;
            shifted_value = sprite_descriptor << 6;
        } while (sprite_descriptor < 5);
    }
    return 0;
}

/**
 * 根据角色当前动作分派等待、移动和交互逻辑。
 * 修改状态：g_map_redraw_required。
 */
static uint32_t npc_update_action(uint32_t npc_slot)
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
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    uint8_t npc_term;
    uint8_t *npc_term_next;
    uint32_t npc_slot_next;
    char *npc_term_previous;
    int npc_term_candidate;

    npc_slot_next = npc_slot & 0xff;
    if ((uint16_t)(&g_actors_skill)[npc_slot_next * 0x3ec] <
        (uint16_t)(&g_actors_spirit)[npc_slot_next * 0x3ec]) {
        (&g_actors_skill)[npc_slot_next * 0x3ec] = (&g_actors_skill)[npc_slot_next * 0x3ec] + 1;
    } else {
        (&g_actors_record_field_a2)[npc_slot_next * 0x7d8] = 6;
    }
    npc_term_candidate = npc_slot_next * 0x7d8;
    if (((&g_actors_record_field_aa)[npc_term_candidate] & 0x10) != 0) {
        if ((char)(&g_actors_record_field_ab)[npc_term_candidate] < '\x01') {
            (&g_actors_record_field_ab)[npc_term_candidate] = 10;
            (&g_actors_record_field_aa)[npc_term_candidate] = 1;
            (&g_actors_record_field_89)[npc_term_candidate] = 0;
            goto continue_npcs;
        }
        (&g_actors_record_field_ab)[npc_term_candidate] =
            (&g_actors_record_field_ab)[npc_term_candidate] + -1;
        goto continue_npcs_next;
    }
continue_npcs:
    switch ((&g_actors_record_field_a2)[npc_slot_next * 0x7d8]) {
    case 0:
        goto continue_npcs_next;
    case 1:
        npc_term_next = &g_actors_action + npc_slot_next * 0x7d8;
        if (*npc_term_next < 6) {
            *npc_term_next = *npc_term_next + 1;
        } else {
            (&g_actors_record_field_a2)[npc_slot_next * 0x7d8] = 2;
            *npc_term_next = 0;
        }
        goto continue_npcs_next;
    case 2:
        npc_update_idle(npc_slot_next);
        break;
    case 3:
        npc_update_path_movement(npc_slot_next);
        break;
    case 4:
        npc_update_target_movement(npc_slot_next);
        break;
    case 5:
        npc_term_previous = &g_actors_selected_skill + npc_slot_next * 0x7d8;
        if (*npc_term_previous == '\0') {
            if ((&g_actors_record_field_87)[npc_slot_next * 0x7d8] == '\x01') {
                *npc_term_previous = '\x01';
            } else {
                *npc_term_previous = '\x02';
            }
        }
        npc_update_combat((uint8_t)npc_slot);
        break;
    case 6:
        npc_term = (&g_actors_action)[npc_slot_next * 0x7d8];
        if (5 < npc_term) {
            map_world_to_tile((&g_actors_world_x)[npc_slot_next * 0x3ec],
                              (&g_actors_world_y)[npc_slot_next * 0x3ec], &locals.tile_x,
                              locals.tile_y);
            world_clear_entity_tile(locals.tile_x, locals.tile_y[0]);
            render_order_remove_object(
                *(short *)(&g_actors_record_field_ac + npc_slot_next * 0x7d8));
            g_map_redraw_required = 1;
            bytes_fill((uint8_t *)(&g_actors_id + npc_slot_next * 0x3ec), '\0', 0x7d8);
            return 1;
        }
        (&g_actors_action)[npc_slot_next * 0x7d8] = npc_term + 1;
    continue_npcs_next:
    }
    return 1;
}

/**
 * 处理角色等待时的朝向、目标和巡逻选择。
 */
static uint32_t npc_update_idle(uint32_t npc_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[20];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x_next[4];
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[6];
            uint16_t tile_y_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[12];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[16];
            int saved_value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 16,
                   "local record offset");
    uint8_t npc_term;
    short target_y;
    short target_x;
    short source_y;
    short source_x;
    int npc_term_next;
    uint8_t world_position;
    uint8_t npc_flag;
    int target_x_next;
    int shifted_value;
    uint32_t npc_term_previous;
    int remainder;
    uint32_t npc_index;
    int target_y_next;
    uint32_t masked_value;
    uint32_t npc_term_candidate;

    masked_value = npc_slot & 0xff;
    target_x_next =
        integer_absolute((int)g_actors_world_x - (int)(&g_actors_world_x)[masked_value * 0x3ec]);
    if (target_x_next < 0x12d) {
        target_x_next = integer_absolute((int)g_actors_world_y -
                                         (int)(&g_actors_world_y)[masked_value * 0x3ec]);
        if (target_x_next < 0xc9) {
            npc_term_candidate =
                (uint32_t)(uint8_t)(&g_actors_record_field_a3)[masked_value * 0x7d8];
            map_world_to_tile((&g_actors_world_x)[masked_value * 0x3ec],
                              (&g_actors_world_y)[masked_value * 0x3ec], &locals.tile_x,
                              &locals.tile_y);
            npc_index = (uint32_t)locals.tile_y;
            target_x_next = npc_term_candidate * 2;
            if ((locals.tile_y & 1) == 0) {
                target_y_next = (int)((npc_index + npc_term_candidate * -2) * 0x10000) >> 0x10;
                npc_term_previous = (uint32_t)locals.tile_x;
                locals.saved_value = target_x_next;
                if (target_y_next <= (short)locals.tile_y + target_x_next) {
                    do {
                        target_x_next =
                            (int)(((npc_term_previous - npc_term_candidate) + target_y_next % 2) *
                                  0x10000) >>
                            0x10;
                        if (target_x_next <=
                            (int)((int)(short)npc_term_previous + npc_term_candidate)) {
                            do {
                                if ((-1 < target_x_next) && (-1 < target_y_next)) {
                                    npc_index = 0;
                                    shifted_value = 0;
                                    do {
                                        shifted_value = shifted_value * 0x10 + npc_index * 0x15;
                                        if (((((&g_enemies_id)[shifted_value * 4] != 0) &&
                                              ((&g_enemies_health)[shifted_value * 4] != 0)) &&
                                             (map_world_to_tile(
                                                  (&g_enemies_world_x)[shifted_value * 4],
                                                  (&g_enemies_world_y)[shifted_value * 4],
                                                  &locals.tile_x_next, &locals.tile_y_next),
                                              (short)locals.tile_x_next == target_x_next)) &&
                                            (npc_term_next = masked_value * 0xfb,
                                             (short)locals.tile_y_next == target_y_next))
                                            goto continue_npcs;
                                        npc_index = npc_index + 1 & 0xffff;
                                        shifted_value = npc_index << 1;
                                    } while (npc_index < 0x32);
                                    npc_term_previous = (uint32_t)locals.tile_x;
                                }
                                target_x_next = (int)(short)((short)target_x_next + 1);
                            } while (target_x_next <=
                                     (int)((int)(short)npc_term_previous + npc_term_candidate));
                            npc_index = (uint32_t)locals.tile_y;
                        }
                        target_y_next = (target_y_next + 1) * 0x10000 >> 0x10;
                    } while (target_y_next <= (short)npc_index + locals.saved_value);
                }
            } else {
                target_y_next = (int)((npc_index + npc_term_candidate * -2) * 0x10000) >> 0x10;
                npc_term_previous = (uint32_t)locals.tile_x;
                locals.saved_value_next = target_x_next;
                if (target_y_next <= (short)locals.tile_y + target_x_next) {
                    do {
                        remainder = (target_y_next + 1) % 2;
                        target_x_next =
                            (int)((npc_term_previous - npc_term_candidate) * 0x10000) >> 0x10;
                        if (target_x_next <=
                            (int)(((int)(short)npc_term_previous + npc_term_candidate) -
                                  remainder)) {
                            locals.saved_value_previous = masked_value * 0xfc;
                            do {
                                if ((-1 < target_x_next) && (-1 < target_y_next)) {
                                    npc_index = 0;
                                    locals.saved_value_candidate =
                                        locals.saved_value_previous - masked_value;
                                    shifted_value = 0;
                                    do {
                                        shifted_value = shifted_value * 0x10 + npc_index * 0x15;
                                        if ((((&g_enemies_id)[shifted_value * 4] != 0) &&
                                             ((&g_enemies_health)[shifted_value * 4] != 0)) &&
                                            ((map_world_to_tile(
                                                  (&g_enemies_world_x)[shifted_value * 4],
                                                  (&g_enemies_world_y)[shifted_value * 4],
                                                  &locals.tile_x_next, &locals.tile_y_next),
                                              (short)locals.tile_x_next == target_x_next &&
                                                  (npc_term_next = locals.saved_value_candidate,
                                                   (short)locals.tile_y_next == target_y_next)))) {
                                        continue_npcs:
                                            remainder = npc_term_next * 8;
                                            *(short *)(&g_actors_record_field_a6 + remainder) =
                                                (short)npc_index;
                                            if ((&g_actors_record_field_87)[remainder] == '\x02') {
                                                masked_value = direction_between_world_points(
                                                    locals.tile_x, locals.tile_y,
                                                    (short)target_x_next, (short)target_y_next);
                                                target_y = (&g_enemies_world_y)[shifted_value * 4];
                                                target_x = (&g_enemies_world_x)[shifted_value * 4];
                                                source_y = (&g_actors_world_y)[npc_term_next * 4];
                                                source_x = (&g_actors_world_x)[npc_term_next * 4];
                                                (&g_actors_animation_frame)[remainder] =
                                                    (char)masked_value;
                                                npc_flag = direction_between_points(
                                                    source_x, source_y, target_x, target_y);
                                                (&g_actors_record_field_8d)[remainder] = npc_flag;
                                                world_position = 5;
                                            } else {
                                                world_position = 3;
                                            }
                                            (&g_actors_record_field_a2)[remainder] = world_position;
                                            return 1;
                                        }
                                        npc_index = npc_index + 1 & 0xffff;
                                        shifted_value = npc_index << 1;
                                    } while (npc_index < 0x32);
                                    npc_term_previous = (uint32_t)locals.tile_x;
                                }
                                target_x_next = (target_x_next + 1) * 0x10000 >> 0x10;
                            } while (target_x_next <=
                                     (int)(((int)(short)npc_term_previous + npc_term_candidate) -
                                           remainder));
                            npc_index = (uint32_t)locals.tile_y;
                        }
                        target_y_next = (target_y_next + 1) * 0x10000 >> 0x10;
                    } while (target_y_next <= (short)npc_index + locals.saved_value_next);
                }
            }
            npc_index = runtime_random();
            target_x_next = integer_absolute((int)npc_index % 100);
            if (0 < target_x_next) {
                return 1;
            }
            npc_term = (&g_actors_animation_frame)[masked_value * 0x7d8];
            npc_index = runtime_random();
            target_x_next = integer_absolute((int)npc_index % 3);
            target_x_next = (uint32_t)npc_term + target_x_next;
            target_y_next = target_x_next + 7;
            target_x_next = target_x_next + 0xe;
            if (-1 < target_y_next) {
                target_x_next = target_y_next;
            }
            (&g_actors_animation_frame)[masked_value * 0x7d8] =
                (char)target_y_next + (char)(target_x_next >> 3) * -8;
            return 1;
        }
    }
    (&g_actors_record_field_a2)[masked_value * 0x7d8] = 4;
    return 1;
}

/**
 * 按寻路结果推进角色到目标位置。
 */
static uint32_t npc_update_path_movement(uint32_t npc_slot)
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
    int absolute_delta;
    uint32_t npc_term;
    int npc_term_next;
    uint32_t actor_slot;

    actor_slot = npc_slot & 0xff;
    npc_term_next = actor_slot * 0x7d8;
    absolute_delta =
        integer_absolute((int)g_actors_world_x - (int)(&g_actors_world_x)[actor_slot * 0x3ec]);
    if (absolute_delta < 0x12d) {
        absolute_delta =
            integer_absolute((int)g_actors_world_y - (int)(&g_actors_world_y)[actor_slot * 0x3ec]);
        if (absolute_delta < 0xc9) {
            map_world_to_tile((&g_actors_world_x)[actor_slot * 0x3ec],
                              (&g_actors_world_y)[actor_slot * 0x3ec], &locals.tile_x,
                              &locals.tile_y);
            map_world_to_tile(
                (&g_enemies_world_x)
                    [(uint32_t)*(uint16_t *)(&g_actors_record_field_a6 + npc_term_next) * 0xd4],
                (&g_enemies_world_y)
                    [(uint32_t)*(uint16_t *)(&g_actors_record_field_a6 + npc_term_next) * 0xd4],
                &locals.tile_x_next, &locals.tile_y_next);
            if ((&g_actors_record_field_7ab)[npc_term_next] == '\0') {
                npc_term =
                    path_find(locals.tile_x, locals.tile_y, locals.tile_x_next, locals.tile_y_next,
                              (uint32_t)(&g_actors_record_field_7b0 + npc_term_next),
                              (uint32_t)(&g_actors_record_field_7ad + npc_term_next), '\x06');
                if (npc_term == 0) {
                    npc_term = direction_between_world_points(
                        locals.tile_x, locals.tile_y, locals.tile_x_next, locals.tile_y_next);
                    (&g_actors_animation_frame)[npc_term_next] = (char)npc_term;
                } else {
                    (&g_actors_record_field_7ab)[npc_term_next] = 1;
                    (&g_actors_record_field_7ac)[npc_term_next] = 0;
                }
            }
            npc_term = player_find_attack_target(actor_slot);
            if (npc_term != 0xffff) {
                (&g_actors_record_field_a2)[actor_slot * 0x7d8] = 5;
                return 1;
            }
            player_move_step(actor_slot, (&g_actors_animation_frame)[actor_slot * 0x7d8]);
            return 1;
        }
    }
    (&g_actors_record_field_a2)[npc_term_next] = 4;
    return 1;
}

/**
 * 更新已有目标角色的移动状态。
 */
static uint32_t npc_update_target_movement(uint32_t npc_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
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
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    uint32_t npc_term;
    int absolute_delta;
    uint32_t actor_slot;

    actor_slot = npc_slot & 0xff;
    map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x, &locals.tile_y);
    absolute_delta = actor_slot * 0x7d8;
    map_world_to_tile((&g_actors_world_x)[actor_slot * 0x3ec],
                      (&g_actors_world_y)[actor_slot * 0x3ec], &locals.tile_x_next,
                      &locals.tile_y_next);
    if ((&g_actors_record_field_7ab)[absolute_delta] == '\0') {
        npc_term = path_find(locals.tile_x_next, locals.tile_y_next, locals.tile_x, locals.tile_y,
                             (uint32_t)(&g_actors_record_field_7b0 + absolute_delta),
                             (uint32_t)(&g_actors_record_field_7ad + absolute_delta), '\n');
        if (npc_term == 0) {
            npc_term = direction_between_world_points(locals.tile_x_next, locals.tile_y_next,
                                                      locals.tile_x, locals.tile_y);
            (&g_actors_animation_frame)[absolute_delta] = (char)npc_term;
        } else {
            (&g_actors_record_field_7ab)[absolute_delta] = 1;
            (&g_actors_record_field_7ac)[absolute_delta] = 0;
        }
    }
    player_move_step(actor_slot, (&g_actors_animation_frame)[actor_slot * 0x7d8]);
    absolute_delta =
        integer_absolute((int)g_actors_world_x - (int)(&g_actors_world_x)[actor_slot * 0x3ec]);
    if ((absolute_delta < 100) &&
        (absolute_delta =
             integer_absolute((int)g_actors_world_y - (int)(&g_actors_world_y)[actor_slot * 0x3ec]),
         absolute_delta < 100)) {
        (&g_actors_record_field_a2)[actor_slot * 0x7d8] = 2;
    }
    return 1;
}

/**
 * 推进 NPC 对应的战斗行为。
 */
static uint32_t npc_update_combat(uint8_t npc_slot)
{
    player_update_combat((uint32_t)npc_slot);
    return 1;
}

/**
 * 解析角色描述并分配场景角色记录。
 * @param resource_id 资源索引中的编号。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t npc_spawn(uint32_t name, uint16_t resource_id, uint8_t action, short x, short y,
                   uint8_t direction, uint32_t reserved, uint16_t appearance, uint32_t reserved_9,
                   uint32_t reserved_10, uint8_t range_x, uint8_t range_y, uint16_t actor_id)
{
    int remainder;
    uint8_t *object_data;
    uint32_t sprite_descriptor;
    int npc_term;

    sprite_descriptor = 0;
    if (resource_id - 1 < 15000) {
        sprite_descriptor = 0;
        remainder = 0;
        do {
            npc_term = sprite_descriptor * 0xe;
            sprite_descriptor = sprite_descriptor + 1 & 0xff;
            if ((uint32_t)(uint16_t)(&g_npcs_id)[npc_term + remainder * 0x10] ==
                (uint32_t)resource_id) {
                return 0;
            }
            remainder = sprite_descriptor << 1;
        } while (sprite_descriptor < 0x14);
        sprite_descriptor = 0;
        remainder = 0;
        do {
            if ((&g_npcs_id)[sprite_descriptor * 0xe + remainder * 0x10] == 0) {
                if (0x13 < sprite_descriptor) {
                    return 1;
                }
                npc_term = sprite_descriptor * 0x5c;
                object_data = &g_npcs_record_field_4 + npc_term;
                bytes_copy_forward(object_data, (uint8_t *)name, 0xc);
                remainder = string_compare(&k_world_npcs_data, object_data);
                if (remainder == 0) {
                    (&g_npcs_record_field_4)[npc_term] = 0;
                }
                (&g_npcs_id)[sprite_descriptor * 0x2e] = resource_id;
                (&g_npcs_record_field_10)[npc_term] = direction;
                (&g_npcs_record_field_13)[npc_term] = action;
                *(uint16_t *)(&g_npcs_record_field_1e + npc_term) = resource_id;
                *(uint16_t *)(&g_npcs_record_field_2c + npc_term) = actor_id;
                (&g_npcs_record_field_11)[npc_term] = 0;
                (&g_npcs_record_field_12)[npc_term] = 0;
                *(uint16_t *)(&g_npcs_record_field_2 + npc_term) = appearance;
                (&g_npcs_record_field_14)[npc_term] = 0;
                sprite_descriptor = runtime_random();
                remainder = integer_absolute((int)sprite_descriptor % 100);
                (&g_npcs_record_field_25)[npc_term] = range_y;
                *(short *)(&g_npcs_record_field_16 + npc_term) = (short)remainder + 0x14;
                (&g_npcs_record_field_24)[npc_term] = range_x;
                *(short *)(&g_npcs_record_field_20 + npc_term) = x;
                *(short *)(&g_npcs_record_field_22 + npc_term) = y;
                map_tile_to_world((int)x, y, (short *)(&g_npcs_world_x + npc_term),
                                  (short *)(&g_npcs_world_y + npc_term));
                sprite_descriptor =
                    entity_descriptor_get(*(short *)(&g_npcs_record_field_1e + npc_term));
                if (sprite_descriptor == 0) {
                    return 0;
                }
                *(uint16_t *)(&g_npcs_record_field_28 + npc_term) =
                    *(uint16_t *)(sprite_descriptor + 4);
                *(uint16_t *)(&g_npcs_record_field_2a + npc_term) =
                    *(uint16_t *)(sprite_descriptor + 6);
                world_mark_entity_tile(x, y);
                remainder =
                    render_order_add_object('\x05', x, y, sprite_descriptor, (uint32_t)object_data);
                *(short *)(&g_npcs_record_field_18 + npc_term) = (short)remainder;
                break;
            }
            sprite_descriptor = sprite_descriptor + 1 & 0xff;
            remainder = sprite_descriptor << 1;
        } while (sprite_descriptor < 0x14);
        sprite_descriptor = 1;
    }
    return sprite_descriptor;
}

/**
 * 遍历当前场景角色并推进各自动作。
 */
uint32_t npcs_update(void)
{
    char npc_term;
    int shifted_value;
    int shifted_value_next;
    uint32_t npc_slot;
    uint32_t npc_index;
    uint32_t npc_result;

    npc_slot = (uint32_t)(uint16_t)g_world_map_loading_state_limit;
    npc_result = 0;
    npc_index = 0;
    if (npc_slot != 0) {
        shifted_value = 0;
        shifted_value_next = g_world_map_loading_state_next;
        do {
            npc_term = *(char *)(shifted_value + shifted_value_next + 1);
            if ((npc_term != -1) && (npc_term != '\0')) {
                *(char *)(shifted_value + shifted_value_next + 1) = npc_term + -1;
                shifted_value_next = g_world_map_loading_state_next;
                if (*(char *)(shifted_value + g_world_map_loading_state_next + 1) == '\0') {
                    npc_slot = (uint32_t)(uint16_t)g_world_map_loading_state_limit;
                    npc_result = 1;
                } else {
                    npc_slot = (uint32_t)(uint16_t)g_world_map_loading_state_limit;
                }
            }
            npc_index = npc_index + 1 & 0xffff;
            shifted_value = npc_index << 2;
        } while (npc_index < npc_slot);
    }
    npc_slot = (uint32_t)FIELD2(g_world_map_loading_state_candidate, 2);
    npc_index = 0;
    if (npc_slot != 0) {
        shifted_value = 0;
        shifted_value_next = g_world_map_loading_state;
        do {
            npc_term = *(char *)(shifted_value + shifted_value_next + 1);
            if ((npc_term != -1) && (npc_term != '\0')) {
                *(char *)(shifted_value + shifted_value_next + 1) = npc_term + -1;
                shifted_value_next = g_world_map_loading_state;
                if (*(char *)(shifted_value + g_world_map_loading_state + 1) == '\0') {
                    npc_slot = (uint32_t)FIELD2(g_world_map_loading_state_candidate, 2);
                    npc_result = 1;
                } else {
                    npc_slot = (uint32_t)FIELD2(g_world_map_loading_state_candidate, 2);
                }
            }
            npc_index = npc_index + 1 & 0xffff;
            shifted_value = npc_index << 2;
        } while (npc_index < npc_slot);
    }
    npc_slot = 0;
    shifted_value_next = 0;
    do {
        if ((&g_npcs_id)[npc_slot * 0xe + shifted_value_next * 0x10] != 0) {
            npc_index = npc_update_animation(npc_slot);
            npc_result = npc_result | npc_index;
        }
        npc_slot = npc_slot + 1 & 0xffff;
        shifted_value_next = npc_slot << 1;
    } while (npc_slot < 0x14);
    return npc_result;
}

/**
 * 遍历当前场景敌人并推进各自动作。
 */
uint32_t enemies_update(void)
{
    int absolute_delta;
    uint32_t tile_value;
    int absolute_delta_next;
    uint32_t remainder;
    uint32_t enemy_slot;
    uint32_t npc_result;

    npc_result = 0;
    enemy_slot = 0;
    absolute_delta = 0;
    do {
        absolute_delta = absolute_delta * 0x10 + enemy_slot * 0x15;
        if (((((&g_enemies_id)[absolute_delta * 4] != 0) &&
              ((&g_enemies_health)[absolute_delta * 4] != 0)) &&
             (absolute_delta_next = integer_absolute(
                  (int)g_actors_world_x - (int)(short)(&g_enemies_world_x)[absolute_delta * 4]),
              absolute_delta_next < 0x2bd)) &&
            (absolute_delta = integer_absolute(
                 (int)g_actors_world_y - (int)(short)(&g_enemies_world_y)[absolute_delta * 4]),
             absolute_delta < 0x191)) {
            remainder = enemy_update_action(enemy_slot);
            npc_result = npc_result | remainder;
        }
        enemy_slot = enemy_slot + 1 & 0xffff;
        absolute_delta = enemy_slot << 1;
    } while (enemy_slot < 5);
    remainder = ((uint32_t)g_frame_counter * 10) % 0x32;
    enemy_slot = remainder + 5;
    do {
        if (0x31 < enemy_slot) {
            return npc_result;
        }
        if ((((&g_enemies_id)[enemy_slot * 0xd4] != 0) &&
             ((&g_enemies_health)[enemy_slot * 0xd4] != 0)) &&
            ((absolute_delta = integer_absolute(
                  (int)g_actors_world_x - (int)(short)(&g_enemies_world_x)[enemy_slot * 0xd4]),
              absolute_delta < 0x2bd &&
                  (absolute_delta = integer_absolute(
                       (int)g_actors_world_y - (int)(short)(&g_enemies_world_y)[enemy_slot * 0xd4]),
                   absolute_delta < 0x191)))) {
            tile_value = enemy_update_action(enemy_slot);
            npc_result = npc_result | tile_value;
        }
        enemy_slot = enemy_slot + 1 & 0xffff;
    } while (enemy_slot < remainder + 0xf);
    return npc_result;
}

/**
 * 推进单个角色的移动、朝向及动画帧。
 */
static uint32_t npc_update_animation(uint32_t npc_slot)
{
    uint8_t npc_term;
    uint32_t npc_slot_next;
    uint32_t npc_result;

    npc_slot_next = npc_slot & 0xffff;
    npc_term = (&g_npcs_record_field_14)[npc_slot_next * 0x5c];
    npc_result = 0;
    if (npc_term == 1) {
        npc_result = npc_update_walk_frame(npc_slot_next);
    } else if (npc_term < 2) {
        if (npc_term == 0) {
            npc_update_sprite_descriptor(npc_slot_next);
            npc_result = 0;
        }
    } else if ((npc_term != 3) && (npc_term == 5)) {
        npc_result = npc_update_idle_frame(npc_slot_next);
    }
    return npc_result;
}

/**
 * 按行走方向推进角色位置和动画帧。
 */
static uint32_t npc_update_walk_frame(uint32_t npc_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t padding_before_column_delta[4];
            uint16_t column_delta;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row_delta[6];
            uint16_t row_delta;
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), column_delta) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row_delta) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    int npc_term;
    uint32_t npc_slot_next;

    npc_slot_next = npc_slot & 0xffff;
    npc_term = npc_slot_next * 0x5c;
    if (*(short *)(&g_npcs_record_field_26 + npc_term) != 0) {
        *(short *)(&g_npcs_record_field_26 + npc_term) =
            *(short *)(&g_npcs_record_field_26 + npc_term) + -1;
        return 1;
    }
    *(uint16_t *)(&g_npcs_record_field_26 + npc_term) = 1;
    if ((&g_npcs_record_field_12)[npc_term] == '\0') {
        (&g_npcs_record_field_14)[npc_term] = 0;
        return 1;
    }
    if (((&g_npcs_record_field_24)[npc_term] == '\0') &&
        ((&g_npcs_record_field_25)[npc_term] == '\0')) {
    continue_npcs:
        (&g_npcs_record_field_12)[npc_slot_next * 0x5c] =
            (&g_npcs_record_field_12)[npc_slot_next * 0x5c] + -1;
        npc_move_step(npc_slot_next);
    } else {
        direction_to_tile_delta((&g_npcs_record_field_10)[npc_term], &locals.column_delta,
                                &locals.row_delta);
        locals.row_delta = locals.row_delta + *(short *)(&g_npcs_world_y + npc_term);
        locals.column_delta = locals.column_delta + *(short *)(&g_npcs_world_x + npc_term);
        map_world_to_tile(locals.column_delta, locals.row_delta, &locals.tile_x, &locals.tile_y);
        if (((int)((uint32_t)*(uint16_t *)(&g_npcs_record_field_20 + npc_term) -
                   (uint32_t)(uint8_t)(&g_npcs_record_field_24)[npc_term]) <=
             (int)(short)locals.tile_x) &&
            ((int)(short)locals.tile_x <=
             (int)((uint32_t)*(uint16_t *)(&g_npcs_record_field_20 + npc_term) +
                   (uint32_t)(uint8_t)(&g_npcs_record_field_24)[npc_term]))) {
            if (((int)((uint32_t)*(uint16_t *)(&g_npcs_record_field_22 + npc_term) -
                       (uint32_t)(uint8_t)(&g_npcs_record_field_25)[npc_term]) <=
                 (int)(short)locals.tile_y) &&
                ((int)(short)locals.tile_y <=
                 (int)((uint32_t)*(uint16_t *)(&g_npcs_record_field_22 + npc_term) +
                       (uint32_t)(uint8_t)(&g_npcs_record_field_25)[npc_term])))
                goto continue_npcs;
        }
        (&g_npcs_record_field_14)[npc_slot_next * 0x5c] = 0;
        (&g_npcs_record_field_12)[npc_slot_next * 0x5c] = 0;
    }
    return 1;
}

/**
 * 处理角色空闲动画及随机朝向。
 */
static uint32_t npc_update_idle_frame(uint32_t npc_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    H1GuiApi *tile_value;
    uint32_t npc_term;
    H1GuiApi_random_next_Fn *tile_value_next;
    uint32_t random_value;
    int remainder;
    int absolute_delta;
    uint32_t random_value_next;

    random_value_next = npc_slot & 0xffff;
    remainder = random_value_next * 0x5c;
    if (((&g_npcs_record_field_24)[remainder] == '\0') &&
        ((&g_npcs_record_field_25)[remainder] == '\0')) {
    continue_npcs:
        random_value = (*h1_gui->random_next)();
        npc_term = random_value + 7;
        if (-1 < (int)random_value) {
            npc_term = random_value;
        }
        absolute_delta = integer_absolute(random_value + ((int)npc_term >> 3) * -8);
        (&g_npcs_record_field_10)[remainder] = (char)absolute_delta;
    } else {
        map_world_to_tile(*(short *)(&g_npcs_world_x + remainder),
                          *(short *)(&g_npcs_world_y + remainder), &locals.tile_x, locals.tile_y);
        if (((int)((uint32_t)*(uint16_t *)(&g_npcs_record_field_20 + remainder) -
                   (uint32_t)(uint8_t)(&g_npcs_record_field_24)[remainder]) <=
             (int)(uint32_t)locals.tile_x) &&
            ((uint32_t)locals.tile_x <=
             (uint32_t)*(uint16_t *)(&g_npcs_record_field_20 + remainder) +
                 (uint32_t)(uint8_t)(&g_npcs_record_field_24)[remainder])) {
            if (((int)((uint32_t)*(uint16_t *)(&g_npcs_record_field_22 + remainder) -
                       (uint32_t)(uint8_t)(&g_npcs_record_field_25)[remainder]) <=
                 (int)(uint32_t)locals.tile_y[0]) &&
                ((uint32_t)locals.tile_y[0] <=
                 (uint32_t)*(uint16_t *)(&g_npcs_record_field_22 + remainder) +
                     (uint32_t)(uint8_t)(&g_npcs_record_field_25)[remainder]))
                goto continue_npcs;
        }
        remainder = random_value_next * 0x5c;
        npc_term = direction_between_world_points(locals.tile_x, locals.tile_y[0],
                                                  *(short *)(&g_npcs_record_field_20 + remainder),
                                                  *(short *)(&g_npcs_record_field_22 + remainder));
        (&g_npcs_record_field_10)[remainder] = (char)npc_term;
    }
    absolute_delta = random_value_next * 0x5c;
    random_value_next = (*h1_gui->random_next)();
    remainder = integer_absolute((int)random_value_next % 400);
    tile_value = h1_gui;
    (&g_npcs_record_field_12)[absolute_delta] =
        ((&g_npcs_record_field_24)[absolute_delta] + (&g_npcs_record_field_25)[absolute_delta]) *
        '\x04';
    tile_value_next = tile_value->random_next;
    *(short *)(&g_npcs_record_field_16 + absolute_delta) = (short)remainder + 200;
    random_value_next = (*tile_value_next)();
    remainder = integer_absolute((int)random_value_next % 2);
    (&g_npcs_record_field_14)[absolute_delta] = (char)remainder;
    return 1;
}

/**
 * 根据角色动作刷新图片帧描述。
 * 修改状态：k_world_npcs_data_next。
 */
static uint32_t npc_update_sprite_descriptor(uint32_t npc_slot)
{
    uint32_t npc_term;
    uint32_t npc_term_next;
    int masked_value;

    masked_value = (npc_slot & 0xffff) * 0x5c;
    npc_term = entity_descriptor_get(*(short *)(&g_npcs_record_field_1e + masked_value));
    npc_term_next = 0;
    if (npc_term != 0) {
        npc_term_next = image_count_grid_frames((uint32_t)*(uint16_t *)(npc_term + 8),
                                                (uint32_t)*(uint16_t *)(npc_term + 4),
                                                (uint32_t)*(uint16_t *)(npc_term + 6), 1);
        if (3 < (npc_term_next & 0xff) >> 3) {
            if (*(short *)(&g_npcs_record_field_16 + masked_value) == 0) {
                (&g_npcs_record_field_14)[masked_value] = 5;
                return 5;
            }
            *(short *)(&g_npcs_record_field_16 + masked_value) =
                *(short *)(&g_npcs_record_field_16 + masked_value) + -1;
        }
        masked_value = (npc_slot & 0xffff) * 0x5c;
        if (((&g_npcs_record_field_15)[masked_value] & 1) == 0) {
            (&g_npcs_record_field_15)[masked_value] = 1;
            *(uint16_t *)(&g_npcs_record_field_26 + masked_value) = 10;
            k_world_npcs_data_next = '\x01';
            (&g_npcs_record_field_11)[masked_value] = 0;
        }
        if (*(uint16_t *)(&g_npcs_record_field_26 + masked_value) == 0) {
            if (k_world_npcs_data_next == '\x01') {
                if ('\x01' < (char)(&g_npcs_record_field_11)[masked_value]) {
                    k_world_npcs_data_next = 2;
                    return 2;
                }
                npc_term_next = (uint8_t)(&g_npcs_record_field_11)[masked_value] + 1;
            } else {
                if ((char)(&g_npcs_record_field_11)[masked_value] < 1) {
                    k_world_npcs_data_next = 1;
                    return (int)(char)(&g_npcs_record_field_11)[masked_value];
                }
                npc_term_next = (uint8_t)(&g_npcs_record_field_11)[masked_value] - 1;
            }
            (&g_npcs_record_field_11)[masked_value] = (char)npc_term_next;
            *(uint16_t *)(&g_npcs_record_field_26 + masked_value) = 10;
        } else {
            npc_term_next = *(uint16_t *)(&g_npcs_record_field_26 + masked_value) - 1;
            *(short *)(&g_npcs_record_field_26 + masked_value) = (short)npc_term_next;
        }
    }
    return npc_term_next;
}

/**
 * 执行角色移动一步并更新碰撞与绘制顺序。
 */
uint32_t npc_move_step(uint32_t npc_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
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
            uint16_t column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[2];
            uint16_t row;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), column_delta) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row_delta) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 2, "local record offset");
    char npc_flag;
    short npc_term;
    short npc_term_next;
    uint32_t sprite_descriptor;
    int npc_term_previous;
    int masked_value;

    masked_value = (npc_slot & 0xffff) * 0x5c;
    if (((&g_npcs_record_field_15)[masked_value] & 2) == 0) {
        (&g_npcs_record_field_15)[masked_value] = 2;
        (&g_npcs_record_field_11)[masked_value] = 3;
    }
    npc_flag = (&g_npcs_record_field_11)[masked_value];
    (&g_npcs_record_field_11)[masked_value] = npc_flag + '\x01';
    if ('\n' < (char)(npc_flag + '\x01')) {
        (&g_npcs_record_field_11)[masked_value] = 3;
    }
    sprite_descriptor = world_move_entity_step((&g_npcs_record_field_10)[masked_value],
                                               *(short *)(&g_npcs_world_x + masked_value),
                                               *(short *)(&g_npcs_world_y + masked_value));
    if (sprite_descriptor == 0) {
        sprite_descriptor = 0;
        (&g_npcs_record_field_12)[masked_value] = 0;
    } else {
        if (sprite_descriptor == 1) {
            direction_to_tile_delta((&g_npcs_record_field_10)[masked_value], &locals.column_delta,
                                    locals.row_delta);
        } else {
            direction_to_pixel_step((&g_npcs_record_field_10)[masked_value], &locals.column_delta,
                                    locals.row_delta, (char)sprite_descriptor + -1);
        }
        masked_value = (npc_slot & 0xffff) * 0x5c;
        map_world_to_tile(*(short *)(&g_npcs_world_x + masked_value),
                          *(short *)(&g_npcs_world_y + masked_value), &locals.tile_x,
                          &locals.tile_y);
        npc_term = *(short *)(&g_npcs_world_x + masked_value);
        npc_term_next = *(short *)(&g_npcs_world_y + masked_value);
        *(uint16_t *)(&g_npcs_world_x + masked_value) = npc_term + locals.column_delta;
        *(uint16_t *)(&g_npcs_world_y + masked_value) = npc_term_next + locals.row_delta[0];
        map_world_to_tile(npc_term + locals.column_delta, npc_term_next + locals.row_delta[0],
                          &locals.column, &locals.row);
        if ((locals.tile_x == locals.column) && (locals.tile_y == locals.row)) {
            sprite_descriptor = 1;
        } else {
            world_clear_entity_tile(locals.tile_x, locals.tile_y);
            render_order_remove_object(*(short *)(&g_npcs_record_field_18 + masked_value));
            sprite_descriptor =
                entity_descriptor_get(*(short *)(&g_npcs_record_field_1e + masked_value));
            npc_term_previous =
                render_order_add_object('\x05', locals.column, locals.row, sprite_descriptor,
                                        (uint32_t)(&g_npcs_record_field_4 + masked_value));
            *(short *)(&g_npcs_record_field_18 + masked_value) = (short)npc_term_previous;
            world_mark_entity_tile(locals.column, locals.row);
            sprite_descriptor = 1;
        }
    }
    return sprite_descriptor;
}

/**
 * 在场景角色上方绘制姓名和文字提示。
 */
uint32_t npcs_draw_names(void)
{
    uint32_t y;
    int text_length;
    uint32_t masked_value;
    int npc_term;
    uint32_t x;
    uint32_t masked_value_next;
    char *text;

    masked_value_next = 0;
    do {
        npc_term = masked_value_next * 0x5c;
        if ((&g_npcs_id)[masked_value_next * 0x2e] != 0) {
            text = &g_npcs_record_field_4 + npc_term;
            y = entity_descriptor_get(*(short *)(&g_npcs_record_field_1e + npc_term));
            if (y != 0) {
                text_length = string_length(text);
                masked_value = text_length * 3 & 0xff;
                x = (int)((((uint32_t)*(uint16_t *)(&g_npcs_world_x + npc_term) -
                            (uint32_t)g_camera_x) -
                           masked_value) *
                          0x10000) >>
                    0x10;
                y = (int)(((((uint32_t)*(uint16_t *)(&g_npcs_world_y + npc_term) -
                             (uint32_t)g_camera_y) -
                            (uint32_t)*(uint16_t *)(y + 2)) +
                           -0x14) *
                          0x10000) >>
                    0x10;
                if (((((int)x < map_view_right(&g_sdl_runtime)) && ((int)y < map_view_bottom(&g_sdl_runtime))) &&
                     (map_view_left(&g_sdl_runtime) - 1 < (int)(x + masked_value * 2))) &&
                    (map_view_top(&g_sdl_runtime) - 1 < (int)(y + 0x14))) {
                    (*h1_gui->text_foreground_set)(0, g_map_canvas);
                    (*h1_gui->text_draw_mode)((int)((x + 1) * 0x10000) >> 0x10,
                                              (int)((y + 1) * 0x10000) >> 0x10, (uint32_t)text,
                                              g_map_canvas, 1);
                    (*h1_gui->text_foreground_set)(0x15f9fc, g_map_canvas);
                    (*h1_gui->text_draw_mode)(x, y, (uint32_t)text, g_map_canvas, 1);
                }
            }
        }
        y = masked_value_next + 1;
        masked_value_next = y & 0xff;
    } while (masked_value_next < 0x14);
    return y;
}

/**
 * 遍历角色槽并分派逐帧动作。
 */
uint32_t npcs_update_actions(void)
{
    int shifted_value;
    uint32_t npc_slot;

    npc_slot = 1;
    shifted_value = 0x40;
    do {
        shifted_value = shifted_value * 4 + npc_slot * -5;
        if (((&g_actors_id)[shifted_value * 4] != 0) &&
            ((&g_actors_record_field_3)[shifted_value * 8] == '\x02')) {
            npc_update_action(npc_slot);
        }
        npc_slot = npc_slot + 1 & 0xff;
        shifted_value = npc_slot << 6;
    } while (npc_slot < 5);
    return 1;
}

/**
 * 清空指定角色记录。
 */
uint32_t npc_remove(uint32_t npc_slot)
{
    uint8_t *masked_value;

    masked_value = bytes_fill((uint8_t *)(&g_npcs_id + (npc_slot & 0xff) * 0x2e), '\0', 0x5c);
    return (uint32_t)masked_value;
}

/**
 * 将指定角色标记为隐藏。
 */
uint32_t npc_hide(uint32_t npc_slot)
{
    int masked_value;

    masked_value = (npc_slot & 0xff) * 0x5c;
    (&g_npcs_record_field_11)[masked_value] = (&g_npcs_record_field_11)[masked_value] + '\x01';
    return (uint32_t)(&g_npcs_record_field_8 + masked_value);
}

/**
 * 清空场景中全部角色记录。
 */
uint32_t npcs_clear(void)
{
    int shifted_value;
    uint32_t npc_index;

    npc_index = 0;
    shifted_value = 0;
    do {
        bytes_fill((uint8_t *)(&g_npcs_id + npc_index * 0xe + shifted_value * 0x10), '\0', 0x5c);
        npc_index = npc_index + 1 & 0xff;
        shifted_value = npc_index << 1;
    } while (npc_index < 0x14);
    return 0;
}

/**
 * 按角色编号搜索角色槽。
 */
char npc_find_by_id(short actor_id, uint8_t *slot_out)
{
    uint32_t npc_index;
    char npc_result;

    npc_result = '\0';
    npc_index = 0;
    do {
        if ((&g_npcs_id)[npc_index * 0x2e] == actor_id) {
            *slot_out = (uint8_t)npc_index;
            npc_result = npc_result + '\x01';
        }
        npc_index = npc_index + 1 & 0xff;
    } while (npc_index < 0x14);
    return npc_result;
}
