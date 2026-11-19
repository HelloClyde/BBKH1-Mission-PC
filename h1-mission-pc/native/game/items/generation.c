/** @file generation.c
 * items/generation：按职责组织的原生 C 实现。
 */
#include "game/items/generation.h"
#include "compat/data_layout.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"

static uint32_t item_roll_stat_range(uint32_t minimum, uint32_t maximum, uint32_t distribution);

/**
 * 读取物品模板并分配动态物品编号及附加属性。
 */
uint32_t item_generate(uint32_t template_id)
{
    bool generation_term;
    uint8_t *generation_term_next;
    uint32_t item_id;
    uint8_t *allocation;
    uint8_t *generation_term_previous;
    uint32_t generation_term_candidate;
    uint32_t resource_id;
    uint32_t generation_index;
    int generation_term_limit;
    int *item_value;

    resource_id = template_id & 0xffff;
    if ((template_id & 0xc000) != 0) {
        return resource_id;
    }
    if (resource_id == 0) {
        return 0;
    }
    if (resource_id - 1 < 15000) {
        if ((&g_resource_buffers)[resource_id] == 0) {
            (*h1_gui->file_seek)(g_archive_index_file, resource_id * 0xc - 0xc, 0);
            (*h1_gui->file_read)(0x83cc1070, 0xc, 1, g_archive_index_file);
            generation_term_next = (uint8_t *)0x0;
            if (g_resource_byte_count == 0)
                goto continue_generation_next;
            generation_index = resource_cache_allocate(g_resource_byte_count + 1);
            (&g_resource_buffers)[resource_id] = generation_index;
            if (generation_index == 0)
                goto continue_generation;
            resource_archive_read(resource_id, g_resource_file_offset, g_resource_byte_count);
        }
        generation_term_next = (uint8_t *)(&g_resource_buffers)[resource_id];
        if (generation_term_next != (uint8_t *)0x0)
            goto continue_generation_next;
    }
continue_generation:
    generation_term_next = (uint8_t *)0x0;
continue_generation_next:
    generation_index = resource_id;
    if (((((generation_term_next != (uint8_t *)0x0) && (*generation_term_next == '\x01')) &&
          (generation_term_next[1] != '\x06')) &&
         (generation_term_next[0x11] == '\x01')) &&
        ((*(short *)(generation_term_next + 0x40) != 0 ||
          (*(short *)(generation_term_next + 0x4c) != 0)))) {
        item_id = item_id_find_free(-0x7c33f040, 100);
        generation_index = 0;
        if (item_id != 0) {
            allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x56);
            generation_term_previous = (uint8_t *)0x0;
            if (allocation != (uint8_t *)0x0) {
                bytes_fill(allocation, '\0', 0x56);
                generation_term_previous = allocation;
            }
            (&g_item_extra_records)[item_id] = generation_term_previous;
            item_value = &g_item_extra_records + item_id;
            generation_index = 0;
            if ((uint8_t *)*item_value != (uint8_t *)0x0) {
                bytes_copy_forward((uint8_t *)*item_value, generation_term_next, 0x14);
                bytes_copy_forward((uint8_t *)(*item_value + 0x14), generation_term_next + 0x14,
                                   0x2c);
                generation_term_limit = *item_value;
                generation_term = *(short *)(generation_term_limit + 0x22) < 0;
                if (generation_term) {
                    generation_index =
                        item_roll_stat_range((uint32_t)*(uint16_t *)(generation_term_next + 0x40),
                                             (uint32_t)*(uint16_t *)(generation_term_next + 0x4c),
                                             (uint32_t)*(uint8_t *)(generation_term_limit + 0x22));
                    *(short *)(generation_term_limit + 0x22) = (short)generation_index;
                    generation_term_limit = *item_value;
                }
                generation_index = (uint32_t)generation_term;
                if (*(short *)(generation_term_limit + 0x24) < 0) {
                    generation_term_candidate = item_roll_stat_range(
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x40),
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x4c),
                        (uint32_t)*(uint8_t *)(generation_term_limit + 0x24));
                    *(short *)(generation_term_limit + 0x24) = (short)generation_term_candidate;
                    generation_term_limit = *item_value;
                    generation_index = generation_index + 1;
                }
                if (*(short *)(generation_term_limit + 0x26) < 0) {
                    generation_term_candidate = item_roll_stat_range(
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x40),
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x4c),
                        (uint32_t)*(uint8_t *)(generation_term_limit + 0x26));
                    *(short *)(generation_term_limit + 0x26) = (short)generation_term_candidate;
                    generation_term_limit = *item_value;
                    generation_index = generation_index + 1;
                }
                if (*(short *)(generation_term_limit + 0x2c) < 0) {
                    generation_term_candidate = item_roll_stat_range(
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x40),
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x4c),
                        (uint32_t)*(uint8_t *)(generation_term_limit + 0x2c));
                    *(short *)(generation_term_limit + 0x2c) = (short)generation_term_candidate;
                    generation_term_limit = *item_value;
                    generation_index = generation_index + 1;
                }
                if (*(short *)(generation_term_limit + 0x2e) < 0) {
                    generation_term_candidate = item_roll_stat_range(
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x40),
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x4c),
                        (uint32_t)*(uint8_t *)(generation_term_limit + 0x2e));
                    *(short *)(generation_term_limit + 0x2e) = (short)generation_term_candidate;
                    generation_term_limit = *item_value;
                    generation_index = generation_index + 1;
                }
                if (*(short *)(generation_term_limit + 0x38) < 0) {
                    generation_term_candidate = item_roll_stat_range(
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x40),
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x4c),
                        (uint32_t)*(uint8_t *)(generation_term_limit + 0x38));
                    *(short *)(generation_term_limit + 0x38) = (short)generation_term_candidate;
                    generation_term_limit = *item_value;
                    generation_index = generation_index + 1;
                }
                if ((*(short *)(generation_term_limit + 0x3a) < 0) && (generation_index < 6)) {
                    generation_index = item_roll_stat_range(
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x40),
                        (uint32_t)*(uint16_t *)(generation_term_next + generation_index * 2 + 0x4c),
                        (uint32_t)*(uint8_t *)(generation_term_limit + 0x3a));
                    *(short *)(generation_term_limit + 0x3a) = (short)generation_index;
                }
                item_id_mark_used(-0x7c33f040, item_id);
                generation_index = item_id & 0xffff | 0xc000;
                if (resource_id != 0) {
                    item_id = (&g_resource_buffers)[resource_id];
                    if (item_id != 0) {
                        (*h1_gui->heap_release)(item_id);
                        (&g_resource_buffers)[resource_id] = 0;
                    }
                }
            }
        }
    }
    return generation_index;
}

/**
 * 按原分布模式在属性取值区间内采样整数。
 */
static uint32_t item_roll_stat_range(uint32_t minimum, uint32_t maximum, uint32_t distribution)
{
    bool condition_met;
    bool condition_met_next;
    uint32_t absolute_delta;
    uint32_t remainder;
    uint32_t random_value;
    uint32_t masked_value;
    uint32_t masked_value_next;
    uint32_t masked_value_previous;

    masked_value = distribution & 0xff;
    masked_value_next = minimum & 0xffff;
    if (8 < masked_value - 2) {
        return masked_value_next;
    }
    if ((maximum & 0xffff) <= masked_value_next) {
        return masked_value_next;
    }
    masked_value_previous = ((maximum & 0xffff) - masked_value_next) + 1 & 0xffff;
    if (masked_value_previous < masked_value) {
        return masked_value_next;
    }
    absolute_delta = runtime_random();
    if (masked_value_previous == 0) {
        trap(7);
    }
    remainder = integer_absolute((int)absolute_delta % (int)masked_value_previous);
    random_value = runtime_random();
    absolute_delta = random_value + 0x3ff;
    if (-1 < (int)random_value) {
        absolute_delta = random_value;
    }
    absolute_delta = integer_absolute(random_value + ((int)absolute_delta >> 10) * -0x400);
    absolute_delta = absolute_delta & 0xffff;
    if (masked_value == 0) {
        trap(7);
    }
    condition_met_next = false;
    switch ((remainder & 0xffff) / (masked_value_previous / masked_value) & 0xff) {
    case 0:
        condition_met = absolute_delta < 0x301;
        break;
    case 1:
        condition_met = absolute_delta - 0x301 < 0xc0;
        break;
    case 2:
        condition_met = absolute_delta - 0x3c1 < 0x20;
        break;
    case 3:
        condition_met = absolute_delta - 0x3e1 < 10;
        break;
    case 4:
        condition_met = absolute_delta - 0x3eb < 6;
        break;
    case 5:
        condition_met = absolute_delta - 0x3f1 < 5;
        break;
    case 6:
        condition_met = absolute_delta - 0x3f6 < 4;
        break;
    case 7:
        condition_met = absolute_delta - 0x3fa < 3;
        break;
    case 8:
        condition_met = absolute_delta - 0x3fd < 2;
        break;
    case 9:
        condition_met_next = absolute_delta == 0x3ff;
        goto continue_generation;
    default:
        goto continue_generation_next;
    }
    if (condition_met) {
        condition_met_next = true;
    }
continue_generation:
    if (condition_met_next) {
        masked_value_next = (remainder & 0xffff) + masked_value_next & 0xffff;
    }
continue_generation_next:
    return masked_value_next;
}

/**
 * 在物品编号位图中查找未占用位置。
 */
uint32_t item_id_find_free(int id_bitmap, uint32_t bitmap_bytes)
{
    uint32_t masked_value;
    uint32_t generation_result;
    uint32_t masked_value_next;

    masked_value = (bitmap_bytes & 0xffff) << 3;
    generation_result = 1;
    if (1 < masked_value) {
        do {
            masked_value_next = generation_result + 1 & 0xffff;
            if ((1 << (generation_result & 7) &
                 (uint32_t)*(uint8_t *)(id_bitmap + (generation_result >> 3))) == 0) {
                return generation_result;
            }
            generation_result = masked_value_next;
        } while (masked_value_next < masked_value);
    }
    return 0;
}

/**
 * 在物品编号位图中标记已使用编号。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_id_mark_used(int id_bitmap, uint32_t item_id)
{
    uint32_t shifted_value;
    uint8_t *masked_value;

    masked_value = (uint8_t *)(id_bitmap + ((item_id & 0xffff) >> 3));
    shifted_value = 1 << (item_id & 7);
    *masked_value = *masked_value | (uint8_t)shifted_value;
    return shifted_value;
}

/**
 * 清除动态物品编号对应的占用位。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_id_release(int id_bitmap, uint32_t item_id)
{
    uint32_t shifted_value;
    uint8_t *masked_value;

    masked_value = (uint8_t *)(id_bitmap + ((item_id & 0xffff) >> 3));
    shifted_value = ~(1 << (item_id & 7));
    *masked_value = *masked_value & (uint8_t)shifted_value;
    return shifted_value;
}
