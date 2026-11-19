/** @file equipment_attributes.c
 * character/equipment_attributes：按职责组织的原生 C 实现。
 */
#include "game/character/equipment_attributes.h"
#include "compat/data_layout.h"

/**
 * 按普通属性等级曲线更新物品的第一项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_grade_curve(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x44);
    if (equipment_attribute_term < 7) {
        *(short *)(item_address + 0x46) =
            *(short *)(item_address + 0x26) + (short)(equipment_attribute_term * 3);
        return equipment_attribute_term * 3;
    }
    if (equipment_attribute_term == 7) {
        equipment_attribute_term = *(uint16_t *)(item_address + 0x26) + 0x16;
    } else if (equipment_attribute_term == 8) {
        equipment_attribute_term = *(uint16_t *)(item_address + 0x26) + 0x1b;
    } else {
        if (equipment_attribute_term != 9) {
            if (equipment_attribute_term != 10) {
                return 10;
            }
            equipment_attribute_term = *(uint16_t *)(item_address + 0x26) + 0x22;
            *(short *)(item_address + 0x46) = (short)equipment_attribute_term;
            return equipment_attribute_term;
        }
        equipment_attribute_term = *(uint16_t *)(item_address + 0x26) + 0x21;
    }
    *(short *)(item_address + 0x46) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按普通属性等级曲线更新物品的第二项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_grade_curve(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x44);
    if (equipment_attribute_term < 7) {
        *(short *)(item_address + 0x4a) =
            *(short *)(item_address + 0x2a) + (short)(equipment_attribute_term * 3);
        return equipment_attribute_term * 3;
    }
    if (equipment_attribute_term == 7) {
        equipment_attribute_term = *(uint16_t *)(item_address + 0x2a) + 0x16;
    } else if (equipment_attribute_term == 8) {
        equipment_attribute_term = *(uint16_t *)(item_address + 0x2a) + 0x1b;
    } else {
        if (equipment_attribute_term != 9) {
            if (equipment_attribute_term != 10) {
                return 10;
            }
            equipment_attribute_term = *(uint16_t *)(item_address + 0x2a) + 0x22;
            *(short *)(item_address + 0x4a) = (short)equipment_attribute_term;
            return equipment_attribute_term;
        }
        equipment_attribute_term = *(uint16_t *)(item_address + 0x2a) + 0x21;
    }
    *(short *)(item_address + 0x4a) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘五更新第一项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_first_bonus_five(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 5;
    *(short *)(item_address + 0x50) =
        *(short *)(item_address + 0x30) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘五更新第二项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_second_bonus_five(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 5;
    *(short *)(item_address + 0x52) =
        *(short *)(item_address + 0x32) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按特殊属性等级乘七更新第一项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_special_bonus_seven(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x5a) * 7;
    *(short *)(item_address + 0x5c) =
        *(short *)(item_address + 0x3c) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按特殊属性等级乘七更新第二项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_special_bonus_seven(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x5a) * 7;
    *(short *)(item_address + 0x5e) =
        *(short *)(item_address + 0x3e) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘四更新第一项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_first_bonus_four(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 4;
    *(short *)(item_address + 0x50) =
        *(short *)(item_address + 0x30) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘四更新第二项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_second_bonus_four(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 4;
    *(short *)(item_address + 0x52) =
        *(short *)(item_address + 0x32) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘二更新第一项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_first_bonus_two(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 2;
    *(short *)(item_address + 0x50) =
        *(short *)(item_address + 0x30) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按特殊属性等级乘五更新第一项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_special_bonus_five(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x5a) * 5;
    *(short *)(item_address + 0x5c) =
        *(short *)(item_address + 0x3c) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按普通属性等级曲线更新物品的中间基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_middle_grade_curve(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x44);
    if (equipment_attribute_term < 7) {
        *(short *)(item_address + 0x48) =
            *(short *)(item_address + 0x28) + (short)(equipment_attribute_term * 3);
        return equipment_attribute_term * 3;
    }
    if (equipment_attribute_term == 7) {
        equipment_attribute_term = *(uint16_t *)(item_address + 0x28) + 0x16;
    } else if (equipment_attribute_term == 8) {
        equipment_attribute_term = *(uint16_t *)(item_address + 0x28) + 0x1b;
    } else {
        if (equipment_attribute_term != 9) {
            if (equipment_attribute_term != 10) {
                return 10;
            }
            equipment_attribute_term = *(uint16_t *)(item_address + 0x28) + 0x22;
            *(short *)(item_address + 0x48) = (short)equipment_attribute_term;
            return equipment_attribute_term;
        }
        equipment_attribute_term = *(uint16_t *)(item_address + 0x28) + 0x21;
    }
    *(short *)(item_address + 0x48) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘二十更新第二项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_second_bonus_twenty(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 0x14;
    *(short *)(item_address + 0x52) =
        *(short *)(item_address + 0x32) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘五更新第三项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_third_bonus_five(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 5;
    *(short *)(item_address + 0x54) =
        *(short *)(item_address + 0x34) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘五更新第四项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_fourth_bonus_five(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 5;
    *(short *)(item_address + 0x56) =
        *(short *)(item_address + 0x36) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 按强化属性等级乘五更新第五项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_fifth_bonus_five(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = (uint32_t)*(uint16_t *)(item_address + 0x4e) * 5;
    *(short *)(item_address + 0x58) =
        *(short *)(item_address + 0x38) + (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将特殊属性等级直接累加到第一项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_special_bonus_direct(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term =
        (uint32_t)*(uint16_t *)(item_address + 0x3c) + (uint32_t)*(uint16_t *)(item_address + 0x5a);
    *(short *)(item_address + 0x5c) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将特殊属性等级直接累加到第二项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_special_bonus_direct(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term =
        (uint32_t)*(uint16_t *)(item_address + 0x3e) + (uint32_t)*(uint16_t *)(item_address + 0x5a);
    *(short *)(item_address + 0x5e) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将特殊属性等级直接累加到第三项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_tertiary_special_bonus_direct(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term =
        (uint32_t)*(uint16_t *)(item_address + 0x40) + (uint32_t)*(uint16_t *)(item_address + 0x5a);
    *(short *)(item_address + 0x60) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将特殊属性等级直接累加到第四项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_quaternary_special_bonus_direct(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term =
        (uint32_t)*(uint16_t *)(item_address + 0x42) + (uint32_t)*(uint16_t *)(item_address + 0x5a);
    *(short *)(item_address + 0x62) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将普通属性等级直接累加到第一项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_grade_direct(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term =
        (uint32_t)*(uint16_t *)(item_address + 0x26) + (uint32_t)*(uint16_t *)(item_address + 0x44);
    *(short *)(item_address + 0x46) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将普通属性等级直接累加到第二项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_grade_direct(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term =
        (uint32_t)*(uint16_t *)(item_address + 0x2a) + (uint32_t)*(uint16_t *)(item_address + 0x44);
    *(short *)(item_address + 0x4a) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}

/**
 * 将基本值与普通属性等级之和乘三后写回。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_grade_tripled(int item_address)
{
    uint32_t equipment_attribute_term;

    equipment_attribute_term = ((uint32_t)*(uint16_t *)(item_address + 0x26) +
                                (uint32_t)*(uint16_t *)(item_address + 0x44)) *
                               3;
    *(short *)(item_address + 0x46) = (short)equipment_attribute_term;
    return equipment_attribute_term;
}
