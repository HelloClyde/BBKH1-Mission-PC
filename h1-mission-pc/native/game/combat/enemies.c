/** @file enemies.c
 * combat/enemies：按职责组织的原生 C 实现。
 */
#include "game/combat/enemies.h"
#include "compat/data_layout.h"
#include "game/character/progression.h"
#include "game/character/stats.h"
#include "game/combat/damage.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/skills/casting.h"
#include "game/ui/dialogs.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/movement.h"
#include "game/world/pathfinding.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"

static uint32_t enemy_update_melee_attack(uint32_t enemy_slot, char attack_kind);
static uint32_t enemy_find_attack_target(uint32_t enemy_slot);
static uint32_t enemy_update_casting(uint32_t enemy_slot);
static uint32_t player_handle_death(void);
static uint32_t enemy_update_combat(uint32_t enemy_slot);
static uint32_t enemy_roll_spawn_parameters(uint16_t *resource_id_out, short *x_out, short *y_out,
                                            uint8_t *direction_out, uint8_t *action_out,
                                            char *flags_out, uint16_t *appearance_out,
                                            uint16_t *script_id_out, short *interaction_id_out,
                                            short *level_out, char *range_x_out, char *range_y_out);
static uint32_t enemy_update_action_timers(uint32_t enemy_slot);
static uint32_t enemy_choose_wander_target(uint32_t enemy_slot);
static uint32_t enemy_seek_player(uint32_t enemy_slot);
static uint32_t enemy_move_step(uint32_t enemy_slot);
static uint32_t enemy_update_chase_target(uint32_t enemy_slot, uint16_t *target_x_out,
                                          uint16_t *target_y_out);
static uint32_t enemy_follow_path(uint32_t enemy_slot);
static uint32_t enemy_update_wander_path(uint32_t enemy_slot);
static uint32_t enemy_choose_attack_direction(uint32_t enemy_slot);
static uint32_t enemy_can_reach_player(uint32_t enemy_slot, short target_column, short target_row);
static uint32_t enemy_target_is_active(uint32_t enemy_slot);

/**
 * 搜索玩家目标并推进敌人的普通攻击。
 * 修改状态：g_actors_record_field_89, g_actors_record_field_91, g_actors_record_field_aa,
 * g_actors_record_field_ab。
 */
static uint32_t enemy_update_melee_attack(uint32_t enemy_slot, char attack_kind)
{
    char enemie_flag;
    uint32_t enemie_value;
    uint32_t remainder;
    int enemie_term;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    enemie_term = enemy_slot_next * 0x1a8;
    if (((((&g_enemies_record_field_35)[enemie_term] & 4) == 0) &&
         (*(uint16_t *)(&g_enemies_record_field_10 + enemie_term) / 0x14 < 7)) &&
        ((int)(uint32_t)(uint8_t)(&g_enemies_record_field_30)[enemie_term] <
         (int)(6 - *(uint16_t *)(&g_enemies_record_field_10 + enemie_term) / 0x14))) {
        enemy_slot_next = 1;
        (&g_enemies_record_field_30)[enemie_term] = (&g_enemies_record_field_30)[enemie_term] + 1;
    } else {
        enemie_term = enemy_slot_next * 0x1a8;
        if (((&g_enemies_record_field_35)[enemie_term] & 4) == 0) {
            (&g_enemies_record_field_35)[enemie_term] = 4;
            (&g_enemies_record_field_2d)[enemie_term] = 4;
            (&g_enemies_record_field_34)[enemie_term] = 1;
            (&g_enemies_record_field_39)[enemie_term] = 1;
        }
        if ((&g_enemies_record_field_34)[enemie_term] == '\0') {
            (&g_enemies_record_field_39)[enemie_term] = 1;
            enemie_flag = (&g_enemies_record_field_2d)[enemie_term] + '\x01';
            (&g_enemies_record_field_2d)[enemie_term] = enemie_flag;
            (&g_enemies_record_field_34)[enemie_term] = 1;
            if (enemie_flag == '\x06') {
                enemie_value = enemy_find_attack_target(enemy_slot_next);
                if (enemie_value == 0xff) {
                    if (attack_kind == '\x03') {
                        (&g_enemies_record_field_39)[enemie_term] = 1;
                        g_actors_record_field_ab = 10;
                        (&g_enemies_record_field_31)[enemie_term] = 2;
                        (&g_enemies_record_field_2d)[enemie_term] = 0;
                        g_actors_record_field_91 = 1;
                        g_actors_record_field_aa = 1;
                        g_actors_record_field_89 = 0;
                    } else if (attack_kind == '\a') {
                        (&g_enemies_record_field_39)[enemie_term] = 1;
                        g_actors_record_field_ab = 10;
                        (&g_enemies_record_field_31)[enemie_term] = 7;
                        (&g_enemies_record_field_2d)[enemie_term] = 0;
                        g_actors_record_field_91 = 1;
                        g_actors_record_field_aa = 1;
                        g_actors_record_field_89 = 0;
                    }
                    enemy_slot_next = 0;
                } else {
                    enemie_term = enemie_value * 0x7d8;
                    if (((((&g_actors_record_field_aa)[enemie_term] & 0xc) == 0) &&
                         (remainder = runtime_random(), (int)remainder % 100 < 0x1e)) &&
                        (((&g_actors_record_field_aa)[enemie_term] & 0x10) == 0)) {
                        (&g_actors_record_field_ab)[enemie_term] = 1;
                        (&g_actors_record_field_aa)[enemie_term] = 0x10;
                        (&g_actors_record_field_89)[enemie_term] = 0x13;
                        (&g_actors_record_field_91)[enemie_term] = 1;
                    }
                    (&g_enemies_record_field_30)[enemy_slot_next * 0x1a8] = 1;
                    enemy_resolve_hit((uint32_t)(&g_enemies_id + enemy_slot_next * 0xd4),
                                      (uint32_t)(&g_actors_id + enemie_value * 0x3ec), '\0');
                    enemy_slot_next = 1;
                }
            } else {
                if ('\x06' < enemie_flag) {
                    (&g_enemies_record_field_35)[enemie_term] = 2;
                    (&g_enemies_record_field_39)[enemie_term] = 1;
                    (&g_enemies_record_field_22)[enemie_term] = 0;
                    (&g_enemies_record_field_2d)[enemie_term] = 0;
                    if ((attack_kind == '\x03') || (attack_kind == '\a')) {
                        (&g_enemies_record_field_31)[enemie_term] = attack_kind;
                    }
                }
                enemy_slot_next = 1;
            }
        } else {
            enemy_slot_next = 0;
            (&g_enemies_record_field_34)[enemie_term] =
                (&g_enemies_record_field_34)[enemie_term] + -1;
        }
    }
    return enemy_slot_next;
}

/**
 * 计算敌人对玩家的命中和伤害并应用结果。
 */
uint32_t enemy_resolve_hit(uint32_t actor_slot, uint32_t enemy_slot, uint8_t attack_kind)
{
    int damage;
    uint32_t hit_chance;

    damage = combat_roll_enemy_damage(enemy_slot, actor_slot, attack_kind);
    hit_chance = combat_enemy_hit_chance(enemy_slot, actor_slot);
    hit_chance = player_apply_damage(actor_slot, enemy_slot, (short)damage, hit_chance);
    return hit_chance;
}

/**
 * 扣除玩家生命并在死亡时进入失败处理。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * 修改状态：g_map_redraw_required。
 */
uint32_t player_apply_damage(uint32_t reserved, int attacker_address, short damage,
                             uint32_t hit_chance)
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

    random_value = (*h1_gui->random_next)();
    remainder = integer_absolute((int)random_value % 100);
    random_value = 0;
    if (remainder < (int)(hit_chance & 0xffff)) {
        if ((int)(uint32_t)*(uint16_t *)(attacker_address + 0x5a) < (int)damage) {
            *(uint16_t *)(attacker_address + 0x5a) = 0;
        } else {
            *(uint16_t *)(attacker_address + 0x5a) =
                *(uint16_t *)(attacker_address + 0x5a) - damage;
        }
        random_value = (uint32_t)*(uint16_t *)(attacker_address + 0x5a);
        if (random_value == 0) {
            *(uint8_t *)(attacker_address + 0x89) = 0x14;
            *(uint8_t *)(attacker_address + 0x91) = 1;
            if (*(char *)(attacker_address + 3) == '\x01') {
                dialog_message_run(0x83c6a490);
                random_value = player_handle_death();
            } else {
                map_world_to_tile(*(short *)(attacker_address + 0xae),
                                  *(short *)(attacker_address + 0xb0), &locals.tile_x,
                                  locals.tile_y);
                world_clear_entity_tile(locals.tile_x, locals.tile_y[0]);
                random_value = render_order_remove_object(*(short *)(attacker_address + 0xac));
                g_map_redraw_required = 1;
            }
        }
    }
    return random_value;
}

/**
 * 根据敌人位置、攻击范围和朝向寻找玩家。
 */
static uint32_t enemy_find_attack_target(uint32_t enemy_slot)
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
    int enemie_term;
    uint32_t enemie_index;
    int enemie_term_next;
    int shifted_value;

    enemie_index = enemy_slot & 0xffff;
    map_world_to_tile((&g_enemies_world_x)[enemie_index * 0xd4],
                      (&g_enemies_world_y)[enemie_index * 0xd4], &locals.tile_x, &locals.tile_y);
    world_find_entity_at_tile((int *)&locals.column,
                              (&g_enemies_record_field_2c)[enemie_index * 0x1a8], locals.tile_y);
    locals.tile_x = locals.tile_x + locals.column;
    shifted_value = (int)(short)locals.tile_x;
    locals.tile_y = locals.tile_y + locals.saved_value;
    if (((-1 < shifted_value) &&
         (enemie_term_next = (int)(short)locals.tile_y, -1 < enemie_term_next)) &&
        (enemie_index = (uint32_t)FIELD2(g_map_dimensions_word, 2),
         shifted_value <= (int)(enemie_index - 1))) {
        if (enemie_term_next <= (int)(g_map_rows - 1)) {
            shifted_value = enemie_term_next * enemie_index + shifted_value;
            enemie_term_next = shifted_value;
            if ((*(uint16_t *)(shifted_value * 4 + g_map_tiles + 2) & 0x2000) == 0) {
                enemie_term_next = shifted_value + locals.saved_value_next;
                enemie_term = enemie_index * g_map_rows;
                if (enemie_term_next < 1) {
                    return 0xff;
                }
                if (enemie_term <= enemie_term_next) {
                    return 0xff;
                }
                if ((*(uint16_t *)(enemie_term_next * 4 + g_map_tiles + 2) & 0x2000) == 0) {
                    enemie_term_next = shifted_value + locals.saved_value_previous;
                    if (enemie_term_next < 1) {
                        return 0xff;
                    }
                    if (enemie_term <= enemie_term_next) {
                        return 0xff;
                    }
                    if ((*(uint16_t *)(enemie_term_next * 4 + g_map_tiles + 2) & 0x2000) == 0) {
                        return 0xff;
                    }
                }
            }
            enemie_index = 0;
            if (-1 < enemie_term_next) {
                shifted_value = 0;
                do {
                    shifted_value = shifted_value * 4 + enemie_index * -5;
                    if ((&g_actors_id)[shifted_value * 4] != 0) {
                        if (((&g_actors_health)[shifted_value * 4] != 0) &&
                            (map_world_to_tile((&g_actors_world_x)[shifted_value * 4],
                                               (&g_actors_world_y)[shifted_value * 4],
                                               &locals.tile_x_next, &locals.tile_y_next),
                             enemie_term_next ==
                                 (int)(short)locals.tile_y_next *
                                         (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                                     (int)(short)locals.tile_x_next)) {
                            return enemie_index;
                        }
                    }
                    enemie_index = enemie_index + 1 & 0xff;
                    shifted_value = enemie_index << 6;
                } while (enemie_index < 5);
            }
        }
    }
    return 0xff;
}

/**
 * 按敌人动作状态推进技能释放。
 */
static uint32_t enemy_update_casting(uint32_t enemy_slot)
{
    int enemie_term;
    uint32_t masked_value;
    uint32_t enemie_value;
    int enemie_term_next;

    masked_value = enemy_slot & 0xffff;
    enemie_term_next = masked_value * 0x1a8;
    enemie_value = (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next];
    enemie_term = enemie_term_next + enemie_value * 0x48;
    if (*(short *)(&g_enemies_record_field_52 + enemie_term) == 0) {
        *(uint16_t *)(&g_enemies_record_field_52 + enemie_term) = 1;
        enemie_value = (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next];
    }
    (&g_enemies_record_field_56)[enemie_term_next + enemie_value * 0x48] = 1;
    (&g_enemies_record_field_54)[enemie_term_next +
                                 (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] *
                                     0x48] = 0;
    (&g_enemies_record_field_55)[enemie_term_next +
                                 (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] *
                                     0x48] = 0;
    if (((&g_enemies_record_field_35)[enemie_term_next] & 8) == 0) {
        (&g_enemies_record_field_35)[enemie_term_next] = 8;
        (&g_enemies_record_field_2d)[enemie_term_next] = 4;
        (&g_enemies_record_field_39)[enemie_term_next] = 1;
        (&g_enemies_record_field_34)[enemie_term_next] = 1;
    }
    if ((&g_enemies_record_field_34)[enemie_term_next] == '\0') {
        if ((&g_enemies_record_field_2d)[enemie_term_next] == '\x04') {
            (&g_enemies_record_field_56)
                [enemie_term_next +
                 (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] * 0x48] = 2;
            skill_cast(
                (int)(&g_enemies_record_field_50 +
                      (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] * 0x24 +
                      masked_value * 0xd4),
                (&g_enemies_world_x)[masked_value * 0xd4],
                (&g_enemies_world_y)[masked_value * 0xd4],
                (&g_enemies_record_field_36)[enemie_term_next],
                (int)(&g_enemies_id + masked_value * 0xd4));
            (&g_enemies_record_field_22)[enemie_term_next] = 0;
            enemie_term = enemie_term_next +
                          (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] * 0x48;
            if ((&g_enemies_record_field_7e)[enemie_term] == '\0') {
                (&g_enemies_record_field_39)[enemie_term_next] = 1;
                (&g_enemies_record_field_31)[enemie_term_next] = 3;
                (&g_enemies_record_field_35)[enemie_term_next] = 2;
                (&g_enemies_record_field_2d)[enemie_term_next] = 0;
            } else {
                if ((&g_enemies_record_field_81)[enemie_term] == '\x03') {
                    (&g_enemies_record_field_35)[enemie_term_next] = 2;
                }
                (&g_enemies_record_field_31)[enemie_term_next] = 3;
            }
        }
        masked_value = 1;
    } else {
        masked_value = 0;
        (&g_enemies_record_field_34)[enemie_term_next] =
            (&g_enemies_record_field_34)[enemie_term_next] + -1;
    }
    return masked_value;
}

/**
 * 处理死亡经验、装备状态和重生场景脚本。
 * 修改状态：g_scenario_script_id, g_loot_notification_page, g_map_redraw_required,
 * g_loot_notification_count。
 */
static uint32_t player_handle_death(void)
{
    uint16_t enemie_term;
    bool condition_met;
    char *enemie_term_next;
    int enemie_value;
    int enemie_value_next;
    uint8_t enemie_term_previous;
    int remainder;
    uint16_t resource_id;
    uint16_t *enemie_term_candidate;
    uint32_t enemie_index;
    uint32_t enemie_index_next;

    enemie_index_next = 0;
    actor_apply_death_penalty(-0x7c3399e0);
    enemie_index = 0;
    g_loot_notification_page = '\0';
    g_loot_notification_count = 0;
    remainder = 0;
    do {
        enemie_term_candidate = (uint16_t *)((int)&g_loot_item_ids + remainder);
        enemie_term_previous = g_loot_notification_count;
        if ((*enemie_term_candidate != 0) &&
            (enemie_term_next = (char *)item_definition_get((uint32_t)*enemie_term_candidate),
             enemie_term_previous = g_loot_notification_count, enemie_term_next != (char *)0x0)) {
            if (*enemie_term_next == '\x04') {
                enemie_index_next = enemie_index_next + 1 & 0xff;
                enemie_term_previous = g_loot_notification_count + 1;
                condition_met = 4 < g_loot_notification_count;
                if (enemie_index != enemie_index_next - 1) {
                    enemie_term = *(uint16_t *)((int)&g_loot_quantities + remainder);
                    *(uint16_t *)(&g_combat_enemies_state_scaled + enemie_index_next * 4) =
                        *enemie_term_candidate;
                    *(uint16_t *)(&g_combat_enemies_state_saved + enemie_index_next * 4) =
                        enemie_term;
                    *enemie_term_candidate = 0;
                    *(uint16_t *)((int)&g_loot_quantities + remainder) = 0;
                }
                if (condition_met) {
                    g_loot_notification_page = g_loot_notification_page + '\x01';
                    enemie_term_previous = g_loot_notification_count;
                }
            } else {
                *enemie_term_candidate = 0;
                *(uint16_t *)((int)&g_loot_quantities + remainder) = 0;
                enemie_term_previous = g_loot_notification_count;
            }
        }
        g_loot_notification_count = enemie_term_previous;
        enemie_index = enemie_index + 1 & 0xff;
        remainder = enemie_index << 2;
    } while (enemie_index < 0x14);
    enemie_index = runtime_random();
    if (g_actors_money + 1 == 0) {
        trap(7);
    }
    remainder = integer_absolute((int)enemie_index % (g_actors_money + 1));
    enemie_index = (uint32_t)g_script_opcodes_world_state;
    g_actors_skill = g_actors_max_skill >> 1;
    g_actors_health = g_actors_max_health >> 1;
    g_actors_spirit = g_actors_max_spirit >> 1;
    g_actors_money = g_actors_money - remainder;
    game_abort_to_title();
    event_clear();
    enemie_value = (int)(enemie_index - 1) >> 0x1f;
    remainder = (int)(enemie_index - 1) / 0x14 + enemie_value;
    enemie_value_next = remainder - enemie_value;
    resource_id = 0xfa6;
    if (enemie_value_next != 1) {
        if (enemie_value_next < 2) {
            resource_id = 100;
            if (remainder == enemie_value)
                goto continue_enemies;
        } else {
            resource_id = 0xfad;
            if ((enemie_value_next == 2) || (resource_id = 0xfb4, enemie_value_next == 3))
                goto continue_enemies;
        }
        resource_id = 100;
    }
continue_enemies:
    script_start_scenario(resource_id);
    g_map_redraw_required = 1;
    g_scenario_script_id = resource_id;
    enemie_index = (*h1_system->audio_device_resume)();
    return enemie_index;
}

/**
 * 依次处理敌人的普通攻击与技能动作。
 */
static uint32_t enemy_update_combat(uint32_t enemy_slot)
{
    char enemie_term;
    uint32_t enemie_result;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    enemie_term = (&g_enemies_record_field_22)[enemy_slot_next * 0x1a8];
    enemie_result = 0;
    if (enemie_term != '\0') {
        if (enemie_term == '\x01') {
            enemy_update_melee_attack(enemy_slot_next, '\x03');
            enemie_result = 1;
        } else if (enemie_term == '\x02') {
            enemy_update_casting(enemy_slot_next);
            enemie_result = 1;
        } else {
            enemie_result = 1;
        }
    }
    return enemie_result;
}

/**
 * 读取敌人资源并分配初始属性、位置和活动范围。
 * @param resource_id 资源索引中的编号。
 */
uint32_t enemy_spawn(uint16_t resource_id, short x, short y, uint8_t direction, uint8_t action,
                     uint8_t flags, uint16_t appearance, uint16_t script_id,
                     uint16_t interaction_id, uint16_t level, uint8_t range_x, uint8_t range_y)
{
    uint8_t enemie_flag;
    short resource_id_next;
    uint32_t resource_id_previous;
    uint32_t sprite_descriptor;
    int shifted_value;
    uint8_t *enemie_term;
    uint32_t enemie_result;
    int enemie_term_next;
    int enemie_term_previous;
    uint32_t enemie_index;
    uint32_t enemie_index_next;
    uint8_t *enemie_term_candidate;

    resource_id_previous = (uint32_t)resource_id;
    enemie_result = 0xffff;
    if (resource_id_previous - 1 < 15000) {
        for (enemie_index = 0; (&g_enemies_id)[enemie_index * 0xd4] != 0;
             enemie_index = enemie_index + 1 & 0xffff) {
        }
        enemie_result = 0xffff;
        if (enemie_index < 0x32) {
            enemie_term_previous = enemie_index * 0x1a8;
            bytes_fill((uint8_t *)(&g_enemies_id + enemie_index * 0xd4), '\0', 0x1a8);
            (&g_enemies_record_field_2)[enemie_term_previous] = 2;
            (&g_enemies_id)[enemie_index * 0xd4] = resource_id;
            sprite_descriptor = resource_data_get(resource_id_previous);
            enemie_term_candidate = (uint8_t *)(sprite_descriptor + 0x10);
            enemie_result = 0xffff;
            if (enemie_term_candidate != (uint8_t *)0x0) {
                bytes_copy_forward(&g_enemies_record_field_8 + enemie_term_previous,
                                   enemie_term_candidate, 0x18);
                enemie_index_next = 0;
                *(uint16_t *)(&g_enemies_max_health + enemie_term_previous) =
                    (&g_enemies_health)[enemie_index * 0xd4];
                *(uint16_t *)(&g_enemies_record_field_3c + enemie_term_previous) =
                    *(uint16_t *)(sprite_descriptor + 0x28);
                (&g_enemies_record_field_37)[enemie_term_previous] =
                    *(uint8_t *)(sprite_descriptor + 0x10);
                shifted_value = 0;
                do {
                    if (*(uint16_t *)(enemie_term_candidate + shifted_value + 0x1c) == 0)
                        break;
                    enemie_term = (uint8_t *)resource_data_get(
                        (uint32_t)*(uint16_t *)(enemie_term_candidate + shifted_value + 0x1c));
                    enemie_term_next = enemie_term_previous + enemie_index_next * 0x48;
                    if (enemie_term != (uint8_t *)0x0) {
                        bytes_copy_forward(&g_enemies_record_field_5c + enemie_term_next,
                                           enemie_term, 0x3c);
                        (&g_enemies_record_field_50)[enemie_index_next * 0x24 +
                                                     enemie_index * 0xd4] =
                            *(uint16_t *)(enemie_term_candidate + shifted_value + 0x1c);
                        (&g_enemies_record_field_57)[enemie_term_next] = 0;
                        *(uint16_t *)(&g_enemies_record_field_5a + enemie_term_next) = 0;
                        *(uint16_t *)(&g_enemies_record_field_52 + enemie_term_next) = 0;
                        (&g_enemies_record_field_54)[enemie_term_next] = 0;
                        (&g_enemies_record_field_55)[enemie_term_next] = 0;
                        *(uint16_t *)(&g_enemies_record_field_58 + enemie_term_next) = 0;
                    }
                    enemie_index_next = enemie_index_next + 1 & 0xffff;
                    shifted_value = enemie_index_next << 1;
                } while (enemie_index_next < 4);
                enemie_term_previous = enemie_index * 0x1a8;
                (&g_enemies_record_field_30)[enemie_term_previous] = 1;
                (&g_enemies_record_field_2c)[enemie_term_previous] = direction;
                (&g_enemies_record_field_31)[enemie_term_previous] = action;
                *(uint16_t *)(&g_enemies_record_field_44 + enemie_term_previous) =
                    *(uint16_t *)(&g_enemies_record_field_1e + enemie_term_previous);
                (&g_enemies_record_field_2f)[enemie_term_previous] = 1;
                (&g_enemies_record_field_2e)[enemie_term_previous] = 0;
                map_tile_to_world((int)x, y, &g_enemies_world_x + enemie_index * 0xd4,
                                  &g_enemies_world_y + enemie_index * 0xd4);
                (&g_enemies_record_field_32)[enemie_term_previous] = flags;
                bytes_fill(&g_combat_enemies_state_previous + enemie_index * 4, '\0', 4);
                enemie_flag = (&g_enemies_record_field_35)[enemie_term_previous];
                resource_id_next = *(short *)(&g_enemies_record_field_44 + enemie_term_previous);
                (&g_combat_enemies_state_previous)[enemie_index * 4] = flags;
                (&g_enemies_record_field_35)[enemie_term_previous] = enemie_flag | 1;
                *(uint16_t *)(&g_enemies_record_field_176 + enemie_term_previous) = appearance;
                *(uint16_t *)(&g_enemies_record_field_178 + enemie_term_previous) = script_id;
                (&g_enemies_record_field_4a)[enemie_term_previous] = range_x;
                *(uint16_t *)(&g_enemies_record_field_46 + enemie_term_previous) = interaction_id;
                (&g_enemies_record_field_2d)[enemie_term_previous] = 0;
                *(uint16_t *)(&g_enemies_record_field_48 + enemie_term_previous) = level;
                (&g_enemies_record_field_4b)[enemie_term_previous] = range_y;
                sprite_descriptor = entity_descriptor_get(resource_id_next);
                enemie_result = 0xffff;
                if (sprite_descriptor != 0) {
                    *(uint16_t *)(&g_enemies_record_field_4c + enemie_term_previous) =
                        *(uint16_t *)(sprite_descriptor + 4);
                    *(uint16_t *)(&g_enemies_record_field_4e + enemie_term_previous) =
                        *(uint16_t *)(sprite_descriptor + 6);
                    world_mark_entity_tile(x, y);
                    shifted_value = render_order_add_object(
                        '\x06', x, y, sprite_descriptor,
                        (uint32_t)(&g_enemies_record_field_2c + enemie_term_previous));
                    *(short *)(&g_enemies_record_field_3e + enemie_term_previous) =
                        (short)shifted_value;
                    resource_release((uint32_t)*(uint16_t *)(enemie_term_candidate +
                                                             enemie_index_next * 2 + 0x1c));
                    resource_release(resource_id_previous);
                    enemie_result = enemie_index;
                }
            }
        }
    }
    return enemie_result;
}

/**
 * 生成敌人刷新所需的资源、位置、动作和范围参数。
 */
static uint32_t enemy_roll_spawn_parameters(uint16_t *resource_id_out, short *x_out, short *y_out,
                                            uint8_t *direction_out, uint8_t *action_out,
                                            char *flags_out, uint16_t *appearance_out,
                                            uint16_t *script_id_out, short *interaction_id_out,
                                            short *level_out, char *range_x_out, char *range_y_out)
{
    H1GuiApi *enemie_value;
    int remainder;
    uint32_t remainder_next;
    H1GuiApi_random_next_Fn *enemie_value_next;
    uint16_t enemie_value_previous;
    uint32_t random_value;
    uint16_t *enemie_term;
    short *enemie_term_next;
    uint16_t masked_value;
    uint32_t random_value_next;
    uint16_t enemie_value_candidate;

    random_value_next = 0;
    remainder = 0;
    do {
        if (*(short *)((int)&g_combat_enemies_state + remainder) == 0)
            break;
        random_value_next = random_value_next + 1 & 0xff;
        remainder = random_value_next << 2;
    } while (random_value_next < 10);
    random_value = 0;
    if (random_value_next != 0) {
        random_value = 0;
        do {
            enemie_term = &g_combat_enemies_state_next + random_value * 2;
            if ((&g_combat_enemies_state)[random_value * 2] == 0)
                break;
            if (*enemie_term == 0) {
                *enemie_term = 1;
            } else if (100 < *enemie_term) {
                *enemie_term = 100;
            }
            random_value = random_value + 1 & 0xffff;
        } while (random_value < 10);
        enemie_value_candidate = 0;
        do {
            random_value = (*h1_gui->random_next)();
            if (random_value_next == 0) {
                trap(7);
            }
            remainder_next = integer_absolute((int)random_value % (int)random_value_next);
            masked_value = (&g_combat_enemies_state_next)[(remainder_next & 0xff) * 2];
            random_value = (*h1_gui->random_next)();
            remainder = integer_absolute((int)random_value % 100);
            enemie_value_previous = enemie_value_candidate + 1;
        } while (((int)(uint32_t)masked_value <= remainder) &&
                 (enemie_value_candidate = enemie_value_previous, enemie_value_previous < 500));
        random_value = 0;
        if (enemie_value_candidate != 500) {
            *resource_id_out = (&g_combat_enemies_state)[(remainder_next & 0xff) * 2];
            enemie_value_candidate = 0;
            do {
                random_value_next = (*h1_gui->random_next)();
                if (FIELD2(g_map_dimensions_word, 2) == 0) {
                    trap(7);
                }
                remainder = integer_absolute((int)random_value_next %
                                             (int)(uint32_t)FIELD2(g_map_dimensions_word, 2));
                enemie_value = h1_gui;
                *x_out = (short)remainder;
                random_value_next = (*enemie_value->random_next)();
                if (g_map_rows == 0) {
                    trap(7);
                }
                remainder = integer_absolute((int)random_value_next % (int)(uint32_t)g_map_rows);
                *y_out = (short)remainder;
                enemie_term_next =
                    (short *)(((int)(short)remainder * (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                               (int)*x_out) *
                                  4 +
                              g_map_tiles);
                masked_value = enemie_value_candidate + 1;
            } while ((((*enemie_term_next < 0) || (enemie_term_next[1] < 0)) ||
                      ((enemie_term_next[1] & 0x6000U) != 0)) &&
                     (enemie_value_candidate = masked_value, masked_value < 500));
            random_value = 0;
            if (enemie_value_candidate != 500) {
                random_value = (*h1_gui->random_next)();
                random_value_next = random_value + 7;
                if (-1 < (int)random_value) {
                    random_value_next = random_value;
                }
                remainder = integer_absolute(random_value + ((int)random_value_next >> 3) * -8);
                *direction_out = (uint8_t)remainder;
                *action_out = '\x06';
                random_value_next = (*h1_gui->random_next)();
                remainder = integer_absolute((int)random_value_next % 3);
                *flags_out = (char)remainder + '\b';
                *appearance_out = 0;
                *script_id_out = 0;
                *interaction_id_out = *x_out;
                enemie_value_next = h1_gui->random_next;
                *level_out = *y_out;
                random_value_next = (*enemie_value_next)();
                remainder = integer_absolute((int)random_value_next % 0x14);
                *range_x_out = (char)remainder + '\x14';
                random_value_next = (*h1_gui->random_next)();
                remainder = integer_absolute((int)random_value_next % 0x14);
                *range_y_out = (char)remainder * '\x04' + 'P';
                random_value = 1;
            }
        }
    }
    return random_value;
}

/**
 * 根据当前动作推进玩家状态与场景位置。
 */
uint32_t player_update_action_state(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint16_t column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[2];
            uint16_t row;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sprite_descriptor[4];
            uint32_t sprite_descriptor;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sprite_descriptor) == 4, "local record offset");
    uint32_t random_value;
    int remainder;
    int absolute_delta;
    int absolute_delta_next;
    uint32_t random_value_next;
    int remainder_next;
    int remainder_previous;
    uint32_t enemie_value;
    short world_x;
    short world_y;
    uint32_t masked_value;
    int shifted_value;
    uint32_t enemie_index;

    random_value = runtime_random();
    enemie_index = 0;
    masked_value = 5;
    remainder = integer_absolute((int)random_value % 5);
    shifted_value = 10;
    do {
        absolute_delta_next = shifted_value * 0x10 + masked_value * 0x15;
        if (((((&g_enemies_id)[absolute_delta_next * 4] == 0) ||
              ((&g_enemies_health)[absolute_delta_next * 4] == 0)) ||
             (absolute_delta =
                  integer_absolute((int)(short)g_actors_world_x -
                                   (int)(short)(&g_enemies_world_x)[absolute_delta_next * 4]),
              absolute_delta < 0x781)) ||
            (absolute_delta_next =
                 integer_absolute((int)(short)g_actors_world_y -
                                  (int)(short)(&g_enemies_world_y)[absolute_delta_next * 4]),
             absolute_delta_next < 0x441))
            goto continue_enemies_next;
        absolute_delta = 0;
        absolute_delta_next = 0;
        if (7 < g_actors_animation_frame)
            goto continue_enemies;
        /* WARNING: Switch is manually overridden */
        switch ((uint32_t)(&k_combat_enemies_data)[g_actors_animation_frame] & 0xfffffffe) {
        case 0x83c0e340:
            absolute_delta = -0x1e0;
            break;
        case 0x83c0e524:
            absolute_delta = -0x1e0;
            goto continue_enemies;
        case 0x83c0e52c:
            absolute_delta = -0x1e0;
        case 0x83c0e530:
            goto override_jmp_83c0e338_case_4;
        case 0x83c0e538:
            absolute_delta = 0x1e0;
            goto override_jmp_83c0e338_case_4;
        case 0x83c0e540:
            absolute_delta = 0x1e0;
            goto continue_enemies;
        case 0x83c0e548:
            absolute_delta = 0x1e0;
        }
        absolute_delta_next = 0x110;
    continue_enemies:
        enemie_value = (uint32_t)g_actors_world_x;
        random_value = (uint32_t)g_actors_world_y;
        random_value_next = runtime_random();
        remainder_next = integer_absolute((int)random_value_next % 10);
        random_value_next = runtime_random();
        remainder_previous = integer_absolute((int)random_value_next % 10);
        world_x = (short)((uint32_t)((((int)((absolute_delta + enemie_value) * 0x10000) >> 0x10) +
                                      (remainder_next + -5) * 0x20) *
                                     0x10000) >>
                          0x10);
        world_y =
            (short)((uint32_t)((((int)((absolute_delta_next + random_value) * 0x10000) >> 0x10) +
                                (remainder_previous + -5) * 0x10) *
                               0x10000) >>
                    0x10);
        map_world_to_tile(world_x, world_y, &locals.column, &locals.row);
        random_value = map_tile_is_trigger(0, 0, locals.column, locals.row);
        if (random_value != 0) {
            shifted_value = shifted_value * 0x10 + masked_value * 0x15;
            absolute_delta_next = shifted_value * 8;
            locals.sprite_descriptor =
                entity_descriptor_get(*(short *)(&g_enemies_record_field_44 + absolute_delta_next));
            if (locals.sprite_descriptor != 0) {
                map_world_to_tile((&g_enemies_world_x)[shifted_value * 4],
                                  (&g_enemies_world_y)[shifted_value * 4], &locals.column,
                                  &locals.row);
                world_clear_entity_tile(locals.column, locals.row);
                render_order_remove_object(
                    *(short *)(&g_enemies_record_field_3e + absolute_delta_next));
                (&g_enemies_world_x)[shifted_value * 4] = world_x;
                (&g_enemies_world_y)[shifted_value * 4] = world_y;
                map_world_to_tile(world_x, world_y, &locals.column, &locals.row);
                world_mark_entity_tile(locals.column, locals.row);
                shifted_value = render_order_add_object(
                    '\x06', locals.column, locals.row, locals.sprite_descriptor,
                    (uint32_t)(&g_enemies_record_field_2c + absolute_delta_next));
                *(short *)(&g_enemies_record_field_3e + absolute_delta_next) = (short)shifted_value;
                enemie_index = enemie_index + 1 & 0xff;
                *(uint16_t *)(&g_enemies_record_field_48 + absolute_delta_next) = locals.row;
                (&g_enemies_record_field_31)[absolute_delta_next] = 6;
                *(uint16_t *)(&g_enemies_record_field_46 + absolute_delta_next) = locals.column;
                if ((remainder + 1U & 0xff) <= enemie_index) {
                    return (uint32_t)locals.column;
                }
            }
        }
    continue_enemies_next:
        random_value = masked_value + 1;
        masked_value = random_value & 0xff;
        shifted_value = masked_value << 1;
        if (0x31 < masked_value) {
            return random_value;
        }
    } while (true);
override_jmp_83c0e338_case_4:
    absolute_delta_next = -0x110;
    goto continue_enemies;
}

/**
 * 按动作持续时间推进敌人状态。
 */
static uint32_t enemy_update_action_timers(uint32_t enemy_slot)
{
    int remainder;
    uint32_t random_value;
    uint32_t random_value_next;
    uint32_t random_value_previous;
    int masked_value;
    uint16_t *enemie_term;
    uint32_t random_value_candidate;

    random_value_candidate = 1;
    remainder = 4;
    do {
        if (*(short *)((int)&g_combat_player_state + remainder) == 0)
            break;
        random_value_candidate = random_value_candidate + 1 & 0xff;
        remainder = random_value_candidate << 2;
    } while (random_value_candidate < 0x32);
    random_value_candidate = random_value_candidate - 1 & 0xff;
    if (random_value_candidate < 3) {
        random_value_next = (*h1_gui->random_next)();
        remainder = (int)random_value_next % (int)(random_value_candidate + 1);
        if (random_value_candidate + 1 == 0) {
            trap(7);
        }
    } else {
        random_value = (*h1_gui->random_next)();
        random_value_next = random_value + 3;
        if (-1 < (int)random_value) {
            random_value_next = random_value;
        }
        remainder = random_value + ((int)random_value_next >> 2) * -4;
    }
    random_value = 1;
    random_value_next = integer_absolute(remainder);
    remainder = 4;
    do {
        enemie_term = (uint16_t *)((int)&g_combat_player_state_next + remainder);
        if (*(short *)((int)&g_combat_player_state + remainder) == 0)
            break;
        if (*enemie_term == 0) {
            *enemie_term = 1;
        } else if (100 < *enemie_term) {
            *enemie_term = 100;
        }
        random_value = random_value + 1 & 0xffff;
        remainder = random_value << 2;
    } while (random_value < 0x32);
    random_value = 0;
    if ((random_value_next & 0xff) != 0) {
        do {
            random_value_previous = (*h1_gui->random_next)();
            if (random_value_candidate == 0) {
                trap(7);
            }
            remainder = integer_absolute((int)random_value_previous % (int)random_value_candidate);
            masked_value = (enemy_slot & 0xffff) * 0xd4 + random_value;
            random_value = random_value + 1 & 0xffff;
            *(uint16_t *)(&g_enemies_record_field_170 + masked_value * 2) =
                (&g_combat_player_state)[(remainder + 1U & 0xff) * 2];
        } while (random_value < (random_value_next & 0xff));
    }
    random_value_candidate = (*h1_gui->random_next)();
    if (g_combat_player_state + 1 == 0) {
        trap(7);
    }
    random_value_candidate =
        integer_absolute((int)random_value_candidate % (int)(g_combat_player_state + 1));
    *(uint32_t *)(&g_enemies_record_field_4 + (enemy_slot & 0xffff) * 0x1a8) =
        random_value_candidate;
    return random_value_candidate;
}

/**
 * 将路线节点写入指定敌人的移动记录。
 */
uint32_t enemy_set_route(uint32_t enemy_slot, uint32_t node_count, int nodes)
{
    int masked_value;
    uint32_t enemie_index;
    uint32_t enemie_index_next;

    enemie_index_next = 0;
    while (*(short *)(&g_enemies_record_field_170 +
                      ((enemy_slot & 0xffff) * 0xd4 + enemie_index_next) * 2) != 0) {
        enemie_index_next = enemie_index_next + 1 & 0xff;
        if (2 < enemie_index_next) {
            return 0;
        }
    }
    if (2 < enemie_index_next) {
        return 0;
    }
    if (3 < (node_count & 0xff) + enemie_index_next) {
        return 0;
    }
    enemie_index = 0;
    do {
        masked_value = (enemy_slot & 0xffff) * 0xd4 + enemie_index_next;
        enemie_index_next = enemie_index_next + 1 & 0xff;
        *(uint16_t *)(&g_enemies_record_field_170 + masked_value * 2) =
            *(uint16_t *)(enemie_index * 4 + nodes);
        enemie_index = enemie_index + 1 & 0xff;
    } while (enemie_index_next < 3);
    return 1;
}

/**
 * 按敌人状态分派待机、追踪、攻击和技能逻辑。
 */
uint32_t enemy_update_action(uint32_t enemy_slot)
{
    uint32_t enemie_result;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    enemy_target_is_active(enemy_slot_next);
    enemie_result = 0;
    switch ((&g_enemies_record_field_31)[enemy_slot_next * 0x1a8]) {
    case 2:
        enemie_result = enemy_seek_player(enemy_slot_next);
        break;
    case 3:
        enemie_result = enemy_follow_path(enemy_slot_next);
        break;
    case 4:
        enemie_result = enemy_choose_attack_direction(enemy_slot_next);
        break;
    case 5:
        enemie_result = enemy_update_combat(enemy_slot_next);
        break;
    case 6:
        enemie_result = enemy_choose_wander_target(enemy_slot_next);
        break;
    case 7:
        enemie_result = enemy_update_wander_path(enemy_slot_next);
        break;
    case 8:
        enemie_result = enemy_update_melee_attack(enemy_slot_next, '\a');
    }
    return enemie_result;
}

/**
 * 为待机敌人选择活动范围内的随机目标。
 */
static uint32_t enemy_choose_wander_target(uint32_t enemy_slot)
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
    H1GuiApi *enemie_value;
    uint32_t random_value;
    int absolute_delta;
    int remainder;
    uint32_t enemie_value_next;
    uint32_t masked_value;
    int enemie_term;

    enemie_value_next = (uint32_t)FIELD2(g_map_dimensions_word, 2);
    if ((uint32_t)g_map_rows < (uint32_t)FIELD2(g_map_dimensions_word, 2)) {
        enemie_value_next = (uint32_t)g_map_rows;
    }
    masked_value = enemy_slot & 0xffff;
    random_value = (*h1_gui->random_next)();
    remainder = (enemie_value_next >> 1) + 1;
    if (remainder == 0) {
        trap(7);
    }
    remainder = integer_absolute((int)random_value % remainder);
    enemie_value = h1_gui;
    enemie_term = masked_value * 0x1a8;
    if (((&g_enemies_record_field_4a)[enemie_term] == '\0') &&
        ((&g_enemies_record_field_4b)[enemie_term] == '\0')) {
        (&g_enemies_record_field_17b)[enemie_term] = 0;
        random_value = (*enemie_value->random_next)();
        enemie_value_next = random_value + 7;
        if (-1 < (int)random_value) {
            enemie_value_next = random_value;
        }
        absolute_delta = integer_absolute(random_value + ((int)enemie_value_next >> 3) * -8);
        (&g_enemies_record_field_2c)[enemie_term] = (char)absolute_delta;
    } else {
        map_world_to_tile((&g_enemies_world_x)[masked_value * 0xd4],
                          (&g_enemies_world_y)[masked_value * 0xd4], &locals.tile_x, locals.tile_y);
        enemie_value = h1_gui;
        if (((int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_46 + enemie_term) -
                   (uint32_t)(uint8_t)(&g_enemies_record_field_4a)[enemie_term]) <=
             (int)(uint32_t)locals.tile_x) &&
            ((uint32_t)locals.tile_x <=
             (uint32_t)*(uint16_t *)(&g_enemies_record_field_46 + enemie_term) +
                 (uint32_t)(uint8_t)(&g_enemies_record_field_4a)[enemie_term])) {
            if (((int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + enemie_term) -
                       (uint32_t)(uint8_t)(&g_enemies_record_field_4b)[enemie_term]) <=
                 (int)(uint32_t)locals.tile_y[0]) &&
                ((uint32_t)locals.tile_y[0] <=
                 (uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + enemie_term) +
                     (uint32_t)(uint8_t)(&g_enemies_record_field_4b)[enemie_term])) {
                (&g_enemies_record_field_17b)[enemie_term] = 0;
                random_value = (*enemie_value->random_next)();
                enemie_value_next = random_value + 7;
                if (-1 < (int)random_value) {
                    enemie_value_next = random_value;
                }
                absolute_delta =
                    integer_absolute(random_value + ((int)enemie_value_next >> 3) * -8);
                (&g_enemies_record_field_31)[enemie_term] = 2;
                (&g_enemies_record_field_2c)[enemie_term] = (char)absolute_delta;
                goto continue_enemies;
            }
        }
        (&g_enemies_record_field_31)[masked_value * 0x1a8] = 7;
    }
continue_enemies:
    (&g_enemies_record_field_2e)[masked_value * 0x1a8] = (char)remainder;
    return 1;
}

/**
 * 搜索玩家并设置追踪目标。
 */
static uint32_t enemy_seek_player(uint32_t enemy_slot)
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
    uint32_t random_value;
    uint32_t enemie_term;
    int absolute_delta;
    int enemie_term_next;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    enemie_term_next = enemy_slot_next * 0x1a8;
    if (*(uint16_t *)(&g_enemies_record_field_12 + enemie_term_next) / 10 < 0xc) {
        if ((int)(uint32_t)(uint8_t)(&g_enemies_record_field_2f)[enemie_term_next] <
            (int)(0xb - *(uint16_t *)(&g_enemies_record_field_12 + enemie_term_next) / 10)) {
            (&g_enemies_record_field_2f)[enemie_term_next] =
                (&g_enemies_record_field_2f)[enemie_term_next] + 1;
            return 1;
        }
        (&g_enemies_record_field_2f)[enemie_term_next] = 1;
    }
    enemie_term_next = enemy_slot_next * 0x1a8;
    if ((&g_enemies_record_field_17b)[enemie_term_next] == '\0') {
        if ((&g_enemies_record_field_2e)[enemie_term_next] == '\0') {
            (&g_enemies_record_field_31)[enemie_term_next] = 6;
            return 1;
        }
        (&g_enemies_record_field_2e)[enemie_term_next] =
            (&g_enemies_record_field_2e)[enemie_term_next] + -1;
    }
    enemie_term_next = enemy_slot_next * 0x1a8;
    map_world_to_tile((&g_enemies_world_x)[enemy_slot_next * 0xd4],
                      (&g_enemies_world_y)[enemy_slot_next * 0xd4], &locals.tile_x, locals.tile_y);
    random_value = enemy_move_step(enemy_slot_next);
    if (random_value == 0) {
        enemie_term = (*h1_gui->random_next)();
        random_value = enemie_term + 7;
        if (-1 < (int)enemie_term) {
            random_value = enemie_term;
        }
        absolute_delta = integer_absolute(enemie_term + ((int)random_value >> 3) * -8);
        (&g_enemies_record_field_2c)[enemie_term_next] = (char)absolute_delta;
        enemy_move_step(enemy_slot_next);
    }
    random_value = (uint32_t)(uint8_t)(&g_enemies_record_field_4a)[enemie_term_next];
    if ((random_value == 0) && ((&g_enemies_record_field_4b)[enemie_term_next] == '\0')) {
    continue_enemies:
        enemy_can_reach_player(enemy_slot_next, locals.tile_x, locals.tile_y[0]);
    } else {
        if (((int)(*(uint16_t *)(&g_enemies_record_field_46 + enemie_term_next) - random_value) <=
             (short)locals.tile_x + -1) &&
            ((short)locals.tile_x + 1 <=
             (int)(*(uint16_t *)(&g_enemies_record_field_46 + enemie_term_next) + random_value))) {
            if (((int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + enemie_term_next) -
                       (uint32_t)(uint8_t)(&g_enemies_record_field_4b)[enemie_term_next]) <=
                 (short)locals.tile_y[0] + -1) &&
                ((short)locals.tile_y[0] + 1 <=
                 (int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + enemie_term_next) +
                       (uint32_t)(uint8_t)(&g_enemies_record_field_4b)[enemie_term_next])))
                goto continue_enemies;
        }
        (&g_enemies_record_field_31)[enemy_slot_next * 0x1a8] = 7;
    }
    return 1;
}

/**
 * 推进敌人的一个移动步并处理碰撞。
 */
static uint32_t enemy_move_step(uint32_t enemy_slot)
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
    char enemie_flag;
    short enemie_term;
    short enemie_term_next;
    uint32_t enemie_term_previous;
    int enemie_term_candidate;
    int enemie_term_limit;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    enemie_term_candidate = enemy_slot_next * 0x1a8;
    if (((&g_enemies_record_field_56)[enemie_term_candidate] != '\0') &&
        ((&g_enemies_record_field_81)[enemie_term_candidate] == '\x01')) {
        (&g_enemies_record_field_56)[enemie_term_candidate] = 0;
    }
    if (((&g_enemies_record_field_56)[enemy_slot_next * 0x1a8] != '\0') &&
        ((&g_enemies_record_field_81)[enemy_slot_next * 0x1a8] == '\x02')) {
        return 1;
    }
    enemie_term_candidate = enemy_slot_next * 0x1a8;
    enemie_flag = (&g_enemies_record_field_2d)[enemie_term_candidate];
    (&g_enemies_record_field_39)[enemie_term_candidate] = 1;
    (&g_enemies_record_field_2d)[enemie_term_candidate] = enemie_flag + '\x01';
    if ('\x03' < (char)(enemie_flag + '\x01')) {
        (&g_enemies_record_field_2d)[enemie_term_candidate] = 0;
    }
    if ((&g_enemies_record_field_17b)[enemie_term_candidate] == '\0') {
        enemie_term_previous =
            world_move_entity_step((&g_enemies_record_field_2c)[enemie_term_candidate],
                                   (&g_enemies_world_x)[enemy_slot_next * 0xd4],
                                   (&g_enemies_world_y)[enemy_slot_next * 0xd4]);
        if (enemie_term_previous == 0) {
        continue_enemies:
            (&g_enemies_record_field_2e)[enemie_term_candidate] = 0;
            return 0;
        }
        if (enemie_term_previous == 1) {
            direction_to_tile_delta((&g_enemies_record_field_2c)[enemie_term_candidate],
                                    &locals.column_delta, locals.row_delta);
        } else {
            direction_to_pixel_step((&g_enemies_record_field_2c)[enemie_term_candidate],
                                    &locals.column_delta, locals.row_delta,
                                    (char)enemie_term_previous + -1);
        }
    } else {
        enemie_term_previous =
            enemy_update_chase_target(enemy_slot_next, &locals.column_delta, locals.row_delta);
        if (enemie_term_previous == 0) {
            enemie_term_previous =
                world_move_entity_step((&g_enemies_record_field_2c)[enemie_term_candidate],
                                       (&g_enemies_world_x)[enemy_slot_next * 0xd4],
                                       (&g_enemies_world_y)[enemy_slot_next * 0xd4]);
            if (enemie_term_previous == 0) {
                (&g_enemies_record_field_17b)[enemie_term_candidate] = 0;
                goto continue_enemies;
            }
            if (enemie_term_previous == 1) {
                direction_to_tile_delta((&g_enemies_record_field_2c)[enemie_term_candidate],
                                        &locals.column_delta, locals.row_delta);
            } else {
                direction_to_pixel_step((&g_enemies_record_field_2c)[enemie_term_candidate],
                                        &locals.column_delta, locals.row_delta,
                                        (char)enemie_term_previous + -1);
            }
            (&g_enemies_record_field_17b)[enemy_slot_next * 0x1a8] = 0;
        } else if (enemie_term_previous == 2) {
            (&g_enemies_record_field_17b)[enemie_term_candidate] = 0;
            (&g_enemies_record_field_2f)[enemie_term_candidate] = 0;
            return 1;
        }
    }
    map_world_to_tile((&g_enemies_world_x)[enemy_slot_next * 0xd4],
                      (&g_enemies_world_y)[enemy_slot_next * 0xd4], &locals.tile_x, &locals.tile_y);
    enemie_term = (&g_enemies_world_x)[enemy_slot_next * 0xd4];
    enemie_term_next = (&g_enemies_world_y)[enemy_slot_next * 0xd4];
    (&g_enemies_world_y)[enemy_slot_next * 0xd4] = enemie_term_next + locals.row_delta[0];
    (&g_enemies_world_x)[enemy_slot_next * 0xd4] = enemie_term + locals.column_delta;
    map_world_to_tile(enemie_term + locals.column_delta, enemie_term_next + locals.row_delta[0],
                      &locals.column, &locals.row);
    if ((locals.tile_x != locals.column) || (locals.tile_y != locals.row)) {
        enemie_term_limit = enemy_slot_next * 0x1a8;
        world_clear_entity_tile(locals.tile_x, locals.tile_y);
        render_order_remove_object(*(short *)(&g_enemies_record_field_3e + enemie_term_limit));
        enemy_slot_next =
            entity_descriptor_get(*(short *)(&g_enemies_record_field_44 + enemie_term_limit));
        enemie_term_candidate =
            render_order_add_object('\x06', locals.column, locals.row, enemy_slot_next,
                                    (uint32_t)(&g_enemies_record_field_2c + enemie_term_limit));
        *(short *)(&g_enemies_record_field_3e + enemie_term_limit) = (short)enemie_term_candidate;
        world_mark_entity_tile(locals.column, locals.row);
    }
    return 1;
}

/**
 * 按方向检查通行条件并更新场景实体的位置。
 */
uint32_t world_move_entity_step(uint8_t entity_kind, short entity_slot, short direction)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_entity_slot[4];
            uint16_t entity_slot;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_entity_kind[6];
            uint16_t entity_kind;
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
    _Static_assert(offsetof(__typeof__(locals), entity_slot) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), entity_kind) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 10, "local record offset");
    uint32_t enemie_term;
    uint32_t enemie_term_next;

    map_world_to_tile(entity_slot, direction, &locals.entity_slot, &locals.entity_kind);
    direction_to_tile_delta(entity_kind, &locals.world_x, &locals.world_y);
    locals.world_y = direction + locals.world_y;
    locals.world_x = entity_slot + locals.world_x;
    map_world_to_tile(locals.world_x, locals.world_y - 4, &locals.tile_x, locals.tile_y);
    enemie_term_next = 1;
    if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
        (locals.entity_kind != locals.tile_y[0])) {
        enemie_term_next =
            map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                locals.tile_x, locals.tile_y[0]);
        enemie_term_next = enemie_term_next & 1;
    }
    map_world_to_tile(locals.world_x, locals.world_y + 4, &locals.tile_x, locals.tile_y);
    if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
        (locals.entity_kind != locals.tile_y[0])) {
        enemie_term =
            map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                locals.tile_x, locals.tile_y[0]);
        enemie_term_next = enemie_term_next & enemie_term;
    }
    map_world_to_tile(locals.world_x - 8, locals.world_y, &locals.tile_x, locals.tile_y);
    if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
        (locals.entity_kind != locals.tile_y[0])) {
        enemie_term =
            map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                locals.tile_x, locals.tile_y[0]);
        enemie_term_next = enemie_term_next & enemie_term;
    }
    map_world_to_tile(locals.world_x + 8, locals.world_y, &locals.tile_x, locals.tile_y);
    if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
        (locals.entity_kind != locals.tile_y[0])) {
        enemie_term =
            map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                locals.tile_x, locals.tile_y[0]);
        enemie_term_next = enemie_term_next & enemie_term;
    }
    if (enemie_term_next != 0) {
        return 1;
    }
    if ((entity_kind & 1) == 0) {
        direction_to_pixel_step(entity_kind, &locals.world_x, &locals.world_y, '\x01');
        locals.world_y = direction + locals.world_y;
        locals.world_x = entity_slot + locals.world_x;
        map_world_to_tile(locals.world_x, locals.world_y - 4, &locals.tile_x, locals.tile_y);
        enemie_term_next = 1;
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term_next =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & 1;
        }
        map_world_to_tile(locals.world_x, locals.world_y + 4, &locals.tile_x, locals.tile_y);
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & enemie_term;
        }
        map_world_to_tile(locals.world_x - 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & enemie_term;
        }
        map_world_to_tile(locals.world_x + 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & enemie_term;
        }
        if (enemie_term_next != 0) {
            return 2;
        }
        direction_to_pixel_step(entity_kind, &locals.world_x, &locals.world_y, '\x02');
        locals.world_y = direction + locals.world_y;
        locals.world_x = entity_slot + locals.world_x;
        map_world_to_tile(locals.world_x, locals.world_y - 4, &locals.tile_x, locals.tile_y);
        enemie_term_next = 1;
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term_next =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & 1;
        }
        map_world_to_tile(locals.world_x, locals.world_y + 4, &locals.tile_x, locals.tile_y);
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & enemie_term;
        }
        map_world_to_tile(locals.world_x - 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & enemie_term;
        }
        map_world_to_tile(locals.world_x + 8, locals.world_y, &locals.tile_x, locals.tile_y);
        if (((int)(short)locals.entity_slot != (int)(short)locals.tile_x) ||
            (locals.entity_kind != locals.tile_y[0])) {
            enemie_term =
                map_tile_is_trigger((int)(short)locals.entity_slot, (int)(short)locals.entity_kind,
                                    locals.tile_x, locals.tile_y[0]);
            enemie_term_next = enemie_term_next & enemie_term;
        }
        enemie_term = 3;
    } else {
        if (entity_kind == '\x03') {
            enemie_term_next =
                map_tile_is_trigger(0, 0, locals.entity_slot - 1, locals.entity_kind);
            if (enemie_term_next != 0) {
                return 4;
            }
            locals.entity_kind = locals.entity_kind - 2;
        } else if (entity_kind == '\x01') {
            enemie_term_next =
                map_tile_is_trigger(0, 0, locals.entity_slot, locals.entity_kind + 2);
            if (enemie_term_next != 0) {
                return 4;
            }
            locals.entity_slot = locals.entity_slot - 1;
        } else if (entity_kind == '\x05') {
            enemie_term_next =
                map_tile_is_trigger(0, 0, locals.entity_slot, locals.entity_kind - 2);
            if (enemie_term_next != 0) {
                return 4;
            }
            locals.entity_slot = locals.entity_slot + 1;
        } else {
            if (entity_kind != '\a') {
                return 0;
            }
            enemie_term_next =
                map_tile_is_trigger(0, 0, locals.entity_slot + 1, locals.entity_kind);
            if (enemie_term_next != 0) {
                return 4;
            }
            locals.entity_kind = locals.entity_kind + 2;
        }
        enemie_term_next = map_tile_is_trigger(0, 0, locals.entity_slot, locals.entity_kind);
        enemie_term = 5;
    }
    if (enemie_term_next == 0) {
        return 0;
    }
    return enemie_term;
}

/**
 * 重新计算敌人追踪玩家时的目标点。
 */
static uint32_t enemy_update_chase_target(uint32_t enemy_slot, uint16_t *target_x_out,
                                          uint16_t *target_y_out)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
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
    short enemie_term;
    short enemie_term_next;
    uint16_t enemie_term_previous;
    int enemie_term_candidate;
    uint32_t enemie_term_limit;
    short *enemie_term_part;
    uint32_t masked_value;
    int enemie_term_saved;
    uint32_t enemie_value;

    masked_value = enemy_slot & 0xffff;
    enemie_term_saved = masked_value * 0x1a8;
    enemie_value = (uint32_t)(uint8_t)(&g_enemies_record_field_17c)[enemie_term_saved];
    enemie_term_limit = 2;
    if ((int)enemie_value <= (int)((uint8_t)(&g_enemies_record_field_17d)[enemie_term_saved] - 1)) {
        enemie_term_candidate = (masked_value * 0x6a + enemie_value) * 4;
        enemie_term_limit = direction_between_world_points(
            *(short *)(&g_enemies_record_field_180 + enemie_term_candidate),
            *(short *)(&g_enemies_record_field_182 + enemie_term_candidate),
            *(short *)(&g_enemies_record_field_184 + enemie_term_candidate),
            *(short *)(&g_enemies_record_field_186 + enemie_term_candidate));
        (&g_enemies_record_field_2c)[enemie_term_saved] = (char)enemie_term_limit;
        enemie_term = (&g_enemies_world_y)[masked_value * 0xd4];
        enemie_term_next = *(short *)(&g_enemies_record_field_186 + enemie_term_candidate);
        enemie_term_previous = *(short *)(&g_enemies_record_field_184 + enemie_term_candidate) -
                               (&g_enemies_world_x)[masked_value * 0xd4];
        *target_x_out = (short)enemie_term_previous >> 3;
        *target_y_out = (short)(enemie_term_next - enemie_term) >> 2;
        if ((*target_x_out != 0) && (enemie_term_previous = 8, (short)*target_x_out < 1)) {
            enemie_term_previous = 0xfff8;
        }
        *target_x_out = enemie_term_previous;
        if (*target_y_out == 0) {
            *target_y_out = enemie_term_next - enemie_term;
        } else {
            enemie_term_previous = 0xfffc;
            if (0 < (short)*target_y_out) {
                enemie_term_previous = 4;
            }
            *target_y_out = enemie_term_previous;
        }
        map_world_to_tile((&g_enemies_world_x)[masked_value * 0xd4],
                          (&g_enemies_world_y)[masked_value * 0xd4], &locals.tile_x,
                          &locals.tile_y);
        map_world_to_tile((&g_enemies_world_x)[masked_value * 0xd4] + *target_x_out,
                          (&g_enemies_world_y)[masked_value * 0xd4] + *target_y_out,
                          &locals.tile_x_next, &locals.tile_y_next);
        if ((((int)(short)locals.tile_x == (int)(short)locals.tile_x_next) &&
             ((int)(short)locals.tile_y == (int)(short)locals.tile_y_next)) ||
            ((enemie_term_part = (short *)(((int)(short)locals.tile_x_next +
                                            (int)(short)locals.tile_y_next *
                                                (uint32_t)FIELD2(g_map_dimensions_word, 2)) *
                                               4 +
                                           g_map_tiles),
              -1 < *enemie_term_part &&
                  ((-1 < enemie_term_part[1] && ((enemie_term_part[1] & 0x2000U) == 0)))))) {
            enemie_term_saved = (masked_value * 0x6a + enemie_value) * 4;
            if (((int)(short)(&g_enemies_world_x)[masked_value * 0xd4] +
                     (int)(short)*target_x_out ==
                 (int)*(short *)(&g_enemies_record_field_184 + enemie_term_saved)) &&
                ((int)(short)(&g_enemies_world_y)[masked_value * 0xd4] +
                     (int)(short)*target_y_out ==
                 (int)*(short *)(&g_enemies_record_field_186 + enemie_term_saved))) {
                (&g_enemies_record_field_17c)[masked_value * 0x1a8] =
                    (&g_enemies_record_field_17c)[masked_value * 0x1a8] + '\x01';
            }
            enemie_term_limit = 1;
        } else {
            enemie_term_limit = 0;
        }
    }
    return enemie_term_limit;
}

/**
 * 按寻路节点推进追踪与攻击状态。
 */
static uint32_t enemy_follow_path(uint32_t enemy_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t source_column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_source_row[2];
            uint16_t source_row;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_target_column[4];
            uint16_t target_column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_target_row[6];
            uint16_t target_row;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), source_column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), source_row) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), target_column) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), target_row) == 6, "local record offset");
    char enemie_term;
    short source_y;
    short target_y;
    short source_x;
    short target_x;
    uint8_t enemie_value;
    uint8_t enemie_term_next;
    uint32_t enemie_term_previous;
    char *enemie_term_candidate;
    int enemie_term_limit;
    uint32_t enemie_value_next;
    int enemie_term_part;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    enemie_term_limit = enemy_slot_next * 0x1a8;
    if (*(uint16_t *)(&g_enemies_record_field_12 + enemie_term_limit) / 10 < 0xc) {
        if ((int)(uint32_t)(uint8_t)(&g_enemies_record_field_2f)[enemie_term_limit] <
            (int)(0xb - *(uint16_t *)(&g_enemies_record_field_12 + enemie_term_limit) / 10)) {
            (&g_enemies_record_field_2f)[enemie_term_limit] =
                (&g_enemies_record_field_2f)[enemie_term_limit] + 1;
            return 1;
        }
        (&g_enemies_record_field_2f)[enemie_term_limit] = 1;
    }
    enemie_term_limit = enemy_slot_next * 0x1a8;
    map_world_to_tile((&g_enemies_world_x)[enemy_slot_next * 0xd4],
                      (&g_enemies_world_y)[enemy_slot_next * 0xd4], &locals.source_column,
                      &locals.source_row);
    enemy_can_reach_player(enemy_slot_next, locals.source_column, locals.source_row);
    enemie_term_previous = (uint32_t)(uint8_t)(&g_enemies_record_field_33)[enemie_term_limit];
    if (enemie_term_previous == 0xff) {
        if (((&g_enemies_record_field_35)[enemie_term_limit] & 8) != 0) {
            (&g_enemies_record_field_35)[enemie_term_limit] = 2;
            (&g_enemies_record_field_2d)[enemie_term_limit] = 0;
            (&g_enemies_record_field_56)
                [enemie_term_limit +
                 (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_limit] * 0x48] = 0;
        }
        (&g_enemies_record_field_31)[enemie_term_limit] = 2;
        return 1;
    }
    map_world_to_tile((&g_actors_world_x)[enemie_term_previous * 0x3ec],
                      (&g_actors_world_y)[enemie_term_previous * 0x3ec], &locals.target_column,
                      &locals.target_row);
    if ((((&g_enemies_record_field_35)[enemie_term_limit] & 8) != 0) &&
        ((&g_enemies_record_field_81)
             [enemie_term_limit +
              (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_limit] * 0x48] ==
         '\x01')) {
        return 1;
    }
    enemie_term_previous = (uint32_t)(uint8_t)(&g_enemies_record_field_4a)[enemie_term_limit];
    if ((enemie_term_previous == 0) && ((&g_enemies_record_field_4b)[enemie_term_limit] == '\0')) {
        if ((&g_enemies_record_field_17b)[enemie_term_limit] != '\0')
            goto continue_enemies_previous;
        if ((&g_combat_enemies_state_limit)[enemy_slot_next * 4] == '\0') {
            enemie_term_previous = path_find(
                locals.source_column, locals.source_row, locals.target_column, locals.target_row,
                (uint32_t)(&g_enemies_record_field_180 + enemie_term_limit),
                (uint32_t)(&g_enemies_record_field_17d + enemie_term_limit), '\x06');
            if (enemie_term_previous != 0) {
                (&g_enemies_record_field_17b)[enemie_term_limit] = 1;
                (&g_enemies_record_field_17c)[enemie_term_limit] = 0;
                goto continue_enemies_previous;
            }
            enemie_term_candidate = &g_combat_enemies_state_part + enemy_slot_next * 4;
            enemie_term = *enemie_term_candidate;
        continue_enemies:
            *enemie_term_candidate = enemie_term + '\x01';
        }
    } else {
        enemie_value_next = (uint32_t)(uint8_t)(&g_enemies_record_field_32)[enemie_term_limit];
        if (((short)locals.source_column + -1 <
             (int)((*(uint16_t *)(&g_enemies_record_field_46 + enemie_term_limit) -
                    enemie_term_previous) -
                   enemie_value_next)) ||
            ((int)(*(uint16_t *)(&g_enemies_record_field_46 + enemie_term_limit) +
                   enemie_term_previous + enemie_value_next) < (short)locals.source_column + 1)) {
        continue_enemies_next:
            (&g_enemies_record_field_31)[enemy_slot_next * 0x1a8] = 7;
            return 1;
        }
        if (((short)locals.source_row + -1 <
             (int)(((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + enemie_term_limit) -
                    (uint32_t)(uint8_t)(&g_enemies_record_field_4b)[enemie_term_limit]) -
                   enemie_value_next)) ||
            ((int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + enemie_term_limit) +
                   (uint32_t)(uint8_t)(&g_enemies_record_field_4b)[enemie_term_limit] +
                   enemie_value_next) < (short)locals.source_row + 1))
            goto continue_enemies_next;
        if ((&g_enemies_record_field_17b)[enemie_term_limit] != '\0')
            goto continue_enemies_previous;
        if ((&g_combat_enemies_state_limit)[enemy_slot_next * 4] == '\0') {
            enemie_term_previous = path_find(
                locals.source_column, locals.source_row, locals.target_column, locals.target_row,
                (uint32_t)(&g_enemies_record_field_180 + enemie_term_limit),
                (uint32_t)(&g_enemies_record_field_17d + enemie_term_limit), '\x06');
            if (enemie_term_previous != 0) {
                (&g_enemies_record_field_17b)[enemie_term_limit] = 1;
                (&g_enemies_record_field_17c)[enemie_term_limit] = 0;
                goto continue_enemies_previous;
            }
            enemie_term_candidate = &g_combat_enemies_state_part + enemy_slot_next * 4;
            enemie_term = *enemie_term_candidate;
            goto continue_enemies;
        }
    }
    enemie_term_previous = direction_between_world_points(locals.source_column, locals.source_row,
                                                          locals.target_column, locals.target_row);
    (&g_enemies_record_field_2c)[enemie_term_limit] = (char)enemie_term_previous;
continue_enemies_previous:
    enemie_term_limit = enemy_slot_next * 0x1a8;
    if ((((&g_enemies_record_field_35)[enemie_term_limit] & 8) == 0) ||
        (enemie_term_part =
             enemie_term_limit +
             (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_limit] * 0x48,
         (&g_enemies_record_field_81)[enemie_term_part] != '\x02')) {
        enemy_choose_attack_direction(enemy_slot_next);
        enemie_term_limit = enemy_slot_next * 0x1a8;
        if ((&g_enemies_record_field_22)[enemie_term_limit] == '\x02') {
            source_y = (&g_enemies_world_y)[enemy_slot_next * 0xd4];
            target_y = (&g_actors_world_y)
                [(uint32_t)(uint8_t)(&g_enemies_record_field_33)[enemie_term_limit] * 0x3ec];
            source_x = (&g_enemies_world_x)[enemy_slot_next * 0xd4];
            target_x = (&g_actors_world_x)
                [(uint32_t)(uint8_t)(&g_enemies_record_field_33)[enemie_term_limit] * 0x3ec];
            (&g_enemies_record_field_31)[enemie_term_limit] = 5;
            enemy_slot_next =
                direction_between_world_points(source_x, source_y, target_x, target_y);
            (&g_enemies_record_field_2c)[enemie_term_limit] = (char)enemy_slot_next;
        } else {
            if ((&g_enemies_record_field_22)[enemie_term_limit] == '\x01') {
                (&g_enemies_record_field_31)[enemie_term_limit] = 3;
            }
            enemie_term_previous = enemy_find_attack_target(enemy_slot_next);
            enemie_value = 4;
            if (enemie_term_previous == 0xff) {
                enemie_term_previous = enemy_move_step(enemy_slot_next);
                if (enemie_term_previous != 0) {
                    return 1;
                }
                if ((&g_enemies_record_field_17b)[enemie_term_limit] == '\x01') {
                    (&g_combat_enemies_state_candidate)[enemy_slot_next * 4] =
                        (&g_combat_enemies_state_candidate)[enemy_slot_next * 4] + '\x01';
                }
                enemie_value = 6;
            }
            (&g_enemies_record_field_31)[enemie_term_limit] = enemie_value;
        }
    } else {
        enemie_term_previous = (uint32_t)(uint8_t)(&g_enemies_record_field_33)[enemie_term_limit];
        if (enemie_term_previous == 0xff) {
            (&g_enemies_record_field_35)[enemie_term_limit] = 2;
            (&g_enemies_record_field_2d)[enemie_term_limit] = 0;
            (&g_enemies_record_field_31)[enemie_term_limit] = 2;
            (&g_enemies_record_field_56)[enemie_term_part] = 0;
        } else {
            enemie_term_next =
                direction_between_points((&g_enemies_world_x)[enemy_slot_next * 0xd4],
                                         (&g_enemies_world_y)[enemy_slot_next * 0xd4],
                                         (&g_actors_world_x)[enemie_term_previous * 0x3ec],
                                         (&g_actors_world_y)[enemie_term_previous * 0x3ec]);
            (&g_enemies_record_field_36)[enemie_term_limit] = enemie_term_next;
        }
    }
    return 1;
}

/**
 * 推进敌人巡逻或返回出生区的寻路逻辑。
 */
static uint32_t enemy_update_wander_path(uint32_t enemy_slot)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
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
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    short source_y;
    short source_x;
    bool condition_met;
    uint32_t random_value;
    uint32_t enemie_term;
    int shifted_value;
    int remainder;
    int absolute_delta;
    short target_x;
    short target_y;
    int remainder_next;
    uint32_t enemie_index;
    uint32_t enemy_slot_next;

    enemy_slot_next = enemy_slot & 0xffff;
    absolute_delta = enemy_slot_next * 0x1a8;
    if (*(uint16_t *)(&g_enemies_record_field_12 + absolute_delta) / 10 < 0xc) {
        if ((int)(uint32_t)(uint8_t)(&g_enemies_record_field_2f)[absolute_delta] <
            (int)(0xb - *(uint16_t *)(&g_enemies_record_field_12 + absolute_delta) / 10)) {
            (&g_enemies_record_field_2f)[absolute_delta] =
                (&g_enemies_record_field_2f)[absolute_delta] + 1;
            return 1;
        }
        (&g_enemies_record_field_2f)[absolute_delta] = 1;
    }
    random_value = enemy_move_step(enemy_slot_next);
    if (random_value == 0) {
        enemie_term = (*h1_gui->random_next)();
        random_value = enemie_term + 7;
        if (-1 < (int)enemie_term) {
            random_value = enemie_term;
        }
        absolute_delta = integer_absolute(enemie_term + ((int)random_value >> 3) * -8);
        (&g_enemies_record_field_2c)[enemy_slot_next * 0x1a8] = (char)absolute_delta;
        enemie_term = enemy_move_step(enemy_slot_next);
        random_value = (uint32_t)locals.tile_y;
        if (enemie_term == 0) {
            (&g_combat_enemies_state_candidate)[enemy_slot_next * 4] =
                (&g_combat_enemies_state_candidate)[enemy_slot_next * 4] + '\x01';
        }
    } else {
        absolute_delta = enemy_slot_next * 0x1a8;
        map_world_to_tile((&g_enemies_world_x)[enemy_slot_next * 0xd4],
                          (&g_enemies_world_y)[enemy_slot_next * 0xd4], &locals.tile_x,
                          &locals.tile_y);
        if (((&g_enemies_record_field_4a)[absolute_delta] != 0) ||
            ((&g_enemies_record_field_4b)[absolute_delta] != '\0')) {
            random_value = (uint32_t)((uint8_t)(&g_enemies_record_field_4a)[absolute_delta] >> 1);
            if (((int)(*(uint16_t *)(&g_enemies_record_field_46 + absolute_delta) - random_value) <
                 (int)(short)locals.tile_x) &&
                ((int)(short)locals.tile_x <
                 (int)(*(uint16_t *)(&g_enemies_record_field_46 + absolute_delta) +
                       random_value))) {
                if (((int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + absolute_delta) -
                           (uint32_t)((uint8_t)(&g_enemies_record_field_4b)[absolute_delta] >> 1)) <
                     (int)(short)locals.tile_y) &&
                    ((int)(short)locals.tile_y <
                     (int)((uint32_t)*(uint16_t *)(&g_enemies_record_field_48 + absolute_delta) +
                           (uint32_t)((uint8_t)(&g_enemies_record_field_4b)[absolute_delta] >>
                                      1)))) {
                    (&g_enemies_record_field_31)[absolute_delta] = 6;
                    return 1;
                }
            }
        }
        random_value = (uint32_t)locals.tile_y;
        absolute_delta = enemy_slot_next * 0x1a8;
        if ((&g_enemies_record_field_17b)[absolute_delta] == '\0') {
            if ((&g_combat_enemies_state_limit)[enemy_slot_next * 4] == '\0') {
                random_value =
                    path_find(locals.tile_x, locals.tile_y,
                              *(short *)(&g_enemies_record_field_46 + absolute_delta),
                              *(short *)(&g_enemies_record_field_48 + absolute_delta),
                              (uint32_t)(&g_enemies_record_field_180 + absolute_delta),
                              (uint32_t)(&g_enemies_record_field_17d + absolute_delta), '\n');
                if (random_value != 0) {
                    random_value = (uint32_t)locals.tile_y;
                    (&g_enemies_record_field_17b)[absolute_delta] = 1;
                    (&g_enemies_record_field_17c)[absolute_delta] = 0;
                    goto continue_enemies;
                }
                target_y = *(short *)(&g_enemies_record_field_48 + absolute_delta);
                target_x = *(short *)(&g_enemies_record_field_46 + absolute_delta);
                (&g_combat_enemies_state_part)[enemy_slot_next * 4] =
                    (&g_combat_enemies_state_part)[enemy_slot_next * 4] + '\x01';
            } else {
                target_y = *(short *)(&g_enemies_record_field_48 + absolute_delta);
                target_x = *(short *)(&g_enemies_record_field_46 + absolute_delta);
            }
            enemie_term =
                direction_between_world_points(locals.tile_x, locals.tile_y, target_x, target_y);
            random_value = (uint32_t)locals.tile_y;
            (&g_enemies_record_field_2c)[absolute_delta] = (char)enemie_term;
        }
    }
continue_enemies:
    enemie_term = 0xff;
    condition_met = true;
    if ((random_value & 1) == 0) {
        absolute_delta = (int)((random_value - 2) * 0x10000) >> 0x10;
        if (absolute_delta <= (short)random_value + 2) {
            do {
                remainder_next =
                    (int)(((locals.tile_x - 1) + absolute_delta % 2) * 0x10000) >> 0x10;
                if ((condition_met) && (remainder_next <= (short)locals.tile_x + 1)) {
                    do {
                        if ((-1 < remainder_next) &&
                            ((-1 < absolute_delta && (enemie_index = 0, condition_met)))) {
                            remainder = 0;
                            do {
                                remainder = remainder * 4 + enemie_index * -5;
                                if ((((&g_actors_id)[remainder * 4] != 0) &&
                                     (map_world_to_tile((&g_actors_world_x)[remainder * 4],
                                                        (&g_actors_world_y)[remainder * 4],
                                                        &locals.tile_x_next, &locals.tile_y_next),
                                      (short)locals.tile_x_next == remainder_next)) &&
                                    ((short)locals.tile_y_next == absolute_delta)) {
                                    condition_met = false;
                                    enemie_term = enemie_index;
                                    break;
                                }
                                enemie_index = enemie_index + 1 & 0xff;
                                remainder = enemie_index << 6;
                            } while (enemie_index < 5);
                        }
                        remainder_next = (remainder_next + 1) * 0x10000 >> 0x10;
                    } while ((condition_met) && (remainder_next <= (short)locals.tile_x + 1));
                }
                absolute_delta = (int)(short)((short)absolute_delta + 1);
            } while ((condition_met) && (absolute_delta <= (short)locals.tile_y + 2));
        }
    } else {
        absolute_delta = (int)((random_value - 2) * 0x10000) >> 0x10;
        if (absolute_delta <= (short)random_value + 2) {
            do {
                remainder_next = (int)((locals.tile_x - 1) * 0x10000) >> 0x10;
                if ((condition_met) && (remainder = (absolute_delta + 1) % 2,
                                        remainder_next <= ((short)locals.tile_x + 1) - remainder)) {
                    do {
                        if ((-1 < remainder_next) &&
                            ((-1 < absolute_delta && (enemie_index = 0, condition_met)))) {
                            shifted_value = 0;
                            do {
                                shifted_value = shifted_value * 4 + enemie_index * -5;
                                if ((((&g_actors_id)[shifted_value * 4] != 0) &&
                                     (map_world_to_tile((&g_actors_world_x)[shifted_value * 4],
                                                        (&g_actors_world_y)[shifted_value * 4],
                                                        &locals.tile_x_next, &locals.tile_y_next),
                                      (short)locals.tile_x_next == remainder_next)) &&
                                    ((short)locals.tile_y_next == absolute_delta)) {
                                    condition_met = false;
                                    enemie_term = enemie_index;
                                    break;
                                }
                                enemie_index = enemie_index + 1 & 0xff;
                                shifted_value = enemie_index << 6;
                            } while (enemie_index < 5);
                        }
                        remainder_next = (remainder_next + 1) * 0x10000 >> 0x10;
                    } while ((condition_met) &&
                             (remainder_next <= ((short)locals.tile_x + 1) - remainder));
                }
                absolute_delta = (absolute_delta + 1) * 0x10000 >> 0x10;
            } while ((condition_met) && (absolute_delta <= (short)locals.tile_y + 2));
        }
    }
    if (enemie_term != 0xff) {
        absolute_delta = enemy_slot_next * 0x1a8;
        target_y = (&g_actors_world_y)[enemie_index * 0x3ec];
        target_x = (&g_actors_world_x)[enemie_index * 0x3ec];
        source_y = (&g_enemies_world_y)[enemy_slot_next * 0xd4];
        source_x = (&g_enemies_world_x)[enemy_slot_next * 0xd4];
        (&g_enemies_record_field_31)[absolute_delta] = 8;
        (&g_enemies_record_field_22)[absolute_delta] = 1;
        enemy_slot_next = direction_between_world_points(source_x, source_y, target_x, target_y);
        (&g_enemies_record_field_2c)[absolute_delta] = (char)enemy_slot_next;
    }
    return 1;
}

/**
 * 根据玩家相对位置选择攻击朝向。
 */
static uint32_t enemy_choose_attack_direction(uint32_t enemy_slot)
{
    uint8_t enemie_term;
    uint32_t enemie_index;
    int remainder;
    uint32_t random_value;
    int enemie_term_next;
    uint32_t masked_value;

    masked_value = enemy_slot & 0xffff;
    enemie_term_next = masked_value * 0x1a8;
    if ((&g_enemies_record_field_50)[masked_value * 0xd4] != 0) {
        enemie_index = runtime_random();
        remainder = integer_absolute((int)enemie_index % 100);
        if (remainder < 0x32) {
            (&g_enemies_record_field_22)[enemie_term_next] = 2;
            (&g_enemies_record_field_35)[enemie_term_next] = 8;
            (&g_enemies_record_field_2d)[enemie_term_next] = 4;
            enemie_index = 0;
            remainder = 0;
            do {
                if ((&g_enemies_record_field_50)[(remainder + enemie_index) * 4 +
                                                 masked_value * 0xd4] == 0)
                    break;
                enemie_index = enemie_index + 1 & 0xff;
                remainder = enemie_index << 3;
            } while (enemie_index < 4);
            random_value = runtime_random();
            if (enemie_index == 0) {
                trap(7);
            }
            enemie_index = integer_absolute((int)random_value % (int)enemie_index);
            if ((uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] !=
                (enemie_index & 0xff)) {
                (&g_enemies_record_field_56)
                    [enemie_term_next +
                     (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] * 0x48] = 0;
            }
            random_value = (uint32_t)(uint8_t)(&g_enemies_record_field_33)[enemie_term_next];
            (&g_enemies_record_field_23)[enemie_term_next] = (char)enemie_index;
            if (random_value == 0xff) {
                (&g_enemies_record_field_31)[enemie_term_next] = 2;
                return 1;
            }
            enemie_term = direction_between_points((&g_enemies_world_x)[masked_value * 0xd4],
                                                   (&g_enemies_world_y)[masked_value * 0xd4],
                                                   (&g_actors_world_x)[random_value * 0x3ec],
                                                   (&g_actors_world_y)[random_value * 0x3ec]);
            (&g_enemies_record_field_36)[enemie_term_next] = enemie_term;
            remainder = enemie_term_next +
                        (uint32_t)(uint8_t)(&g_enemies_record_field_23)[enemie_term_next] * 0x48;
            if (*(short *)(&g_enemies_record_field_52 + remainder) == 0) {
                (&g_enemies_record_field_56)[remainder] = 1;
            } else {
                (&g_enemies_record_field_22)[enemie_term_next] = 1;
            }
            goto continue_enemies;
        }
    }
    (&g_enemies_record_field_22)[enemie_term_next] = 1;
continue_enemies:
    (&g_enemies_record_field_31)[masked_value * 0x1a8] = 5;
    return 1;
}

/**
 * 检查敌人和玩家间的位置与可攻击条件。
 */
static uint32_t enemy_can_reach_player(uint32_t enemy_slot, short target_column, short target_row)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    int shifted_value;
    uint32_t enemie_term;
    int enemie_term_next;
    uint32_t enemie_index;
    int enemie_index_next;
    int enemie_term_previous;
    uint32_t enemie_value;
    uint32_t masked_value;

    masked_value = enemy_slot & 0xffff;
    locals.saved_value = masked_value * 2;
    enemie_value = (uint32_t)target_row;
    enemie_term_next = (int)target_column;
    (&g_enemies_record_field_33)[masked_value * 0x1a8] = 0xff;
    enemie_term = (uint32_t)(uint8_t)(&g_enemies_record_field_32)[masked_value * 0x1a8];
    if ((enemie_value & 1) == 0) {
        enemie_term_previous = (int)((enemie_value + enemie_term * -4) * 0x10000) >> 0x10;
        if (enemie_term_previous <= (int)(enemie_value + enemie_term * 4)) {
            locals.saved_value_next = enemie_term_next - enemie_term;
            do {
                for (enemie_index_next = locals.saved_value_next + enemie_term_previous % 2;
                     enemie_index_next = enemie_index_next * 0x10000 >> 0x10,
                    enemie_index_next <= (int)(enemie_term_next + enemie_term);
                     enemie_index_next = enemie_index_next + 1) {
                    if ((-1 < enemie_index_next) && (-1 < enemie_term_previous)) {
                        enemie_index = 0;
                        shifted_value = 0;
                        do {
                            shifted_value = shifted_value * 4 + enemie_index * -5;
                            if ((((&g_actors_id)[shifted_value * 4] != 0) &&
                                 (map_world_to_tile((&g_actors_world_x)[shifted_value * 4],
                                                    (&g_actors_world_y)[shifted_value * 4],
                                                    &locals.tile_x, &locals.tile_y),
                                  (short)locals.tile_x == enemie_index_next)) &&
                                ((short)locals.tile_y == enemie_term_previous))
                                goto continue_enemies;
                            enemie_index = enemie_index + 1 & 0xff;
                            shifted_value = enemie_index << 6;
                        } while (enemie_index < 5);
                    }
                }
                enemie_term_previous = (int)(short)((short)enemie_term_previous + 1);
            } while (enemie_term_previous <= (int)(enemie_value + enemie_term * 4));
        }
    } else {
        enemie_term_previous = (int)((enemie_value + enemie_term * -4) * 0x10000) >> 0x10;
        if (enemie_term_previous <= (int)(enemie_value + enemie_term * 4)) {
            locals.saved_value_next = enemie_term_next - enemie_term;
            do {
                for (enemie_index_next = (int)(short)locals.saved_value_next;
                     enemie_index_next <=
                     (int)((enemie_term_next + enemie_term) - (enemie_term_previous + 1) % 2);
                     enemie_index_next = (enemie_index_next + 1) * 0x10000 >> 0x10) {
                    if ((-1 < enemie_index_next) && (-1 < enemie_term_previous)) {
                        enemie_index = 0;
                        shifted_value = 0;
                        do {
                            shifted_value = shifted_value * 4 + enemie_index * -5;
                            if ((((&g_actors_id)[shifted_value * 4] != 0) &&
                                 (map_world_to_tile((&g_actors_world_x)[shifted_value * 4],
                                                    (&g_actors_world_y)[shifted_value * 4],
                                                    &locals.tile_x, &locals.tile_y),
                                  (short)locals.tile_x == enemie_index_next)) &&
                                ((short)locals.tile_y == enemie_term_previous)) {
                            continue_enemies:
                                enemie_term_next = locals.saved_value * 0x80 + masked_value * 0xa8;
                                (&g_enemies_record_field_31)[enemie_term_next] = 3;
                                (&g_enemies_record_field_33)[enemie_term_next] = (char)enemie_index;
                                return 1;
                            }
                            enemie_index = enemie_index + 1 & 0xff;
                            shifted_value = enemie_index << 6;
                        } while (enemie_index < 5);
                    }
                }
                enemie_term_previous = (enemie_term_previous + 1) * 0x10000 >> 0x10;
            } while (enemie_term_previous <= (int)(enemie_value + enemie_term * 4));
        }
    }
    return 1;
}

/**
 * 检查敌人当前目标角色是否仍有效。
 */
static uint32_t enemy_target_is_active(uint32_t enemy_slot)
{
    uint32_t enemie_term;
    uint8_t *enemie_value;
    uint32_t masked_value;
    int enemie_term_next;
    int enemie_term_previous;
    int enemie_value_next;

    masked_value = enemy_slot & 0xffff;
    enemie_term_next = masked_value * 0x1a8;
    if (((&g_enemies_id)[masked_value * 0xd4] != 0) &&
        (enemie_term_previous = masked_value * 4, (&g_enemies_health)[masked_value * 0xd4] != 0)) {
        enemie_value_next = 0x32;
        if (4 < masked_value) {
            enemie_value_next = 0xfa;
        }
        if (((uint8_t)(&g_combat_enemies_state_part)[enemie_term_previous] < 6) &&
            ((uint8_t)(&g_combat_enemies_state_candidate)[enemie_term_previous] < 6)) {
            if ((uint8_t)(&g_enemies_record_field_32)[enemie_term_next] <
                (uint8_t)(&g_combat_enemies_state_previous)[enemie_term_previous]) {
                enemie_value = &g_combat_enemies_state_limit + enemie_term_previous;
                enemie_term = *enemie_value - 1;
                if (*enemie_value != 0) {
                    *enemie_value = (uint8_t)enemie_term;
                    return enemie_term;
                }
                (&g_enemies_record_field_32)[enemie_term_next] =
                    (&g_enemies_record_field_32)[enemie_term_next] + 1;
                *enemie_value = 0;
            }
        } else {
            if ((&g_enemies_record_field_32)[enemie_term_next] != '\x01') {
                (&g_enemies_record_field_32)[enemie_term_next] = 1;
                (&g_combat_enemies_state_limit)[enemie_term_previous] = 0x78;
            }
            (&g_combat_enemies_state_candidate)[enemie_term_previous] = 0;
            (&g_combat_enemies_state_part)[enemie_term_previous] = 0;
        }
        masked_value =
            enemie_value_next *
            (0xb - *(uint16_t *)(&g_enemies_record_field_12 + masked_value * 0x1a8) / 10);
        if (masked_value == 0) {
            trap(7);
        }
        if ((int)(uint32_t)g_frame_counter % (int)masked_value == 0) {
            (&g_combat_enemies_state_part)[enemie_term_previous] = 0;
            (&g_combat_enemies_state_candidate)[enemie_term_previous] = 0;
        }
        return masked_value;
    }
    masked_value = masked_value * 4;
    (&g_combat_enemies_state_part)[masked_value] = 0;
    (&g_combat_enemies_state_candidate)[masked_value] = 0;
    return masked_value;
}

/**
 * 更新敌人生成、待机计时和动作状态。
 */
uint32_t enemies_update_states(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[2];
            short x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[4];
            short y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_direction[6];
            uint8_t direction;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_action[7];
            uint8_t action;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_flags[8];
            uint8_t flags[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_appearance[10];
            uint16_t appearance;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_script_id[12];
            uint16_t script_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_interaction_id[14];
            uint16_t interaction_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_level[16];
            uint16_t level;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_range_x[18];
            uint8_t range_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_range_y[19];
            uint8_t range_y[5];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), direction) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), action) == 7, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), flags) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), appearance) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), script_id) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), interaction_id) == 14, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), level) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), range_x) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), range_y) == 19, "local record offset");
    uint32_t enemy_slot;
    uint32_t enemie_result;

    enemy_slot = enemy_roll_spawn_parameters(
        &locals.resource_id, &locals.x, &locals.y, &locals.direction, &locals.action,
        (char *)locals.flags, &locals.appearance, &locals.script_id,
        (short *)&locals.interaction_id, (short *)&locals.level, (char *)&locals.range_x,
        (char *)locals.range_y);
    enemie_result = 0;
    if (enemy_slot != 0) {
        enemy_slot =
            enemy_spawn(locals.resource_id, locals.x, locals.y, locals.direction, locals.action,
                        locals.flags[0], locals.appearance, locals.script_id, locals.interaction_id,
                        locals.level, locals.range_x, locals.range_y[0]);
        enemie_result = 0;
        if (enemy_slot != 0xffff) {
            enemy_update_action_timers(enemy_slot);
            enemie_result = 1;
        }
    }
    return enemie_result;
}

/**
 * 按资源编号查找敌人并返回槽位。
 * @param resource_id 资源索引中的编号。
 */
short enemy_find_by_resource(short resource_id, uint16_t *slot_out)
{
    uint32_t enemie_index;
    short enemie_index_next;

    enemie_index_next = 0;
    enemie_index = 0;
    do {
        if ((&g_enemies_id)[enemie_index * 0xd4] == resource_id) {
            *slot_out = (uint16_t)enemie_index;
            enemie_index_next = enemie_index_next + 1;
        }
        enemie_index = enemie_index + 1 & 0xffff;
    } while (enemie_index < 0x32);
    return enemie_index_next;
}

/**
 * 清空指定敌人记录。
 */
uint32_t enemy_remove(uint32_t enemy_slot)
{
    uint8_t *masked_value;

    masked_value =
        bytes_fill((uint8_t *)(&g_enemies_id + (enemy_slot & 0xffff) * 0xd4), '\0', 0x1a8);
    return (uint32_t)masked_value;
}

/**
 * 清空当前地图的全部敌人记录。
 */
uint32_t enemies_clear(void)
{
    int shifted_value;
    uint32_t enemie_index;

    enemie_index = 0;
    shifted_value = 0;
    do {
        bytes_fill((uint8_t *)(&g_enemies_id + enemie_index * 0x54 + shifted_value * 0x40), '\0',
                   0x1a8);
        enemie_index = enemie_index + 1 & 0xffff;
        shifted_value = enemie_index << 1;
    } while (enemie_index < 0x32);
    return 0;
}
