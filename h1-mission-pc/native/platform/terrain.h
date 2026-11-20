#ifndef MISSION_TERRAIN_H
#define MISSION_TERRAIN_H
#include <stdint.h>
struct SdlGameRuntime;

/** 按真实世界坐标合成连续地表；缺少材料或不支持的图集返回 0，沿用原绘制路径。 */
int sdl_terrain_draw(struct SdlGameRuntime *runtime, uint32_t resource_id, int camera_x,
                     int camera_y, unsigned columns, unsigned rows, const uint32_t *cells,
                     unsigned canvas);
/** 释放地表图集、材料及有界分块缓存。 */
void sdl_terrain_shutdown(struct SdlGameRuntime *runtime);
#endif
