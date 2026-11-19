/** @file restocking.c
 * items/restocking：按职责组织的原生 C 实现。
 */
#include "game/items/restocking.h"
#include "compat/data_layout.h"

/**
 * 按补充周期逐步恢复公共容器中的物品数量。
 */
uint32_t containers_update_restock(void)
{
    uint16_t restocking_term;
    int shifted_value;
    uint32_t restocking_index;
    int restocking_term_next;
    uint16_t *restocking_term_previous;
    uint32_t masked_value;
    uint32_t item_value;

    item_value = (uint32_t)g_frame_counter;
    masked_value = 0;
    do {
        restocking_index = 0;
        shifted_value = 0;
        do {
            shifted_value = masked_value * 0xb6 + shifted_value;
            restocking_term_next = masked_value * 0xb6 + restocking_index;
            restocking_index = restocking_index + 1 & 0xff;
            restocking_term_previous = (uint16_t *)((int)&g_shared_item_containers + shifted_value);
            if (*(short *)((int)&g_script_opcodes_world_state_previous + shifted_value) == 0)
                break;
            restocking_term = *restocking_term_previous;
            if (restocking_term <
                (uint8_t)(&g_script_opcodes_world_state_candidate)[restocking_term_next]) {
                if ((uint8_t)(&g_script_opcodes_world_state_limit)[restocking_term_next] == 0) {
                    trap(7);
                }
                if (item_value % ((uint32_t)(uint8_t)(&g_script_opcodes_world_state_limit)
                                      [restocking_term_next]
                                  << 0xc) ==
                    0) {
                    *restocking_term_previous = restocking_term + 1;
                }
            }
            shifted_value = restocking_index << 2;
        } while (restocking_index < 0x1e);
        restocking_index = masked_value + 1;
        masked_value = restocking_index & 0xff;
        if (4 < masked_value) {
            return restocking_index;
        }
    } while (true);
}
