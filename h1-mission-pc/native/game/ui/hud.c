/** @file hud.c
 * ui/hud：按职责组织的原生 C 实现。
 */
#include "game/ui/hud.h"
#include "compat/data_layout.h"
#include "game/character/progression.h"
#include "game/resources/images.h"
#include "runtime/strings.h"

/**
 * 使用数字资源绘制状态栏数值。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param canvas 目标画布编号。
 */
uint32_t hud_draw_number(short x, short y, uint32_t value, uint16_t digit_resource,
                         uint8_t digit_width, uint32_t reserved, uint8_t digit_count,
                         uint8_t digit_height, char fixed_width, uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[16];
            int destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t record_buffer[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short height;
    uint32_t text_length;
    int hud_term;
    int hud_term_next;
    int layout_position;

    locals.destination_x = (int)x;
    bytes_fill(locals.record_buffer, '\0', 10);
    (*h1_gui->integer_format)(value, (uint32_t)locals.record_buffer, 10);
    text_length = string_length((char *)locals.record_buffer);
    if (fixed_width != '\0') {
        text_length = (uint32_t)digit_count;
    }
    text_length = text_length << 0x18;
    layout_position = (int)text_length >> 0x18;
    hud_term_next = 1;
    if (0 < layout_position) {
        hud_term = (uint32_t)digit_height * 8;
        do {
            height = *(short *)(&k_ui_character_data_21 + hud_term);
            image_draw((uint32_t)digit_resource,
                       (short)locals.destination_x +
                           ((uint16_t)digit_count - (short)hud_term_next) * (uint16_t)digit_width,
                       y, *(short *)(&k_ui_character_data_20 + hud_term), height, 0,
                       (short)((((int)value % 10) * (int)height +
                                (uint32_t)digit_height * (int)height * 10) *
                                   0x10000 >>
                               0x10),
                       canvas, 0);
            hud_term_next = (hud_term_next + 1) * 0x1000000 >> 0x18;
            text_length = 0x66660000;
            value = (int)value / 10;
        } while (hud_term_next <= layout_position);
    }
    return text_length;
}

/**
 * 按 GBK 字节序列计算末尾字符占用的一或两个字节。
 */
uint32_t text_last_character_width(char *text)
{
    int text_length;
    char *draw_value;
    int hud_index;
    uint32_t hud_result;

    text_length = string_length(text);
    hud_index = 0;
    hud_result = 0;
    draw_value = text;
    if (0 < text_length) {
        do {
            hud_result = 1;
            if (*draw_value < '\0') {
                hud_result = 2;
                hud_index = hud_index + 2;
            } else {
                hud_index = hud_index + 1;
            }
            draw_value = text + hud_index;
        } while (hud_index < text_length);
    }
    return hud_result;
}

/**
 * 按原角点判断规则检测两个矩形的覆盖关系。
 */
uint32_t rectangles_have_corner_overlap(uint16_t *first_rectangle, uint16_t *second_rectangle)
{
    uint16_t hud_term;
    uint32_t shifted_value;

    hud_term = *first_rectangle;
    if (((((short)*second_rectangle <= (short)*first_rectangle) ||
          ((short)first_rectangle[2] <= (short)*second_rectangle)) ||
         ((short)second_rectangle[1] <= (short)first_rectangle[1])) ||
        (shifted_value = 1, (short)first_rectangle[3] <= (short)second_rectangle[1])) {
        if ((((((short)second_rectangle[2] <= (short)hud_term) ||
               ((short)first_rectangle[2] <= (short)second_rectangle[2])) ||
              (((short)second_rectangle[1] <= (short)first_rectangle[1] ||
                (shifted_value = 1, (short)first_rectangle[3] <= (short)second_rectangle[1])))) &&
             ((((int)((uint32_t)*second_rectangle << 0x10) <= (int)((uint32_t)hud_term << 0x10) ||
                ((int)(short)first_rectangle[2] <= (int)((uint32_t)*second_rectangle << 0x10) >>
                 0x10)) ||
               (((short)second_rectangle[3] <= (short)first_rectangle[1] ||
                 (shifted_value = 1,
                  (short)first_rectangle[3] <= (short)second_rectangle[3])))))) &&
            (((int)((uint32_t)second_rectangle[2] << 0x10) <= (int)((uint32_t)hud_term << 0x10) ||
              (((shifted_value = 0, (int)((uint32_t)second_rectangle[2] << 0x10) >> 0x10 <
                                            (int)(short)first_rectangle[2] &&
                                        ((short)first_rectangle[1] < (short)second_rectangle[3])) &&
                (shifted_value = 1, (short)first_rectangle[3] <= (short)second_rectangle[3])))))) {
            shifted_value = 0;
        }
    }
    return shifted_value;
}

/**
 * 扣除死亡损失并更新玩家显示状态。
 */
uint32_t hud_apply_player_death(short actor_id)
{
    uint32_t shifted_value;
    uint32_t hud_index;

    hud_index = 0;
    shifted_value = 0;
    do {
        if (*(short *)((int)&g_ui_quests_state_candidate + shifted_value) == actor_id) {
            if ((&g_ui_quests_state_part)[shifted_value] == '\x03') {
                return 3;
            }
            (&g_ui_quests_state_limit)[shifted_value] = 1;
            actor_adjust_experience(-0x7c3399e0, (&g_ui_quests_state_part)[shifted_value]);
        }
        hud_index = hud_index + 1 & 0xff;
        shifted_value = hud_index << 4;
    } while (hud_index < 0x28);
    return shifted_value;
}

/**
 * 绘制地名提示的背景和文字。
 * @param canvas 目标画布编号。
 */
uint32_t hud_draw_location_label(int left, int top, int width, int height, uint32_t text,
                                 uint32_t canvas)
{
    uint32_t hud_term;
    int hud_term_next;
    int hud_term_previous;

    /* 背景宽度按 GBK 每字节 6 像素计算，不能继承 NPC／菜单的较大字号。 */
    (*h1_gui->font_select)(0, canvas);
    int label_width = string_length((char *)text) * 6 + 16;
    /* 按本次实际地名重算宽度，保留原提示中心，避免沿用读档中的旧尺寸。 */
    left += (width - label_width) / 2;
    width = label_width;
    hud_term_next = left * 0x10000 >> 0x10;
    image_draw_blended(
        (uint32_t)g_ui_dialogs_state, (short)((uint32_t)(left * 0x10000 + -0x10000) >> 0x10),
        (short)((uint32_t)(top * 0x10000 + -0x10000) >> 0x10),
        (short)((uint32_t)(width * 0x10000 + 0x20000) >> 0x10),
        (short)((uint32_t)(height * 0x10000 + 0x20000) >> 0x10), 0, 0, canvas, 0, 0x28);
    hud_term_previous = top * 0x10000 >> 0x10;
    (*h1_gui->rectangle_fill)((hud_term_next + 2) * 0x10000 >> 0x10,
                              (hud_term_previous + 2) * 0x10000 >> 0x10,
                              (hud_term_next + (width * 0x10000 >> 0x10) + -3) * 0x10000 >> 0x10,
                              (hud_term_previous + 0x1d) * 0x10000 >> 0x10, 0, canvas);
    hud_term = (*h1_gui->text_draw)((hud_term_next + 8) * 0x10000 >> 0x10,
                                    (hud_term_previous + 10) * 0x10000 >> 0x10, text, canvas);
    return hud_term;
}
