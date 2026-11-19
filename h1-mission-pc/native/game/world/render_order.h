#ifndef MISSION_WORLD_RENDER_ORDER_H
#define MISSION_WORLD_RENDER_ORDER_H
#include "compat/scalar_types.h"

/**
 * 移除绘制对象及其前后遮挡关系。
 */
uint32_t render_order_remove_object(short object_index);

/**
 * 根据遮挡依赖选择可绘制对象并输出图片。
 */
uint32_t render_order_draw_objects(short viewport_x, short viewport_y);

/**
 * 分配对象、排序和依赖节点的工作区。
 */
uint32_t render_order_initialize(short object_capacity, short edge_capacity);

/**
 * 释放绘制对象和遮挡关系工作区。
 */
uint32_t render_order_shutdown(void);

/**
 * 创建绘制对象并计算其排序和遮挡关系。
 */
int render_order_add_object(uint8_t object_kind, uint16_t column, uint16_t row,
                            uint32_t sprite_descriptor, uint32_t object_data);

#endif
