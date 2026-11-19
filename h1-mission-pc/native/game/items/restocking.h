#ifndef MISSION_ITEMS_RESTOCKING_H
#define MISSION_ITEMS_RESTOCKING_H
#include "compat/scalar_types.h"

/**
 * 按补充周期逐步恢复公共容器中的物品数量。
 */
uint32_t containers_update_restock(void);

#endif
