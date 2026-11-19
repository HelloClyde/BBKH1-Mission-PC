/** @file records.c
 * resources/records：按职责组织的原生 C 实现。
 */
#include "game/resources/records.h"
#include "compat/data_layout.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"

/**
 * 读取并复制物品定义到调用者提供的缓冲区。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_definition_read(uint16_t *item_definition, uint32_t item_id)
{
    uint32_t masked_value;
    uint8_t *masked_value_next;

    masked_value_next = (uint8_t *)0x0;
    if ((item_id & 0xffff) == 0) {
        return 0;
    }
    masked_value = item_id & 0xc000;
    if (masked_value != 0x4000) {
        if (masked_value < 0x4001) {
            if (masked_value == 0) {
                masked_value_next = (uint8_t *)resource_data_get(item_id & 0xffff);
            }
            goto continue_records;
        }
        if ((masked_value != 0x8000) && (masked_value != 0xc000))
            goto continue_records;
    }
    masked_value_next = (uint8_t *)(&g_item_extra_records)[item_id & 0x3fff];
continue_records:
    if (masked_value_next == (uint8_t *)0x0) {
        return 0;
    }
    *item_definition = (uint16_t)item_id;
    bytes_copy_forward((uint8_t *)(item_definition + 2), masked_value_next, 0x14);
    bytes_copy_forward((uint8_t *)(item_definition + 0xc), masked_value_next + 0x14, 0x2c);
    return 1;
}

/**
 * 按物品编号返回定义记录。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_definition_get(uint32_t item_id)
{
    uint32_t masked_value;

    if ((item_id & 0xffff) == 0) {
        return 0;
    }
    masked_value = item_id & 0xc000;
    if (masked_value != 0x4000) {
        if (masked_value < 0x4001) {
            if (masked_value != 0) {
                return 0;
            }
            masked_value = resource_data_get(item_id & 0xffff);
            return masked_value;
        }
        if ((masked_value != 0x8000) && (masked_value != 0xc000)) {
            return 0;
        }
    }
    return (&g_item_extra_records)[item_id & 0x3fff];
}

/**
 * 按动态物品编号取得对应的附加记录。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_extra_record_get(uint32_t item_id)
{
    return (&g_item_extra_records)[item_id & 0xffff];
}

/**
 * 分配并清空一条八十六字节的动态物品附加记录。
 */
uint32_t item_extra_record_allocate(void)
{
    uint8_t *allocation;
    uint8_t *cleared_record;

    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x56);
    cleared_record = (uint8_t *)0x0;
    if (allocation != (uint8_t *)0x0) {
        bytes_fill(allocation, '\0', 0x56);
        cleared_record = allocation;
    }
    return (uint32_t)cleared_record;
}

/**
 * 逐项释放物品记录链表。
 */
uint32_t item_record_list_release(uint32_t record_list)
{
    uint32_t masked_value;
    uint32_t record_term;
    uint32_t allocation;

    masked_value = record_list & 0xffff;
    record_term = 0;
    if (masked_value != 0) {
        record_term = masked_value * 4;
        if ((record_list & 0xc000) == 0) {
            allocation = (&g_resource_buffers)[masked_value];
            record_term = 0;
            if (allocation != 0) {
                record_term = (*h1_gui->heap_release)(allocation);
                (&g_resource_buffers)[masked_value] = 0;
            }
        }
    }
    return record_term;
}

/**
 * 释放临时物品记录链上的全部节点。
 */
uint32_t item_record_chain_release(uint32_t record_chain)
{
    uint32_t allocation;
    uint32_t record_result;

    record_result = 0;
    if (((record_chain & 0xc000) != 0) &&
        (allocation = (&g_item_extra_records)[record_chain & 0x3fff], allocation != 0)) {
        (*h1_gui->heap_release)(allocation);
        (&g_item_extra_records)[record_chain & 0x3fff] = 0;
        record_result = 1;
    }
    return record_result;
}
