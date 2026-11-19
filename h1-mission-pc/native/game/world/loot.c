/** @file loot.c
 * world/loot：按职责组织的原生 C 实现。
 */
#include "game/world/loot.h"
#include "compat/data_layout.h"
#include "game/resources/records.h"
#include "runtime/strings.h"

static uint32_t loot_queue_find_empty(void);
static uint32_t loot_queue_find_item(short item_id);
static uint32_t loot_queue_remove_obsolete(void);

/**
 * 将掉落物品加入二十项待显示列表，已有物品可累加数量。
 * @param item_id 原物品或动态物品编号。
 * 修改状态：g_loot_notification_page, g_loot_notification_count, g_loot_last_quantity,
 * g_loot_last_item_id。
 */
uint32_t loot_queue_add_item(uint16_t item_id)
{
    uint16_t loot_term;
    uint8_t loot_flag;
    uint8_t loot_flag_next;
    uint32_t tile_value;

    tile_value = item_definition_get((uint32_t)item_id);
    loot_flag_next = g_loot_notification_count;
    if ((tile_value != 0) && ((*(char *)(tile_value + 0x11) != '\x01' || (item_id >> 0xe == 3)))) {
        tile_value = loot_queue_find_item(item_id);
        if (tile_value == 0xff) {
            tile_value = loot_queue_find_empty();
            loot_flag = g_loot_notification_count;
            if (tile_value == 0xff) {
                tile_value = loot_queue_remove_obsolete();
                loot_flag_next = g_loot_notification_count;
                if (tile_value == 1) {
                    g_loot_last_quantity = 1;
                    g_loot_last_item_id = item_id;
                }
            } else {
                (&g_loot_quantities)[tile_value * 2] = 1;
                (&g_loot_item_ids)[tile_value * 2] = item_id;
                loot_flag_next = loot_flag + 1;
                if (4 < loot_flag) {
                    g_loot_notification_page = g_loot_notification_page + '\x01';
                    loot_flag_next = g_loot_notification_count;
                }
            }
        } else {
            loot_term = (&g_loot_quantities)[tile_value * 2];
            loot_flag_next = g_loot_notification_count;
            if (loot_term < 10) {
                (&g_loot_quantities)[tile_value * 2] = loot_term + 1;
                loot_flag_next = g_loot_notification_count;
            }
        }
    }
    g_loot_notification_count = loot_flag_next;
    return 1;
}

/**
 * 查找掉落列表中的第一个空槽。
 */
static uint32_t loot_queue_find_empty(void)
{
    int shifted_value;
    uint32_t loot_result;
    uint32_t masked_value;

    shifted_value = 0;
    loot_result = 0;
    do {
        masked_value = loot_result + 1 & 0xff;
        if (*(short *)((int)&g_loot_item_ids + shifted_value) == 0) {
            return loot_result;
        }
        shifted_value = masked_value << 2;
        loot_result = masked_value;
    } while (masked_value < 0x14);
    return 0xff;
}

/**
 * 按物品编号查找掉落列表中的槽位。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t loot_queue_find_item(short item_id)
{
    uint32_t loot_result;
    uint32_t masked_value;

    loot_result = 0;
    while (true) {
        masked_value = loot_result + 1 & 0xff;
        if ((&g_loot_item_ids)[loot_result * 2] == 0) {
            return 0xff;
        }
        if ((&g_loot_item_ids)[loot_result * 2] == item_id)
            break;
        loot_result = masked_value;
        if (0x13 < masked_value) {
            return 0xff;
        }
    }
    return loot_result;
}

/**
 * 移除失效的掉落记录，为新物品释放列表空间。
 * 修改状态：g_loot_last_quantity, g_loot_last_item_id。
 */
static uint32_t loot_queue_remove_obsolete(void)
{
    bool condition_met;
    char *loot_term;
    uint32_t loot_result;
    uint32_t loot_index;

    condition_met = false;
    loot_index = 0;
    while (true) {
        loot_term =
            (char *)item_definition_get((uint32_t)(uint16_t)(&g_loot_item_ids)[loot_index * 2]);
        if ((loot_term != (char *)0x0) && (*loot_term != '\x04'))
            break;
        loot_index = loot_index + 1 & 0xff;
        if (0x13 < loot_index) {
        continue_loot:
            loot_result = 0;
            if (condition_met) {
                for (; loot_index < 0x13; loot_index = loot_index + 1 & 0xff) {
                    bytes_copy_forward((uint8_t *)(&g_loot_quantities + loot_index * 2),
                                       (uint8_t *)(&g_world_loot_state + loot_index * 2), 4);
                }
                g_loot_last_item_id = 0;
                g_loot_last_quantity = 0;
                loot_result = 1;
            }
            return loot_result;
        }
    }
    condition_met = true;
    goto continue_loot;
}
