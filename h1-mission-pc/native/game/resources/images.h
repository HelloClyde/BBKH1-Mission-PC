#ifndef MISSION_RESOURCES_IMAGES_H
#define MISSION_RESOURCES_IMAGES_H
#include "compat/scalar_types.h"

/**
 * 按资源帧描述绘制普通图片。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_frame_draw(uint32_t resource_id, uint16_t frame_width, uint16_t frame_height,
                          uint32_t frame_index, short destination_x, short destination_y,
                          uint32_t canvas, uint32_t draw_flags);

/**
 * 按资源帧描述绘制透明图片。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_frame_draw_blended(uint32_t resource_id, uint16_t frame_width, uint16_t frame_height,
                                  uint32_t frame_index, short destination_x, short destination_y,
                                  uint32_t canvas, uint32_t draw_flags, uint32_t opacity);

/**
 * 解码图像尺寸，计算按指定帧宽和帧高划分后的帧数。
 * @param resource_id 资源索引中的编号。
 */
uint32_t image_count_grid_frames(uint32_t resource_id, uint32_t frame_width, uint32_t frame_height,
                                 uint32_t decode_flags);

/**
 * 释放已解码图片画布和相关描述缓存。
 */
uint32_t image_release_decoded_frames(void);

/**
 * 加载图片资源并绘制指定源矩形。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_draw(uint32_t resource_id, short destination_x, short destination_y, short width,
                    short height, short source_x, short source_y, uint32_t canvas,
                    uint32_t draw_flags);

/**
 * 加载图片资源并按原透明绘制规则合成。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_draw_blended(uint32_t resource_id, short destination_x, short destination_y,
                            short width, short height, short source_x, short source_y,
                            uint32_t canvas, uint32_t draw_flags, uint32_t opacity);

#endif
