#ifndef MISSION_CHARACTER_EQUIPMENT_BONUSES_H
#define MISSION_CHARACTER_EQUIPMENT_BONUSES_H
#include "compat/scalar_types.h"

/**
 * 按物品类别分派强化后的属性重算。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param item_address 展开后的物品定义地址。
 */
uint32_t item_rebuild_upgrade_bonuses(uint32_t reserved, int item_address);

/**
 * 对指定装备槽增加或移除装备属性；特殊槽值表示全部槽。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
uint32_t actor_apply_equipment_bonuses(int actor_address, uint8_t equipment_slot,
                                       uint8_t add_bonus);

/**
 * 增减装备中的特殊附加属性。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param add_bonus 非零时增加加成，零时移除加成。
 */
uint32_t actor_apply_equipment_special_bonuses(int actor_address, char bonus_kind, char add_bonus);

#endif
