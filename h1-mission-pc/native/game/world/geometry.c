/** @file geometry.c
 * world/geometry：按职责组织的原生 C 实现。
 */
#include "game/world/geometry.h"
#include "compat/data_layout.h"
#include "runtime/float32.h"
#include "runtime/float64.h"
#include "runtime/math_functions.h"
#include "runtime/strings.h"
#include "game/world/rendering.h"

/**
 * 根据两个世界坐标的差值返回八方向编号。
 */
uint32_t direction_between_world_points(short source_x, short source_y, short target_x,
                                        short target_y)
{
    uint32_t geometry_result;
    int geometry_term;
    int geometry_term_next;

    geometry_term = ((int)target_x - (int)source_x) * 0x10000 >> 0x10;
    geometry_term_next = ((int)target_y - (int)source_y) * 0x10000 >> 0x10;
    geometry_result = 0;
    if (geometry_term_next <= geometry_term) {
        geometry_result = 4;
    }
    if (geometry_term != 0) {
        geometry_result = 6;
        if (geometry_term <= geometry_term_next) {
            geometry_result = 2;
        }
        if (geometry_term_next != 0) {
            geometry_result = 3;
            if (-1 < geometry_term_next) {
                geometry_result = 1;
            }
            if (-1 < geometry_term) {
                geometry_result = 0xff;
                if ((0 < geometry_term) && (geometry_result = 5, -1 < geometry_term_next)) {
                    geometry_result = 7;
                }
            }
        }
    }
    return geometry_result;
}

/**
 * 根据交错瓦片邻接关系返回八方向编号。
 */
uint32_t direction_between_tiles(short source_column, short source_row, short target_column,
                                 short target_row)
{
    int world_position;
    int world_position_next;
    uint32_t tile_value;
    int world_position_previous;
    uint32_t tile_value_next;
    int world_position_candidate;
    uint32_t geometry_result;

    world_position_next = (int)source_column;
    world_position_previous = (int)target_column;
    tile_value = (uint32_t)source_row;
    tile_value_next = (uint32_t)target_row;
    if (((((world_position_next != world_position_previous) ||
           (geometry_result = 4, tile_value_next != tile_value - 2)) &&
          ((world_position_candidate = world_position_next - world_position_previous,
            world_position_candidate != 1 ||
                (geometry_result = 2, tile_value != tile_value_next)))) &&
         ((world_position = world_position_previous - world_position_next,
           world_position != 1 || (geometry_result = 6, tile_value != tile_value_next)))) &&
        ((world_position_next != world_position_previous ||
          (geometry_result = 0, tile_value != tile_value_next - 2)))) {
        if ((tile_value & 1) == 0) {
            if ((world_position_next == world_position_previous) &&
                (tile_value_next == tile_value - 1)) {
                return 3;
            }
            if ((world_position == 1) && (tile_value - tile_value_next == 1)) {
                return 5;
            }
            if ((world_position_next == world_position_previous) &&
                (tile_value == tile_value_next - 1)) {
                return 1;
            }
            if (world_position != 1) {
                return 0xff;
            }
            if (tile_value_next - tile_value == 1) {
                return 7;
            }
        } else {
            if ((world_position_candidate == 1) && (tile_value - tile_value_next == 1)) {
                return 3;
            }
            if ((world_position_next == world_position_previous) &&
                (tile_value_next == tile_value - 1)) {
                return 5;
            }
            if ((world_position_candidate == 1) && (tile_value_next - tile_value == 1)) {
                return 1;
            }
            if ((world_position_next == world_position_previous) &&
                (tile_value == tile_value_next - 1)) {
                return 7;
            }
        }
        geometry_result = 0xff;
    }
    return geometry_result;
}

/**
 * 按原游戏的七十二方向表返回单位向量。
 */
uint32_t direction_unit_vector(uint8_t direction, uint32_t *x_word_out, uint32_t *y_word_out)
{
    uint32_t tile_value;
    uint32_t geometry_result;
    uint32_t tile_value_next;
    uint32_t tile_value_previous;
    uint32_t tile_value_candidate;
    uint32_t tile_value_limit;
    uint32_t tile_value_part;
    uint32_t tile_value_saved;
    uint32_t tile_value_scaled;
    uint32_t tile_value_converted;
    uint32_t tile_value_remaining;
    uint32_t tile_value_2;
    uint32_t tile_value_3;
    uint32_t tile_value_4;
    uint32_t tile_value_5;
    uint32_t tile_value_6;
    uint32_t tile_value_7;
    uint32_t tile_value_8;
    uint32_t tile_value_9;
    uint32_t tile_value_10;
    uint32_t tile_value_11;
    uint32_t tile_value_12;
    uint32_t tile_value_13;
    uint32_t tile_value_14;
    uint32_t tile_value_15;
    uint32_t tile_value_16;
    uint32_t tile_value_17;
    uint32_t tile_value_18;
    uint32_t tile_value_19;
    uint32_t tile_value_20;
    uint32_t tile_value_21;
    uint32_t tile_value_22;
    uint32_t tile_value_23;
    uint32_t geometry_result_next;
    uint32_t geometry_term;
    uint32_t geometry_result_previous;
    uint32_t tile_value_24;

    *x_word_out = 0;
    *y_word_out = 0;
    geometry_result_next = k_world_geometry_data_27;
    tile_value_23 = k_world_geometry_data_26;
    tile_value_22 = k_world_geometry_data_25;
    tile_value_21 = k_world_geometry_data_24;
    tile_value_20 = k_world_geometry_data_23;
    tile_value_19 = k_world_geometry_data_22;
    tile_value_18 = k_world_geometry_data_21;
    tile_value_17 = k_world_geometry_data_20;
    tile_value_16 = k_world_geometry_data_19;
    tile_value_15 = k_world_geometry_data_18;
    tile_value_14 = k_world_geometry_data_17;
    tile_value_13 = k_world_geometry_data_16;
    tile_value_12 = k_world_geometry_data_15;
    tile_value_11 = k_world_geometry_data_14;
    tile_value_10 = k_world_geometry_data_13;
    tile_value_9 = k_world_geometry_data_12;
    tile_value_24 = k_world_geometry_data_11;
    geometry_result_previous = k_world_geometry_data_10;
    tile_value_8 = k_world_geometry_data_9;
    tile_value_7 = k_world_geometry_data_8;
    tile_value_6 = k_world_geometry_data_7;
    tile_value_5 = k_world_geometry_data_6;
    tile_value_4 = k_world_geometry_data_5;
    tile_value_3 = k_world_geometry_data_4;
    tile_value_2 = k_world_geometry_data_3;
    tile_value_remaining = k_world_geometry_data_2;
    tile_value_converted = k_world_geometry_data_remaining;
    tile_value_scaled = k_world_geometry_data_converted;
    tile_value_saved = k_world_geometry_data_scaled;
    tile_value_part = k_world_geometry_data_saved;
    tile_value_limit = k_world_geometry_data_part;
    tile_value_candidate = k_world_geometry_data_limit;
    tile_value_previous = k_world_geometry_data_candidate;
    tile_value_next = k_world_geometry_data_previous;
    geometry_result = k_world_geometry_data_next;
    tile_value = k_f32_half;
    geometry_term = 0;
    switch (direction) {
    case '\0':
        geometry_term = soft_f32_add(*x_word_out, k_world_geometry_data_next);
        *x_word_out = geometry_term;
        return geometry_term;
    case '\x01':
        geometry_term = k_world_geometry_data_previous;
        goto continue_geometry_7;
    case '\x02':
        geometry_term = k_world_geometry_data_limit;
        goto continue_geometry_6;
    case '\x03':
        geometry_term = k_world_geometry_data_saved;
        goto continue_geometry_5;
    case '\x04':
        geometry_term = k_world_geometry_data_converted;
        goto continue_geometry_4;
    case '\x05':
        geometry_term = k_world_geometry_data_2;
        goto continue_geometry_3;
    case '\x06':
        geometry_term = k_world_geometry_data_4;
        goto continue_geometry_2;
    case '\a':
        geometry_term = k_world_geometry_data_6;
        goto continue_geometry_remaining;
    case '\b':
        geometry_term = k_world_geometry_data_8;
        goto continue_geometry_converted;
    case '\t':
        *x_word_out = k_world_geometry_data_10;
        geometry_term = geometry_result_previous;
        break;
    case '\n':
        geometry_term = k_world_geometry_data_12;
        goto continue_geometry_scaled;
    case '\v':
        geometry_term = k_world_geometry_data_14;
        goto continue_geometry_saved;
    case '\f':
        geometry_term = k_f32_half;
        goto continue_geometry_part;
    case '\r':
        geometry_term = k_world_geometry_data_17;
        goto continue_geometry_limit;
    case '\x0e':
        geometry_term = k_world_geometry_data_19;
        goto continue_geometry_candidate;
    case '\x0f':
        geometry_term = k_world_geometry_data_21;
        goto continue_geometry_previous;
    case '\x10':
        geometry_term = k_world_geometry_data_23;
        goto continue_geometry_next;
    case '\x11':
        geometry_term = k_world_geometry_data_25;
        goto continue_geometry;
    case '\x12':
        geometry_result_previous = k_world_geometry_data_27;
        goto continue_geometry_16;
    case '\x13':
        geometry_term = k_world_geometry_data_candidate;
    continue_geometry:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_23;
        break;
    case '\x14':
        geometry_term = k_world_geometry_data_part;
    continue_geometry_next:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_21;
        break;
    case '\x15':
        geometry_term = k_world_geometry_data_scaled;
    continue_geometry_previous:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_19;
        break;
    case '\x16':
        geometry_term = k_world_geometry_data_remaining;
    continue_geometry_candidate:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_17;
        break;
    case '\x17':
        geometry_term = k_world_geometry_data_3;
    continue_geometry_limit:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_15;
        break;
    case '\x18':
        geometry_term = k_world_geometry_data_5;
    continue_geometry_part:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_13;
        break;
    case '\x19':
        geometry_term = k_world_geometry_data_7;
    continue_geometry_saved:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_12;
        break;
    case '\x1a':
        geometry_term = k_world_geometry_data_9;
    continue_geometry_scaled:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_10;
        break;
    case '\x1b':
        *x_word_out = k_world_geometry_data_11;
        geometry_result_previous = tile_value_24;
        goto continue_geometry_16;
    case '\x1c':
        geometry_term = k_world_geometry_data_13;
    continue_geometry_converted:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_8;
        break;
    case '\x1d':
        geometry_term = k_world_geometry_data_15;
    continue_geometry_remaining:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_6;
        break;
    case '\x1e':
        geometry_term = k_world_geometry_data_16;
    continue_geometry_2:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_4;
        break;
    case '\x1f':
        geometry_term = k_world_geometry_data_18;
    continue_geometry_3:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_2;
        break;
    case ' ':
        geometry_term = k_world_geometry_data_20;
    continue_geometry_4:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_converted;
        break;
    case '!':
        geometry_term = k_world_geometry_data_22;
    continue_geometry_5:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_saved;
        break;
    case '\"':
        geometry_term = k_world_geometry_data_24;
    continue_geometry_6:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_limit;
        break;
    case '#':
        geometry_term = k_world_geometry_data_26;
    continue_geometry_7:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_previous;
        break;
    case '$':
        *x_word_out = k_world_geometry_data_27;
        return geometry_result_next;
    case '%':
        geometry_term = k_world_geometry_data_26;
        goto continue_geometry_24;
    case '&':
        geometry_term = k_world_geometry_data_24;
        goto continue_geometry_23;
    case '\'':
        geometry_term = k_world_geometry_data_22;
        goto continue_geometry_22;
    case '(':
        geometry_term = k_world_geometry_data_20;
        goto continue_geometry_21;
    case ')':
        geometry_term = k_world_geometry_data_18;
        goto continue_geometry_20;
    case '*':
        geometry_term = k_world_geometry_data_16;
        goto continue_geometry_19;
    case '+':
        geometry_term = k_world_geometry_data_15;
        goto continue_geometry_18;
    case ',':
        geometry_term = k_world_geometry_data_13;
        goto continue_geometry_17;
    case '-':
        *x_word_out = k_world_geometry_data_11;
        geometry_term = tile_value_24;
        tile_value_24 = geometry_result_previous;
        break;
    case '.':
        geometry_term = k_world_geometry_data_9;
        goto continue_geometry_15;
    case '/':
        geometry_term = k_world_geometry_data_7;
        goto continue_geometry_14;
    case '0':
        geometry_term = k_world_geometry_data_5;
        goto continue_geometry_13;
    case '1':
        geometry_term = k_world_geometry_data_3;
        goto continue_geometry_12;
    case '2':
        geometry_term = k_world_geometry_data_remaining;
        goto continue_geometry_11;
    case '3':
        geometry_term = k_world_geometry_data_scaled;
        goto continue_geometry_10;
    case '4':
        geometry_term = k_world_geometry_data_part;
        goto continue_geometry_9;
    case '5':
        geometry_term = k_world_geometry_data_candidate;
        goto continue_geometry_8;
    case '6':
        *y_word_out = k_world_geometry_data_next;
        return geometry_result;
    case '7':
        geometry_term = k_world_geometry_data_25;
    continue_geometry_8:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_next;
        break;
    case '8':
        geometry_term = k_world_geometry_data_23;
    continue_geometry_9:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_candidate;
        break;
    case '9':
        geometry_term = k_world_geometry_data_21;
    continue_geometry_10:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_part;
        break;
    case ':':
        geometry_term = k_world_geometry_data_19;
    continue_geometry_11:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_scaled;
        break;
    case ';':
        geometry_term = k_world_geometry_data_17;
    continue_geometry_12:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_remaining;
        break;
    case '<':
        geometry_term = k_f32_half;
    continue_geometry_13:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_3;
        break;
    case '=':
        geometry_term = k_world_geometry_data_14;
    continue_geometry_14:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_5;
        break;
    case '>':
        geometry_term = k_world_geometry_data_12;
    continue_geometry_15:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_7;
        break;
    case '?':
        *x_word_out = k_world_geometry_data_10;
    continue_geometry_16:
        *y_word_out = geometry_result_previous;
        return geometry_result_previous;
    case '@':
        geometry_term = k_world_geometry_data_8;
    continue_geometry_17:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_9;
        break;
    case 'A':
        geometry_term = k_world_geometry_data_6;
    continue_geometry_18:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_11;
        break;
    case 'B':
        geometry_term = k_world_geometry_data_4;
    continue_geometry_19:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value;
        break;
    case 'C':
        geometry_term = k_world_geometry_data_2;
    continue_geometry_20:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_14;
        break;
    case 'D':
        geometry_term = k_world_geometry_data_converted;
    continue_geometry_21:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_16;
        break;
    case 'E':
        geometry_term = k_world_geometry_data_saved;
    continue_geometry_22:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_18;
        break;
    case 'F':
        geometry_term = k_world_geometry_data_limit;
    continue_geometry_23:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_20;
        break;
    case 'G':
        geometry_term = k_world_geometry_data_previous;
    continue_geometry_24:
        *x_word_out = geometry_term;
        tile_value_24 = tile_value_22;
        break;
    default:
        goto continue_geometry_25;
    }
    *y_word_out = tile_value_24;
continue_geometry_25:
    return geometry_term;
}

/**
 * 由两个世界坐标计算七十二方向编号。
 */
uint8_t direction_between_points(short source_x, short source_y, short target_x, short target_y)
{
    uint32_t value_word;
    int world_position;
    int world_position_next;
    uint64_t value_low;
    uint64_t exponent_low;

    world_position_next = (int)target_y - (int)source_y;
    world_position = (int)target_x - (int)source_x;
    value_word = integer_absolute(world_position_next);
    value_low = soft_i32_to_f64(value_word);
    value_word = integer_absolute(world_position);
    exponent_low = soft_i32_to_f64(value_word);
    value_low = math_pow_words((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                               (uint32_t)exponent_low, (uint32_t)(exponent_low >> 0x20));
    value_word = soft_f64_to_f32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
    value_low = soft_f32_to_f64(value_word);
    value_low = soft_f64_multiply((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                  k_world_geometry_data_30, k_world_geometry_data_31);
    value_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
    value_word = soft_i32_to_f32((int)(short)value_word);
    if ((world_position < 0) && (world_position_next < 1)) {
        value_word = soft_f32_subtract(k_world_geometry_data_28, value_word);
    }
    if (world_position < 1) {
        if (0 < world_position_next) {
            value_word = soft_f32_add(value_word, k_world_geometry_data_28);
        }
    } else if (-1 < world_position_next) {
        value_word = soft_f32_subtract(k_world_geometry_data_29, value_word);
    }
    value_word = soft_f32_to_u32(value_word);
    return (&k_world_geometry_data)[(value_word & 0xffff) / 5];
}

/**
 * 由两个世界坐标计算角度和象限。
 */
uint16_t angle_between_points(short source_x, short source_y, short target_x, short target_y)
{
    uint32_t value_word;
    int world_position;
    int world_position_next;
    uint64_t value_low;
    uint64_t exponent_low;

    world_position_next = (int)target_y - (int)source_y;
    world_position = (int)target_x - (int)source_x;
    value_word = integer_absolute(world_position_next);
    value_low = soft_i32_to_f64(value_word);
    value_word = integer_absolute(world_position);
    exponent_low = soft_i32_to_f64(value_word);
    value_low = math_pow_words((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                               (uint32_t)exponent_low, (uint32_t)(exponent_low >> 0x20));
    value_word = soft_f64_to_f32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
    value_low = soft_f32_to_f64(value_word);
    value_low = soft_f64_multiply((uint32_t)value_low, (uint32_t)(value_low >> 0x20),
                                  k_world_geometry_data_30, k_world_geometry_data_31);
    value_word = soft_f64_to_i32((uint32_t)value_low, (uint32_t)(value_low >> 0x20));
    value_word = soft_i32_to_f32((int)(short)value_word);
    if ((world_position < 0) && (world_position_next < 1)) {
        value_word = soft_f32_subtract(k_world_geometry_data_28, value_word);
    }
    if (world_position < 1) {
        if (0 < world_position_next) {
            value_word = soft_f32_add(value_word, k_world_geometry_data_28);
        }
    } else if (-1 < world_position_next) {
        value_word = soft_f32_subtract(k_world_geometry_data_29, value_word);
    }
    world_position = soft_f32_to_u32(value_word);
    return (uint16_t)world_position;
}

/**
 * 将八方向编号转换为交错瓦片坐标增量。
 */
uint32_t direction_to_tile_delta(uint8_t direction, uint16_t *column_delta_out,
                                 uint16_t *row_delta_out)
{
    uint32_t geometry_result;
    uint16_t world_position;

    *column_delta_out = 0;
    *row_delta_out = 0;
    geometry_result = 0;
    switch (direction) {
    case '\0':
        geometry_result = 4;
        goto continue_geometry;
    case '\x01':
        geometry_result = 0xfffffff8;
        *column_delta_out = 0xfff8;
        world_position = 4;
        goto continue_geometry_previous;
    case '\x02':
        geometry_result = 0xfffffff8;
        goto continue_geometry_next;
    case '\x03':
        geometry_result = 0xfffffff8;
        break;
    case '\x04':
        geometry_result = 0xfffffffc;
    continue_geometry:
        *row_delta_out = (uint16_t)geometry_result;
        return geometry_result;
    case '\x05':
        geometry_result = 8;
        break;
    case '\x06':
        geometry_result = 8;
    continue_geometry_next:
        *column_delta_out = (uint16_t)geometry_result;
        return geometry_result;
    case '\a':
        geometry_result = 8;
        *column_delta_out = 8;
        *row_delta_out = 4;
    default:
        return geometry_result;
    }
    world_position = 0xfffc;
    *column_delta_out = (uint16_t)geometry_result;
continue_geometry_previous:
    *row_delta_out = world_position;
    return geometry_result;
}

/**
 * 将朝向和移动模式转换为一个更新步的像素增量。
 */
uint32_t direction_to_pixel_step(uint8_t direction, uint16_t *delta_x_out, uint16_t *delta_y_out,
                                 char movement_mode)
{
    uint32_t geometry_result;
    uint16_t world_position;

    *delta_x_out = 0;
    *delta_y_out = 0;
    if (movement_mode == '\x01') {
        geometry_result = 0xfffffff8;
        if (direction != '\x02') {
            if (direction < 3 == 0) {
                if (direction != '\x04') {
                    if (direction != '\x06') {
                        return 6;
                    }
                continue_geometry:
                    geometry_result = 8;
                    goto continue_geometry_limit;
                }
                goto continue_geometry_candidate;
            }
            if (direction != '\0') {
                return (uint32_t)(direction < 3);
            }
        continue_geometry_next:
            geometry_result = 8;
        }
    continue_geometry_previous:
        *delta_x_out = (uint16_t)geometry_result;
        world_position = 4;
        goto continue_geometry_part;
    }
    if (movement_mode == '\x02') {
        if (direction == '\x02')
            goto continue_geometry_candidate;
        world_position = 4;
        if (direction < 3 != 0) {
            if (direction != '\0') {
                return (uint32_t)(direction < 3);
            }
            geometry_result = 0xfffffff8;
            goto continue_geometry_previous;
        }
        geometry_result = 8;
        if (direction == '\x04')
            goto continue_geometry_limit;
        if (direction != '\x06') {
            return 6;
        }
        geometry_result = 8;
    } else {
        if (movement_mode == '\x03') {
            geometry_result = 0xfffffff8;
            if (direction == '\x03')
                goto continue_geometry_previous;
            if (direction < 4 != 0) {
                if (direction != '\x01') {
                    return (uint32_t)(direction < 4);
                }
                goto continue_geometry_next;
            }
            if (direction != '\x05') {
                if (direction != '\a') {
                    return 7;
                }
                goto continue_geometry;
            }
        continue_geometry_candidate:
            geometry_result = 0xfffffff8;
        } else {
            if (movement_mode != '\x04') {
                return 4;
            }
            geometry_result = 8;
            if (direction != '\x03') {
                if (direction < 4 == 0) {
                    if (direction == '\x05') {
                        *delta_x_out = 8;
                        *delta_y_out = 4;
                        return 8;
                    }
                    if (direction != '\a') {
                        return 7;
                    }
                    *delta_x_out = 0xfff8;
                    *delta_y_out = 4;
                    return 0xfffffff8;
                }
                if (direction != '\x01') {
                    return (uint32_t)(direction < 4);
                }
                goto continue_geometry_candidate;
            }
        }
    continue_geometry_limit:
        world_position = 0xfffc;
    }
    *delta_x_out = (uint16_t)geometry_result;
continue_geometry_part:
    *delta_y_out = world_position;
    return geometry_result;
}

/**
 * 将角度转换成角色朝向或象限编号。
 */
uint32_t angle_to_facing(uint16_t angle, char mode)
{
    bool condition_met;
    int world_position;
    uint32_t geometry_result;

    world_position = (int)(short)angle;
    if (mode == '\x01') {
        if (world_position - 0x152U < 0x17) {
            return 6;
        }
        if (angle < 0x17) {
            return 6;
        }
        if (world_position - 0x17U < 0x2d) {
            return 5;
        }
        if (world_position - 0x44U < 0x2d) {
            return 4;
        }
        if (world_position - 0x71U < 0x2d) {
            return 3;
        }
        if (world_position - 0x9eU < 0x2d) {
            return 2;
        }
        if (world_position - 0xcbU < 0x2d) {
            return 1;
        }
        if (world_position - 0xf8U < 0x2d) {
            return 0;
        }
        condition_met = world_position - 0x125U < 0x2d;
        geometry_result = 7;
    } else {
        if ((world_position == 0) || (world_position == 0x168)) {
            return 1;
        }
        if (world_position - 1U < 0x59) {
            return 2;
        }
        if (world_position == 0x5a) {
            return 3;
        }
        if (world_position - 0x5bU < 0x59) {
            return 4;
        }
        if (world_position == 0xb4) {
            return 5;
        }
        if (world_position - 0xb5U < 0x59) {
            return 6;
        }
        if (world_position == 0x10e) {
            return 7;
        }
        condition_met = world_position - 0x10fU < 0x59;
        geometry_result = 8;
    }
    if (!condition_met) {
        geometry_result = 0xff;
    }
    return geometry_result;
}

/**
 * 按朝向为位移分量设置正负号。
 */
uint32_t direction_apply_signs(uint8_t direction, short delta_x, short delta_y, short *signed_x_out,
                               short *signed_y_out)
{
    uint32_t geometry_term;

    *signed_x_out = delta_x;
    *signed_y_out = delta_y;
    geometry_term = 0;
    if (direction < 7) {
        geometry_term = (uint32_t)direction * 4;
        switch (direction) {
        case '\x02':
        case '\x03':
            *signed_y_out = (short)-(int)delta_y;
            return -(int)delta_y;
        case '\x04':
            geometry_term = -(int)delta_x;
            *signed_x_out = (short)geometry_term;
            *signed_y_out = -delta_y;
            return geometry_term;
        case '\x05':
        case '\x06':
            geometry_term = -(int)delta_x;
            *signed_x_out = (short)geometry_term;
            return geometry_term;
        }
    }
    return geometry_term;
}

/**
 * 按目标所在象限判断移动是否已越过目标。
 */
uint32_t direction_target_reached(uint16_t *angle, short *current_x, short *current_y,
                                  short *target_x, short *target_y)
{
    uint16_t geometry_term;
    short geometry_term_next;
    short geometry_term_previous;

    geometry_term = *angle;
    if ((uint16_t)(geometry_term - 0x2d) < 0x5a) {
        geometry_term_next = *current_y;
        geometry_term_previous = *target_y;
    } else if ((uint16_t)(geometry_term - 0x87) < 0x5a) {
        geometry_term_next = *current_x;
        geometry_term_previous = *target_x;
    } else if ((uint16_t)(geometry_term - 0xe1) < 0x5a) {
        geometry_term_previous = *current_y;
        geometry_term_next = *target_y;
    } else {
        if ((0x2d < (uint16_t)(geometry_term - 0x13b)) && (0x2c < geometry_term)) {
            return 0;
        }
        geometry_term_previous = *current_x;
        geometry_term_next = *target_x;
    }
    return (uint32_t)(geometry_term_previous <= geometry_term_next);
}

/**
 * 判断两个世界坐标是否位于相邻等距瓦片。
 */
uint32_t map_positions_adjacent(short first_x, short first_y, short second_x, short second_y)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x_next[4];
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[6];
            uint16_t tile_y_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    int geometry_term;
    int geometry_term_next;

    map_world_to_tile(first_x, first_y, &locals.tile_x, &locals.tile_y);
    map_world_to_tile(second_x, second_y, &locals.tile_x_next, &locals.tile_y_next);
    geometry_term_next = (int)(short)locals.tile_x_next;
    geometry_term = (int)(short)locals.tile_x;
    if ((geometry_term_next == geometry_term) &&
        ((short)locals.tile_y_next + -2 == (int)(short)locals.tile_y)) {
        return 1;
    }
    if ((geometry_term_next + -1 == geometry_term) && (locals.tile_y_next == locals.tile_y)) {
        return 1;
    }
    if ((geometry_term_next + 1 == geometry_term) && (locals.tile_y_next == locals.tile_y)) {
        return 1;
    }
    if ((geometry_term_next == geometry_term) &&
        ((short)locals.tile_y_next + 2 == (int)(short)locals.tile_y)) {
        return 1;
    }
    geometry_term = (int)(short)locals.tile_x_next;
    if ((locals.tile_y_next & 1) == 0) {
        if (((geometry_term == (short)locals.tile_x) ||
             (geometry_term + 1 == (int)(short)locals.tile_x)) &&
            ((short)locals.tile_y_next + -1 == (int)(short)locals.tile_y)) {
            return 1;
        }
        if (((int)(short)locals.tile_x_next == (int)(short)locals.tile_x) &&
            ((short)locals.tile_y_next + 1 == (int)(short)locals.tile_y)) {
            return 1;
        }
        if ((short)locals.tile_x_next + 1 != (int)(short)locals.tile_x) {
            return 0;
        }
    } else {
        if (((geometry_term + -1 == (int)(short)locals.tile_x) ||
             (geometry_term == (short)locals.tile_x)) &&
            ((short)locals.tile_y_next + -1 == (int)(short)locals.tile_y)) {
            return 1;
        }
        if (((short)locals.tile_x_next + -1 == (int)(short)locals.tile_x) &&
            ((short)locals.tile_y_next + 1 == (int)(short)locals.tile_y)) {
            return 1;
        }
        if ((int)(short)locals.tile_x_next != (int)(short)locals.tile_x) {
            return 0;
        }
    }
    if ((short)locals.tile_y_next + 1 != (int)(short)locals.tile_y) {
        return 0;
    }
    return 1;
}
