#ifndef MISSION_UI_DIGITS_H
#define MISSION_UI_DIGITS_H
#include <stdint.h>

/** 用独立矢量轮廓生成资源 17 的 20 个字格，尺寸由实际画布决定。
 * 上半部白字黑底，下半部金字棕底；每格仍对应原来的 8×12 逻辑区域。
 */
void ui_digits_render(uint32_t *pixels, unsigned width, unsigned height);
#endif
