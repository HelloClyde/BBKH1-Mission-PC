#ifndef MISSION_WORLD_LOOT_H
#define MISSION_WORLD_LOOT_H
#include "compat/scalar_types.h"

/**
 * 将掉落物品加入二十项待显示列表，已有物品可累加数量。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t loot_queue_add_item(uint16_t item_id);

#endif
