#ifndef MISSION_RESOURCES_RECORDS_H
#define MISSION_RESOURCES_RECORDS_H
#include "compat/scalar_types.h"

/**
 * 读取并复制物品定义到调用者提供的缓冲区。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_definition_read(uint16_t *item_definition, uint32_t item_id);

/**
 * 按物品编号返回定义记录。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_definition_get(uint32_t item_id);

/**
 * 按动态物品编号取得对应的附加记录。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_extra_record_get(uint32_t item_id);

/**
 * 分配并清空一条八十六字节的动态物品附加记录。
 */
uint32_t item_extra_record_allocate(void);

/**
 * 逐项释放物品记录链表。
 */
uint32_t item_record_list_release(uint32_t record_list);

/**
 * 释放临时物品记录链上的全部节点。
 */
uint32_t item_record_chain_release(uint32_t record_chain);

#endif
