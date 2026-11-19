/** @file equipment_bonuses.c
 * character/equipment_bonuses：按职责组织的原生 C 实现。
 */
#include "game/character/equipment_bonuses.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/character/equipment_attributes.h"
#include "game/character/stats.h"
#include "game/resources/records.h"
#include "runtime/float32.h"
#include "runtime/strings.h"

static uint32_t item_rebuild_dual_power_bonuses(uint32_t item_address);
static uint32_t item_rebuild_armor_bonuses(uint32_t item_address);
static uint32_t item_rebuild_light_gear_bonuses(uint32_t item_address);
static uint32_t item_rebuild_accessory_bonuses(uint32_t item_address);
static uint32_t item_rebuild_weapon_bonuses(uint32_t item_address);
static uint32_t item_rebuild_multi_stat_bonuses(uint32_t item_address);
static uint32_t item_rebuild_secondary_weapon_bonuses(uint32_t item_address);
static uint32_t item_rebuild_small_gear_bonuses(uint32_t item_address);
static uint32_t item_rebuild_triple_power_bonuses(uint32_t item_address);
static uint32_t item_rebuild_triple_power_accessory_bonuses(uint32_t item_address);
static uint32_t item_copy_upgrade_tiers(int item_address);
static uint32_t actor_apply_first_equipment_bonus(int actor_address, char add_bonus);
static uint32_t actor_apply_second_equipment_bonus(int actor_address, char add_bonus);
static uint32_t actor_apply_third_equipment_bonus(int actor_address, char add_bonus);
static uint32_t actor_apply_fourth_equipment_bonus(int actor_address, char add_bonus);
static uint32_t actor_apply_equipment_slot_weapon(int actor_address, char add_bonus);
static uint32_t actor_apply_sixth_equipment_bonus(int actor_address, uint8_t add_bonus);
static uint32_t actor_apply_seventh_equipment_bonus(int actor_address, uint8_t add_bonus);
static uint32_t actor_apply_eighth_equipment_bonus(int actor_address, uint8_t add_bonus);
static uint32_t actor_apply_ninth_equipment_bonus(int actor_address, uint8_t add_bonus);
static uint32_t actor_apply_tenth_equipment_bonus(int actor_address, uint8_t add_bonus);

/**
 * 按物品类别分派强化后的属性重算。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_rebuild_upgrade_bonuses(uint32_t reserved, int item_address)
{
    uint8_t equipment_bonuse_term;
    uint32_t equipment_bonuse_term_next;

    item_copy_upgrade_tiers(item_address);
    equipment_bonuse_term = *(uint8_t *)(item_address + 5);
    equipment_bonuse_term_next = 0;
    if (equipment_bonuse_term < 0xb) {
        equipment_bonuse_term_next = (uint32_t)equipment_bonuse_term * 4;
        switch (equipment_bonuse_term) {
        case 1:
            equipment_bonuse_term_next = item_rebuild_dual_power_bonuses(item_address);
        case 0:
            break;
        case 2:
            equipment_bonuse_term_next = item_rebuild_armor_bonuses(item_address);
            break;
        case 3:
            equipment_bonuse_term_next = item_rebuild_light_gear_bonuses(item_address);
            break;
        case 4:
            equipment_bonuse_term_next = item_rebuild_accessory_bonuses(item_address);
            break;
        case 5:
            equipment_bonuse_term_next = item_rebuild_weapon_bonuses(item_address);
            break;
        case 6:
            equipment_bonuse_term_next = item_rebuild_multi_stat_bonuses(item_address);
            break;
        case 7:
            equipment_bonuse_term_next = item_rebuild_secondary_weapon_bonuses(item_address);
            break;
        case 8:
            equipment_bonuse_term_next = item_rebuild_small_gear_bonuses(item_address);
            break;
        case 9:
            equipment_bonuse_term_next = item_rebuild_triple_power_bonuses(item_address);
            break;
        case 10:
            equipment_bonuse_term_next = item_rebuild_triple_power_accessory_bonuses(item_address);
        }
    }
    return equipment_bonuse_term_next;
}

/**
 * 重算第一类装备的两组主属性与附加数值。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_dual_power_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_curve(item_address);
    item_apply_secondary_grade_curve(item_address);
    item_apply_first_bonus_five(item_address);
    item_apply_second_bonus_five(item_address);
    item_apply_primary_special_bonus_seven(item_address);
    equipment_bonuse_result = item_apply_secondary_special_bonus_seven(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第二类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_armor_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_curve(item_address);
    item_apply_secondary_grade_curve(item_address);
    item_apply_first_bonus_four(item_address);
    item_apply_second_bonus_four(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_seven(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第三类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_light_gear_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_curve(item_address);
    item_apply_secondary_grade_curve(item_address);
    item_apply_first_bonus_two(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_five(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第四类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_accessory_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_curve(item_address);
    item_apply_secondary_grade_curve(item_address);
    item_apply_first_bonus_two(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_five(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第五类武器装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_weapon_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_curve(item_address);
    item_apply_middle_grade_curve(item_address);
    item_apply_secondary_grade_curve(item_address);
    item_apply_first_bonus_five(item_address);
    item_apply_second_bonus_twenty(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_seven(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算同时影响多项数值的第六类装备。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_multi_stat_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_curve(item_address);
    item_apply_secondary_grade_curve(item_address);
    item_apply_first_bonus_five(item_address);
    item_apply_second_bonus_five(item_address);
    item_apply_third_bonus_five(item_address);
    item_apply_fourth_bonus_five(item_address);
    item_apply_fifth_bonus_five(item_address);
    item_apply_primary_special_bonus_direct(item_address);
    item_apply_secondary_special_bonus_direct(item_address);
    item_apply_tertiary_special_bonus_direct(item_address);
    equipment_bonuse_result = item_apply_quaternary_special_bonus_direct(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第七类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_secondary_weapon_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_direct(item_address);
    item_apply_secondary_grade_direct(item_address);
    item_apply_first_bonus_five(item_address);
    item_apply_second_bonus_five(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_direct(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第八类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_small_gear_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_direct(item_address);
    item_apply_first_bonus_five(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_direct(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第九类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_triple_power_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_tripled(item_address);
    item_apply_first_bonus_five(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_direct(item_address);
    return equipment_bonuse_result;
}

/**
 * 重算第十类装备的强化属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_rebuild_triple_power_accessory_bonuses(uint32_t item_address)
{
    uint32_t equipment_bonuse_result;

    item_apply_primary_grade_tripled(item_address);
    item_apply_first_bonus_five(item_address);
    equipment_bonuse_result = item_apply_primary_special_bonus_direct(item_address);
    return equipment_bonuse_result;
}

/**
 * 把原始强化等级复制到当前计算字段。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_copy_upgrade_tiers(int item_address)
{
    *(uint16_t *)(item_address + 0x44) = *(uint16_t *)(item_address + 0x24);
    *(uint16_t *)(item_address + 0x4e) = *(uint16_t *)(item_address + 0x2e);
    *(uint16_t *)(item_address + 0x5a) = *(uint16_t *)(item_address + 0x3a);
    return (uint32_t)*(uint16_t *)(item_address + 0x24);
}

/**
 * 对指定装备槽增加或移除装备属性；特殊槽值表示全部槽。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
uint32_t actor_apply_equipment_bonuses(int actor_address, uint8_t equipment_slot, uint8_t add_bonus)
{
    short equipment_bonuse_term;
    uint32_t equipment_bonuse_result;

    equipment_bonuse_result = 0;
    switch (equipment_slot) {
    case '\0':
        equipment_bonuse_result = actor_apply_first_equipment_bonus(actor_address, add_bonus);
        break;
    case '\x01':
        equipment_bonuse_result = actor_apply_second_equipment_bonus(actor_address, add_bonus);
        break;
    case '\x02':
        equipment_bonuse_result = actor_apply_third_equipment_bonus(actor_address, add_bonus);
        break;
    case '\x03':
        equipment_bonuse_result = actor_apply_fourth_equipment_bonus(actor_address, add_bonus);
        break;
    case '\x04':
        equipment_bonuse_result = actor_apply_equipment_slot_weapon(actor_address, add_bonus);
        break;
    case '\x05':
        equipment_bonuse_result = actor_apply_sixth_equipment_bonus(actor_address, add_bonus);
        break;
    case '\x06':
        equipment_bonuse_result = actor_apply_seventh_equipment_bonus(actor_address, add_bonus);
        break;
    case '\a':
        equipment_bonuse_result = actor_apply_eighth_equipment_bonus(actor_address, add_bonus);
        break;
    case '\b':
        equipment_bonuse_result = actor_apply_ninth_equipment_bonus(actor_address, add_bonus);
        break;
    case '\t':
        goto continue_equipment_bonuses;
    case '\n':
        if (*(short *)(actor_address + 8) == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 10);
        } else {
            actor_apply_first_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 10);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0xc);
        } else {
            actor_apply_second_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0xc);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0xe);
        } else {
            actor_apply_third_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0xe);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0x10);
        } else {
            actor_apply_fourth_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0x10);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0x12);
        } else {
            actor_apply_equipment_slot_weapon(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0x12);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0x14);
        } else {
            actor_apply_sixth_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0x14);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0x16);
        } else {
            actor_apply_seventh_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0x16);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0x18);
        } else {
            actor_apply_eighth_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0x18);
        }
        if (equipment_bonuse_term == 0) {
            equipment_bonuse_term = *(short *)(actor_address + 0x1a);
        } else {
            actor_apply_ninth_equipment_bonus(actor_address, add_bonus);
            equipment_bonuse_term = *(short *)(actor_address + 0x1a);
        }
        if (equipment_bonuse_term == 0) {
            return 0;
        }
    continue_equipment_bonuses:
        equipment_bonuse_result = actor_apply_tenth_equipment_bonus(actor_address, add_bonus);
    }
    return equipment_bonuse_result;
}

/**
 * 增减第一个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_first_equipment_bonus(int actor_address, char add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_previous[24];
            uint32_t value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_candidate[32];
            uint32_t value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_previous) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_candidate) == 32, "local record offset");
    uint16_t equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    short equipment_bonuse_term_limit;
    uint16_t attribute_value;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t left_word_candidate;
    short equipment_bonuse_term_part;
    int equipment_bonuse_term_saved;
    int equipment_bonuse_term_scaled;
    uint32_t attribute_word;
    uint32_t left_word_limit;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 8));
        if (left_word != 0) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 8),
                                         (int)allocation);
            if (add_bonus == '\0') {
                actor_record(actor_address)->spirit_points =
                    (short)actor_record(actor_address)->spirit_points - allocation[0x2e];
                equipment_bonuse_term = allocation[0x2f];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                actor_record(actor_address)->skill_points =
                    (short)actor_record(actor_address)->skill_points - equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next = soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_next =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_next = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_next);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            } else {
                actor_record(actor_address)->spirit_points =
                    (short)actor_record(actor_address)->spirit_points + allocation[0x2e];
                equipment_bonuse_term = allocation[0x2f];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                actor_record(actor_address)->skill_points =
                    (short)actor_record(actor_address)->skill_points + equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value_previous =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value_previous = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_previous);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_candidate =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_candidate = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_candidate);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            }
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = attribute_value;
            actor_record(actor_address)->max_spirit = equipment_bonuse_term_part + 200;
            actor_record(actor_address)->max_skill =
                (short)(left_word >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\0', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第二个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_second_equipment_bonus(int actor_address, char add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_previous[24];
            uint32_t value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_candidate[32];
            uint32_t value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_previous) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_candidate) == 32, "local record offset");
    uint16_t equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    short equipment_bonuse_term_limit;
    uint16_t attribute_value;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t left_word_candidate;
    short equipment_bonuse_term_part;
    int equipment_bonuse_term_saved;
    int equipment_bonuse_term_scaled;
    uint32_t attribute_word;
    uint32_t left_word_limit;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 10));
        if (left_word != 0) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 10),
                                         (int)allocation);
            if (add_bonus == '\0') {
                equipment_bonuse_term = allocation[0x2e];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                *(uint16_t *)(actor_address + 0x20) =
                    *(short *)(actor_address + 0x20) - equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next = soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_next =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_next = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_next);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            } else {
                equipment_bonuse_term = allocation[0x2e];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                *(uint16_t *)(actor_address + 0x20) =
                    *(short *)(actor_address + 0x20) + equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value_previous =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value_previous = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_previous);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_candidate =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_candidate = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_candidate);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            }
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = attribute_value;
            actor_record(actor_address)->max_spirit = equipment_bonuse_term_part + 200;
            actor_record(actor_address)->max_skill =
                (short)(left_word >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\x01', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第三个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_third_equipment_bonus(int actor_address, char add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_previous[24];
            uint32_t value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_candidate[32];
            uint32_t value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_previous) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_candidate) == 32, "local record offset");
    uint16_t equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    short equipment_bonuse_term_limit;
    uint16_t attribute_value;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t left_word_candidate;
    short equipment_bonuse_term_part;
    int equipment_bonuse_term_saved;
    int equipment_bonuse_term_scaled;
    uint32_t attribute_word;
    uint32_t left_word_limit;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0xc));
        if (left_word != 0) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0xc),
                                         (int)allocation);
            if (add_bonus == '\0') {
                equipment_bonuse_term = allocation[0x2e];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                actor_record(actor_address)->agility =
                    (short)actor_record(actor_address)->agility - equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next = soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_next =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_next = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_next);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            } else {
                equipment_bonuse_term = allocation[0x2e];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                actor_record(actor_address)->agility =
                    (short)actor_record(actor_address)->agility + equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value_previous =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value_previous = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_previous);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_candidate =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_candidate = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_candidate);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            }
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = attribute_value;
            actor_record(actor_address)->max_spirit = equipment_bonuse_term_part + 200;
            actor_record(actor_address)->max_skill =
                (short)(left_word >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\x02', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第四个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_fourth_equipment_bonus(int actor_address, char add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_previous[24];
            uint32_t value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_candidate[32];
            uint32_t value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_previous) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_candidate) == 32, "local record offset");
    uint16_t equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    short equipment_bonuse_term_limit;
    uint16_t attribute_value;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t left_word_candidate;
    short equipment_bonuse_term_part;
    int equipment_bonuse_term_saved;
    int equipment_bonuse_term_scaled;
    uint32_t attribute_word;
    uint32_t left_word_limit;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0xe));
        if (left_word != 0) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0xe),
                                         (int)allocation);
            if (add_bonus == '\0') {
                equipment_bonuse_term = allocation[0x2e];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                actor_record(actor_address)->agility =
                    (short)actor_record(actor_address)->agility - equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next = soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_next =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_next = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_next);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            } else {
                equipment_bonuse_term = allocation[0x2e];
                actor_record(actor_address)->attack_max =
                    actor_record(actor_address)->physique >> 2;
                actor_record(actor_address)->agility =
                    (short)actor_record(actor_address)->agility + equipment_bonuse_term;
                left_word = 0;
                actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term_next;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_previous = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_previous >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value_previous =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value_previous = 0;
                }
                equipment_bonuse_term_candidate = actor_record(actor_address)->defense;
                left_word_next =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_previous);
                equipment_bonuse_term_part = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_part);
                if (equipment_bonuse_term_part < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_candidate =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_candidate = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_candidate + locals.value_candidate);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term_next);
                if (equipment_bonuse_term_next < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_previous);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_part =
                    equipment_bonuse_term_limit * 2 + (short)((int)(left_word * 3) >> 1);
            }
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = attribute_value;
            actor_record(actor_address)->max_spirit = equipment_bonuse_term_part + 200;
            actor_record(actor_address)->max_skill =
                (short)(left_word >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\x03', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第五个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_equipment_slot_weapon(int actor_address, char add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_previous[24];
            uint32_t value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_candidate[32];
            uint32_t value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_previous) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_candidate) == 32, "local record offset");
    short equipment_bonuse_term;
    uint16_t equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    short equipment_bonuse_term_candidate;
    uint16_t attribute_value;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t left_word_candidate;
    short equipment_bonuse_term_limit;
    uint16_t equipment_bonuse_term_part;
    int equipment_bonuse_term_saved;
    int equipment_bonuse_term_scaled;
    uint32_t attribute_word;
    uint32_t left_word_limit;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0x10));
        if (left_word != 0) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x10),
                                         (int)allocation);
            if (add_bonus == '\0') {
                equipment_bonuse_term_part =
                    (short)actor_record(actor_address)->physique - allocation[0x2e];
                actor_record(actor_address)->attack_max = equipment_bonuse_term_part >> 2;
                actor_record(actor_address)->physique = equipment_bonuse_term_part;
                left_word = 0;
                actor_record(actor_address)->attack_min = equipment_bonuse_term_part / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term_part = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_next = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term_part +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_next >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term_part / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term_part;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value = 0;
                }
                equipment_bonuse_term_previous = actor_record(actor_address)->defense;
                left_word_next = soft_i32_to_f32(equipment_bonuse_term_previous + locals.value);
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_candidate = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_limit);
                if (equipment_bonuse_term_limit < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_next =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_next = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_previous + locals.value_next);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
                if (equipment_bonuse_term < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term_part / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_next);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_limit =
                    equipment_bonuse_term_candidate * 2 + (short)((int)(left_word * 3) >> 1);
            } else {
                equipment_bonuse_term_part =
                    (short)actor_record(actor_address)->physique + allocation[0x2e];
                actor_record(actor_address)->attack_max = equipment_bonuse_term_part >> 2;
                actor_record(actor_address)->physique = equipment_bonuse_term_part;
                left_word = 0;
                actor_record(actor_address)->attack_min = equipment_bonuse_term_part / 6;
                actor_rebuild_spirit_attack(actor_address);
                left_word_limit = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x01') {
                    left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                }
                equipment_bonuse_term = (short)actor_record(actor_address)->skill_points;
                attribute_word = (uint32_t)equipment_bonuse_term;
                left_word_next =
                    soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
                left_word_previous = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_candidate = soft_f32_divide(left_word_previous, k_f32_ten);
                left_word_previous = k_f32_two_hundred;
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_two_hundred);
                left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_candidate);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_saved;
                left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
                left_word_next = soft_i32_to_f32(attribute_word);
                if ((int)attribute_word < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_add(left_word_next, left_word_previous);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word = soft_f32_multiply(left_word, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word);
                equipment_bonuse_term_part = actor_record(actor_address)->agility;
                left_word = (uint32_t)actor_record(actor_address)->level;
                equipment_bonuse_term_next = actor_record(actor_address)->physique;
                actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_saved;
                equipment_bonuse_term_saved = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->movement_rate = 100;
                actor_record(actor_address)->hit_rating = equipment_bonuse_term_part +
                                                          actor_record(actor_address)->level * 3 +
                                                          (equipment_bonuse_term_next >> 2);
                actor_record(actor_address)->defense = equipment_bonuse_term_part / 3;
                actor_record(actor_address)->agility_rating = equipment_bonuse_term_part;
                if (*(char *)(equipment_bonuse_term_saved + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_saved + 0x212) == '\x01') {
                        locals.value_previous =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_saved + 0x21e);
                    }
                } else {
                    locals.value_previous = 0;
                }
                equipment_bonuse_term_previous = actor_record(actor_address)->defense;
                left_word_next =
                    soft_i32_to_f32(equipment_bonuse_term_previous + locals.value_previous);
                equipment_bonuse_term_limit = (short)actor_record(actor_address)->spirit_points;
                equipment_bonuse_term_candidate = (short)actor_record(actor_address)->spirit_points;
                left_word_previous = soft_i32_to_f32((int)equipment_bonuse_term_limit);
                if (equipment_bonuse_term_limit < 0) {
                    left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
                }
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_twenty);
                left_word_previous = soft_f32_divide(left_word_previous, k_f32_one_hundred);
                left_word_next = soft_f32_multiply(left_word_next, left_word_previous);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_next);
                equipment_bonuse_term_scaled = left_word_limit * 0x48 + actor_address;
                actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_saved;
                if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                    if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                        locals.value_candidate =
                            (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                    }
                } else {
                    locals.value_candidate = 0;
                }
                left_word_limit =
                    soft_i32_to_f32(equipment_bonuse_term_previous + locals.value_candidate);
                left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
                if (equipment_bonuse_term < 0) {
                    left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
                }
                left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
                left_word_next = soft_f32_divide(left_word_next, k_f32_one_hundred);
                left_word_limit = soft_f32_multiply(left_word_limit, left_word_next);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_saved;
                actor_record(actor_address)->evasion_rating = equipment_bonuse_term_part / 3;
                left_word_limit = soft_i32_to_f32((uint32_t)equipment_bonuse_term_next);
                left_word_next = soft_f32_multiply(left_word_limit, k_f32_five);
                left_word_limit = k_f32_half;
                left_word_next = soft_f32_multiply(left_word_next, k_f32_half);
                left_word_next = soft_f32_add(left_word_next, k_f32_five_hundred);
                left_word_previous = soft_i32_to_f32(left_word);
                left_word_previous = soft_f32_multiply(left_word_previous, k_f32_three);
                left_word_limit = soft_f32_multiply(left_word_previous, left_word_limit);
                left_word_limit = soft_f32_add(left_word_next, left_word_limit);
                equipment_bonuse_term_saved = soft_f32_to_u32(left_word_limit);
                attribute_value = (uint16_t)equipment_bonuse_term_saved;
                equipment_bonuse_term_limit =
                    equipment_bonuse_term_candidate * 2 + (short)((int)(left_word * 3) >> 1);
            }
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = attribute_value;
            actor_record(actor_address)->max_spirit = equipment_bonuse_term_limit + 200;
            actor_record(actor_address)->max_skill =
                (short)(left_word >> 1) + equipment_bonuse_term + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\x04', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第六个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_sixth_equipment_bonus(int actor_address, uint8_t add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[68];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    short equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    uint16_t equipment_bonuse_term_limit;
    uint16_t equipment_bonuse_term_part;
    short equipment_bonuse_term_saved;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t denominator_word;
    uint32_t numerator_word;
    int equipment_bonuse_term_scaled;
    int equipment_bonuse_term_converted;
    uint32_t attribute_word;
    uint32_t left_word_candidate;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0x12));
        if (left_word != 0) {
            left_word = 0;
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x12),
                                         (int)allocation);
            actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
            actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
            actor_rebuild_spirit_attack(actor_address);
            left_word_candidate = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x01') {
                left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
            }
            equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
            attribute_word = (uint32_t)equipment_bonuse_term_next;
            left_word_next = soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
            left_word_previous = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
            }
            denominator_word = soft_f32_divide(left_word_previous, k_f32_ten);
            left_word_previous = k_f32_two_hundred;
            numerator_word = soft_f32_add(denominator_word, k_f32_two_hundred);
            denominator_word = k_f32_one_hundred;
            numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
            left_word_next = soft_f32_multiply(left_word_next, numerator_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word_next);
            actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_scaled;
            left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
            left_word_next = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
            left_word_next = soft_f32_add(left_word_next, left_word_previous);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_previous = actor_record(actor_address)->agility;
            equipment_bonuse_term_candidate = actor_record(actor_address)->level;
            equipment_bonuse_term_limit = actor_record(actor_address)->physique;
            actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_scaled;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->movement_rate = 100;
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous +
                                                      equipment_bonuse_term_candidate * 3 +
                                                      (equipment_bonuse_term_limit >> 2);
            actor_record(actor_address)->defense = equipment_bonuse_term_previous / 3;
            actor_record(actor_address)->agility_rating = equipment_bonuse_term_previous;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                    locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                }
            } else {
                locals.value = 0;
            }
            equipment_bonuse_term_part = actor_record(actor_address)->defense;
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value);
            equipment_bonuse_term = (short)actor_record(actor_address)->spirit_points;
            equipment_bonuse_term_saved = (short)actor_record(actor_address)->spirit_points;
            left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
            if (equipment_bonuse_term < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_twenty);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_converted = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_scaled;
            if (*(char *)(equipment_bonuse_term_converted + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_converted + 0x212) == '\x01') {
                    locals.value_next =
                        (uint32_t)*(uint16_t *)(equipment_bonuse_term_converted + 0x21e);
                }
            } else {
                locals.value_next = 0;
            }
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value_next);
            left_word_candidate = soft_i32_to_f32((int)equipment_bonuse_term_next);
            if (equipment_bonuse_term_next < 0) {
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_u16_range);
            }
            left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_ten);
            left_word_candidate = soft_f32_divide(left_word_candidate, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_candidate);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_previous / 3;
            left_word = soft_i32_to_f32((uint32_t)equipment_bonuse_term_limit);
            left_word_candidate = soft_f32_multiply(left_word, k_f32_five);
            left_word = k_f32_half;
            left_word_candidate = soft_f32_multiply(left_word_candidate, k_f32_half);
            left_word_candidate = soft_f32_add(left_word_candidate, k_f32_five_hundred);
            left_word_next = soft_i32_to_f32((uint32_t)equipment_bonuse_term_candidate);
            left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
            left_word = soft_f32_multiply(left_word_next, left_word);
            left_word = soft_f32_add(left_word_candidate, left_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->max_spirit =
                equipment_bonuse_term_saved * 2 +
                (short)((int)((uint32_t)equipment_bonuse_term_candidate * 3) >> 1) + 200;
            actor_record(actor_address)->max_skill =
                (equipment_bonuse_term_candidate >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\x05', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第七个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_seventh_equipment_bonus(int actor_address, uint8_t add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[68];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    short equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    uint16_t equipment_bonuse_term_limit;
    uint16_t equipment_bonuse_term_part;
    short equipment_bonuse_term_saved;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t denominator_word;
    uint32_t numerator_word;
    int equipment_bonuse_term_scaled;
    int equipment_bonuse_term_converted;
    uint32_t attribute_word;
    uint32_t left_word_candidate;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0x14));
        if (left_word != 0) {
            left_word = 0;
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x14),
                                         (int)allocation);
            actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
            actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
            actor_rebuild_spirit_attack(actor_address);
            left_word_candidate = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x01') {
                left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
            }
            equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
            attribute_word = (uint32_t)equipment_bonuse_term_next;
            left_word_next = soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
            left_word_previous = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
            }
            denominator_word = soft_f32_divide(left_word_previous, k_f32_ten);
            left_word_previous = k_f32_two_hundred;
            numerator_word = soft_f32_add(denominator_word, k_f32_two_hundred);
            denominator_word = k_f32_one_hundred;
            numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
            left_word_next = soft_f32_multiply(left_word_next, numerator_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word_next);
            actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_scaled;
            left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
            left_word_next = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
            left_word_next = soft_f32_add(left_word_next, left_word_previous);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_previous = actor_record(actor_address)->agility;
            equipment_bonuse_term_candidate = actor_record(actor_address)->level;
            equipment_bonuse_term_limit = actor_record(actor_address)->physique;
            actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_scaled;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->movement_rate = 100;
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous +
                                                      equipment_bonuse_term_candidate * 3 +
                                                      (equipment_bonuse_term_limit >> 2);
            actor_record(actor_address)->defense = equipment_bonuse_term_previous / 3;
            actor_record(actor_address)->agility_rating = equipment_bonuse_term_previous;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                    locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                }
            } else {
                locals.value = 0;
            }
            equipment_bonuse_term_part = actor_record(actor_address)->defense;
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value);
            equipment_bonuse_term = (short)actor_record(actor_address)->spirit_points;
            equipment_bonuse_term_saved = (short)actor_record(actor_address)->spirit_points;
            left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
            if (equipment_bonuse_term < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_twenty);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_converted = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_scaled;
            if (*(char *)(equipment_bonuse_term_converted + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_converted + 0x212) == '\x01') {
                    locals.value_next =
                        (uint32_t)*(uint16_t *)(equipment_bonuse_term_converted + 0x21e);
                }
            } else {
                locals.value_next = 0;
            }
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value_next);
            left_word_candidate = soft_i32_to_f32((int)equipment_bonuse_term_next);
            if (equipment_bonuse_term_next < 0) {
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_u16_range);
            }
            left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_ten);
            left_word_candidate = soft_f32_divide(left_word_candidate, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_candidate);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_previous / 3;
            left_word = soft_i32_to_f32((uint32_t)equipment_bonuse_term_limit);
            left_word_candidate = soft_f32_multiply(left_word, k_f32_five);
            left_word = k_f32_half;
            left_word_candidate = soft_f32_multiply(left_word_candidate, k_f32_half);
            left_word_candidate = soft_f32_add(left_word_candidate, k_f32_five_hundred);
            left_word_next = soft_i32_to_f32((uint32_t)equipment_bonuse_term_candidate);
            left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
            left_word = soft_f32_multiply(left_word_next, left_word);
            left_word = soft_f32_add(left_word_candidate, left_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->max_spirit =
                equipment_bonuse_term_saved * 2 +
                (short)((int)((uint32_t)equipment_bonuse_term_candidate * 3) >> 1) + 200;
            actor_record(actor_address)->max_skill =
                (equipment_bonuse_term_candidate >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\x06', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第八个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_eighth_equipment_bonus(int actor_address, uint8_t add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[68];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    short equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    uint16_t equipment_bonuse_term_limit;
    uint16_t equipment_bonuse_term_part;
    short equipment_bonuse_term_saved;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t denominator_word;
    uint32_t numerator_word;
    int equipment_bonuse_term_scaled;
    int equipment_bonuse_term_converted;
    uint32_t attribute_word;
    uint32_t left_word_candidate;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0x16));
        if (left_word != 0) {
            left_word = 0;
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x16),
                                         (int)allocation);
            actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
            actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
            actor_rebuild_spirit_attack(actor_address);
            left_word_candidate = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x01') {
                left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
            }
            equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
            attribute_word = (uint32_t)equipment_bonuse_term_next;
            left_word_next = soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
            left_word_previous = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
            }
            denominator_word = soft_f32_divide(left_word_previous, k_f32_ten);
            left_word_previous = k_f32_two_hundred;
            numerator_word = soft_f32_add(denominator_word, k_f32_two_hundred);
            denominator_word = k_f32_one_hundred;
            numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
            left_word_next = soft_f32_multiply(left_word_next, numerator_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word_next);
            actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_scaled;
            left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
            left_word_next = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
            left_word_next = soft_f32_add(left_word_next, left_word_previous);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_previous = actor_record(actor_address)->agility;
            equipment_bonuse_term_candidate = actor_record(actor_address)->level;
            equipment_bonuse_term_limit = actor_record(actor_address)->physique;
            actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_scaled;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->movement_rate = 100;
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous +
                                                      equipment_bonuse_term_candidate * 3 +
                                                      (equipment_bonuse_term_limit >> 2);
            actor_record(actor_address)->defense = equipment_bonuse_term_previous / 3;
            actor_record(actor_address)->agility_rating = equipment_bonuse_term_previous;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                    locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                }
            } else {
                locals.value = 0;
            }
            equipment_bonuse_term_part = actor_record(actor_address)->defense;
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value);
            equipment_bonuse_term = (short)actor_record(actor_address)->spirit_points;
            equipment_bonuse_term_saved = (short)actor_record(actor_address)->spirit_points;
            left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
            if (equipment_bonuse_term < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_twenty);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_converted = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_scaled;
            if (*(char *)(equipment_bonuse_term_converted + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_converted + 0x212) == '\x01') {
                    locals.value_next =
                        (uint32_t)*(uint16_t *)(equipment_bonuse_term_converted + 0x21e);
                }
            } else {
                locals.value_next = 0;
            }
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value_next);
            left_word_candidate = soft_i32_to_f32((int)equipment_bonuse_term_next);
            if (equipment_bonuse_term_next < 0) {
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_u16_range);
            }
            left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_ten);
            left_word_candidate = soft_f32_divide(left_word_candidate, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_candidate);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_previous / 3;
            left_word = soft_i32_to_f32((uint32_t)equipment_bonuse_term_limit);
            left_word_candidate = soft_f32_multiply(left_word, k_f32_five);
            left_word = k_f32_half;
            left_word_candidate = soft_f32_multiply(left_word_candidate, k_f32_half);
            left_word_candidate = soft_f32_add(left_word_candidate, k_f32_five_hundred);
            left_word_next = soft_i32_to_f32((uint32_t)equipment_bonuse_term_candidate);
            left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
            left_word = soft_f32_multiply(left_word_next, left_word);
            left_word = soft_f32_add(left_word_candidate, left_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->max_spirit =
                equipment_bonuse_term_saved * 2 +
                (short)((int)((uint32_t)equipment_bonuse_term_candidate * 3) >> 1) + 200;
            actor_record(actor_address)->max_skill =
                (equipment_bonuse_term_candidate >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\a', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第九个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_ninth_equipment_bonus(int actor_address, uint8_t add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[68];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    short equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    uint16_t equipment_bonuse_term_limit;
    uint16_t equipment_bonuse_term_part;
    short equipment_bonuse_term_saved;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t denominator_word;
    uint32_t numerator_word;
    int equipment_bonuse_term_scaled;
    int equipment_bonuse_term_converted;
    uint32_t attribute_word;
    uint32_t left_word_candidate;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0x18));
        if (left_word != 0) {
            left_word = 0;
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x18),
                                         (int)allocation);
            actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
            actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
            actor_rebuild_spirit_attack(actor_address);
            left_word_candidate = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x01') {
                left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
            }
            equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
            attribute_word = (uint32_t)equipment_bonuse_term_next;
            left_word_next = soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
            left_word_previous = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
            }
            denominator_word = soft_f32_divide(left_word_previous, k_f32_ten);
            left_word_previous = k_f32_two_hundred;
            numerator_word = soft_f32_add(denominator_word, k_f32_two_hundred);
            denominator_word = k_f32_one_hundred;
            numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
            left_word_next = soft_f32_multiply(left_word_next, numerator_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word_next);
            actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_scaled;
            left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
            left_word_next = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
            left_word_next = soft_f32_add(left_word_next, left_word_previous);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_previous = actor_record(actor_address)->agility;
            equipment_bonuse_term_candidate = actor_record(actor_address)->level;
            equipment_bonuse_term_limit = actor_record(actor_address)->physique;
            actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_scaled;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->movement_rate = 100;
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous +
                                                      equipment_bonuse_term_candidate * 3 +
                                                      (equipment_bonuse_term_limit >> 2);
            actor_record(actor_address)->defense = equipment_bonuse_term_previous / 3;
            actor_record(actor_address)->agility_rating = equipment_bonuse_term_previous;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                    locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                }
            } else {
                locals.value = 0;
            }
            equipment_bonuse_term_part = actor_record(actor_address)->defense;
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value);
            equipment_bonuse_term = (short)actor_record(actor_address)->spirit_points;
            equipment_bonuse_term_saved = (short)actor_record(actor_address)->spirit_points;
            left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
            if (equipment_bonuse_term < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_twenty);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_converted = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_scaled;
            if (*(char *)(equipment_bonuse_term_converted + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_converted + 0x212) == '\x01') {
                    locals.value_next =
                        (uint32_t)*(uint16_t *)(equipment_bonuse_term_converted + 0x21e);
                }
            } else {
                locals.value_next = 0;
            }
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value_next);
            left_word_candidate = soft_i32_to_f32((int)equipment_bonuse_term_next);
            if (equipment_bonuse_term_next < 0) {
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_u16_range);
            }
            left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_ten);
            left_word_candidate = soft_f32_divide(left_word_candidate, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_candidate);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_previous / 3;
            left_word = soft_i32_to_f32((uint32_t)equipment_bonuse_term_limit);
            left_word_candidate = soft_f32_multiply(left_word, k_f32_five);
            left_word = k_f32_half;
            left_word_candidate = soft_f32_multiply(left_word_candidate, k_f32_half);
            left_word_candidate = soft_f32_add(left_word_candidate, k_f32_five_hundred);
            left_word_next = soft_i32_to_f32((uint32_t)equipment_bonuse_term_candidate);
            left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
            left_word = soft_f32_multiply(left_word_next, left_word);
            left_word = soft_f32_add(left_word_candidate, left_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->max_spirit =
                equipment_bonuse_term_saved * 2 +
                (short)((int)((uint32_t)equipment_bonuse_term_candidate * 3) >> 1) + 200;
            actor_record(actor_address)->max_skill =
                (equipment_bonuse_term_candidate >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\b', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减第十个装备槽的属性并重算角色派生数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
static uint32_t actor_apply_tenth_equipment_bonus(int actor_address, uint8_t add_bonus)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[68];
        struct __attribute__((packed)) {
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[8];
            uint32_t value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 8, "local record offset");
    short equipment_bonuse_term;
    short equipment_bonuse_term_next;
    uint16_t equipment_bonuse_term_previous;
    uint16_t equipment_bonuse_term_candidate;
    uint16_t equipment_bonuse_term_limit;
    uint16_t equipment_bonuse_term_part;
    short equipment_bonuse_term_saved;
    uint16_t *allocation;
    uint32_t left_word;
    uint32_t left_word_next;
    uint32_t left_word_previous;
    uint32_t denominator_word;
    uint32_t numerator_word;
    int equipment_bonuse_term_scaled;
    int equipment_bonuse_term_converted;
    uint32_t attribute_word;
    uint32_t left_word_candidate;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    left_word = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        left_word = item_definition_read(allocation, (uint32_t)*(uint16_t *)(actor_address + 0x1a));
        if (left_word != 0) {
            left_word = 0;
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x1a),
                                         (int)allocation);
            actor_record(actor_address)->attack_max = actor_record(actor_address)->physique >> 2;
            actor_record(actor_address)->attack_min = actor_record(actor_address)->physique / 6;
            actor_rebuild_spirit_attack(actor_address);
            left_word_candidate = (uint32_t)actor_record(actor_address)->selected_equipment_slot;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x01') {
                left_word = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
            }
            equipment_bonuse_term_next = (short)actor_record(actor_address)->skill_points;
            attribute_word = (uint32_t)equipment_bonuse_term_next;
            left_word_next = soft_i32_to_f32(actor_record(actor_address)->attack_min + left_word);
            left_word_previous = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_previous = soft_f32_add(left_word_previous, k_f32_u16_range);
            }
            denominator_word = soft_f32_divide(left_word_previous, k_f32_ten);
            left_word_previous = k_f32_two_hundred;
            numerator_word = soft_f32_add(denominator_word, k_f32_two_hundred);
            denominator_word = k_f32_one_hundred;
            numerator_word = soft_f32_divide(numerator_word, k_f32_one_hundred);
            left_word_next = soft_f32_multiply(left_word_next, numerator_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word_next);
            actor_record(actor_address)->skill_attack_min = (short)equipment_bonuse_term_scaled;
            left_word = soft_i32_to_f32(actor_record(actor_address)->attack_max + left_word);
            left_word_next = soft_i32_to_f32(attribute_word);
            if ((int)attribute_word < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_ten);
            left_word_next = soft_f32_add(left_word_next, left_word_previous);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_previous = actor_record(actor_address)->agility;
            equipment_bonuse_term_candidate = actor_record(actor_address)->level;
            equipment_bonuse_term_limit = actor_record(actor_address)->physique;
            actor_record(actor_address)->skill_attack_max = (short)equipment_bonuse_term_scaled;
            equipment_bonuse_term_scaled = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->movement_rate = 100;
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous +
                                                      equipment_bonuse_term_candidate * 3 +
                                                      (equipment_bonuse_term_limit >> 2);
            actor_record(actor_address)->defense = equipment_bonuse_term_previous / 3;
            actor_record(actor_address)->agility_rating = equipment_bonuse_term_previous;
            if (*(char *)(equipment_bonuse_term_scaled + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_scaled + 0x212) == '\x01') {
                    locals.value = (uint32_t)*(uint16_t *)(equipment_bonuse_term_scaled + 0x21e);
                }
            } else {
                locals.value = 0;
            }
            equipment_bonuse_term_part = actor_record(actor_address)->defense;
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value);
            equipment_bonuse_term = (short)actor_record(actor_address)->spirit_points;
            equipment_bonuse_term_saved = (short)actor_record(actor_address)->spirit_points;
            left_word_next = soft_i32_to_f32((int)equipment_bonuse_term);
            if (equipment_bonuse_term < 0) {
                left_word_next = soft_f32_add(left_word_next, k_f32_u16_range);
            }
            left_word_next = soft_f32_divide(left_word_next, k_f32_twenty);
            left_word_next = soft_f32_divide(left_word_next, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_next);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            equipment_bonuse_term_converted = left_word_candidate * 0x48 + actor_address;
            actor_record(actor_address)->spirit_defense = (short)equipment_bonuse_term_scaled;
            if (*(char *)(equipment_bonuse_term_converted + 0x211) == '\x02') {
                if (*(char *)(equipment_bonuse_term_converted + 0x212) == '\x01') {
                    locals.value_next =
                        (uint32_t)*(uint16_t *)(equipment_bonuse_term_converted + 0x21e);
                }
            } else {
                locals.value_next = 0;
            }
            left_word = soft_i32_to_f32(equipment_bonuse_term_part + locals.value_next);
            left_word_candidate = soft_i32_to_f32((int)equipment_bonuse_term_next);
            if (equipment_bonuse_term_next < 0) {
                left_word_candidate = soft_f32_add(left_word_candidate, k_f32_u16_range);
            }
            left_word_candidate = soft_f32_divide(left_word_candidate, k_f32_ten);
            left_word_candidate = soft_f32_divide(left_word_candidate, denominator_word);
            left_word = soft_f32_multiply(left_word, left_word_candidate);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            actor_record(actor_address)->skill_defense = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_previous / 3;
            left_word = soft_i32_to_f32((uint32_t)equipment_bonuse_term_limit);
            left_word_candidate = soft_f32_multiply(left_word, k_f32_five);
            left_word = k_f32_half;
            left_word_candidate = soft_f32_multiply(left_word_candidate, k_f32_half);
            left_word_candidate = soft_f32_add(left_word_candidate, k_f32_five_hundred);
            left_word_next = soft_i32_to_f32((uint32_t)equipment_bonuse_term_candidate);
            left_word_next = soft_f32_multiply(left_word_next, k_f32_three);
            left_word = soft_f32_multiply(left_word_next, left_word);
            left_word = soft_f32_add(left_word_candidate, left_word);
            equipment_bonuse_term_scaled = soft_f32_to_u32(left_word);
            *(uint8_t *)(actor_address + 0x7f) = 1;
            *(uint8_t *)(actor_address + 0x7b) = 1;
            *(uint8_t *)(actor_address + 0x7c) = 1;
            *(uint8_t *)(actor_address + 0x7d) = 1;
            *(uint8_t *)(actor_address + 0x7e) = 1;
            *(uint8_t *)(actor_address + 0x7a) = 0;
            actor_record(actor_address)->max_health = (short)equipment_bonuse_term_scaled;
            actor_record(actor_address)->max_spirit =
                equipment_bonuse_term_saved * 2 +
                (short)((int)((uint32_t)equipment_bonuse_term_candidate * 3) >> 1) + 200;
            actor_record(actor_address)->max_skill =
                (equipment_bonuse_term_candidate >> 1) + equipment_bonuse_term_next + 200;
            actor_apply_equipment_special_bonuses(actor_address, '\t', add_bonus);
        }
        left_word = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return left_word;
}

/**
 * 增减装备中的特殊附加属性。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
uint32_t actor_apply_equipment_special_bonuses(int actor_address, char bonus_kind, char add_bonus)
{
    short equipment_bonuse_term;
    uint16_t *item_definition;
    uint32_t item_id;
    short equipment_bonuse_term_next;
    short equipment_bonuse_term_previous;

    item_definition = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    if (item_definition == (uint16_t *)0x0) {
        return 0;
    }
    bytes_fill((uint8_t *)item_definition, '\0', 0x6e);
    if (add_bonus == '\x01') {
        if ((*(uint16_t *)(actor_address + 8) != 0) &&
            (item_id =
                 item_definition_read(item_definition, (uint32_t)*(uint16_t *)(actor_address + 8)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 8),
                                         (int)item_definition);
            actor_record(actor_address)->defense =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->max_spirit =
                (short)actor_record(actor_address)->max_spirit + item_definition[0x28];
            actor_record(actor_address)->max_skill =
                (short)actor_record(actor_address)->max_skill + item_definition[0x29];
        }
        if ((*(uint16_t *)(actor_address + 10) != 0) &&
            (item_id =
                 item_definition_read(item_definition, (uint32_t)*(uint16_t *)(actor_address + 10)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 10),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->defense = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_next;
            actor_record(actor_address)->defense = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->evasion_rating =
                equipment_bonuse_term_next + item_definition[0x29];
        }
        if ((*(uint16_t *)(actor_address + 0xc) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0xc)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0xc),
                                         (int)item_definition);
            actor_record(actor_address)->defense =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->agility_rating =
                (short)actor_record(actor_address)->agility_rating + item_definition[0x28];
        }
        if ((*(uint16_t *)(actor_address + 0xe) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0xe)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0xe),
                                         (int)item_definition);
            actor_record(actor_address)->defense =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->movement_rate =
                (short)actor_record(actor_address)->movement_rate + item_definition[0x28];
        }
        if ((*(uint16_t *)(actor_address + 0x10) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x10)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x10),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->attack_min + item_definition[0x23];
            actor_record(actor_address)->attack_min = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->attack_max + item_definition[0x24];
            actor_record(actor_address)->attack_max = equipment_bonuse_term_next;
            equipment_bonuse_term_previous =
                (short)actor_record(actor_address)->hit_rating + item_definition[0x25];
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous;
            actor_record(actor_address)->attack_min = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->attack_max =
                equipment_bonuse_term_next + item_definition[0x28];
            actor_record(actor_address)->hit_rating =
                equipment_bonuse_term_previous + item_definition[0x29];
        }
        if ((*(uint16_t *)(actor_address + 0x12) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x12)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x12),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->attack_min + item_definition[0x23];
            actor_record(actor_address)->attack_min = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->attack_max + item_definition[0x23];
            actor_record(actor_address)->attack_max = equipment_bonuse_term_next;
            equipment_bonuse_term_previous =
                (short)actor_record(actor_address)->defense + item_definition[0x25];
            actor_record(actor_address)->defense = equipment_bonuse_term_previous;
            actor_record(actor_address)->attack_min = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->attack_max =
                equipment_bonuse_term_next + item_definition[0x28];
            actor_record(actor_address)->defense =
                equipment_bonuse_term_previous + item_definition[0x29];
            actor_record(actor_address)->max_health =
                (short)actor_record(actor_address)->max_health + item_definition[0x2a];
            actor_record(actor_address)->max_spirit =
                (short)actor_record(actor_address)->max_spirit + item_definition[0x2b];
            actor_record(actor_address)->max_skill =
                (short)actor_record(actor_address)->max_skill + item_definition[0x2c];
            *(char *)(actor_address + 0x83) =
                *(char *)(actor_address + 0x83) + (char)item_definition[0x2e];
            *(char *)(actor_address + 0x84) =
                *(char *)(actor_address + 0x84) + (char)item_definition[0x2f];
            *(char *)(actor_address + 0x85) =
                *(char *)(actor_address + 0x85) + (char)item_definition[0x30];
            *(char *)(actor_address + 0x86) =
                *(char *)(actor_address + 0x86) + (char)item_definition[0x31];
        }
        if ((*(uint16_t *)(actor_address + 0x14) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x14)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x14),
                                         (int)item_definition);
            *(char *)(actor_address + 0x7c) =
                *(char *)(actor_address + 0x7c) + (char)item_definition[0x23];
            *(char *)(actor_address + 0x7e) =
                *(char *)(actor_address + 0x7e) + (char)item_definition[0x25];
            actor_record(actor_address)->max_spirit =
                (short)actor_record(actor_address)->max_spirit + item_definition[0x28];
            actor_record(actor_address)->max_skill =
                (short)actor_record(actor_address)->max_skill + item_definition[0x29];
            *(char *)(actor_address + 0x84) =
                *(char *)(actor_address + 0x84) + (char)item_definition[0x2e];
        }
        if ((*(uint16_t *)(actor_address + 0x16) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x16)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x16),
                                         (int)item_definition);
            *(char *)(actor_address + 0x7a) =
                *(char *)(actor_address + 0x7a) + (char)item_definition[0x23];
            actor_record(actor_address)->max_health =
                (short)actor_record(actor_address)->max_health + item_definition[0x28];
            *(char *)(actor_address + 0x86) =
                *(char *)(actor_address + 0x86) + (char)item_definition[0x2e];
        }
        if ((*(uint16_t *)(actor_address + 0x18) != 0) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x18)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x18),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->attack_min + item_definition[0x23];
            actor_record(actor_address)->attack_min = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->attack_max + item_definition[0x23];
            actor_record(actor_address)->attack_max = equipment_bonuse_term_next;
            actor_record(actor_address)->attack_min = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->attack_max =
                equipment_bonuse_term_next + item_definition[0x28];
            *(char *)(actor_address + 0x83) =
                *(char *)(actor_address + 0x83) + (char)item_definition[0x2e];
        }
        item_id = (uint32_t)*(uint16_t *)(actor_address + 0x1a);
        if (item_id == 0)
            goto continue_equipment_bonuses;
    } else {
        if (((*(uint16_t *)(actor_address + 8) != 0) && (bonus_kind != '\0')) &&
            (item_id =
                 item_definition_read(item_definition, (uint32_t)*(uint16_t *)(actor_address + 8)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 8),
                                         (int)item_definition);
            actor_record(actor_address)->defense =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->max_spirit =
                (short)actor_record(actor_address)->max_spirit + item_definition[0x28];
            actor_record(actor_address)->max_skill =
                (short)actor_record(actor_address)->max_skill + item_definition[0x29];
        }
        if (((*(uint16_t *)(actor_address + 10) != 0) && (bonus_kind != '\x01')) &&
            (item_id =
                 item_definition_read(item_definition, (uint32_t)*(uint16_t *)(actor_address + 10)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 10),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->defense = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->evasion_rating = equipment_bonuse_term_next;
            actor_record(actor_address)->defense = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->evasion_rating =
                equipment_bonuse_term_next + item_definition[0x29];
        }
        if (((*(uint16_t *)(actor_address + 0xc) != 0) && (bonus_kind != '\x02')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0xc)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0xc),
                                         (int)item_definition);
            actor_record(actor_address)->defense =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->agility_rating =
                (short)actor_record(actor_address)->agility_rating + item_definition[0x28];
        }
        if (((*(uint16_t *)(actor_address + 0xe) != 0) && (bonus_kind != '\x03')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0xe)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0xe),
                                         (int)item_definition);
            actor_record(actor_address)->defense =
                (short)actor_record(actor_address)->defense + item_definition[0x23];
            actor_record(actor_address)->evasion_rating =
                (short)actor_record(actor_address)->evasion_rating + item_definition[0x25];
            actor_record(actor_address)->movement_rate =
                (short)actor_record(actor_address)->movement_rate + item_definition[0x28];
        }
        if (((*(uint16_t *)(actor_address + 0x10) != 0) && (bonus_kind != '\x04')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x10)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x10),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->attack_min + item_definition[0x23];
            actor_record(actor_address)->attack_min = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->attack_max + item_definition[0x24];
            actor_record(actor_address)->attack_max = equipment_bonuse_term_next;
            equipment_bonuse_term_previous =
                (short)actor_record(actor_address)->hit_rating + item_definition[0x25];
            actor_record(actor_address)->hit_rating = equipment_bonuse_term_previous;
            actor_record(actor_address)->attack_min = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->attack_max =
                equipment_bonuse_term_next + item_definition[0x28];
            actor_record(actor_address)->hit_rating =
                equipment_bonuse_term_previous + item_definition[0x29];
        }
        if (((*(uint16_t *)(actor_address + 0x12) != 0) && (bonus_kind != '\x05')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x12)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x12),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->attack_min + item_definition[0x23];
            actor_record(actor_address)->attack_min = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->attack_max + item_definition[0x23];
            actor_record(actor_address)->attack_max = equipment_bonuse_term_next;
            equipment_bonuse_term_previous =
                (short)actor_record(actor_address)->defense + item_definition[0x25];
            actor_record(actor_address)->defense = equipment_bonuse_term_previous;
            actor_record(actor_address)->attack_min = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->attack_max =
                equipment_bonuse_term_next + item_definition[0x28];
            actor_record(actor_address)->defense =
                equipment_bonuse_term_previous + item_definition[0x29];
            actor_record(actor_address)->max_health =
                (short)actor_record(actor_address)->max_health + item_definition[0x2a];
            actor_record(actor_address)->max_spirit =
                (short)actor_record(actor_address)->max_spirit + item_definition[0x2b];
            actor_record(actor_address)->max_skill =
                (short)actor_record(actor_address)->max_skill + item_definition[0x2c];
            *(char *)(actor_address + 0x83) =
                *(char *)(actor_address + 0x83) + (char)item_definition[0x2e];
            *(char *)(actor_address + 0x84) =
                *(char *)(actor_address + 0x84) + (char)item_definition[0x2f];
            *(char *)(actor_address + 0x85) =
                *(char *)(actor_address + 0x85) + (char)item_definition[0x30];
            *(char *)(actor_address + 0x86) =
                *(char *)(actor_address + 0x86) + (char)item_definition[0x31];
        }
        if (((*(uint16_t *)(actor_address + 0x14) != 0) && (bonus_kind != '\x06')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x14)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x14),
                                         (int)item_definition);
            *(char *)(actor_address + 0x7c) =
                *(char *)(actor_address + 0x7c) + (char)item_definition[0x23];
            *(char *)(actor_address + 0x7e) =
                *(char *)(actor_address + 0x7e) + (char)item_definition[0x25];
            actor_record(actor_address)->max_spirit =
                (short)actor_record(actor_address)->max_spirit + item_definition[0x28];
            actor_record(actor_address)->max_skill =
                (short)actor_record(actor_address)->max_skill + item_definition[0x29];
            *(char *)(actor_address + 0x84) =
                *(char *)(actor_address + 0x84) + (char)item_definition[0x2e];
        }
        if (((*(uint16_t *)(actor_address + 0x16) != 0) && (bonus_kind != '\a')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x16)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x16),
                                         (int)item_definition);
            *(char *)(actor_address + 0x7a) =
                *(char *)(actor_address + 0x7a) + (char)item_definition[0x23];
            actor_record(actor_address)->max_health =
                (short)actor_record(actor_address)->max_health + item_definition[0x28];
            *(char *)(actor_address + 0x86) =
                *(char *)(actor_address + 0x86) + (char)item_definition[0x2e];
        }
        if (((*(uint16_t *)(actor_address + 0x18) != 0) && (bonus_kind != '\b')) &&
            (item_id = item_definition_read(item_definition,
                                            (uint32_t)*(uint16_t *)(actor_address + 0x18)),
             item_id != 0)) {
            item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x18),
                                         (int)item_definition);
            equipment_bonuse_term =
                (short)actor_record(actor_address)->attack_min + item_definition[0x23];
            actor_record(actor_address)->attack_min = equipment_bonuse_term;
            equipment_bonuse_term_next =
                (short)actor_record(actor_address)->attack_max + item_definition[0x23];
            actor_record(actor_address)->attack_max = equipment_bonuse_term_next;
            actor_record(actor_address)->attack_min = equipment_bonuse_term + item_definition[0x28];
            actor_record(actor_address)->attack_max =
                equipment_bonuse_term_next + item_definition[0x28];
            *(char *)(actor_address + 0x83) =
                *(char *)(actor_address + 0x83) + (char)item_definition[0x2e];
        }
        item_id = (uint32_t)*(uint16_t *)(actor_address + 0x1a);
        if ((item_id == 0) || (bonus_kind == '\t'))
            goto continue_equipment_bonuses;
    }
    item_id = item_definition_read(item_definition, item_id);
    if (item_id != 0) {
        item_rebuild_upgrade_bonuses((uint32_t)*(uint16_t *)(actor_address + 0x1a),
                                     (int)item_definition);
        equipment_bonuse_term = (short)actor_record(actor_address)->defense + item_definition[0x23];
        actor_record(actor_address)->defense = equipment_bonuse_term;
        actor_record(actor_address)->defense = equipment_bonuse_term + item_definition[0x28];
        *(char *)(actor_address + 0x85) =
            *(char *)(actor_address + 0x85) + (char)item_definition[0x2e];
    }
continue_equipment_bonuses:
    item_id = (*h1_gui->heap_release)((uint32_t)item_definition);
    return item_id;
}
