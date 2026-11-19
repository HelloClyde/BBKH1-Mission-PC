#ifndef MISSION_ITEMS_GENERATION_H
#define MISSION_ITEMS_GENERATION_H
#include "compat/scalar_types.h"

/**
 * 读取物品模板并分配动态物品编号及附加属性。
 */
uint32_t item_generate(uint32_t template_id);

/**
 * 在物品编号位图中查找未占用位置。
 */
uint32_t item_id_find_free(int id_bitmap, uint32_t bitmap_bytes);

/**
 * 在物品编号位图中标记已使用编号。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_id_mark_used(int id_bitmap, uint32_t item_id);

/**
 * 清除动态物品编号对应的占用位。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_id_release(int id_bitmap, uint32_t item_id);

#endif
