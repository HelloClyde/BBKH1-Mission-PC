/** @file progression.c
 * character/progression：按职责组织的原生 C 实现。
 */
#include "game/character/progression.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/character/equipment_bonuses.h"
#include "game/character/stats.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/character_creation.h"
#include "game/world/map_loading.h"

static uint32_t actor_initialize_spawn_state(int actor_address, uint16_t spawn_state);
static uint32_t actor_initialize_appearance(uint16_t *actor_address, uint16_t appearance_resource);
static uint32_t actor_initialize_progression(int actor_address);
static uint32_t actor_update_portrait_origin(void);

/**
 * 检查经验阈值，提升等级并发放属性与技能点。
 * @param actor_address 角色记录的 32 位原生地址。
 * 修改状态：g_actors_health, g_actors_spirit, g_actors_skill。
 */
uint32_t actor_try_level_up(int actor_address)
{
    uint32_t level_up_result;
    uint16_t attribute_points;

    level_up_result = (uint32_t)(actor_record(actor_address)->experience <
                                 actor_record(actor_address)->next_level_experience);
    if (level_up_result == 0) {
        level_up_result = 0;
        if (actor_record(actor_address)->level < 99) {
            actor_record(actor_address)->level = actor_record(actor_address)->level + 1;
            attribute_points = (short)actor_record(actor_address)->attribute_points + 5;
            actor_record(actor_address)->attribute_points = attribute_points;
            if (99 < attribute_points) {
                actor_record(actor_address)->attribute_points = 99;
            }
            if ((actor_record(actor_address)->level & 1) == 0) {
                actor_record(actor_address)->learning_points =
                    (short)actor_record(actor_address)->learning_points + 1;
            }
            actor_apply_equipment_bonuses(actor_address, '\n', '\0');
            actor_apply_equipment_bonuses(actor_address, '\n', '\x01');
            g_actors_spirit = g_actors_max_spirit;
            g_actors_health = g_actors_max_health;
            g_actors_skill = g_actors_max_skill;
            actor_record(actor_address)->level_experience = 0;
            level_up_result =
                script_run_resource(0x62, '\x02', actor_record(actor_address)->level - 1 & 0xffff);
            *(uint8_t *)(actor_address + 0x90) = 0x80;
        }
    }
    return level_up_result;
}

/**
 * 按原经验倍率增加经验并检查升级。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_award_scaled_experience(int actor_address, uint32_t experience)
{
    uint32_t masked_value;

    masked_value = (uint32_t)((uint64_t)((int64_t)(int)(experience & 0xffff) * 0x66666667) >> 0x21);
    actor_record(actor_address)->experience =
        (int)actor_record(actor_address)->experience + masked_value;
    actor_record(actor_address)->level_experience =
        (int)actor_record(actor_address)->level_experience + masked_value;
    masked_value = actor_try_level_up(actor_address);
    return masked_value;
}

/**
 * 增加击杀奖励经验并处理升级。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_award_experience(int actor_address, int experience)
{
    uint32_t random_value;
    int remainder;

    random_value = runtime_random();
    if (actor_record(actor_address)->level == 0) {
        trap(7);
    }
    remainder = integer_absolute((int)random_value %
                                 (int)(((uint32_t)*(uint16_t *)(experience + 10) * 10) /
                                           (uint32_t)actor_record(actor_address)->level +
                                       1));
    random_value = remainder + 5U & 0xffff;
    actor_record(actor_address)->level_experience =
        (int)actor_record(actor_address)->level_experience + random_value;
    actor_record(actor_address)->experience =
        (int)actor_record(actor_address)->experience + random_value;
    random_value = actor_try_level_up(actor_address);
    return random_value;
}

/**
 * 扣除本级经验的一半作为死亡损失。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_apply_death_penalty(int actor_address)
{
    uint32_t progression_term;
    uint32_t progression_term_next;

    progression_term_next = actor_record(actor_address)->level_experience >> 1;
    progression_term = (int)actor_record(actor_address)->experience - progression_term_next;
    actor_record(actor_address)->experience = progression_term;
    actor_record(actor_address)->level_experience =
        actor_record(actor_address)->level_experience - progression_term_next;
    return progression_term;
}

/**
 * 按脚本要求调整角色经验并检查升级。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_adjust_experience(int actor_address, char experience)
{
    uint32_t shifted_value;
    int absolute_delta;
    uint32_t masked_value;

    shifted_value = (int)((uint32_t)actor_record(actor_address)->level +
                          (uint32_t)*(uint16_t *)(actor_address + 0x3a)) >>
                    1;
    if (shifted_value == 0) {
        trap(7);
    }
    absolute_delta = integer_absolute((uint32_t)actor_record(actor_address)->level -
                                      (uint32_t)*(uint16_t *)(actor_address + 0x3a));
    if (absolute_delta + 1 == 0) {
        trap(7);
    }
    masked_value = (int)(1 / shifted_value) / (absolute_delta + 1) & 0xffff;
    shifted_value = masked_value >> 1;
    if (experience == '\x02') {
        actor_record(actor_address)->level_experience =
            (int)actor_record(actor_address)->level_experience + shifted_value;
        actor_record(actor_address)->experience =
            (int)actor_record(actor_address)->experience + shifted_value;
    } else if (experience == '\x03') {
        shifted_value = (masked_value << 3) / 10;
        actor_record(actor_address)->level_experience =
            (int)actor_record(actor_address)->level_experience + shifted_value;
        actor_record(actor_address)->experience =
            (int)actor_record(actor_address)->experience + shifted_value;
    }
    shifted_value = actor_try_level_up(actor_address);
    return shifted_value;
}

/**
 * 在指定角色槽创建玩家并初始化位置和基础属性。
 * 修改状态：g_background_resource。
 */
uint32_t actor_create_player(uint32_t actor_slot, uint16_t spawn_resource,
                             uint16_t appearance_resource, uint16_t spawn_state)
{
    short resource_id;
    uint32_t attribute_word;
    uint32_t entry_index;
    int progression_term;
    short *actor_address;
    uint16_t *actor_address_next;
    uint32_t masked_value;

    masked_value = actor_slot & 0xff;
    actor_address = &g_actors_id + masked_value * 0x3ec;
    entry_index = 0;
    if (*actor_address == 0) {
        bytes_fill((uint8_t *)actor_address, '\0', 0x7d8);
        attribute_word = character_creation_run((int)actor_address);
        entry_index = 0;
        if (attribute_word != 0) {
            entry_index = 0x24;
            if ((&g_actors_record_field_34)[masked_value * 0x7d8] == '\0') {
                entry_index = 5;
                appearance_resource = spawn_resource;
            }
            script_run_resource(99, '\x01', entry_index);
            progression_term = masked_value * 0x7d8;
            actor_address_next = &g_actors_id + masked_value * 0x3ec;
            g_background_resource = g_selected_resource;
            actor_initialize_spawn_state((int)actor_address_next, spawn_state);
            actor_initialize_appearance(actor_address_next, appearance_resource);
            resource_id = *(short *)(&g_actors_record_field_26 + progression_term);
            (&g_actors_sprite_id)[masked_value * 0x3ec] = resource_id;
            entry_index = entity_descriptor_get(resource_id);
            *(uint16_t *)(&g_actors_sprite_frame + progression_term) =
                *(uint16_t *)(entry_index + 4);
            *(uint16_t *)(&g_actors_record_field_b6 + progression_term) =
                *(uint16_t *)(entry_index + 4);
            actor_initialize_progression((int)actor_address_next);
            actor_update_portrait_origin();
            entry_index = 1;
        }
    }
    return entry_index;
}

/**
 * 设置新角色的初始朝向、动作与场景标志。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t actor_initialize_spawn_state(int actor_address, uint16_t spawn_state)
{
    *(uint16_t *)(actor_address + 0x8e) = spawn_state;
    *(uint8_t *)(actor_address + 0xaa) = *(uint8_t *)(actor_address + 0xaa) | 1;
    *(uint8_t *)(actor_address + 0x8c) = 1;
    *(uint8_t *)(actor_address + 0x88) = 0;
    *(uint8_t *)(actor_address + 0x8a) = 0;
    *(uint8_t *)(actor_address + 0x8b) = 1;
    actor_record(actor_address)->world_x = 0;
    actor_record(actor_address)->world_y = 0;
    *(uint8_t *)(actor_address + 0x89) = 0;
    return 1;
}

/**
 * 读取并复制角色外观和动画定义。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t actor_initialize_appearance(uint16_t *actor_address, uint16_t appearance_resource)
{
    uint32_t attribute_word;
    uint32_t resource_id;

    resource_id = (uint32_t)appearance_resource;
    if (resource_id - 1 < 15000) {
        attribute_word = resource_data_get(resource_id);
        if ((uint8_t *)(attribute_word + 0x10) != (uint8_t *)0x0) {
            *(uint8_t *)((int)actor_address + 3) = 1;
            *actor_address = appearance_resource;
            *(uint8_t *)(actor_address + 1) = 1;
            actor_address[2] = 0;
            actor_address[3] = 0;
            actor_address[0x3d2] = 0;
            actor_address[0x3d3] = 0;
            bytes_copy_forward((uint8_t *)(actor_address + 0xe), (uint8_t *)(attribute_word + 0x10),
                               0xc);
            resource_id = resource_release(resource_id);
            return resource_id;
        }
    }
    return 0;
}

/**
 * 初始化等级、经验、属性点及战斗派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t actor_initialize_progression(int actor_address)
{
    uint32_t attribute_word;
    uint32_t equipment_bonus;

    actor_record(actor_address)->level = 1;
    actor_record(actor_address)->experience = 0;
    actor_record(actor_address)->level_experience = 0;
    script_run_resource(0x62, '\x02', 0);
    attribute_word = 3;
    equipment_bonus = 0;
    *(uint16_t *)(actor_address + 0x3a) = 1;
    script_run_resource(0x62, '\x03', 0);
    *(uint8_t *)(actor_address + 0x80) = 0;
    actor_record(actor_address)->selected_equipment_slot = 0;
    *(uint8_t *)(actor_address + 0x82) = 0;
    actor_record(actor_address)->attribute_points = 0;
    *(uint16_t *)(actor_address + 0x74) = 0;
    actor_record(actor_address)->learning_points = 0;
    actor_rebuild_base_attack(actor_address);
    actor_rebuild_spirit_attack(actor_address);
    actor_rebuild_skill_attack(actor_address);
    actor_rebuild_accuracy(actor_address);
    actor_rebuild_agility_value(actor_address);
    actor_reset_attack_rate(actor_address);
    actor_rebuild_base_defense(actor_address);
    actor_rebuild_primary_defense(actor_address, attribute_word, equipment_bonus);
    actor_rebuild_secondary_defense(actor_address, attribute_word, equipment_bonus);
    actor_rebuild_evasion(actor_address);
    actor_rebuild_max_health(actor_address);
    actor_rebuild_max_spirit(actor_address);
    actor_rebuild_max_skill(actor_address);
    *(uint8_t *)(actor_address + 0x7f) = 1;
    *(uint8_t *)(actor_address + 0x7b) = 1;
    *(uint8_t *)(actor_address + 0x7c) = 1;
    *(uint8_t *)(actor_address + 0x7d) = 1;
    *(uint8_t *)(actor_address + 0x7e) = 1;
    actor_record(actor_address)->health = actor_record(actor_address)->max_health;
    actor_record(actor_address)->spirit = actor_record(actor_address)->max_spirit;
    actor_record(actor_address)->skill = actor_record(actor_address)->max_skill;
    *(uint8_t *)(actor_address + 0x7a) = 0;
    return (uint32_t)actor_record(actor_address)->max_health;
}

/**
 * 根据当前角色图片尺寸计算头像和显示原点。
 * 修改状态：g_world_rendering_state, g_world_rendering_state_next。
 */
static uint32_t actor_update_portrait_origin(void)
{
    uint16_t *progression_term;
    uint32_t progression_term_next;

    progression_term = (uint16_t *)resource_data_get(
        (uint32_t)(uint16_t)(&g_actors_sprite_id)[(uint32_t)g_active_actor_slot * 0x3ec]);
    progression_term_next = 0;
    if (progression_term != (uint16_t *)0x0) {
        g_world_rendering_state_next =
            (short)((int)(0x120 - (uint32_t)progression_term[3]) >> 1) + -8 + progression_term[1];
        g_world_rendering_state =
            (uint16_t)(((int)((((int)(0x200 - (uint32_t)progression_term[2]) >> 1) +
                               (uint32_t)*progression_term) *
                              0x10000) >>
                        0x12)
                       << 2);
        progression_term_next = resource_release(
            (uint32_t)(uint16_t)(&g_actors_sprite_id)[(uint32_t)g_active_actor_slot * 0x3ec]);
    }
    return progression_term_next;
}
