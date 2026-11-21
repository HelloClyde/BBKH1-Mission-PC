/** @file images.c
 * resources/images：按职责组织的原生 C 实现。
 */
#include "game/resources/images.h"
#include "compat/data_layout.h"
#include "platform/runtime.h"
#include "game/resources/archive.h"

/**
 * 按资源帧描述绘制普通图片。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_frame_draw(uint32_t resource_id, uint16_t frame_width, uint16_t frame_height,
                          uint32_t frame_index, short destination_x, short destination_y,
                          uint32_t canvas, uint32_t draw_flags)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[104];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[28];
            char *saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[44];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_encoded_data[24];
            uint32_t encoded_data;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[16];
            uint32_t byte_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[32];
            uint8_t *image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t pixel_descriptor[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_width[36];
            uint32_t width;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[2];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_height[40];
            uint32_t height;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count_next[20];
            uint32_t byte_count_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), encoded_data) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), pixel_descriptor) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), width) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), height) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count_next) == 20, "local record offset");
    uint32_t encoded_data;
    uint32_t image_term;
    int image_term_next;
    uint32_t destination_x_next;
    uint32_t resource_id_next;
    uint32_t destination_y_next;
    int image_term_previous;

    destination_x_next = (uint32_t)destination_x;
    resource_id_next = resource_id & 0xffff;
    destination_y_next = (uint32_t)destination_y;
    if (display_left(&g_sdl_runtime) - 1 < (int)(destination_x_next + frame_width + -1)) {
        if (display_left(&g_sdl_runtime) + display_logical_width(&g_sdl_runtime) - 1 < (int)destination_x_next) {
            return 0;
        }
        if ((int)(destination_y_next + frame_height + -1) < display_top(&g_sdl_runtime)) {
            return 0;
        }
        if (display_top(&g_sdl_runtime) + display_logical_height(&g_sdl_runtime) - 1 < (int)destination_y_next) {
            return 0;
        }
        if (frame_width == 0) {
            return 0;
        }
        if (frame_height == 0) {
            return 0;
        }
        locals.saved_byte = &g_image_is_decoded + resource_id_next;
        locals.saved_value = resource_id_next << 1;
        if (*locals.saved_byte == '\0') {
            locals.encoded_data = resource_load(resource_id_next, (int *)&locals.byte_count);
            if (locals.encoded_data == 0) {
                return 0;
            }
            locals.saved_value = resource_id_next * 2;
            encoded_data =
                (*h1_gui->image_decode)((uint32_t)(&g_decoded_images + resource_id_next * 0xc),
                                        locals.encoded_data, draw_flags, locals.byte_count);
            if (encoded_data == 0) {
                return 0;
            }
            (*h1_gui->heap_release)(locals.encoded_data);
            (&g_resource_buffers)[resource_id_next] = 0;
            *locals.saved_byte = '\x01';
        }
        locals.image_descriptor = &g_decoded_images + (locals.saved_value + resource_id_next) * 4;
        (*h1_gui->image_pixels_query)((uint32_t)locals.pixel_descriptor,
                                      (uint32_t)locals.image_descriptor);
        locals.width = (uint32_t)(short)frame_width;
        image_term_previous = (int)locals.saved_value_next / (int)(uint32_t)frame_width;
        locals.height = (uint32_t)(short)frame_height;
        if (frame_width == 0) {
            trap(7);
        }
        if (display_left(&g_sdl_runtime) - 1 < (int)(destination_x_next + locals.width + -1)) {
            if ((int)(destination_y_next + locals.height + -1) < display_top(&g_sdl_runtime)) {
                return 0;
            }
            if (*locals.saved_byte == '\0') {
                encoded_data = resource_load(resource_id_next, (int *)&locals.byte_count_next);
                if (encoded_data == 0) {
                    return 0;
                }
                image_term =
                    (*h1_gui->image_decode)((uint32_t)locals.image_descriptor, encoded_data,
                                            draw_flags, locals.byte_count_next);
                if (image_term == 0) {
                    return 0;
                }
                (*h1_gui->heap_release)(encoded_data);
                *locals.saved_byte = '\x01';
                (&g_resource_buffers)[resource_id_next] = 0;
            }
            image_term_next = (locals.saved_value + resource_id_next) * 4;
            (*h1_gui->image_blit)(
                destination_x_next, destination_y_next, locals.width, locals.height,
                (int)(short)((short)((int)(frame_index & 0xffff) % image_term_previous) *
                             frame_width),
                (int)(short)((short)((int)(frame_index & 0xffff) / image_term_previous) *
                             frame_height),
                *(uint32_t *)(&g_decoded_images + image_term_next),
                *(uint32_t *)(&g_decoded_image_flags + image_term_next),
                *(uint32_t *)(&g_decoded_image_auxiliary + image_term_next), canvas, draw_flags);
            return 1;
        }
    }
    return 0;
}

/**
 * 按资源帧描述绘制透明图片。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_frame_draw_blended(uint32_t resource_id, uint16_t frame_width, uint16_t frame_height,
                                  uint32_t frame_index, short destination_x, short destination_y,
                                  uint32_t canvas, uint32_t draw_flags, uint32_t opacity)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[104];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[28];
            char *saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[44];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_encoded_data[24];
            uint32_t encoded_data;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[16];
            uint32_t byte_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[32];
            uint8_t *image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t pixel_descriptor[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_width[36];
            uint32_t width;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[2];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_height[40];
            uint32_t height;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count_next[20];
            uint32_t byte_count_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), encoded_data) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), pixel_descriptor) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), width) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), height) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count_next) == 20, "local record offset");
    uint32_t encoded_data;
    uint32_t image_term;
    int image_term_next;
    uint32_t destination_x_next;
    uint32_t resource_id_next;
    uint32_t destination_y_next;
    int image_term_previous;

    destination_x_next = (uint32_t)destination_x;
    resource_id_next = resource_id & 0xffff;
    destination_y_next = (uint32_t)destination_y;
    if (display_left(&g_sdl_runtime) - 1 < (int)(destination_x_next + frame_width + -1)) {
        if (display_left(&g_sdl_runtime) + display_logical_width(&g_sdl_runtime) - 1 < (int)destination_x_next) {
            return 0;
        }
        if ((int)(destination_y_next + frame_height + -1) < display_top(&g_sdl_runtime)) {
            return 0;
        }
        if (display_top(&g_sdl_runtime) + display_logical_height(&g_sdl_runtime) - 1 < (int)destination_y_next) {
            return 0;
        }
        if (frame_width == 0) {
            return 0;
        }
        if (frame_height == 0) {
            return 0;
        }
        locals.saved_byte = &g_image_is_decoded + resource_id_next;
        locals.saved_value = resource_id_next << 1;
        if (*locals.saved_byte == '\0') {
            locals.encoded_data = resource_load(resource_id_next, (int *)&locals.byte_count);
            if (locals.encoded_data == 0) {
                return 0;
            }
            locals.saved_value = resource_id_next * 2;
            encoded_data =
                (*h1_gui->image_decode)((uint32_t)(&g_decoded_images + resource_id_next * 0xc),
                                        locals.encoded_data, draw_flags, locals.byte_count);
            if (encoded_data == 0) {
                return 0;
            }
            (*h1_gui->heap_release)(locals.encoded_data);
            (&g_resource_buffers)[resource_id_next] = 0;
            *locals.saved_byte = '\x01';
        }
        locals.image_descriptor = &g_decoded_images + (locals.saved_value + resource_id_next) * 4;
        (*h1_gui->image_pixels_query)((uint32_t)locals.pixel_descriptor,
                                      (uint32_t)locals.image_descriptor);
        locals.width = (uint32_t)(short)frame_width;
        image_term_previous = (int)locals.saved_value_next / (int)(uint32_t)frame_width;
        locals.height = (uint32_t)(short)frame_height;
        if (frame_width == 0) {
            trap(7);
        }
        if (display_left(&g_sdl_runtime) - 1 < (int)(destination_x_next + locals.width + -1)) {
            if ((int)(destination_y_next + locals.height + -1) < display_top(&g_sdl_runtime)) {
                return 0;
            }
            if (*locals.saved_byte == '\0') {
                encoded_data = resource_load(resource_id_next, (int *)&locals.byte_count_next);
                if (encoded_data == 0) {
                    return 0;
                }
                image_term =
                    (*h1_gui->image_decode)((uint32_t)locals.image_descriptor, encoded_data,
                                            draw_flags, locals.byte_count_next);
                if (image_term == 0) {
                    return 0;
                }
                (*h1_gui->heap_release)(encoded_data);
                *locals.saved_byte = '\x01';
                (&g_resource_buffers)[resource_id_next] = 0;
            }
            image_term_next = (locals.saved_value + resource_id_next) * 4;
            (*h1_gui->image_blit_alpha)(
                destination_x_next, destination_y_next, locals.width, locals.height,
                (int)(short)((short)((int)(frame_index & 0xffff) % image_term_previous) *
                             frame_width),
                (int)(short)((short)((int)(frame_index & 0xffff) / image_term_previous) *
                             frame_height),
                *(uint32_t *)(&g_decoded_images + image_term_next),
                *(uint32_t *)(&g_decoded_image_flags + image_term_next),
                *(uint32_t *)(&g_decoded_image_auxiliary + image_term_next), canvas, draw_flags,
                opacity);
            return 1;
        }
    }
    return 0;
}

/**
 * 解码图像尺寸，计算按指定帧宽和帧高划分后的帧数。
 * @param resource_id 资源索引中的编号。
 */
uint32_t image_count_grid_frames(uint32_t resource_id, uint32_t frame_width, uint32_t frame_height,
                                 uint32_t decode_flags)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[16];
            uint32_t byte_count[2];
        };
        struct __attribute__((packed)) {
            uint8_t pixel_descriptor[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[2];
            short saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[4];
            short saved_value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), pixel_descriptor) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 4, "local record offset");
    uint32_t encoded_data;
    uint32_t image_term;
    uint32_t resource_id_next;
    uint32_t masked_value;

    masked_value = frame_width & 0xffff;
    resource_id_next = resource_id & 0xffff;
    if (masked_value == 0) {
        return 0;
    }
    if ((frame_height & 0xffff) == 0) {
        return 0;
    }
    if ((&g_image_is_decoded)[resource_id_next] == '\0') {
        encoded_data = resource_load(resource_id_next, (int *)locals.byte_count);
        if (encoded_data == 0) {
            return 0;
        }
        image_term = (*h1_gui->image_decode)((uint32_t)(&g_decoded_images + resource_id_next * 0xc),
                                             encoded_data, decode_flags, locals.byte_count[0]);
        if (image_term == 0) {
            return 0;
        }
        (*h1_gui->heap_release)(encoded_data);
        (&g_image_is_decoded)[resource_id_next] = '\x01';
        (&g_resource_buffers)[resource_id_next] = 0;
    }
    (*h1_gui->image_pixels_query)((uint32_t)locals.pixel_descriptor,
                                  (uint32_t)(&g_decoded_images + resource_id_next * 0xc));
    if (masked_value == 0) {
        trap(7);
    }
    return ((int)locals.saved_value / (int)masked_value) *
               ((int)locals.saved_value_next / (int)(frame_height & 0xffff)) &
           0xffff;
}

/**
 * 释放已解码图片画布和相关描述缓存。
 */
uint32_t image_release_decoded_frames(void)
{
    uint32_t image_index;
    char *image_value;

    image_index = 0;
    do {
        image_value = &g_image_is_decoded + image_index;
        if (*image_value == '\x01') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + image_index * 0xc));
        }
        image_index = image_index + 1 & 0xffff;
        *image_value = '\0';
    } while (image_index < 0x3a99);
    return 0;
}

/**
 * 加载图片资源并绘制指定源矩形。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_draw(uint32_t resource_id, short destination_x, short destination_y, short width,
                    short height, short source_x, short source_y, uint32_t canvas,
                    uint32_t draw_flags)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[4];
            char *saved_byte;
        };
        struct __attribute__((packed)) {
            uint32_t byte_count;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 0, "local record offset");
    int image_term;
    uint32_t encoded_data;
    uint32_t image_term_next;
    uint32_t resource_id_next;
    uint32_t destination_x_next;
    uint32_t destination_y_next;

    destination_x_next = (uint32_t)destination_x;
    resource_id_next = resource_id & 0xffff;
    destination_y_next = (uint32_t)destination_y;
    if (display_left(&g_sdl_runtime) - 1 < (int)(destination_x_next + (int)width + -1)) {
        if (display_left(&g_sdl_runtime) + display_logical_width(&g_sdl_runtime) - 1 < (int)destination_x_next) {
            return 0;
        }
        if ((int)(destination_y_next + (int)height + -1) < display_top(&g_sdl_runtime)) {
            return 0;
        }
        if ((int)destination_y_next < display_top(&g_sdl_runtime) + display_logical_height(&g_sdl_runtime)) {
            locals.saved_byte = &g_image_is_decoded + resource_id_next;
            if (*locals.saved_byte == '\0') {
                encoded_data = resource_load(resource_id_next, (int *)&locals.byte_count);
                if (encoded_data == 0) {
                    return 0;
                }
                image_term_next =
                    (*h1_gui->image_decode)((uint32_t)(&g_decoded_images + resource_id_next * 0xc),
                                            encoded_data, draw_flags, locals.byte_count);
                if (image_term_next == 0) {
                    return 0;
                }
                (*h1_gui->heap_release)(encoded_data);
                *locals.saved_byte = '\x01';
                (&g_resource_buffers)[resource_id_next] = 0;
            }
            image_term = resource_id_next * 0xc;
            (*h1_gui->image_blit)(
                destination_x_next, destination_y_next, (int)width, (int)height, (int)source_x,
                (int)source_y, *(uint32_t *)(&g_decoded_images + image_term),
                *(uint32_t *)(&g_decoded_image_flags + image_term),
                *(uint32_t *)(&g_decoded_image_auxiliary + image_term), canvas, draw_flags);
            return 1;
        }
    }
    return 0;
}

/**
 * 加载图片资源并按原透明绘制规则合成。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t image_draw_blended(uint32_t resource_id, short destination_x, short destination_y,
                            short width, short height, short source_x, short source_y,
                            uint32_t canvas, uint32_t draw_flags, uint32_t opacity)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[4];
            char *saved_byte;
        };
        struct __attribute__((packed)) {
            uint32_t byte_count;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 0, "local record offset");
    int image_term;
    uint32_t encoded_data;
    uint32_t image_term_next;
    uint32_t resource_id_next;
    uint32_t destination_x_next;
    uint32_t destination_y_next;

    destination_x_next = (uint32_t)destination_x;
    resource_id_next = resource_id & 0xffff;
    destination_y_next = (uint32_t)destination_y;
    if (display_left(&g_sdl_runtime) - 1 < (int)(destination_x_next + (int)width + -1)) {
        if (display_left(&g_sdl_runtime) + display_logical_width(&g_sdl_runtime) - 1 < (int)destination_x_next) {
            return 0;
        }
        if ((int)(destination_y_next + (int)height + -1) < display_top(&g_sdl_runtime)) {
            return 0;
        }
        if ((int)destination_y_next < display_top(&g_sdl_runtime) + display_logical_height(&g_sdl_runtime)) {
            locals.saved_byte = &g_image_is_decoded + resource_id_next;
            if (*locals.saved_byte == '\0') {
                encoded_data = resource_load(resource_id_next, (int *)&locals.byte_count);
                if (encoded_data == 0) {
                    return 0;
                }
                image_term_next =
                    (*h1_gui->image_decode)((uint32_t)(&g_decoded_images + resource_id_next * 0xc),
                                            encoded_data, draw_flags, locals.byte_count);
                if (image_term_next == 0) {
                    return 0;
                }
                (*h1_gui->heap_release)(encoded_data);
                *locals.saved_byte = '\x01';
                (&g_resource_buffers)[resource_id_next] = 0;
            }
            image_term = resource_id_next * 0xc;
            (*h1_gui->image_blit_alpha)(destination_x_next, destination_y_next, (int)width,
                                        (int)height, (int)source_x, (int)source_y,
                                        *(uint32_t *)(&g_decoded_images + image_term),
                                        *(uint32_t *)(&g_decoded_image_flags + image_term),
                                        *(uint32_t *)(&g_decoded_image_auxiliary + image_term),
                                        canvas, draw_flags, opacity);
            return 1;
        }
    }
    return 0;
}
