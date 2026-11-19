#ifndef MISSION_WORLD_GEOMETRY_H
#define MISSION_WORLD_GEOMETRY_H
#include "compat/scalar_types.h"

/**
 * 根据两个世界坐标的差值返回八方向编号。
 */
uint32_t direction_between_world_points(short source_x, short source_y, short target_x,
                                        short target_y);

/**
 * 根据交错瓦片邻接关系返回八方向编号。
 */
uint32_t direction_between_tiles(short source_column, short source_row, short target_column,
                                 short target_row);

/**
 * 按原游戏的七十二方向表返回单位向量。
 */
uint32_t direction_unit_vector(uint8_t direction, uint32_t *x_word_out, uint32_t *y_word_out);

/**
 * 由两个世界坐标计算七十二方向编号。
 */
uint8_t direction_between_points(short source_x, short source_y, short target_x, short target_y);

/**
 * 由两个世界坐标计算角度和象限。
 */
uint16_t angle_between_points(short source_x, short source_y, short target_x, short target_y);

/**
 * 将八方向编号转换为交错瓦片坐标增量。
 */
uint32_t direction_to_tile_delta(uint8_t direction, uint16_t *column_delta_out,
                                 uint16_t *row_delta_out);

/**
 * 将朝向和移动模式转换为一个更新步的像素增量。
 */
uint32_t direction_to_pixel_step(uint8_t direction, uint16_t *delta_x_out, uint16_t *delta_y_out,
                                 char movement_mode);

/**
 * 将角度转换成角色朝向或象限编号。
 */
uint32_t angle_to_facing(uint16_t angle, char mode);

/**
 * 按朝向为位移分量设置正负号。
 */
uint32_t direction_apply_signs(uint8_t direction, short delta_x, short delta_y, short *signed_x_out,
                               short *signed_y_out);

/**
 * 按目标所在象限判断移动是否已越过目标。
 */
uint32_t direction_target_reached(uint16_t *angle, short *current_x, short *current_y,
                                  short *target_x, short *target_y);

/**
 * 判断两个世界坐标是否位于相邻等距瓦片。
 */
uint32_t map_positions_adjacent(short first_x, short first_y, short second_x, short second_y);

#endif
