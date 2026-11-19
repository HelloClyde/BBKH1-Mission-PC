#ifndef MISSION_ITEMS_EQUIPMENT_H
#define MISSION_ITEMS_EQUIPMENT_H
#include "compat/scalar_types.h"

/**
 * 加载完整物品定义并执行装备或消耗。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_use(uint32_t actor_address, short item_id, uint8_t container_kind);

/**
 * 读取物品定义并执行装备更换。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t equipment_equip_item(uint32_t actor_address, uint16_t item_id, uint8_t container_kind);

/**
 * 卸下物品，移回背包并扣除装备加成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t equipment_unequip(int actor_address, short item_id);

#endif
