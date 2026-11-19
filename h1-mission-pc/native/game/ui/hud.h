#ifndef MISSION_UI_HUD_H
#define MISSION_UI_HUD_H
#include "compat/scalar_types.h"

/**
 * 使用数字资源绘制状态栏数值。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param canvas 目标画布编号。
 */
uint32_t hud_draw_number(short x, short y, uint32_t value, uint16_t digit_resource,
                         uint8_t digit_width, uint32_t reserved, uint8_t digit_count,
                         uint8_t digit_height, char fixed_width, uint32_t canvas);

/**
 * 按 GBK 字节序列计算末尾字符占用的一或两个字节。
 */
uint32_t text_last_character_width(char *text);

/**
 * 按原角点判断规则检测两个矩形的覆盖关系。
 */
uint32_t rectangles_have_corner_overlap(uint16_t *first_rectangle, uint16_t *second_rectangle);

/**
 * 扣除死亡损失并更新玩家显示状态。
 */
uint32_t hud_apply_player_death(short actor_id);

/**
 * 绘制地名提示的背景和文字。
 * @param canvas 目标画布编号。
 */
uint32_t hud_draw_location_label(int left, int top, int width, int height, uint32_t text,
                                 uint32_t canvas);

#endif
