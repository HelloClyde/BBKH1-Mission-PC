#ifndef MISSION_FONTS_H
#define MISSION_FONTS_H
#include <stdint.h>
struct SdlGameRuntime;

/** 在原字格内按实际画布分辨率绘制抗锯齿字形；缺少字形时交由原字库回退。 */
int sdl_font_draw_glyph(struct SdlGameRuntime *runtime, int x, int y, unsigned lead,
                        unsigned trail, int transparent);
/** 释放宿主字体、GBK 映射和有界字形缓存。 */
void sdl_fonts_shutdown(struct SdlGameRuntime *runtime);
#endif
