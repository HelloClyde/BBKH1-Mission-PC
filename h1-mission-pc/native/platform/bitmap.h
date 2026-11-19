#ifndef MISSION_BITMAP_H
#define MISSION_BITMAP_H
#include <stdint.h>
struct SdlGameRuntime;
/** 按原逻辑区域裁剪图集，在实际分辨率画布上采样原图或独立尺寸纹理。 */
void sdl_draw_bitmap(struct SdlGameRuntime *runtime, int x, int y, int width, int height,
                     int source_x, int source_y, uint32_t image_address, int transparent,
                     unsigned opacity_percent);
#endif
