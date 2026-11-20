#ifndef MISSION_UI_CHARACTER_NUMBERS_H
#define MISSION_UI_CHARACTER_NUMBERS_H
#include <stdint.h>

/** 按原双字节坐标将等级数值绘入属性窗口右侧字段。 */
void character_draw_level_number(uint32_t actor_address, uint16_t digit_resource, uint32_t canvas);
#endif
