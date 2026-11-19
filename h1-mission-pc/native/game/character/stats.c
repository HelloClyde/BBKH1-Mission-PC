/** @file stats.c
 * character/stats：按职责组织的原生 C 实现。
 */
#include "game/character/stats.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "runtime/float32.h"

/**
 * 根据武器、灵气点和基础攻击重算灵气攻击上下界。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_spirit_attack(int actor_address)
{
    uint16_t spirit_points;
    uint32_t scale_word;
    int weapon_or_attack_value;
    uint32_t weapon_divisor;
    uint32_t weapon_attack_bonus;
    uint32_t attack_word;

    weapon_or_attack_value =
        (uint32_t)actor_record(actor_address)->selected_equipment_slot * 0x48 + actor_address;
    weapon_attack_bonus = 0;
    if (*(char *)(weapon_or_attack_value + 0x211) == '\x01') {
        weapon_divisor = (uint32_t)*(uint8_t *)(weapon_or_attack_value + 0x222);
        weapon_attack_bonus = (uint32_t)*(uint16_t *)(weapon_or_attack_value + 0x21e);
    }
    spirit_points = actor_record(actor_address)->spirit_points;
    if (weapon_divisor == 0) {
        attack_word = (uint32_t)actor_record(actor_address)->attack_min;
    } else {
        if (weapon_divisor == 0) {
            trap(7);
        }
        attack_word = (int)(uint32_t)actor_record(actor_address)->attack_min / (int)weapon_divisor;
    }
    attack_word = soft_i32_to_f32(attack_word);
    scale_word = soft_i32_to_f32((int)(short)spirit_points);
    if ((short)spirit_points < 0) {
        scale_word = soft_f32_add(scale_word, k_f32_u16_range);
    }
    scale_word = soft_f32_divide(scale_word, k_f32_nine);
    attack_word = soft_f32_add(attack_word, scale_word);
    scale_word = soft_i32_to_f32(weapon_attack_bonus);
    attack_word = soft_f32_add(attack_word, scale_word);
    weapon_or_attack_value = soft_f32_to_u32(attack_word);
    actor_record(actor_address)->spirit_attack_min = (short)weapon_or_attack_value;
    if (weapon_divisor == 0) {
        attack_word = (uint32_t)actor_record(actor_address)->attack_max;
    } else {
        if (weapon_divisor == 0) {
            trap(7);
        }
        attack_word = (int)(uint32_t)actor_record(actor_address)->attack_max / (int)weapon_divisor;
    }
    attack_word = soft_i32_to_f32(attack_word + (spirit_points >> 2));
    weapon_attack_bonus = soft_i32_to_f32(weapon_attack_bonus);
    weapon_attack_bonus = soft_f32_multiply(weapon_attack_bonus, k_f32_one_and_half);
    weapon_attack_bonus = soft_f32_add(attack_word, weapon_attack_bonus);
    weapon_attack_bonus = soft_f32_to_u32(weapon_attack_bonus);
    actor_record(actor_address)->spirit_attack_max = (short)weapon_attack_bonus;
    return weapon_attack_bonus;
}

/**
 * 重算角色攻击、防御、生命、灵气和技能值等派生属性。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_derived_stats(int actor_address)
{
    uint32_t spirit_defense_bonus;
    uint32_t skill_defense_bonus;
    uint8_t selected_equipment_slot;
    short signed_spirit_points;
    short signed_skill_points;
    uint16_t agility;
    uint16_t level;
    uint16_t physique;
    uint16_t base_defense;
    short spirit_points;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t denominator_word;
    uint32_t numerator_word;
    int record_or_stat_value;
    int equipped_record_address;
    uint32_t skill_point_word;
    uint32_t left_word_previous;

    actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
    left_word_previous = 0;
    actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
    actor_rebuild_spirit_attack(actor_address);
    record_or_stat_value =
        (uint32_t)actor_record(actor_address)->selected_equipment_slot * 0x48 + actor_address;
    if (*(char *)(record_or_stat_value + 0x211) == '\x01') {
        left_word_previous = (uint32_t)*(uint16_t *)(record_or_stat_value + 0x21e);
    }
    signed_skill_points = (short)actor_record(actor_address)->skill_points;
    skill_point_word = (uint32_t)signed_skill_points;
    left_word = soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word_previous);
    left_word_next = soft_i32_to_f32(skill_point_word);
    if ((int)skill_point_word < 0) {
        left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
    }
    denominator_word = soft_f32_divide(left_word_next, k_f32_ten);
    left_word_next = k_f32_two_hundred;
    numerator_word = soft_f32_add(denominator_word, k_f32_two_hundred);
    denominator_word = k_f32_one_hundred;
    numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
    left_word = soft_f32_multiply(left_word, numerator_word);
    record_or_stat_value = soft_f32_to_u32(left_word);
    actor_record(actor_address)->skill_attack_min = (short)record_or_stat_value;
    left_word_previous =
        soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word_previous);
    left_word = soft_i32_to_f32(skill_point_word);
    if ((int)skill_point_word < 0) {
        left_word = soft_f32_add(left_word, k_f32_u16_range);
    }
    left_word = soft_f32_divide(left_word, k_f32_ten);
    left_word = soft_f32_add(left_word, left_word_next);
    left_word = soft_f32_divide(left_word, denominator_word);
    left_word_previous = soft_f32_multiply(left_word_previous, left_word);
    record_or_stat_value = soft_f32_to_u32(left_word_previous);
    agility = actor_record(actor_address)->agility;
    level = actor_record(actor_address)->level;
    selected_equipment_slot = actor_record(actor_address)->selected_equipment_slot;
    physique = actor_record(actor_address)->physique;
    actor_record(actor_address)->skill_attack_max = (short)record_or_stat_value;
    record_or_stat_value = (uint32_t)selected_equipment_slot * 0x48 + actor_address;
    actor_record(actor_address)->movement_rate = 100;
    actor_record(actor_address)->hit_rating = agility + level * 3 + (physique >> 2);
    actor_record(actor_address)->defense = agility / 3;
    actor_record(actor_address)->agility_rating = agility;
    if (*(char *)(record_or_stat_value + 0x211) == '\x02') {
        if (*(char *)(record_or_stat_value + 0x212) == '\x01') {
            spirit_defense_bonus = (uint32_t)*(uint16_t *)(record_or_stat_value + 0x21e);
        }
    } else {
        spirit_defense_bonus = 0;
    }
    base_defense = actor_record(actor_address)->defense;
    left_word_previous = soft_i32_to_f32(base_defense + spirit_defense_bonus);
    signed_spirit_points = (short)actor_record(actor_address)->spirit_points;
    spirit_points = (short)actor_record(actor_address)->spirit_points;
    left_word = soft_i32_to_f32((int)signed_spirit_points);
    if (signed_spirit_points < 0) {
        left_word = soft_f32_add(left_word, k_f32_u16_range);
    }
    left_word = soft_f32_divide(left_word, k_f32_twenty);
    left_word = soft_f32_divide(left_word, denominator_word);
    left_word_previous = soft_f32_multiply(left_word_previous, left_word);
    record_or_stat_value = soft_f32_to_u32(left_word_previous);
    equipped_record_address = (uint32_t)selected_equipment_slot * 0x48 + actor_address;
    actor_record(actor_address)->spirit_defense = (short)record_or_stat_value;
    if (*(char *)(equipped_record_address + 0x211) == '\x02') {
        if (*(char *)(equipped_record_address + 0x212) == '\x01') {
            skill_defense_bonus = (uint32_t)*(uint16_t *)(equipped_record_address + 0x21e);
        }
    } else {
        skill_defense_bonus = 0;
    }
    left_word_previous = soft_i32_to_f32(base_defense + skill_defense_bonus);
    left_word = soft_i32_to_f32((int)signed_skill_points);
    if (signed_skill_points < 0) {
        left_word = soft_f32_add(left_word, k_f32_u16_range);
    }
    left_word = soft_f32_divide(left_word, k_f32_ten);
    left_word = soft_f32_divide(left_word, denominator_word);
    left_word_previous = soft_f32_multiply(left_word_previous, left_word);
    record_or_stat_value = soft_f32_to_u32(left_word_previous);
    actor_record(actor_address)->skill_defense = (short)record_or_stat_value;
    actor_record(actor_address)->evasion_rating = agility / 3;
    left_word_previous = soft_i32_to_f32((uint32_t)physique);
    left_word = soft_f32_multiply(left_word_previous, k_f32_five);
    left_word_previous = k_f32_half;
    left_word = soft_f32_multiply(left_word, k_f32_half);
    left_word = soft_f32_add(left_word, k_f32_five_hundred);
    left_word_next = soft_i32_to_f32((uint32_t)level);
    left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
    left_word_previous = soft_f32_multiply(left_word_next, left_word_previous);
    left_word_previous = soft_f32_add(left_word, left_word_previous);
    left_word_previous = soft_f32_to_u32(left_word_previous);
    actor_record(actor_address)->max_skill = (level >> 1) + signed_skill_points + 200;
    *(uint8_t *)(actor_address + 0x7f) = 1;
    actor_record(actor_address)->max_health = (short)left_word_previous;
    actor_record(actor_address)->max_spirit =
        spirit_points * 2 + (short)((int)((uint32_t)level * 3) >> 1) + 200;
    *(uint8_t *)(actor_address + 0x7a) = 0;
    *(uint8_t *)(actor_address + 0x7b) = 1;
    *(uint8_t *)(actor_address + 0x7c) = 1;
    *(uint8_t *)(actor_address + 0x7d) = 1;
    *(uint8_t *)(actor_address + 0x7e) = 1;
    return left_word_previous;
}

/**
 * 由基础体格计算攻击上下界。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_base_attack(int actor_address)
{
    uint32_t minimum_attack;

    actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
    minimum_attack = actor_record(actor_address)->physique / 6;
    actor_record(actor_address)->attack_min = (short)minimum_attack;
    return minimum_attack;
}

/**
 * 根据武器、技能点和基础攻击重算技能攻击上下界。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_skill_attack(int actor_address)
{
    uint32_t denominator_word;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t numerator_word;
    int record_or_attack_value;
    uint32_t skill_point_word;
    uint32_t weapon_bonus_or_attack_word;

    record_or_attack_value =
        (uint32_t)actor_record(actor_address)->selected_equipment_slot * 0x48 + actor_address;
    weapon_bonus_or_attack_word = 0;
    if (*(char *)(record_or_attack_value + 0x211) == '\x01') {
        weapon_bonus_or_attack_word = (uint32_t)*(uint16_t *)(record_or_attack_value + 0x21e);
    }
    skill_point_word = (uint32_t)(short)actor_record(actor_address)->skill_points;
    left_word =
        soft_i32_to_f32(actor_record(actor_address)->attack_min + weapon_bonus_or_attack_word);
    left_word_next = soft_i32_to_f32(skill_point_word);
    if ((int)skill_point_word < 0) {
        left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
    }
    denominator_word = k_f32_ten;
    left_word_previous = soft_f32_divide(left_word_next, k_f32_ten);
    left_word_next = k_f32_two_hundred;
    numerator_word = soft_f32_add(left_word_previous, k_f32_two_hundred);
    left_word_previous = k_f32_one_hundred;
    numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
    left_word = soft_f32_multiply(left_word, numerator_word);
    record_or_attack_value = soft_f32_to_u32(left_word);
    actor_record(actor_address)->skill_attack_min = (short)record_or_attack_value;
    weapon_bonus_or_attack_word =
        soft_i32_to_f32(actor_record(actor_address)->attack_max + weapon_bonus_or_attack_word);
    left_word = soft_i32_to_f32(skill_point_word);
    if ((int)skill_point_word < 0) {
        left_word = soft_f32_add(left_word, k_f32_u16_range);
    }
    left_word = soft_f32_divide(left_word, denominator_word);
    left_word = soft_f32_add(left_word, left_word_next);
    left_word = soft_f32_divide(left_word, left_word_previous);
    weapon_bonus_or_attack_word = soft_f32_multiply(weapon_bonus_or_attack_word, left_word);
    weapon_bonus_or_attack_word = soft_f32_to_u32(weapon_bonus_or_attack_word);
    actor_record(actor_address)->skill_attack_max = (short)weapon_bonus_or_attack_word;
    return weapon_bonus_or_attack_word;
}

/**
 * 由属性和等级计算命中数值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_accuracy(int actor_address)
{
    uint32_t stat_term;

    stat_term = (uint32_t)actor_record(actor_address)->level * 3;
    actor_record(actor_address)->hit_rating = (short)actor_record(actor_address)->agility +
                                              (short)stat_term +
                                              (actor_record(actor_address)->physique >> 2);
    return stat_term;
}

/**
 * 将角色敏捷同步到对应派生字段。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_agility_value(int actor_address)
{
    actor_record(actor_address)->agility_rating = actor_record(actor_address)->agility;
    return (uint32_t)actor_record(actor_address)->agility;
}

/**
 * 将基础攻击速率恢复为默认值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_reset_attack_rate(int actor_address)
{
    actor_record(actor_address)->movement_rate = 100;
    return 100;
}

/**
 * 由角色基础属性计算防御基值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_base_defense(int actor_address)
{
    actor_record(actor_address)->defense = actor_record(actor_address)->agility / 3;
    return 0xaaaaaaab;
}

/**
 * 计入装备和属性后重算第一组防御。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t actor_rebuild_primary_defense(int actor_address, uint32_t reserved,
                                       uint32_t equipment_bonus)
{
    short stat_term;
    uint32_t left_word;
    uint32_t numerator_word;
    int stat_term_next;

    stat_term_next =
        (uint32_t)actor_record(actor_address)->selected_equipment_slot * 0x48 + actor_address;
    if (*(char *)(stat_term_next + 0x211) == '\x02') {
        if (*(char *)(stat_term_next + 0x212) == '\x01') {
            equipment_bonus = (uint32_t)*(uint16_t *)(stat_term_next + 0x21e);
        }
    } else {
        equipment_bonus = 0;
    }
    left_word = soft_i32_to_f32(actor_record(actor_address)->defense + equipment_bonus);
    stat_term = (short)actor_record(actor_address)->spirit_points;
    numerator_word = soft_i32_to_f32((int)stat_term);
    if (stat_term < 0) {
        numerator_word = soft_f32_add(numerator_word, k_f32_u16_range);
    }
    numerator_word = soft_f32_divide(numerator_word, k_f32_twenty);
    numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
    left_word = soft_f32_multiply(left_word, numerator_word);
    left_word = soft_f32_to_u32(left_word);
    actor_record(actor_address)->spirit_defense = (short)left_word;
    return left_word;
}

/**
 * 计入装备和属性后重算第二组防御。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t actor_rebuild_secondary_defense(int actor_address, uint32_t reserved,
                                         uint32_t equipment_bonus)
{
    short stat_term;
    uint32_t left_word;
    uint32_t numerator_word;
    int stat_term_next;

    stat_term_next =
        (uint32_t)actor_record(actor_address)->selected_equipment_slot * 0x48 + actor_address;
    if (*(char *)(stat_term_next + 0x211) == '\x02') {
        if (*(char *)(stat_term_next + 0x212) == '\x01') {
            equipment_bonus = (uint32_t)*(uint16_t *)(stat_term_next + 0x21e);
        }
    } else {
        equipment_bonus = 0;
    }
    left_word = soft_i32_to_f32(actor_record(actor_address)->defense + equipment_bonus);
    stat_term = (short)actor_record(actor_address)->skill_points;
    numerator_word = soft_i32_to_f32((int)stat_term);
    if (stat_term < 0) {
        numerator_word = soft_f32_add(numerator_word, k_f32_u16_range);
    }
    numerator_word = soft_f32_divide(numerator_word, k_f32_ten);
    numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
    left_word = soft_f32_multiply(left_word, numerator_word);
    left_word = soft_f32_to_u32(left_word);
    actor_record(actor_address)->skill_defense = (short)left_word;
    return left_word;
}

/**
 * 由角色属性计算闪避基值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_evasion(int actor_address)
{
    actor_record(actor_address)->evasion_rating = actor_record(actor_address)->agility / 3;
    return 0xaaaaaaab;
}

/**
 * 根据角色属性和等级重算最大生命值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_max_health(int actor_address)
{
    uint32_t right_word;
    uint32_t left_word;
    uint32_t left_word_next;

    right_word = soft_i32_to_f32((uint32_t)actor_record(actor_address)->physique);
    left_word = soft_f32_multiply(right_word, k_f32_five);
    right_word = k_f32_half;
    left_word = soft_f32_multiply(left_word, k_f32_half);
    left_word = soft_f32_add(left_word, k_f32_five_hundred);
    left_word_next = soft_i32_to_f32((uint32_t)actor_record(actor_address)->level);
    left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
    right_word = soft_f32_multiply(left_word_next, right_word);
    right_word = soft_f32_add(left_word, right_word);
    right_word = soft_f32_to_u32(right_word);
    actor_record(actor_address)->max_health = (short)right_word;
    return right_word;
}

/**
 * 根据灵气点和等级重算最大灵气值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_max_spirit(int actor_address)
{
    uint32_t stat_term;

    stat_term = (uint32_t)actor_record(actor_address)->spirit_points * 2 +
                ((int)((uint32_t)actor_record(actor_address)->level * 3) >> 1) + 200;
    actor_record(actor_address)->max_spirit = (short)stat_term;
    return stat_term;
}

/**
 * 根据技能点和等级重算最大技能值。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_rebuild_max_skill(int actor_address)
{
    uint32_t stat_term;

    stat_term = (uint32_t)actor_record(actor_address)->skill_points +
                (uint32_t)(actor_record(actor_address)->level >> 1) + 200;
    actor_record(actor_address)->max_skill = (short)stat_term;
    return stat_term;
}

/**
 * 按玩家命中与目标闪避计算命中百分比。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t combat_player_hit_chance(int actor_address, int target_address)
{
    uint32_t rating_sum;

    rating_sum = (uint32_t)actor_record(actor_address)->hit_rating +
                 (uint32_t)*(uint16_t *)(target_address + 0x16);
    if (rating_sum == 0) {
        trap(7);
    }
    return ((uint32_t)actor_record(actor_address)->hit_rating * 100) / rating_sum & 0xffff;
}

/**
 * 按敌方命中与玩家闪避计算命中百分比。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t combat_enemy_hit_chance(int actor_address, int target_address)
{
    uint32_t rating_sum;

    rating_sum = (uint32_t)*(uint16_t *)(target_address + 0xe) +
                 (uint32_t)actor_record(actor_address)->evasion_rating;
    if (rating_sum == 0) {
        trap(7);
    }
    return ((uint32_t)*(uint16_t *)(target_address + 0xe) * 100) / rating_sum & 0xffff;
}
