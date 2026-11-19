#ifndef MISSION_WORLD_RENDERING_H
#define MISSION_WORLD_RENDERING_H
#include "compat/scalar_types.h"

/**
 * 遍历视口中的瓦片并提交绘制。
 */
uint32_t map_draw_viewport_tiles(short viewport_x, short viewport_y);

/**
 * 将场景像素坐标转换为交错等距瓦片坐标。
 */
uint32_t map_world_to_tile(short world_x, short world_y, uint16_t *tile_x_out,
                           uint16_t *tile_y_out);

/**
 * 将交错等距瓦片坐标转换为世界像素坐标。
 */
uint32_t map_tile_to_world(int column, short row, short *world_x_out, short *world_y_out);

/**
 * 按绘制顺序合成地图、实体、名称和状态条，并提交画布。
 */
uint32_t world_render_frame(void);

/**
 * 解析组合图片帧中的子图片，裁剪后绘制到目标画布。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t world_draw_sprite_group(uint16_t resource_id, short x, short y, uint16_t frame_index,
                                 uint32_t canvas);

#endif
