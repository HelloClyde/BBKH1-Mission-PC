#ifndef MISSION_CHARACTER_EQUIPMENT_ATTRIBUTES_H
#define MISSION_CHARACTER_EQUIPMENT_ATTRIBUTES_H
#include "compat/scalar_types.h"

/**
 * 按普通属性等级曲线更新物品的第一项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_grade_curve(int item_address);

/**
 * 按普通属性等级曲线更新物品的第二项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_grade_curve(int item_address);

/**
 * 按强化属性等级乘五更新第一项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_first_bonus_five(int item_address);

/**
 * 按强化属性等级乘五更新第二项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_second_bonus_five(int item_address);

/**
 * 按特殊属性等级乘七更新第一项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_special_bonus_seven(int item_address);

/**
 * 按特殊属性等级乘七更新第二项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_special_bonus_seven(int item_address);

/**
 * 按强化属性等级乘四更新第一项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_first_bonus_four(int item_address);

/**
 * 按强化属性等级乘四更新第二项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_second_bonus_four(int item_address);

/**
 * 按强化属性等级乘二更新第一项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_first_bonus_two(int item_address);

/**
 * 按特殊属性等级乘五更新第一项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_special_bonus_five(int item_address);

/**
 * 按普通属性等级曲线更新物品的中间基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_middle_grade_curve(int item_address);

/**
 * 按强化属性等级乘二十更新第二项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_second_bonus_twenty(int item_address);

/**
 * 按强化属性等级乘五更新第三项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_third_bonus_five(int item_address);

/**
 * 按强化属性等级乘五更新第四项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_fourth_bonus_five(int item_address);

/**
 * 按强化属性等级乘五更新第五项派生加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_fifth_bonus_five(int item_address);

/**
 * 将特殊属性等级直接累加到第一项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_special_bonus_direct(int item_address);

/**
 * 将特殊属性等级直接累加到第二项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_special_bonus_direct(int item_address);

/**
 * 将特殊属性等级直接累加到第三项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_tertiary_special_bonus_direct(int item_address);

/**
 * 将特殊属性等级直接累加到第四项特殊加成。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_quaternary_special_bonus_direct(int item_address);

/**
 * 将普通属性等级直接累加到第一项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_grade_direct(int item_address);

/**
 * 将普通属性等级直接累加到第二项基本数值。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_secondary_grade_direct(int item_address);

/**
 * 将基本值与普通属性等级之和乘三后写回。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_apply_primary_grade_tripled(int item_address);

#endif
