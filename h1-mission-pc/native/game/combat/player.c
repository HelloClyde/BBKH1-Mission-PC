/** @file player.c
 * combat/player：按职责组织的原生 C 实现。
 */
#include "game/combat/player.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/character/progression.h"
#include "game/character/stats.h"
#include "game/combat/damage.h"
#include "game/items/generation.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/skills/casting.h"
#include "game/world/loot.h"
#include "game/world/movement.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"

static uint32_t player_update_melee_attack(uint32_t actor_slot);
static uint32_t enemy_drop_loot(uint32_t reserved, int enemy_address);
static uint32_t player_update_casting(uint32_t actor_slot);

/**
 * 检测近战目标并推进普通攻击状态。
 */
static uint32_t player_update_melee_attack(uint32_t actor_slot)
{
    char player_flag;
    uint32_t player_value;
    uint32_t player_result;
    int player_term;
    uint32_t actor_slot_next;

    actor_slot_next = actor_slot & 0xff;
    player_term = actor_slot_next * 0x7d8;
    if ((*(uint16_t *)(&g_actors_record_field_4e + player_term) / 0x14 < 7) &&
        ((int)(uint32_t)(uint8_t)(&g_actors_direction)[player_term] <
         (int)(6 - *(uint16_t *)(&g_actors_record_field_4e + player_term) / 0x14))) {
        player_result = 1;
        (&g_actors_direction)[player_term] = (&g_actors_direction)[player_term] + 1;
    } else {
        player_term = actor_slot_next * 0x7d8;
        if (((&g_actors_record_field_aa)[player_term] & 4) == 0) {
            (&g_actors_record_field_aa)[player_term] = 4;
            (&g_actors_record_field_89)[player_term] = 0xb;
            (&g_actors_record_field_ab)[player_term] = 1;
            (&g_actors_record_field_91)[player_term] = 1;
        }
        if ((char)(&g_actors_record_field_ab)[player_term] < '\x01') {
            player_flag = (&g_actors_record_field_89)[player_term] + '\x01';
            (&g_actors_record_field_89)[player_term] = player_flag;
            (&g_actors_record_field_91)[player_term] = 1;
            (&g_actors_record_field_ab)[player_term] = 1;
            if (player_flag == '\x10') {
                player_value = player_find_attack_target(actor_slot_next);
                player_result = 0;
                if (player_value != 0xffff) {
                    (&g_actors_direction)[player_term] = 1;
                    player_resolve_hit((uint32_t)(&g_actors_id + actor_slot_next * 0x3ec),
                                       (uint32_t)(&g_enemies_id + player_value * 0xd4), '\0');
                    player_result = 1;
                }
            } else {
                if ('\x10' < player_flag) {
                    (&g_actors_record_field_91)[player_term] = 1;
                    (&g_actors_record_field_ab)[player_term] = 10;
                    (&g_actors_record_field_a2)[player_term] = 2;
                    (&g_actors_record_field_89)[player_term] = 0;
                    (&g_actors_selected_skill)[player_term] = 0;
                    (&g_actors_record_field_aa)[player_term] = 1;
                }
                player_result = 1;
            }
        } else {
            player_result = 0;
            (&g_actors_record_field_ab)[player_term] =
                (&g_actors_record_field_ab)[player_term] + -1;
        }
    }
    return player_result;
}

/**
 * 计算玩家对目标的命中和伤害并应用结果。
 */
uint32_t player_resolve_hit(uint32_t actor_slot, uint32_t enemy_slot, uint8_t attack_kind)
{
    int damage;
    uint32_t hit_chance;

    damage = combat_roll_player_damage(actor_slot, enemy_slot, attack_kind);
    hit_chance = combat_player_hit_chance(actor_slot, enemy_slot);
    hit_chance = enemy_apply_damage(actor_slot, enemy_slot, (short)damage, hit_chance);
    return hit_chance;
}

/**
 * 扣除敌人生命，处理死亡、经验和剧情入口。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * 修改状态：g_map_redraw_required。
 */
uint32_t enemy_apply_damage(uint32_t reserved, int enemy_address, short damage, uint32_t hit_chance)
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
    uint32_t random_value;
    int remainder;
    short world_x;

    random_value = (*h1_gui->random_next)();
    remainder = integer_absolute((int)random_value % 100);
    random_value = 0;
    if (remainder < (int)(hit_chance & 0xffff)) {
        if ((int)(uint32_t)*(uint16_t *)(enemy_address + 0x18) < (int)damage) {
            *(uint16_t *)(enemy_address + 0x18) = 0;
        } else {
            *(uint16_t *)(enemy_address + 0x18) = *(uint16_t *)(enemy_address + 0x18) - damage;
        }
        random_value = (uint32_t)*(uint16_t *)(enemy_address + 0x18);
        if (random_value == 0) {
            *(uint8_t *)(enemy_address + 0x2d) = 7;
            *(uint8_t *)(enemy_address + 0x39) = 1;
            *(uint8_t *)(enemy_address + 0x34) = 200;
            audio_play_effect((uint32_t)*(uint16_t *)(enemy_address + 0x44), 2,
                              &g_ui_inventory_state, '\x01');
            actor_award_experience(-0x7c3399e0, enemy_address);
            actor_try_level_up(-0x7c3399e0);
            if (*(char *)(enemy_address + 8) == '\x02') {
                enemy_drop_loot(0x83cc6620, enemy_address);
                world_x = *(short *)(enemy_address + 0x178);
            } else {
                world_x = *(short *)(enemy_address + 0x178);
            }
            if (world_x == 0) {
                world_x = *(short *)(enemy_address + 0x40);
            } else {
                script_run_scenario_entry((uint32_t)*(uint8_t *)(enemy_address + 0x178));
                world_x = *(short *)(enemy_address + 0x40);
            }
            map_world_to_tile(world_x, *(short *)(enemy_address + 0x42), &locals.tile_x,
                              locals.tile_y);
            world_clear_entity_tile(locals.tile_x, locals.tile_y[0]);
            render_order_remove_object(*(short *)(enemy_address + 0x3e));
            random_value = 1;
            g_map_redraw_required = 1;
        }
    }
    return random_value;
}

/**
 * 根据敌人掉落表生成物品与声音事件。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * 修改状态：g_actors_money。
 */
static uint32_t enemy_drop_loot(uint32_t reserved, int enemy_address)
{
    short player_term;
    uint16_t player_term_next;
    int remainder;
    uint32_t item_definition;
    uint32_t random_value;
    uint32_t random_value_next;

    random_value_next = 0;
    remainder = 0;
    do {
        player_term = *(short *)(remainder + enemy_address + 0x170);
        if (player_term != 0) {
            item_definition = 1;
            random_value = 4;
            while (player_term != *(short *)((int)&g_combat_player_state + random_value)) {
                item_definition = item_definition + 1 & 0xff;
                random_value = item_definition << 2;
                if (0x31 < item_definition) {
                    return random_value;
                }
            }
            if (0x31 < item_definition) {
                return 0;
            }
            player_term_next = (&g_combat_player_state_next)[item_definition * 2];
            random_value = (*h1_gui->random_next)();
            remainder = integer_absolute((int)random_value % 100);
            if (remainder < (int)(uint32_t)player_term_next) {
                random_value =
                    item_generate((uint32_t)(&g_combat_player_state)[item_definition * 2]);
                loot_queue_add_item((uint16_t)random_value);
                item_definition = item_definition_get(random_value);
                if (item_definition != 0) {
                    audio_play_positional_effect((uint16_t)random_value, item_definition, 0,
                                                 &g_ui_inventory_state);
                }
            }
        }
        random_value_next = random_value_next + 1 & 0xff;
        remainder = random_value_next << 1;
        if (2 < random_value_next) {
            random_value = (uint32_t)g_combat_player_state_next;
            random_value_next = (*h1_gui->random_next)();
            remainder = integer_absolute((int)random_value_next % 100);
            random_value_next = 0;
            if ((remainder < (int)random_value) &&
                (random_value_next = 0, g_combat_player_state != 0)) {
                random_value_next = (*h1_gui->random_next)();
                if (g_combat_player_state == 0) {
                    trap(7);
                }
                random_value_next =
                    integer_absolute((int)random_value_next % (int)(uint32_t)g_combat_player_state);
                if ((random_value_next & 0xffff) != 0) {
                    audio_play_music_resource(0x2712);
                    remainder = g_actors_money + (random_value_next & 0xffff);
                    random_value_next = (uint32_t)(999999999 < remainder);
                    g_actors_money = 999999999;
                    if (random_value_next == 0) {
                        g_actors_money = remainder;
                    }
                }
            }
            return random_value_next;
        }
    } while (true);
}

/**
 * 根据玩家位置和朝向搜索近战目标。
 */
uint32_t player_find_attack_target(uint32_t actor_slot)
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
    int player_term;
    uint32_t player_index;
    int player_term_next;
    int shifted_value;

    player_index = actor_slot & 0xff;
    map_world_to_tile((&g_actors_world_x)[player_index * 0x3ec],
                      (&g_actors_world_y)[player_index * 0x3ec], &locals.tile_x, &locals.tile_y);
    world_find_entity_at_tile((int *)&locals.column,
                              (&g_actors_animation_frame)[player_index * 0x7d8], locals.tile_y);
    locals.tile_x = locals.tile_x + locals.column;
    shifted_value = (int)(short)locals.tile_x;
    locals.tile_y = locals.tile_y + locals.saved_value;
    if (((-1 < shifted_value) &&
         (player_term_next = (int)(short)locals.tile_y, -1 < player_term_next)) &&
        (player_index = (uint32_t)FIELD2(g_map_dimensions_word, 2),
         shifted_value <= (int)(player_index - 1))) {
        if (player_term_next <= (int)(g_map_rows - 1)) {
            shifted_value = player_term_next * player_index + shifted_value;
            player_term_next = shifted_value;
            if ((*(uint16_t *)(shifted_value * 4 + g_map_tiles + 2) & 0x2000) == 0) {
                player_term_next = shifted_value + locals.saved_value_next;
                player_term = player_index * g_map_rows;
                if (player_term_next < 1) {
                    return 0xffff;
                }
                if (player_term <= player_term_next) {
                    return 0xffff;
                }
                if ((*(uint16_t *)(player_term_next * 4 + g_map_tiles + 2) & 0x2000) == 0) {
                    player_term_next = shifted_value + locals.saved_value_previous;
                    if (player_term_next < 1) {
                        return 0xffff;
                    }
                    if (player_term <= player_term_next) {
                        return 0xffff;
                    }
                    if ((*(uint16_t *)(player_term_next * 4 + g_map_tiles + 2) & 0x2000) == 0) {
                        return 0xffff;
                    }
                }
            }
            player_index = 0;
            if (-1 < player_term_next) {
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 0x10 + player_index * 0x15;
                    if ((&g_enemies_id)[shifted_value * 4] != 0) {
                        if (((&g_enemies_health)[shifted_value * 4] != 0) &&
                            (map_world_to_tile((&g_enemies_world_x)[shifted_value * 4],
                                               (&g_enemies_world_y)[shifted_value * 4],
                                               &locals.tile_x_next, &locals.tile_y_next),
                             player_term_next ==
                                 (int)(short)locals.tile_y_next *
                                         (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                                     (int)(short)locals.tile_x_next)) {
                            return player_index;
                        }
                    }
                    player_index = player_index + 1 & 0xffff;
                    shifted_value = player_index << 1;
                } while (player_index < 0x32);
            }
        }
    }
    return 0xffff;
}

/**
 * 更新玩家技能释放与攻击动作。
 */
static uint32_t player_update_casting(uint32_t actor_slot)
{
    char player_flag;
    bool player_term;
    int player_term_next;
    uint32_t player_value;
    int player_term_previous;
    uint32_t masked_value;

    masked_value = actor_slot & 0xff;
    player_term_previous = masked_value * 0x7d8;
    if ((&g_actors_record_field_3)[player_term_previous] == '\x01') {
        if ((uint32_t)(uint8_t)(&g_actors_record_field_82)[player_term_previous] <=
            (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous]) {
            return 0;
        }
        player_term_previous =
            player_term_previous +
            (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous] * 0x48;
        if ((&g_actors_skills)[player_term_previous] == '\x01') {
            player_term = (uint16_t)(&g_actors_spirit)[masked_value * 0x3ec] <
                          *(uint16_t *)(&g_actors_record_field_21c + player_term_previous);
        } else {
            if ((&g_actors_skills)[player_term_previous] != '\x02')
                goto continue_player;
            player_term = (uint16_t)(&g_actors_skill)[masked_value * 0x3ec] <
                          *(uint16_t *)(&g_actors_record_field_21c + player_term_previous);
        }
        if (player_term) {
            return 1;
        }
    }
continue_player:
    player_term_previous = masked_value * 0x7d8;
    player_value = (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous];
    if ((&g_actors_record_field_206)[player_value * 0x24 + masked_value * 0x3ec] == 0) {
        (&g_actors_record_field_206)[player_value * 0x24 + masked_value * 0x3ec] = 1;
        player_value = (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous];
    }
    (&g_actors_record_field_20a)[player_term_previous + player_value * 0x48] = 1;
    (&g_actors_record_field_208)
        [player_term_previous +
         (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous] * 0x48] = 0;
    (&g_actors_record_field_209)
        [player_term_previous +
         (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous] * 0x48] = 0;
    if (((&g_actors_record_field_aa)[player_term_previous] & 8) == 0) {
        (&g_actors_record_field_aa)[player_term_previous] = 8;
        (&g_actors_record_field_89)[player_term_previous] = 0x11;
        (&g_actors_record_field_91)[player_term_previous] = 1;
        (&g_actors_record_field_ab)[player_term_previous] = 1;
    }
    if ((char)(&g_actors_record_field_ab)[player_term_previous] < '\x01') {
        player_flag = (&g_actors_record_field_89)[player_term_previous];
        (&g_actors_record_field_ab)[player_term_previous] = 1;
        (&g_actors_record_field_89)[player_term_previous] = player_flag + '\x01';
        (&g_actors_record_field_91)[player_term_previous] = 1;
        if ((char)(player_flag + '\x01') < '\x14') {
            masked_value = 1;
        } else {
            (&g_actors_record_field_20a)
                [player_term_previous +
                 (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous] * 0x48] = 2;
            actor_rebuild_spirit_attack((int)(&g_actors_id + masked_value * 0x3ec));
            skill_cast(
                (int)(&g_actors_record_field_204 +
                      (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous] * 0x24 +
                      masked_value * 0x3ec),
                (&g_actors_world_x)[masked_value * 0x3ec],
                (&g_actors_world_y)[masked_value * 0x3ec],
                (&g_actors_record_field_8d)[player_term_previous],
                (int)(&g_actors_id + masked_value * 0x3ec));
            (&g_actors_selected_skill)[player_term_previous] = 0;
            player_term_next =
                player_term_previous +
                (uint32_t)(uint8_t)(&g_actors_selected_weapon)[player_term_previous] * 0x48;
            if ((&g_actors_record_field_232)[player_term_next] == '\0') {
                (&g_actors_record_field_91)[player_term_previous] = 1;
                (&g_actors_record_field_ab)[player_term_previous] = 10;
                (&g_actors_record_field_89)[player_term_previous] = 0;
                (&g_actors_record_field_aa)[player_term_previous] = 1;
            } else if ((&g_actors_record_field_235)[player_term_next] == '\x03') {
                (&g_actors_record_field_91)[player_term_previous] = 1;
                (&g_actors_record_field_aa)[player_term_previous] = 1;
                (&g_actors_record_field_89)[player_term_previous] = 0;
            } else {
                (&g_actors_record_field_89)[player_term_previous] =
                    (&g_actors_record_field_89)[player_term_previous] + -1;
            }
            (&g_actors_record_field_a2)[masked_value * 0x7d8] = 2;
            masked_value = 1;
        }
    } else {
        masked_value = 0;
        (&g_actors_record_field_ab)[player_term_previous] =
            (&g_actors_record_field_ab)[player_term_previous] + -1;
    }
    return masked_value;
}

/**
 * 推进技能动作帧，并在命中帧应用技能。
 * 修改状态：k_combat_player_data。
 */
uint32_t player_update_skill_animation(void)
{
    short player_term;
    uint16_t player_term_next;
    int shifted_value;
    int shifted_value_next;
    uint32_t player_value;
    uint32_t player_value_next;
    int player_term_previous;
    uint32_t player_index;
    uint32_t player_index_next;
    int shifted_value_previous;

    player_index_next = 0;
    shifted_value_previous = 0;
    do {
        shifted_value = shifted_value_previous * 4 + player_index_next * -5;
        if (((&g_actors_id)[shifted_value * 4] != 0) &&
            ((&g_actors_health)[shifted_value * 4] != 0)) {
            player_index = 0;
            shifted_value_next = 0;
            do {
                shifted_value_next = shifted_value_next + player_index;
                player_term_previous = shifted_value * 8 + shifted_value_next * 8;
                if ((&g_actors_record_field_204)[shifted_value_next * 4 + shifted_value * 4] != 0) {
                    player_term =
                        (&g_actors_record_field_206)[shifted_value_next * 4 + shifted_value * 4];
                    if ((player_term != 0) &&
                        (player_term_next =
                             *(uint16_t *)(&g_actors_record_field_21a + shifted_value * 8 +
                                           shifted_value_next * 8),
                         (&g_actors_record_field_206)[shifted_value_next * 4 + shifted_value * 4] =
                             player_term + 1,
                         player_term_next <= (uint16_t)(player_term + 1U))) {
                        (&g_actors_record_field_206)[shifted_value_next * 4 + shifted_value * 4] =
                            0;
                    }
                    if (1 < (uint8_t)(&g_actors_record_field_20a)[player_term_previous]) {
                        if ((uint8_t)(&g_actors_record_field_209)[player_term_previous] <
                            (uint8_t)(&g_actors_record_field_234)[player_term_previous]) {
                            (&g_actors_record_field_209)[player_term_previous] =
                                (&g_actors_record_field_209)[player_term_previous] + 1;
                        } else {
                            skill_cast((int)(&g_actors_record_field_204 + shifted_value_next * 4 +
                                             shifted_value * 4),
                                       (&g_actors_world_x)[shifted_value * 4],
                                       (&g_actors_world_y)[shifted_value * 4],
                                       (&g_actors_record_field_8d)[shifted_value * 8],
                                       (int)(&g_actors_id + shifted_value * 4));
                        }
                    }
                }
                player_index = player_index + 1 & 0xff;
                shifted_value_next = player_index << 3;
            } while (player_index < 0x14);
            player_value = (uint32_t)k_combat_player_data;
            shifted_value_next = 1;
            shifted_value = 0;
            player_index = 0;
            do {
                player_value_next = player_index;
                shifted_value = (shifted_value_previous * 4 + player_index_next * -5) * 8 +
                                (shifted_value + player_value_next) * 8;
                if ((&g_actors_record_field_235)[shifted_value] != '\x03') {
                    if ((&g_actors_record_field_20a)[shifted_value] != '\0') {
                        shifted_value_next = 2;
                        break;
                    }
                    if (player_value == player_value_next) {
                        shifted_value_next = 4;
                        player_value_next = player_value;
                        break;
                    }
                }
                player_index = player_value_next + 1 & 0xff;
                shifted_value = player_index << 3;
                player_value_next = player_value;
            } while (player_index < 0x14);
            k_combat_player_data = (uint8_t)player_value_next;
            if ((shifted_value_next == 4) &&
                (shifted_value_previous = (shifted_value_previous * 4 + player_index_next * -5) * 8,
                 ((&g_actors_record_field_aa)[shifted_value_previous] & 8) != 0)) {
                (&g_actors_record_field_aa)[shifted_value_previous] = 1;
                (&g_actors_record_field_91)[shifted_value_previous] = 1;
                k_combat_player_data = 0xfe;
                (&g_actors_record_field_89)[shifted_value_previous] = 0;
            }
        }
        player_index_next = player_index_next + 1 & 0xffff;
        shifted_value_previous = player_index_next << 6;
    } while (player_index_next < 5);
    player_index_next = 0;
    shifted_value_previous = 0;
    do {
        shifted_value = shifted_value_previous * 0x10 + player_index_next * 0x15;
        if (((&g_enemies_id)[shifted_value * 4] != 0) &&
            ((&g_enemies_health)[shifted_value * 4] != 0)) {
            player_index = 0;
            do {
                shifted_value_next = shifted_value * 8 + player_index * 0x48;
                player_term_previous = shifted_value * 8 + player_index * 0x48;
                if ((&g_enemies_record_field_50)[player_index * 0x24 + shifted_value * 4] != 0) {
                    player_term = *(short *)(&g_enemies_record_field_52 + shifted_value_next);
                    if ((player_term != 0) &&
                        (*(short *)(&g_enemies_record_field_52 + shifted_value_next) =
                             player_term + 1,
                         *(uint16_t *)(&g_enemies_record_field_66 + shifted_value_next) <=
                             (uint16_t)(player_term + 1U))) {
                        *(uint16_t *)(&g_enemies_record_field_52 + shifted_value_next) = 0;
                    }
                    if (1 < (uint8_t)(&g_enemies_record_field_56)[player_term_previous]) {
                        if ((uint8_t)(&g_enemies_record_field_55)[player_term_previous] <
                            (uint8_t)(&g_enemies_record_field_80)[player_term_previous]) {
                            (&g_enemies_record_field_55)[player_term_previous] =
                                (&g_enemies_record_field_55)[player_term_previous] + 1;
                        } else {
                            skill_cast((int)(&g_enemies_record_field_50 + player_index * 0x24 +
                                             shifted_value * 4),
                                       (&g_enemies_world_x)[shifted_value * 4],
                                       (&g_enemies_world_y)[shifted_value * 4],
                                       (&g_enemies_record_field_36)[shifted_value * 8],
                                       (int)(&g_enemies_id + shifted_value * 4));
                        }
                    }
                }
                player_index = player_index + 1 & 0xff;
            } while (player_index < 4);
            player_index = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value + player_index;
                player_index = player_index + 1 & 0xff;
                if ((&g_enemies_record_field_56)[shifted_value_previous * 0x80 +
                                                 player_index_next * 0xa8 + shifted_value * 8] !=
                    '\0')
                    goto continue_player;
                shifted_value = player_index << 3;
            } while (player_index < 4);
            shifted_value_previous = (shifted_value_previous * 0x10 + player_index_next * 0x15) * 8;
            if (((&g_enemies_record_field_35)[shifted_value_previous] & 8) != 0) {
                (&g_enemies_record_field_39)[shifted_value_previous] = 1;
                (&g_enemies_record_field_35)[shifted_value_previous] = 2;
                (&g_enemies_record_field_2d)[shifted_value_previous] = 0;
            }
        }
    continue_player:
        player_index_next = player_index_next + 1 & 0xffff;
        shifted_value_previous = player_index_next << 1;
        if (0x31 < player_index_next) {
            return 1;
        }
    } while (true);
}

/**
 * 依次处理玩家普通攻击和技能施放。
 */
uint32_t player_update_combat(uint32_t actor_slot)
{
    uint32_t actor_slot_next;

    actor_slot_next = actor_slot & 0xff;
    if ((&g_actors_selected_skill)[actor_slot_next * 0x7d8] == '\x01') {
        player_update_melee_attack(actor_slot_next);
    } else if ((&g_actors_selected_skill)[actor_slot_next * 0x7d8] == '\x02') {
        player_update_casting(actor_slot_next);
    }
    return 1;
}
