#ifndef MISSION_ITEMS_CRAFTING_H
#define MISSION_ITEMS_CRAFTING_H
#include "compat/scalar_types.h"

/**
 * 显示普通强化和特殊属性合成界面，并校验材料。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t upgrade_dialog_run(int actor_address);

/**
 * 在当前界面容器中查找可放置物品的位置。
 * @param actor_address 角色记录的 32 位原生地址。
 */
int inventory_find_ui_slot(int actor_address, uint8_t container_kind, int default_slot);

#endif
