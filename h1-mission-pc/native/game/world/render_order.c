/** @file render_order.c
 * world/render_order：按职责组织的原生 C 实现。
 */
#include "game/world/render_order.h"
#include "compat/data_layout.h"
#include "platform/map_view.h"
#include "game/audio/playback.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/world/rendering.h"
#include "platform/actor_animation.h"
#include <stdio.h>

static uint32_t render_order_add_dependency(short back_object, short front_object);
static uint32_t render_order_remove_dependency(short object_index, int edge_index);
static uint32_t render_order_insert_sorted(short object_index);
static uint32_t render_order_remove_sorted(short object_index);
static uint32_t render_order_link_predecessors(short object_index);
static uint32_t render_order_link_successors(short object_index);
static int render_order_edge_allocate(void);
static uint32_t render_order_edge_release(short edge_index);
static uint32_t render_order_objects_overlap(short first_object, short second_object);
static uint32_t render_order_object_bounds(short object_index, short *left_out, uint16_t *right_out,
                                           uint16_t *top_out);
static uint32_t render_order_has_dependency(int back_object, int front_object);
static int render_order_next_object(short *cursor);
static uint32_t render_order_visit_object(short object_index);

/**
 * 移除绘制对象及其前后遮挡关系。
 * 修改状态：g_render_object_count。
 */
uint32_t render_order_remove_object(short object_index)
{
    short render_order_term;
    short edge_index;
    short world_position;
    int edge_index_next;
    uint16_t *render_order_term_next;
    short *render_order_term_previous;
    int render_order_term_candidate;
    int render_order_term_limit;
    int render_order_term_part;
    int edge_index_previous;
    int world_position_next;

    world_position_next = (int)object_index;
    render_order_term_next = (uint16_t *)(uint32_t)(g_render_object_count < world_position_next);
    if (render_order_term_next == (uint16_t *)0x0) {
        edge_index = *(short *)(world_position_next * 0x14 + g_render_objects + 4);
        while (edge_index_next = (int)edge_index, edge_index_next != -1) {
            render_order_term = *(short *)(edge_index_next * 4 + g_render_edges + 2);
            render_order_remove_dependency(object_index, edge_index_next);
            render_order_edge_release(edge_index);
            edge_index = render_order_term;
        }
        edge_index = *(short *)(world_position_next * 0x14 + g_render_objects + 6);
        while (edge_index != -1) {
            render_order_term_previous = (short *)(edge_index * 4 + g_render_edges);
            render_order_term = *render_order_term_previous;
            world_position = render_order_term_previous[1];
            render_order_edge_release(edge_index);
            edge_index_next = g_render_edges;
            render_order_term_limit = render_order_term * 0x14 + g_render_objects;
            render_order_term_part = (int)*(short *)(render_order_term_limit + 4);
            render_order_term_candidate = render_order_term_part * 4;
            edge_index_previous = render_order_term_part;
            if (*(short *)(render_order_term_candidate + g_render_edges) == world_position_next) {
                *(short *)(render_order_term_limit + 4) =
                    ((short *)(render_order_term_candidate + g_render_edges))[1];
            } else if (render_order_term_part != -1) {
                do {
                    render_order_term_part = edge_index_previous;
                    edge_index_previous =
                        (int)*(short *)(render_order_term_candidate + g_render_edges + 2);
                    render_order_term_candidate = edge_index_previous * 4;
                    if (edge_index_previous == -1)
                        break;
                } while (*(short *)(render_order_term_candidate + g_render_edges) !=
                         world_position_next);
            }
            edge_index = world_position;
            if ((-1 < render_order_term_part) && (-1 < edge_index_previous)) {
                *(uint16_t *)(render_order_term_part * 4 + edge_index_next + 2) =
                    *(uint16_t *)(edge_index_previous * 4 + edge_index_next + 2);
                render_order_edge_release((short)edge_index_previous);
            }
        }
        render_order_remove_sorted(object_index);
        if (world_position_next == g_render_object_count + -1) {
            g_render_object_count = g_render_object_count + -1;
        }
        render_order_term_next = (uint16_t *)(world_position_next * 0x14 + g_render_objects);
        *(uint8_t *)(render_order_term_next + 5) = 0;
        edge_index_next = g_render_objects;
        render_order_term_next[3] = 0xffff;
        *(uint8_t *)(world_position_next * 0x14 + edge_index_next + 0xb) = 0;
        *render_order_term_next = 0;
        render_order_term_next[1] = 0;
        render_order_term_next[2] = 0xffff;
        render_order_term_next[4] = 0;
    }
    return (uint32_t)render_order_term_next;
}

/**
 * 为两个绘制对象建立前后遮挡关系。
 */
static uint32_t render_order_add_dependency(short back_object, short front_object)
{
    short render_order_term;
    int render_order_term_next;
    short *render_order_term_previous;
    uint32_t render_order_result;
    int world_position;
    int render_order_term_candidate;
    int render_order_term_limit;
    int world_position_next;

    render_order_term_candidate = (int)*(short *)(back_object * 0x14 + g_render_objects + 4);
    render_order_term_next = render_order_edge_allocate();
    render_order_term_limit = g_render_edges;
    world_position = g_render_objects;
    render_order_result = 0;
    if (-1 < render_order_term_next) {
        if (render_order_term_candidate < 0) {
            *(short *)(back_object * 0x14 + g_render_objects + 4) = (short)render_order_term_next;
        } else {
            render_order_term_candidate = render_order_term_candidate * 4;
            render_order_term = *(short *)(render_order_term_candidate + g_render_edges + 2);
            while (-1 < render_order_term) {
                if ((int)*(short *)(render_order_term_candidate + g_render_edges) ==
                    (int)front_object) {
                    return 0;
                }
                render_order_term_candidate =
                    ((short *)(render_order_term_candidate + g_render_edges))[1] * 4;
                render_order_term = *(short *)(render_order_term_candidate + g_render_edges + 2);
            }
            *(short *)(render_order_term_candidate + g_render_edges + 2) =
                (short)render_order_term_next;
        }
        render_order_term_previous =
            (short *)(render_order_term_next * 4 + render_order_term_limit);
        render_order_term_limit = front_object * 0x14;
        render_order_term_previous[1] = -1;
        *render_order_term_previous = front_object;
        world_position = render_order_term_limit + world_position;
        *(char *)(world_position + 0xb) = *(char *)(world_position + 0xb) + '\x01';
        world_position = render_order_edge_allocate();
        render_order_term_candidate = g_render_edges;
        render_order_result = 0;
        if (-1 < world_position) {
            render_order_term_limit = render_order_term_limit + g_render_objects;
            render_order_term_next = (int)*(short *)(render_order_term_limit + 6);
            if (render_order_term_next == -1) {
                *(short *)(render_order_term_limit + 6) = (short)world_position;
            } else {
                while (render_order_term_limit = render_order_term_next,
                       -1 < render_order_term_limit) {
                    world_position_next = render_order_term_limit;
                    render_order_term_next =
                        (int)*(short *)(render_order_term_limit * 4 + g_render_edges + 2);
                }
                *(short *)(world_position_next * 4 + g_render_edges + 2) = (short)world_position;
            }
            render_order_term_previous =
                (short *)(world_position * 4 + render_order_term_candidate);
            *render_order_term_previous = back_object;
            render_order_term_previous[1] = -1;
            render_order_result = 1;
        }
    }
    return render_order_result;
}

/**
 * 从对象关系链中移除一条依赖。
 */
static uint32_t render_order_remove_dependency(short object_index, int edge_index)
{
    uint32_t render_order_term;
    int render_order_term_next;
    short edge_index_next;
    int world_position;
    int world_position_next;
    short *render_order_term_previous;
    int shifted_value;

    render_order_term_next = g_render_objects;
    shifted_value = (int)*(short *)(((edge_index << 0x10) >> 0xe) + g_render_edges);
    render_order_term = shifted_value * 0x14;
    edge_index_next = *(short *)(render_order_term + g_render_objects + 6);
    world_position_next = (int)edge_index_next;
    if (-1 < world_position_next) {
        render_order_term_previous = (short *)(world_position_next * 4 + g_render_edges);
        if (*render_order_term_previous == object_index) {
            *(short *)(render_order_term + g_render_objects + 6) = render_order_term_previous[1];
        } else {
            render_order_term_previous = (short *)(world_position_next * 4 + g_render_edges);
            do {
                world_position = world_position_next;
                edge_index_next = render_order_term_previous[1];
                world_position_next = (int)edge_index_next;
                if (world_position_next < 0)
                    break;
                render_order_term_previous = (short *)(world_position_next * 4 + g_render_edges);
            } while (*render_order_term_previous != object_index);
            *(uint16_t *)(world_position * 4 + g_render_edges + 2) =
                *(uint16_t *)(world_position_next * 4 + g_render_edges + 2);
        }
        render_order_term_next = shifted_value * 0x14 + render_order_term_next;
        *(char *)(render_order_term_next + 0xb) = *(char *)(render_order_term_next + 0xb) + -1;
        render_order_term = render_order_edge_release(edge_index_next);
    }
    return render_order_term;
}

/**
 * 按地图坐标将对象插入基础绘制序列。
 * 修改状态：g_render_sorted_count。
 */
static uint32_t render_order_insert_sorted(short object_index)
{
    uint16_t world_position;
    uint16_t render_order_term;
    uint16_t *render_order_term_next;
    uint8_t *allocation;
    uint16_t *render_order_term_previous;
    int render_order_term_candidate;
    short *render_order_index;
    uint32_t byte_count;
    int render_order_term_limit;

    byte_count = (uint32_t)g_render_sorted_count;
    render_order_term_next = (uint16_t *)(object_index * 0x14 + g_render_objects);
    world_position = render_order_term_next[1];
    render_order_term_limit = 0;
    render_order_index = g_render_sorted_objects;
    if (byte_count != 0) {
        while (true) {
            render_order_term_previous =
                (uint16_t *)(*render_order_index * 0x14 + g_render_objects);
            render_order_term = render_order_term_previous[1];
            if (world_position < render_order_term)
                break;
            if (((render_order_term == world_position) &&
                 (*render_order_term_next < *render_order_term_previous)) ||
                (render_order_term_limit = (render_order_term_limit + 1) * 0x10000 >> 0x10,
                 render_order_index = render_order_index + 1,
                 (int)byte_count <= render_order_term_limit))
                break;
        }
    }
    render_order_term_candidate = (int)((byte_count - render_order_term_limit) * 0x10000) >> 0x10;
    if (render_order_term_candidate == 0) {
        g_render_sorted_objects[render_order_term_limit] = object_index;
    } else {
        byte_count = render_order_term_candidate << 1;
        allocation = (uint8_t *)(*h1_gui->heap_allocate)(byte_count);
        if (allocation == (uint8_t *)0x0) {
            return 0;
        }
        bytes_copy_forward(
            allocation, (uint8_t *)(g_render_sorted_objects + render_order_term_limit), byte_count);
        render_order_index = g_render_sorted_objects + render_order_term_limit;
        *render_order_index = object_index;
        bytes_copy_forward((uint8_t *)(render_order_index + 1), allocation, byte_count);
        (*h1_gui->heap_release)((uint32_t)allocation);
    }
    byte_count = (uint32_t)g_render_sorted_count;
    g_render_sorted_count = (short)(byte_count + 1);
    return byte_count + 1;
}

/**
 * 从基础绘制序列中移除指定对象。
 * 修改状态：g_render_sorted_count。
 */
static uint32_t render_order_remove_sorted(short object_index)
{
    uint32_t count = g_render_sorted_count;
    uint32_t index = 0;
    while (index < count && g_render_sorted_objects[index] != object_index)
        ++index;
    if (index == count)
        return (uint32_t)(g_render_sorted_objects + count);
    /* 指针已是 short*；只在按字节复制时转换，禁止再次将元素索引乘以 2。 */
    bytes_copy_forward((uint8_t *)(g_render_sorted_objects + index),
                       (uint8_t *)(g_render_sorted_objects + index + 1),
                       (count - index - 1) * sizeof(*g_render_sorted_objects));
    g_render_sorted_count = count - 1;
    g_render_sorted_objects[count - 1] = -1;
    return (uint32_t)(g_render_sorted_objects + count);
}

/**
 * 根据对象边界和位置建立前向遮挡依赖。
 */
static uint32_t render_order_link_predecessors(short object_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t left;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right[2];
            uint16_t right;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_top[4];
            uint16_t top[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), top) == 4, "local record offset");
    uint16_t world_position;
    uint16_t render_order_term;
    uint16_t render_order_term_next;
    short world_position_next;
    uint16_t *render_order_term_previous;
    uint32_t shifted_value;
    int shifted_value_next;
    uint32_t render_order_term_candidate;
    int world_position_previous;
    uint32_t tile_value;
    int second_object;
    int world_position_candidate;

    render_order_term_previous = (uint16_t *)(object_index * 0x14 + g_render_objects);
    world_position = render_order_term_previous[1];
    render_order_term = *render_order_term_previous;
    world_position_next = FIELD2(g_map_dimensions_word, 2) - render_order_term;
    render_order_object_bounds(object_index, (short *)&locals.left, &locals.right, locals.top);
    shifted_value = (uint32_t)(short)g_render_object_count;
    tile_value = (uint32_t)g_render_object_count;
    second_object = 0;
    if (0 < (int)shifted_value) {
        world_position_candidate = 0;
        do {
            if (second_object != object_index) {
                render_order_term_previous =
                    (uint16_t *)(world_position_candidate + g_render_objects);
                render_order_term_next = *render_order_term_previous;
                shifted_value = (int)((uint32_t)render_order_term_previous[1] << 0x10) >> 0x10;
                if (((int)shifted_value <= (int)(uint32_t)world_position) &&
                    (((shifted_value != world_position ||
                       ((int)(short)render_order_term_next < (int)(uint32_t)render_order_term)) &&
                      ((int)(uint32_t)locals.top[0] <= (int)shifted_value)))) {
                    world_position_previous =
                        (int)(short)(render_order_term + ((short)world_position >> 1));
                    shifted_value_next =
                        (int)(((uint32_t)render_order_term_next +
                               ((int)((uint32_t)render_order_term_previous[1] << 0x10) >> 0x11)) *
                              0x10000) >>
                        0x10;
                    shifted_value = (int)((((uint32_t)FIELD2(g_map_dimensions_word, 2) -
                                            (uint32_t)render_order_term_next) +
                                           ((int)(shifted_value + 1) >> 1)) *
                                          0x10000) >>
                                    0x10;
                    if ((world_position_previous != shifted_value_next) &&
                        (render_order_term_candidate =
                             (uint32_t)(short)(world_position_next +
                                               (short)((short)world_position + 1 >> 1)),
                         render_order_term_candidate != shifted_value)) {
                        if ((int)(short)*render_order_term_previous <
                            (int)(uint32_t)render_order_term) {
                            if ((int)(uint32_t)locals.left <= shifted_value_next) {
                            continue_render_order:
                                if ((int)render_order_term_candidate <= (int)shifted_value) {
                                    shifted_value = render_order_objects_overlap(
                                        object_index, (short)second_object);
                                    if (shifted_value != 0) {
                                        render_order_add_dependency(object_index,
                                                                    (short)second_object);
                                    }
                                    tile_value = (uint32_t)g_render_object_count;
                                }
                            }
                        } else if (world_position_previous <= shifted_value_next) {
                            render_order_term_candidate = (uint32_t)locals.right;
                            goto continue_render_order;
                        }
                    }
                }
            }
            shifted_value_next = (second_object + 1) * 0x10000;
            world_position_candidate = world_position_candidate + 0x14;
            second_object = shifted_value_next >> 0x10;
            shifted_value = 0;
        } while (shifted_value_next < (int)(tile_value << 0x10));
    }
    return shifted_value;
}

/**
 * 根据相邻对象的覆盖关系建立后向依赖。
 */
static uint32_t render_order_link_successors(short object_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t left;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right[2];
            uint16_t right;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_top[4];
            uint16_t top[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), top) == 4, "local record offset");
    uint16_t world_position;
    uint16_t render_order_term;
    uint16_t world_position_next;
    uint16_t render_order_term_next;
    bool render_order_term_previous;
    uint16_t *render_order_term_candidate;
    uint32_t render_order_result;
    int absolute_delta;
    short world_position_previous;
    uint32_t tile_value;
    short second_object;
    int front_object;
    int back_object;
    int world_position_candidate;
    uint32_t tile_value_next;

    back_object = (int)object_index;
    render_order_term_candidate = (uint16_t *)(back_object * 0x14 + g_render_objects);
    world_position = render_order_term_candidate[1];
    tile_value_next = (uint32_t)world_position;
    render_order_term = *render_order_term_candidate;
    render_order_result = (short)world_position + 1 >> 1;
    world_position_previous =
        (FIELD2(g_map_dimensions_word, 2) - render_order_term) + (short)render_order_result;
    tile_value = (uint32_t)g_render_object_count;
    front_object = 0;
    if (0 < (short)g_render_object_count) {
        world_position_candidate = 0;
        do {
            if (front_object != back_object) {
                absolute_delta =
                    integer_absolute(tile_value_next - (int)*(short *)(world_position_candidate +
                                                                       g_render_objects + 2));
                if ((absolute_delta < 0xb) &&
                    (render_order_term_candidate =
                         (uint16_t *)(world_position_candidate + g_render_objects),
                     1 < *(uint8_t *)(*(int *)(render_order_term_candidate + 6) + 0x11))) {
                    world_position_next = render_order_term_candidate[1];
                    render_order_term_next = *render_order_term_candidate;
                    if (((int)tile_value_next <= (int)(short)world_position_next) &&
                        ((tile_value_next != (int)(short)world_position_next ||
                          ((int)(uint32_t)render_order_term <
                           (int)(short)render_order_term_next)))) {
                        second_object = (short)front_object;
                        render_order_result =
                            render_order_objects_overlap(object_index, second_object);
                        if (render_order_result != 0) {
                            render_order_result =
                                render_order_has_dependency(back_object, front_object);
                            if (render_order_result == 0) {
                                render_order_object_bounds(second_object, (short *)&locals.left,
                                                           &locals.right, locals.top);
                                absolute_delta =
                                    (int)(short)(render_order_term + ((short)world_position >> 1));
                                if ((int)(uint32_t)render_order_term <
                                    (int)*(short *)(world_position_candidate + g_render_objects)) {
                                    if ((int)(uint32_t)locals.left <= absolute_delta) {
                                        render_order_term_previous =
                                            (int)world_position_previous <
                                            (int)((((uint32_t)FIELD2(g_map_dimensions_word, 2) -
                                                    (uint32_t)render_order_term_next) +
                                                   (((int)((uint32_t)world_position_next << 0x10) >>
                                                     0x10) +
                                                        1 >>
                                                    1)) *
                                                  0x10000) >>
                                            0x10;
                                    continue_render_order:
                                        if (!render_order_term_previous) {
                                            render_order_add_dependency(second_object,
                                                                        object_index);
                                        }
                                    }
                                } else if ((int)(((uint32_t)render_order_term_next +
                                                  ((int)((uint32_t)world_position_next << 0x10) >>
                                                   0x11)) *
                                                 0x10000) >>
                                           0x10 <= absolute_delta) {
                                    render_order_term_previous =
                                        (int)world_position_previous < (int)(uint32_t)locals.right;
                                    goto continue_render_order;
                                }
                            }
                        }
                    }
                }
                tile_value = (uint32_t)g_render_object_count;
            }
            absolute_delta = (front_object + 1) * 0x10000;
            world_position_candidate = world_position_candidate + 0x14;
            front_object = absolute_delta >> 0x10;
            render_order_result = 0;
        } while (absolute_delta < (int)(tile_value << 0x10));
    }
    return render_order_result;
}

/**
 * 从空闲链表取出一个遮挡关系节点。
 * 修改状态：g_render_free_edge, g_render_edge_count。
 */
static int render_order_edge_allocate(void)
{
    int render_order_result;

    render_order_result = (int)g_render_free_edge;
    if (render_order_result != -1) {
        g_render_free_edge = *(short *)(render_order_result * 4 + g_render_edges + 2);
    }
    g_render_edge_count = g_render_edge_count + 1;
    return render_order_result;
}

/**
 * 将遮挡关系节点放回空闲链表。
 * 修改状态：g_render_free_edge, g_render_edge_count。
 */
static uint32_t render_order_edge_release(short edge_index)
{
    uint32_t tile_value;
    uint16_t *render_order_term;

    render_order_term = (uint16_t *)(edge_index * 4 + g_render_edges);
    render_order_term[1] = g_render_free_edge;
    *render_order_term = 0xffff;
    tile_value = (uint32_t)g_render_edge_count;
    g_render_free_edge = edge_index;
    g_render_edge_count = (short)(tile_value - 1);
    return tile_value - 1;
}

/**
 * 根据图片偏移和尺寸判断两个对象是否覆盖。
 */
static uint32_t render_order_objects_overlap(short first_object, short second_object)
{
    uint16_t world_position;
    uint16_t world_position_next;
    short *render_order_term;
    short *render_order_term_next;
    uint32_t render_order_result;
    int absolute_delta;
    short *render_order_term_previous;
    short *render_order_term_candidate;
    int shifted_value;

    render_order_term_next = (short *)(second_object * 0x14 + g_render_objects);
    render_order_term = (short *)(first_object * 0x14 + g_render_objects);
    render_order_term_previous = *(short **)(render_order_term + 6);
    render_order_term_candidate = *(short **)(render_order_term_next + 6);
    absolute_delta =
        ((*render_order_term * 0x20 + ((uint16_t)render_order_term[1] & 1) * -0x10) -
         (int)*render_order_term_previous) -
        ((*render_order_term_next * 0x20 + ((uint16_t)render_order_term_next[1] & 1) * -0x10) -
         (int)*render_order_term_candidate);
    shifted_value = (((int)((uint32_t)(uint16_t)render_order_term[1] << 0x10) >> 0xd) -
                     (int)render_order_term_previous[1]) -
                    (((int)((uint32_t)(uint16_t)render_order_term_next[1] << 0x10) >> 0xd) -
                     (int)render_order_term_candidate[1]);
    world_position = render_order_term_candidate[3];
    world_position_next = render_order_term_previous[2];
    if ((absolute_delta != 0) || (render_order_result = 1, shifted_value != 0)) {
        if (-1 < absolute_delta) {
            world_position_next = render_order_term_candidate[2];
        }
        if (shifted_value < 0) {
            world_position = render_order_term_previous[3];
        }
        absolute_delta = integer_absolute(absolute_delta);
        render_order_result = 0;
        if (absolute_delta < (int)(uint32_t)world_position_next) {
            absolute_delta = integer_absolute(shifted_value);
            render_order_result = 1;
            if ((int)(uint32_t)world_position <= absolute_delta) {
                render_order_result = 0;
            }
        }
    }
    return render_order_result;
}

/**
 * 计算对象在等距地图上的覆盖边界。
 */
static uint32_t render_order_object_bounds(short object_index, short *left_out, uint16_t *right_out,
                                           uint16_t *top_out)
{
    char render_order_term;
    short world_position;
    short render_order_term_next;
    short *render_order_term_previous;
    uint32_t render_order_term_candidate;
    uint16_t render_order_term_limit;
    int render_order_term_part;
    int shifted_value;
    int render_order_term_saved;
    uint32_t render_order_index;
    char *render_order_term_scaled;
    int shifted_value_next;

    render_order_term_previous = (short *)(object_index * 0x14 + g_render_objects);
    world_position = render_order_term_previous[1];
    render_order_term_next = FIELD2(g_map_dimensions_word, 2) - *render_order_term_previous;
    render_order_term_limit = *render_order_term_previous + (world_position >> 1);
    render_order_term_candidate =
        (uint32_t)*(uint8_t *)(*(int *)(render_order_term_previous + 6) + 0x11);
    render_order_term_part = *(int *)(render_order_term_previous + 6) + 0x14;
    render_order_index = 0;
    if (render_order_term_candidate == 0) {
        render_order_term_saved = 0;
        shifted_value_next = 0;
    } else {
        render_order_term_saved = 0;
        shifted_value_next = 0;
        shifted_value = 0;
        do {
            render_order_term_scaled = (char *)(shifted_value + render_order_term_part);
            render_order_term = ((char *)(render_order_term_saved + render_order_term_part))[1];
            if ((render_order_term < render_order_term_scaled[1]) ||
                ((render_order_term_scaled[1] == render_order_term &&
                  (*render_order_term_scaled <
                   *(char *)(render_order_term_saved + render_order_term_part))))) {
                render_order_term_saved = shifted_value;
            }
            render_order_term = *(char *)(shifted_value_next + render_order_term_part);
            if ((render_order_term < *render_order_term_scaled) ||
                ((*render_order_term_scaled == render_order_term &&
                  (render_order_term_scaled[1] <
                   ((char *)(shifted_value_next + render_order_term_part))[1])))) {
                shifted_value_next = render_order_index << 2;
            }
            render_order_index = render_order_index + 1 & 0xff;
            shifted_value = render_order_index << 2;
        } while (render_order_index < render_order_term_candidate);
    }
    render_order_term_scaled = (char *)(render_order_term_saved + render_order_term_part);
    *left_out = render_order_term_limit + (short)*render_order_term_scaled;
    render_order_term_candidate =
        (uint32_t)(uint16_t)(render_order_term_next + (short)(world_position + 1 >> 1));
    render_order_term_saved = render_order_term_candidate +
                              (int)((char *)(shifted_value_next + render_order_term_part))[1];
    *right_out = (uint16_t)render_order_term_saved;
    render_order_index = (int)((((uint32_t)render_order_term_limit +
                                 (int)*(char *)(shifted_value_next + render_order_term_part) +
                                 render_order_term_saved) -
                                (uint32_t)FIELD2(g_map_dimensions_word, 2)) *
                               0x10000) >>
                         0x10;
    render_order_term_candidate =
        (int)((((uint32_t)render_order_term_limit + (int)*render_order_term_scaled +
                render_order_term_candidate + (int)render_order_term_scaled[1]) -
               (uint32_t)FIELD2(g_map_dimensions_word, 2)) *
              0x10000) >>
        0x10;
    if ((int)render_order_index < (int)render_order_term_candidate) {
        render_order_term_candidate = render_order_index;
    }
    *top_out = (uint16_t)render_order_term_candidate;
    return render_order_term_candidate;
}

/**
 * 检查两个对象之间是否已经建立绘制依赖。
 */
static uint32_t render_order_has_dependency(int back_object, int front_object)
{
    short render_order_term;
    short *render_order_term_next;

    render_order_term = *(short *)(back_object * 0x14 + g_render_objects + 4);
    while (true) {
        if (render_order_term < 0) {
            return 0;
        }
        render_order_term_next = (short *)(render_order_term * 4 + g_render_edges);
        if (*render_order_term_next == front_object)
            break;
        render_order_term = render_order_term_next[1];
    }
    return 1;
}

/**
 * 根据遮挡依赖选择可绘制对象并输出图片。
 * 修改状态：g_render_pending_count, g_world_render_order_state。
 */
uint32_t render_order_draw_objects(short viewport_x, short viewport_y)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            short cursor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_x[2];
            uint16_t world_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_y[4];
            uint16_t world_y[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), cursor) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_x) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_y) == 4, "local record offset");
    int remainder;
    short render_order_term;
    int y;
    uint16_t resource_id;
    int render_order_term_next;
    uint8_t *render_order_term_previous;
    uint16_t frame_index;
    short *render_order_term_candidate;
    uint32_t render_order_term_limit;
    int remainder_next;
    int x;
    uint16_t *render_order_term_part;
    uint32_t world_position;
    int world_position_next;
    int world_position_previous;
    uint32_t animation_key = 0;

    world_position_previous = (int)viewport_x;
    world_position_next = (int)viewport_y;
    bytes_fill(g_render_dependency_visits, '\0', (int)g_render_object_capacity);
    g_render_pending_count = 0;
    locals.cursor = 0;
    while (remainder = render_order_next_object(&locals.cursor), remainder != -1) {
        remainder = remainder * 0x14 + g_render_objects;
        if (*(char *)(remainder + 10) == '\x04') {
            remainder_next = *(int *)(remainder + 0x10);
            render_order_term_candidate = *(short **)(remainder_next + 0x1c);
            if ((*render_order_term_candidate != 0) &&
                (render_order_term_candidate[0x16] == 0x304)) {
                render_order_term_part = *(uint16_t **)(remainder + 0xc);
                remainder = (((uint32_t)*(uint16_t *)(remainder_next + 2) -
                              (uint32_t)*render_order_term_part) -
                             world_position_previous) +
                            -0x10;
                render_order_term_next = remainder * 0x10000;
                x = render_order_term_next >> 0x10;
                y = (((uint32_t)*(uint16_t *)(remainder_next + 4) -
                      (uint32_t)render_order_term_part[1]) -
                     world_position_next) +
                    -8;
                locals.world_x = (uint16_t)remainder;
                locals.world_y[0] = (uint16_t)y;
                if (x < map_view_right(&g_sdl_runtime) + 1) {
                    y = y * 0x10000;
                    remainder = y >> 0x10;
                    if (((remainder < map_view_bottom(&g_sdl_runtime) + 1) &&
                         (map_view_left(&g_sdl_runtime) - 1 < (int)(x + (uint32_t)render_order_term_part[2]))) &&
                        (map_view_top(&g_sdl_runtime) - 1 < (int)(remainder + (uint32_t)render_order_term_part[3]))) {
                        render_order_term_limit =
                            (uint32_t)*(uint8_t *)(render_order_term_candidate + 0x20);
                        if (render_order_term_limit == 0) {
                            trap(7);
                        }
                        remainder = (*(uint8_t *)(remainder_next + 0x14) * render_order_term_limit +
                                     (uint32_t)*(uint8_t *)(remainder_next + 0x11) %
                                         render_order_term_limit) *
                                    0x10000;
                        world_position = remainder >> 0x10;
                        world_draw_sprite_group(render_order_term_part[4],
                                                (short)((uint32_t)render_order_term_next >> 0x10),
                                                (short)((uint32_t)y >> 0x10),
                                                (uint16_t)((uint32_t)remainder >> 0x10),
                                                g_map_canvas);
                    }
                }
            }
        }
    }
    bytes_fill(g_render_dependency_visits, '\0', (int)g_render_object_capacity);
    g_render_pending_count = 0;
    locals.cursor = 0;
continue_render_order:
    animation_key = 0;
    remainder = render_order_next_object(&locals.cursor);
    if (remainder == -1) {
        return 0xffffffff;
    }
    remainder_next = remainder * 0x14 + g_render_objects;
    render_order_term_part = *(uint16_t **)(remainder_next + 0xc);
    switch (*(uint8_t *)(remainder_next + 10)) {
    default:
        goto continue_render_order_candidate;
    case 1:
        render_order_term_previous = *(uint8_t **)(remainder * 0x14 + g_render_objects + 0x10);
        world_position = (uint32_t)*render_order_term_previous;
        if (render_order_term_previous[1] == 0 && !g_sdl_runtime.render_only) {
            world_position = world_position + 1;
            render_order_term_limit = image_count_grid_frames(
                (uint32_t)render_order_term_part[4], (uint32_t)render_order_term_part[2],
                (uint32_t)render_order_term_part[3], 1);
            if ((int)render_order_term_limit <= (int)world_position) {
                world_position = 0;
                render_order_term_previous[1] = (uint8_t)render_order_term_part[7];
            }
            if (render_order_term_previous[1] == 0) {
                render_order_term_previous[1] = *(uint8_t *)((int)render_order_term_part + 0xf);
            }
            *render_order_term_previous = (uint8_t)world_position;
        }
        render_order_term_candidate = (short *)(remainder * 0x14 + g_render_objects);
        map_tile_to_world((int)*render_order_term_candidate, render_order_term_candidate[1],
                          (short *)&locals.world_x, (short *)locals.world_y);
        break;
    case 2:
        render_order_term_previous = *(uint8_t **)(remainder * 0x14 + g_render_objects + 0x10);
        animation_key = (uint32_t)(uintptr_t)render_order_term_previous;
        locals.world_x = *(uint16_t *)(render_order_term_previous + 0x26);
        locals.world_y[0] = *(uint16_t *)(render_order_term_previous + 0x28);
        world_position = (int)(((int)(char)render_order_term_previous[1] +
                                (uint32_t)*render_order_term_previous * 0x15) *
                               0x10000) >>
                         0x10;
        if ((render_order_term_previous[0x21] == 0) ||
            ((render_order_term_previous[0x1a] != 1 && (render_order_term_previous[0x1a] != 6))))
            break;
        remainder_next = (((uint32_t)locals.world_x - (uint32_t)*render_order_term_part) -
                          (uint32_t)g_camera_x) +
                         -0x10;
        x = remainder_next * 0x10000 >> 0x10;
        y = (((uint32_t)locals.world_y[0] - (uint32_t)render_order_term_part[1]) -
             (uint32_t)g_camera_y) +
            -8;
        locals.world_x = (uint16_t)remainder_next;
        locals.world_y[0] = (uint16_t)y;
        if ((x < map_view_right(&g_sdl_runtime) + 1) && (((y = y * 0x10000 >> 0x10,
                              y < map_view_bottom(&g_sdl_runtime) + 1 && (map_view_left(&g_sdl_runtime) - 1 < (int)(x + (uint32_t)render_order_term_part[2]))) &&
                             (map_view_top(&g_sdl_runtime) - 1 < (int)(y + (uint32_t)render_order_term_part[3]))))) {
            frame_index = (uint16_t)render_order_term_previous[0x20];
            resource_id = *(uint16_t *)(render_order_term_previous + 0x1c);
            goto continue_render_order_previous;
        }
        goto continue_render_order;
    case 4:
        goto continue_render_order_next;
    case 5:
        remainder_next = *(int *)(remainder * 0x14 + g_render_objects + 0x10);
        animation_key = (uint32_t)remainder_next;
        render_order_term_limit = image_count_grid_frames((uint32_t)render_order_term_part[4],
                                                          (uint32_t)render_order_term_part[2],
                                                          (uint32_t)render_order_term_part[3], 1);
        if (render_order_term_limit < 0x19) {
            render_order_term = (short)*(char *)(remainder_next + 0xd) +
                                (uint16_t)*(uint8_t *)(remainder_next + 0xc) * 3;
        } else {
            render_order_term = (short)*(char *)(remainder_next + 0xd) +
                                (uint16_t)*(uint8_t *)(remainder_next + 0xc) * 0xb;
        }
        world_position = (uint32_t)render_order_term;
        locals.world_y[0] = *(uint16_t *)(remainder_next + 0x18);
        locals.world_x = *(uint16_t *)(remainder_next + 0x16);
        break;
    case 6:
        render_order_term_previous = *(uint8_t **)(remainder * 0x14 + g_render_objects + 0x10);
        animation_key = (uint32_t)(uintptr_t)render_order_term_previous;
        if (render_order_term_previous[0xb] == 3) {
            remainder_next = (int)(char)render_order_term_previous[1] +
                             (uint32_t)*render_order_term_previous * 0x11;
        } else {
            remainder_next = (int)(char)render_order_term_previous[1] +
                             (uint32_t)*render_order_term_previous * 8;
        }
        world_position = remainder_next * 0x10000 >> 0x10;
        locals.world_y[0] = *(uint16_t *)(render_order_term_previous + 0x16);
        locals.world_x = *(uint16_t *)(render_order_term_previous + 0x14);
    }
    remainder_next =
        (((uint32_t)locals.world_x - (uint32_t)*render_order_term_part) - world_position_previous) +
        -0x10;
    render_order_term_next = remainder_next * 0x10000;
    x = render_order_term_next >> 0x10;
    y = (((uint32_t)locals.world_y[0] - (uint32_t)render_order_term_part[1]) -
         world_position_next) +
        -8;
    locals.world_x = (uint16_t)remainder_next;
    locals.world_y[0] = (uint16_t)y;
    if (x < map_view_right(&g_sdl_runtime) + 1) {
        y = y * 0x10000;
        remainder_next = y >> 0x10;
        if (((remainder_next < map_view_bottom(&g_sdl_runtime) + 1) && (map_view_left(&g_sdl_runtime) - 1 < (int)(x + (uint32_t)render_order_term_part[2]))) &&
            (map_view_top(&g_sdl_runtime) - 1 < (int)(remainder_next + (uint32_t)render_order_term_part[3]))) {
            if ((g_ui_settings_state_previous == 0) || (render_order_term_part[5] == 0)) {
                resource_id = render_order_term_part[4];
            } else {
                image_frame_draw_blended((uint32_t)render_order_term_part[5],
                                         render_order_term_part[2], render_order_term_part[3],
                                         world_position & 0xffff,
                                         (short)((uint32_t)render_order_term_next >> 0x10),
                                         (short)((uint32_t)y >> 0x10), g_map_canvas, 1, 0x32);
                resource_id = render_order_term_part[4];
            }
            if (resource_id != 0) {
                sdl_actor_animation_begin(&g_sdl_runtime, animation_key, resource_id, world_position & 0xffff);
                image_frame_draw((uint32_t)resource_id, render_order_term_part[2],
                                 render_order_term_part[3], world_position & 0xffff, locals.world_x,
                                 locals.world_y[0], g_map_canvas, 1);
                sdl_actor_animation_end(&g_sdl_runtime);
            }
            goto continue_render_order_candidate;
        }
    }
    goto continue_render_order;
continue_render_order_next:
    remainder_next = *(int *)(remainder * 0x14 + g_render_objects + 0x10);
    render_order_term_candidate = *(short **)(remainder_next + 0x1c);
    if ((*render_order_term_candidate != 0) && (render_order_term_candidate[0x16] != 0x304)) {
        y = (((uint32_t)*(uint16_t *)(remainder_next + 2) - (uint32_t)*render_order_term_part) -
             world_position_previous) +
            -0x10;
        x = y * 0x10000 >> 0x10;
        render_order_term_next =
            (((uint32_t)*(uint16_t *)(remainder_next + 4) - (uint32_t)render_order_term_part[1]) -
             world_position_next) +
            -8;
        locals.world_x = (uint16_t)y;
        locals.world_y[0] = (uint16_t)render_order_term_next;
        if (((x < map_view_right(&g_sdl_runtime) + 1) &&
             ((y = render_order_term_next * 0x10000 >> 0x10,
               y < map_view_bottom(&g_sdl_runtime) + 1 && (map_view_left(&g_sdl_runtime) - 1 < (int)(x + (uint32_t)render_order_term_part[2]))))) &&
            (map_view_top(&g_sdl_runtime) - 1 < (int)(y + (uint32_t)render_order_term_part[3]))) {
            render_order_term_limit = (uint32_t)*(uint8_t *)(render_order_term_candidate + 0x20);
            if (render_order_term_limit == 0) {
                trap(7);
            }
            resource_id = render_order_term_part[4];
            remainder_next =
                (*(uint8_t *)(remainder_next + 0x14) * render_order_term_limit +
                 (uint32_t)*(uint8_t *)(remainder_next + 0x11) % render_order_term_limit) *
                0x10000;
            world_position = remainder_next >> 0x10;
            frame_index = (uint16_t)((uint32_t)remainder_next >> 0x10);
        continue_render_order_previous:
            world_draw_sprite_group(resource_id, (short)x, (short)y, frame_index, g_map_canvas);
        continue_render_order_candidate:
            audio_update_world_effects(g_render_objects + remainder * 0x14, (short)world_position);
            g_world_render_order_state = g_world_render_order_state + 1;
            if (0xf9 < g_world_render_order_state) {
                g_world_render_order_state = 0;
            }
        }
    }
    goto continue_render_order;
}

/**
 * 寻找依赖已满足的下一个绘制对象。
 * @param cursor 排序列表中的元素索引，不是字节偏移。
 * 修改状态：g_render_ready_count, g_render_pending_count。
 */
static int render_order_next_object(short *cursor)
{
    short object_index;
    uint32_t tile_value;
    uint8_t *render_order_term;
    int render_order_index;
    int render_order_term_next;

    if (g_render_ready_count != '\0') {
        g_render_ready_count = g_render_ready_count + -1;
        render_order_index = 0;
        if (g_render_pending_count != 0) {
            do {
                object_index = *(short *)(render_order_index * 2 + g_render_pending_objects);
                tile_value = render_order_visit_object(object_index);
                if (tile_value != 0) {
                    render_order_term =
                        (uint8_t *)(g_render_pending_objects + render_order_index * 2);
                    bytes_copy_forward(render_order_term, render_order_term + 2,
                                       ((uint32_t)g_render_pending_count - render_order_index) * 2 +
                                           -2);
                    g_render_pending_count = g_render_pending_count - 1;
                    return (int)object_index;
                }
                render_order_index = (render_order_index + 1) * 0x10000 >> 0x10;
            } while (render_order_index < (int)(uint32_t)g_render_pending_count);
        }
    }
    render_order_term_next = (int)*cursor;
    render_order_index = render_order_term_next;
    if (render_order_term_next < (int)(uint32_t)g_render_sorted_count) {
        do {
            render_order_index = render_order_index + 1;
            object_index = g_render_sorted_objects[render_order_term_next];
            tile_value = render_order_visit_object(object_index);
            render_order_term_next = render_order_index * 0x10000 >> 0x10;
            if (tile_value != 0) {
                *cursor = (short)render_order_index;
                return (int)object_index;
            }
            *(short *)((uint32_t)g_render_pending_count * 2 + g_render_pending_objects) =
                object_index;
            g_render_pending_count = g_render_pending_count + 1;
        } while (render_order_term_next < (int)(uint32_t)g_render_sorted_count);
    }
    if (g_render_pending_count) {
        static unsigned reports;
        if (reports++ < 8) {
            fprintf(stderr, "RENDER_PENDING camera=%d,%d pending=%u cursor=%d sorted=%d objects=%d\n",
                    g_camera_x, g_camera_y, (unsigned)g_render_pending_count, *cursor,
                    g_render_sorted_count, g_render_object_count);

        }
    }
    return -1;
}

/**
 * 标记对象完成，并推进后续依赖的满足计数。
 * 修改状态：g_render_ready_count。
 */
static uint32_t render_order_visit_object(short object_index)
{
    short render_order_term;
    uint32_t render_order_result;
    int render_order_term_next;
    int render_order_term_previous;

    render_order_term_next = object_index * 0x14 + g_render_objects;
    render_order_result = 0;
    if (*(char *)(g_render_dependency_visits + object_index) ==
        *(char *)(render_order_term_next + 0xb)) {
        render_order_term = *(short *)(render_order_term_next + 4);
        while (true) {
            render_order_result = 1;
            if (render_order_term == -1)
                break;
            render_order_term_previous = render_order_term * 4;
            render_order_term_next = (int)*(short *)(render_order_term_previous + g_render_edges);
            *(char *)(g_render_dependency_visits + render_order_term_next) =
                *(char *)(g_render_dependency_visits + render_order_term_next) + '\x01';
            render_order_term_previous = render_order_term_previous + g_render_edges;
            if (*(char *)(g_render_dependency_visits + render_order_term_next) ==
                *(char *)(render_order_term_next * 0x14 + g_render_objects + 0xb)) {
                g_render_ready_count = g_render_ready_count + '\x01';
                render_order_term = *(short *)(render_order_term_previous + 2);
            } else {
                render_order_term = *(short *)(render_order_term_previous + 2);
            }
        }
    }
    return render_order_result;
}

/**
 * 分配对象、排序和依赖节点的工作区。
 * 修改状态：g_render_dependency_visits, g_render_free_edge, g_render_pending_objects,
 * g_render_sorted_objects。
 */
uint32_t render_order_initialize(short object_capacity, short edge_capacity)
{
    uint8_t *tile_value;
    uint16_t *tile_value_next;
    int render_order_term;
    int world_position;
    uint32_t byte_count;
    int world_position_next;

    byte_count = (uint32_t)object_capacity;
    g_render_object_capacity = 0;
    g_render_edge_capacity = 0;
    g_render_object_count = 0;
    g_render_edge_count = 0;
    g_render_sorted_count = 0;
    g_render_pending_count = 0;
    if (g_render_sorted_objects != (uint8_t *)0x0) {
        (*h1_gui->heap_release)((uint32_t)g_render_sorted_objects);
    }
    g_render_sorted_objects = (uint8_t *)0x0;
    if (g_render_dependency_visits != 0) {
        (*h1_gui->heap_release)(g_render_dependency_visits);
    }
    g_render_dependency_visits = 0;
    if (g_render_pending_objects != 0) {
        (*h1_gui->heap_release)(g_render_pending_objects);
    }
    g_render_pending_objects = 0;
    if (g_render_objects != (uint8_t *)0x0) {
        (*h1_gui->heap_release)((uint32_t)g_render_objects);
    }
    g_render_objects = (uint8_t *)0x0;
    if (g_render_edges != (uint16_t *)0x0) {
        (*h1_gui->heap_release)((uint32_t)g_render_edges);
    }
    g_render_edges = (uint16_t *)0x0;
    g_render_object_capacity = object_capacity;
    g_render_edge_capacity = edge_capacity;
    g_render_sorted_objects = (uint8_t *)(*h1_gui->heap_allocate)(byte_count << 1);
    g_render_dependency_visits = (*h1_gui->heap_allocate)(byte_count);
    g_render_pending_objects = (*h1_gui->heap_allocate)(byte_count << 1);
    g_render_objects = (uint8_t *)(*h1_gui->heap_allocate)(byte_count * 0x14);
    g_render_edges = (uint16_t *)(*h1_gui->heap_allocate)((int)edge_capacity << 2);
    if ((((g_render_sorted_objects == (uint8_t *)0x0) || (g_render_dependency_visits == 0)) ||
         (g_render_pending_objects == 0)) ||
        ((g_render_objects == (uint8_t *)0x0 || (g_render_edges == (uint16_t *)0x0)))) {
        (*h1_gui->heap_release)((uint32_t)g_render_sorted_objects);
        (*h1_gui->heap_release)(g_render_dependency_visits);
        (*h1_gui->heap_release)(g_render_pending_objects);
        (*h1_gui->heap_release)((uint32_t)g_render_objects);
        (*h1_gui->heap_release)((uint32_t)g_render_edges);
        byte_count = 0;
    } else {
        world_position = (int)g_render_object_capacity;
        g_render_edge_count = 0;
        g_render_object_count = 0;
        g_render_sorted_count = 0;
        world_position_next = (int)g_render_edge_capacity;
        bytes_fill(g_render_sorted_objects, 0xff, world_position << 1);
        bytes_fill(g_render_objects, '\0', world_position * 0x14);
        render_order_term = 0;
        tile_value = g_render_objects;
        if (0 < world_position) {
            do {
                render_order_term = (render_order_term + 1) * 0x10000 >> 0x10;
                tile_value[4] = 0xff;
                tile_value[5] = 0xff;
                tile_value[6] = 0xff;
                tile_value[7] = 0xff;
                tile_value = tile_value + 0x14;
            } while (render_order_term < world_position);
        }
        render_order_term = 0;
        tile_value_next = g_render_edges;
        if (0 < world_position_next) {
            do {
                world_position = render_order_term + 1;
                render_order_term = world_position * 0x10000 >> 0x10;
                *tile_value_next = 0xffff;
                tile_value_next[1] = (short)world_position;
                tile_value_next = tile_value_next + 2;
            } while (render_order_term < world_position_next);
        }
        g_render_free_edge = 0;
        byte_count = 1;
    }
    return byte_count;
}

/**
 * 释放绘制对象和遮挡关系工作区。
 * 修改状态：g_render_dependency_visits, g_render_pending_objects, g_render_sorted_objects,
 * g_render_sorted_count。
 */
uint32_t render_order_shutdown(void)
{
    uint32_t inherited_result;

    g_render_object_capacity = 0;
    g_render_edge_capacity = 0;
    g_render_object_count = 0;
    g_render_edge_count = 0;
    g_render_sorted_count = 0;
    g_render_pending_count = 0;
    if (g_render_sorted_objects != 0) {
        inherited_result = (*h1_gui->heap_release)(g_render_sorted_objects);
    }
    g_render_sorted_objects = 0;
    if (g_render_dependency_visits != 0) {
        inherited_result = (*h1_gui->heap_release)(g_render_dependency_visits);
    }
    g_render_dependency_visits = 0;
    if (g_render_pending_objects != 0) {
        inherited_result = (*h1_gui->heap_release)(g_render_pending_objects);
    }
    g_render_pending_objects = 0;
    if (g_render_objects != 0) {
        inherited_result = (*h1_gui->heap_release)(g_render_objects);
    }
    g_render_objects = 0;
    if (g_render_edges != 0) {
        inherited_result = (*h1_gui->heap_release)(g_render_edges);
    }
    g_render_edges = 0;
    return inherited_result;
}

/**
 * 创建绘制对象并计算其排序和遮挡关系。
 * 修改状态：g_render_object_count。
 */
int render_order_add_object(uint8_t object_kind, uint16_t column, uint16_t row,
                            uint32_t sprite_descriptor, uint32_t object_data)
{
    char render_order_term;
    uint16_t *render_order_term_next;
    short object_index;
    char *render_order_term_previous;
    int shifted_value;
    int render_order_term_candidate;

    render_order_term_candidate = (int)g_render_object_count;
    shifted_value = render_order_term_candidate;
    if (0 < render_order_term_candidate) {
        render_order_term_previous = (char *)(g_render_objects + 10);
        do {
            render_order_term_candidate = render_order_term_candidate + -1;
            if (*render_order_term_previous == '\0') {
                shifted_value = shifted_value + -1;
            }
            render_order_term_previous = render_order_term_previous + 0x14;
        } while (render_order_term_candidate != 0);
    }
    render_order_term_candidate = -1;
    if (shifted_value <= g_render_object_capacity + -1) {
        render_order_term_candidate = 0;
        if (g_render_object_count < 1) {
            shifted_value = 0;
        } else {
            render_order_term_previous = (char *)(g_render_objects + 10);
            do {
                render_order_term = *render_order_term_previous;
                shifted_value = render_order_term_candidate << 2;
                render_order_term_previous = render_order_term_previous + 0x14;
                if (render_order_term == '\0')
                    break;
                render_order_term_candidate = (render_order_term_candidate + 1) * 0x10000 >> 0x10;
                shifted_value = render_order_term_candidate << 2;
            } while (render_order_term_candidate < g_render_object_count);
        }
        object_index = g_render_object_count + 1;
        if (g_render_object_count != render_order_term_candidate) {
            object_index = g_render_object_count;
        }
        g_render_object_count = object_index;
        shifted_value = (shifted_value + render_order_term_candidate) * 4;
        *(uint8_t *)(shifted_value + g_render_objects + 10) = object_kind;
        render_order_term_next = (uint16_t *)(shifted_value + g_render_objects);
        *(uint32_t *)(render_order_term_next + 8) = object_data;
        render_order_term_next[3] = 0xffff;
        *render_order_term_next = column;
        render_order_term_next[1] = row;
        *(uint32_t *)(render_order_term_next + 6) = sprite_descriptor;
        render_order_term_next[2] = 0xffff;
        object_index = (short)render_order_term_candidate;
        render_order_insert_sorted(object_index);
        if ((int)g_render_edge_count <= g_render_edge_capacity + -1) {
            if (1 < *(uint8_t *)(*(int *)(shifted_value + g_render_objects + 0xc) + 0x11)) {
                render_order_link_predecessors(object_index);
            }
            render_order_link_successors(object_index);
        }
    }
    return render_order_term_candidate;
}
