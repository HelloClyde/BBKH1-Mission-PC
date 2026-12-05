/** @file pathfinding.c
 * world/pathfinding：按职责组织的原生 C 实现。
 */
#include "game/world/pathfinding.h"
#include "compat/data_layout.h"
#include "runtime/strings.h"
#include "game/world/rendering.h"

static uint32_t path_open_set_best(int search_nodes);
static uint32_t path_find_node(int reference_node, short column, short row, int search_nodes);
static uint32_t path_expand_neighbors(uint16_t *search_nodes, uint32_t current_node);
static uint32_t path_relax_neighbor(short column, short row, int search_nodes, short *parent_node,
                                    uint8_t entity_kind);
static uint32_t path_expand_cardinal_neighbors(uint16_t *search_node);
static uint32_t path_expand_diagonal_neighbors(short column, short row, int search_nodes,
                                               uint8_t entity_kind);
static uint32_t path_tile_walkable(short column, short row);
static uint32_t path_has_walkable_neighbor(short column, int row);
static uint32_t path_reconstruct(short *target_node, int search_nodes, uint16_t *path_out,
                                 uint8_t *path_count_out, uint8_t entity_kind);

/** 检查节点间的真实像素路径，防止八方向邻接越过菱形城墙的尖角。 */
static int path_segment_walkable(const uint16_t *source,short column,short row,short x,short y)
{
    int source_x=(int16_t)source[2],source_y=(int16_t)source[3];
    int dx=(int)x-source_x,dy=(int)y-source_y;
    int distance_x=dx<0?-dx:dx,distance_y=dy<0?-dy:dy;
    int steps=distance_x>distance_y?distance_x:distance_y;
    for(int step=1;step<steps;++step) {
        uint16_t sample_column,sample_row;
        map_world_to_tile(source_x+dx*step/steps,source_y+dy*step/steps,&sample_column,&sample_row);
        /* 起点可能由自己占位；目标格沿用上层对交互实体的原有放行规则。 */
        if((sample_column==source[0] && sample_row==source[1]) ||
           (sample_column==(uint16_t)column && sample_row==(uint16_t)row))continue;
        if(!path_tile_walkable((short)sample_column,(short)sample_row))return 0;
    }
    return 1;
}

/**
 * 为实体构建到目标瓦片的路径。
 * 修改状态：g_world_pathfinding_state_limit, g_world_pathfinding_state_10。
 */
uint32_t path_find(short source_column, short source_row, short target_column, short target_row,
                   uint32_t path_out, uint32_t path_count_out, uint8_t entity_kind)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[128];
        struct __attribute__((packed)) {
            short target_node;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_current_node[24];
            short current_node;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[26];
            short saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_column[28];
            short column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[30];
            short row[9];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[2];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_x[4];
            short world_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_y[6];
            short world_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[8];
            short saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[10];
            short saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[12];
            short saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[16];
            uint16_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[18];
            uint16_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_search_node[48];
            uint16_t search_node[12];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), target_node) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), current_node) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 26, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), column) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 30, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_x) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_y) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 10,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), search_node) == 48, "local record offset");
    uint32_t pathfinding_term;
    int absolute_delta;
    int absolute_delta_next;
    uint16_t world_position;
    uint32_t pathfinding_term_next;
    uint16_t *search_nodes;

    if (((int)source_column != (int)target_column) ||
        (pathfinding_term_next = 0, (int)source_row != (int)target_row)) {
        pathfinding_term = path_has_walkable_neighbor(target_column, (int)target_row);
        pathfinding_term_next = 0;
        if (pathfinding_term != 0) {
            bytes_fill(&g_world_pathfinding_state_remaining, '\0', 0x2714);
            bytes_fill(&g_world_pathfinding_state, '\0', 0x2714);
            bytes_fill((uint8_t *)&locals.target_node, '\0', 0x14);
            bytes_fill((uint8_t *)&locals.current_node, '\0', 0x14);
            locals.current_node = target_column;
            locals.saved_value = target_row;
            map_tile_to_world((int)target_column, target_row, &locals.column, locals.row);
            locals.target_node = source_column;
            locals.saved_value_next = source_row;
            map_tile_to_world((int)source_column, source_row, &locals.world_x, &locals.world_y);
            locals.saved_value_previous = 0;
            absolute_delta = integer_absolute((int)locals.column - (int)locals.world_x);
            absolute_delta_next = integer_absolute((int)locals.row[0] - (int)locals.world_y);
            locals.saved_value_candidate =
                ((short)(absolute_delta >> 3) + (short)(absolute_delta_next >> 2)) * 4;
            locals.saved_value_limit = locals.saved_value_previous + locals.saved_value_candidate;
            locals.saved_value_part = 0;
            locals.saved_value_saved = 0;
            pathfinding_term_next = 0;
            if (g_world_pathfinding_state_10 < 500) {
                bytes_copy_forward(&g_world_pathfinding_state_remaining +
                                       (uint32_t)g_world_pathfinding_state_10 * 0x14,
                                   (uint8_t *)&locals.target_node, 0x14);
                (&g_world_pathfinding_state_7)[(uint32_t)g_world_pathfinding_state_10 * 0x14] = 1;
                g_world_pathfinding_state_10 = g_world_pathfinding_state_10 + 1;
                pathfinding_term =
                    path_expand_neighbors((uint16_t *)&g_world_pathfinding_state_remaining,
                                          (uint32_t)&locals.current_node);
                pathfinding_term_next = 0;
                if (pathfinding_term != 0) {
                    pathfinding_term_next =
                        path_find_node(0, locals.column, locals.row[0], -0x7c322fc0);
                    if (pathfinding_term_next == 0xffff) {
                        bytes_copy_forward((uint8_t *)locals.search_node,
                                           &g_world_pathfinding_state_remaining, 0x14);
                        pathfinding_term_next = 0;
                        if (g_world_pathfinding_state_10 != 0) {
                            g_world_pathfinding_state_10 = g_world_pathfinding_state_10 - 1;
                            bytes_copy_forward(&g_world_pathfinding_state_remaining,
                                               &g_world_pathfinding_state_remaining +
                                                   (uint32_t)g_world_pathfinding_state_10 * 0x14,
                                               0x14);
                            bytes_fill(&g_world_pathfinding_state_remaining +
                                           (uint32_t)g_world_pathfinding_state_10 * 0x14,
                                       '\0', 0x14);
                            pathfinding_term = (uint32_t)g_world_pathfinding_state_limit;
                            (&g_world_pathfinding_state_7)[(uint32_t)g_world_pathfinding_state_10 *
                                                           0x14] = 0;
                            pathfinding_term_next = 0;
                            if (pathfinding_term < 500) {
                                bytes_copy_forward(&g_world_pathfinding_state +
                                                       pathfinding_term * 0x14,
                                                   (uint8_t *)locals.search_node, 0x14);
                                (&g_world_pathfinding_state_candidate)
                                    [(uint32_t)g_world_pathfinding_state_limit * 0x14] = 1;
                                g_world_pathfinding_state_limit =
                                    g_world_pathfinding_state_limit + 1;
                                while (true) {
                                    pathfinding_term_next = path_open_set_best(-0x7c322fc0);
                                    search_nodes =
                                        (uint16_t *)(&g_world_pathfinding_state_remaining +
                                                     pathfinding_term_next * 0x14);
                                    if (g_world_pathfinding_state_10 == 0)
                                        break;
                                    if (pathfinding_term_next == 0xffff) {
                                        return 0;
                                    }
                                    pathfinding_term = path_expand_neighbors(
                                        search_nodes, (uint32_t)&locals.current_node);
                                    if (pathfinding_term == 0) {
                                        return 0;
                                    }
                                    pathfinding_term = path_find_node(0, locals.column,
                                                                      locals.row[0], -0x7c322fc0);
                                    if (pathfinding_term != 0xffff) {
                                        pathfinding_term_next = path_reconstruct(
                                            &locals.target_node,
                                            (int)(&g_world_pathfinding_state_remaining +
                                                  pathfinding_term * 0x14),
                                            (uint16_t *)path_out, (uint8_t *)path_count_out,
                                            entity_kind);
                                        if (pathfinding_term_next == 0) {
                                            return 0;
                                        }
                                        return 1;
                                    }
                                    bytes_copy_forward((uint8_t *)locals.search_node,
                                                       (uint8_t *)search_nodes, 0x14);
                                    world_position = g_world_pathfinding_state_10 - 1;
                                    if (g_world_pathfinding_state_10 <= pathfinding_term_next) {
                                        return 0;
                                    }
                                    g_world_pathfinding_state_10 = world_position;
                                    bytes_copy_forward((uint8_t *)search_nodes,
                                                       &g_world_pathfinding_state_remaining +
                                                           (uint32_t)world_position * 0x14,
                                                       0x14);
                                    bytes_fill(&g_world_pathfinding_state_remaining +
                                                   (uint32_t)g_world_pathfinding_state_10 * 0x14,
                                               '\0', 0x14);
                                    pathfinding_term_next =
                                        (uint32_t)g_world_pathfinding_state_limit;
                                    (&g_world_pathfinding_state_7)
                                        [(uint32_t)g_world_pathfinding_state_10 * 0x14] = 0;
                                    if (499 < pathfinding_term_next) {
                                        return 0;
                                    }
                                    bytes_copy_forward(&g_world_pathfinding_state +
                                                           pathfinding_term_next * 0x14,
                                                       (uint8_t *)locals.search_node, 0x14);
                                    (&g_world_pathfinding_state_candidate)
                                        [(uint32_t)g_world_pathfinding_state_limit * 0x14] = 1;
                                    g_world_pathfinding_state_limit =
                                        g_world_pathfinding_state_limit + 1;
                                    path_expand_cardinal_neighbors(locals.search_node);
                                }
                                pathfinding_term_next = 0;
                            }
                        }
                    } else {
                        pathfinding_term_next = path_reconstruct(
                            &locals.target_node,
                            (int)(&g_world_pathfinding_state_remaining +
                                  pathfinding_term_next * 0x14),
                            (uint16_t *)path_out, (uint8_t *)path_count_out, entity_kind);
                        pathfinding_term_next = (uint32_t)(pathfinding_term_next != 0);
                    }
                }
            }
        }
    }
    return pathfinding_term_next;
}

/**
 * 从开启列表选择估计总代价最小的节点。
 */
static uint32_t path_open_set_best(int search_nodes)
{
    int shifted_value;
    uint32_t masked_value;
    uint32_t pathfinding_index;
    uint32_t pathfinding_term;
    uint32_t tile_value;

    pathfinding_term = (uint32_t)*(uint16_t *)(search_nodes + 10000);
    pathfinding_index = 0;
    tile_value = 0xffff;
    if (pathfinding_term != 0) {
        shifted_value = 0;
        do {
            tile_value = pathfinding_index;
            if (*(char *)((shifted_value + pathfinding_index) * 4 + search_nodes + 0xe) != '\0')
                break;
            pathfinding_index = pathfinding_index + 1 & 0xffff;
            shifted_value = pathfinding_index << 2;
            tile_value = 0xffff;
        } while (pathfinding_index < pathfinding_term);
    }
    masked_value = 0xffff;
    if (tile_value != 0xffff) {
        for (; masked_value = tile_value, pathfinding_index < pathfinding_term;
             pathfinding_index = pathfinding_index + 1 & 0xffff) {
            shifted_value = pathfinding_index * 0x14 + search_nodes;
            if ((*(char *)(shifted_value + 0xe) != '\0') &&
                (*(short *)(shifted_value + 0xc) <
                 *(short *)(masked_value * 0x14 + search_nodes + 0xc))) {
                masked_value = pathfinding_index;
            }
            tile_value = masked_value;
        }
    }
    return masked_value;
}

/**
 * 在搜索记录中查找指定坐标的节点。
 */
static uint32_t path_find_node(int reference_node, short column, short row, int search_nodes)
{
    int pathfinding_term;
    uint32_t pathfinding_index;

    if (reference_node == 0) {
        pathfinding_index = 0;
        if (*(uint16_t *)(search_nodes + 10000) != 0) {
            while (true) {
                pathfinding_term = pathfinding_index * 0x14 + search_nodes;
                if (((*(char *)(pathfinding_term + 0xe) != '\0') &&
                     (*(short *)(pathfinding_term + 4) == column)) &&
                    (*(short *)(pathfinding_term + 6) == row))
                    break;
                pathfinding_index = pathfinding_index + 1 & 0xffff;
                if (*(uint16_t *)(search_nodes + 10000) <= pathfinding_index) {
                    return 0xffff;
                }
            }
            return pathfinding_index;
        }
    } else {
        pathfinding_index = 0;
        if (*(uint16_t *)(search_nodes + 10000) != 0) {
            do {
                pathfinding_term = pathfinding_index * 0x14 + search_nodes;
                if (((*(char *)(pathfinding_term + 0xe) != '\0') &&
                     (*(short *)(reference_node + 4) == *(short *)(pathfinding_term + 4))) &&
                    (*(short *)(reference_node + 6) == *(short *)(pathfinding_term + 6))) {
                    return pathfinding_index;
                }
                pathfinding_index = pathfinding_index + 1 & 0xffff;
            } while (pathfinding_index < *(uint16_t *)(search_nodes + 10000));
        }
    }
    return 0xffff;
}

/**
 * 根据瓦片交错布局扩展相邻节点。
 */
static uint32_t path_expand_neighbors(uint16_t *search_nodes, uint32_t current_node)
{
    uint16_t world_position;
    uint32_t pathfinding_term;
    uint32_t pathfinding_term_next;
    uint32_t pathfinding_term_previous;
    uint32_t pathfinding_term_candidate;
    uint16_t column;

    pathfinding_term = path_relax_neighbor(*search_nodes, search_nodes[1] - 2, (int)search_nodes,
                                           (short *)current_node, '\x01');
    pathfinding_term_next = path_relax_neighbor(*search_nodes - 1, search_nodes[1],
                                                (int)search_nodes, (short *)current_node, '\x02');
    pathfinding_term_previous = path_relax_neighbor(
        *search_nodes + 1, search_nodes[1], (int)search_nodes, (short *)current_node, '\x03');
    pathfinding_term_candidate = path_relax_neighbor(
        *search_nodes, search_nodes[1] + 2, (int)search_nodes, (short *)current_node, '\x04');
    column = search_nodes[1];
    pathfinding_term_candidate = pathfinding_term & 1 & pathfinding_term_next &
                                 pathfinding_term_previous & pathfinding_term_candidate;
    if ((column & 1) == 0) {
        pathfinding_term_next = path_relax_neighbor(*search_nodes, column - 1, (int)search_nodes,
                                                    (short *)current_node, '\x05');
        pathfinding_term = path_relax_neighbor(*search_nodes + 1, search_nodes[1] - 1,
                                               (int)search_nodes, (short *)current_node, '\x06');
        pathfinding_term = pathfinding_term_candidate & pathfinding_term_next & pathfinding_term;
        pathfinding_term_next = path_relax_neighbor(*search_nodes, search_nodes[1] + 1,
                                                    (int)search_nodes, (short *)current_node, '\a');
        world_position = search_nodes[1];
        column = *search_nodes + 1;
    } else {
        pathfinding_term_next = path_relax_neighbor(
            *search_nodes - 1, column - 1, (int)search_nodes, (short *)current_node, '\x05');
        pathfinding_term = path_relax_neighbor(*search_nodes, search_nodes[1] - 1,
                                               (int)search_nodes, (short *)current_node, '\x06');
        pathfinding_term = pathfinding_term_candidate & pathfinding_term_next & pathfinding_term;
        pathfinding_term_next = path_relax_neighbor(*search_nodes - 1, search_nodes[1] + 1,
                                                    (int)search_nodes, (short *)current_node, '\a');
        world_position = search_nodes[1];
        column = *search_nodes;
    }
    pathfinding_term_previous = path_relax_neighbor(column, world_position + 1, (int)search_nodes,
                                                    (short *)current_node, '\b');
    return pathfinding_term & pathfinding_term_next & pathfinding_term_previous;
}

/**
 * 检查一个相邻节点并更新路径代价。
 * 修改状态：g_world_pathfinding_state_10。
 */
static uint32_t path_relax_neighbor(short column, short row, int search_nodes, short *parent_node,
                                    uint8_t entity_kind)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            short saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_column[4];
            short column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[6];
            short row;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[16];
            uint16_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[18];
            uint16_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[8];
            short saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[2];
            short saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[10];
            short saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[12];
            short saved_value_saved;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), column) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 12, "local record offset");
    uint32_t pathfinding_term;
    int absolute_delta;
    int absolute_delta_next;
    uint32_t pathfinding_result;

    if (((*parent_node != column) || (parent_node[1] != row)) &&
        (pathfinding_term = path_tile_walkable(column, row), pathfinding_term == 0)) {
        return 1;
    }
    bytes_fill((uint8_t *)&locals.saved_value, '\0', 0x14);
    switch (entity_kind) {
    case '\0':
        break;
    case '\x01':
        locals.column = *(short *)(search_nodes + 4);
        locals.row = *(short *)(search_nodes + 6) + -0x10;
        break;
    case '\x02':
        locals.row = *(short *)(search_nodes + 6);
        locals.column = *(short *)(search_nodes + 4) + -0x20;
        break;
    case '\x03':
        locals.row = *(short *)(search_nodes + 6);
        locals.column = *(short *)(search_nodes + 4) + 0x20;
        break;
    case '\x04':
        locals.column = *(short *)(search_nodes + 4);
        locals.row = *(short *)(search_nodes + 6) + 0x10;
        break;
    case '\x05':
        locals.row = *(short *)(search_nodes + 6);
        locals.column = *(short *)(search_nodes + 4) + -0x10;
        goto continue_pathfinding;
    case '\x06':
        locals.row = *(short *)(search_nodes + 6);
        locals.column = *(short *)(search_nodes + 4) + 0x10;
    continue_pathfinding:
        locals.row = locals.row + -8;
        break;
    case '\a':
        locals.row = *(short *)(search_nodes + 6);
        locals.column = *(short *)(search_nodes + 4) + -0x10;
        goto continue_pathfinding_next;
    case '\b':
        locals.row = *(short *)(search_nodes + 6);
        locals.column = *(short *)(search_nodes + 4) + 0x10;
    continue_pathfinding_next:
        locals.row = locals.row + 8;
        break;
    default:
        goto continue_pathfinding_previous;
    }
continue_pathfinding_previous:
    if(!path_segment_walkable((const uint16_t *)(uintptr_t)search_nodes,column,row,locals.column,locals.row))return 1;
    pathfinding_term = path_find_node(0, locals.column, locals.row, -0x7c322fc0);
    pathfinding_result = 1;
    if (pathfinding_term == 0xffff) {
        pathfinding_term = path_find_node(0, locals.column, locals.row, -0x7c341840);
        pathfinding_result = 1;
        if (pathfinding_term == 0xffff) {
            locals.saved_value_next = *(uint16_t *)(search_nodes + 4);
            locals.saved_value_previous = *(uint16_t *)(search_nodes + 6);
            if (entity_kind < 5) {
                locals.saved_value_candidate = *(short *)(search_nodes + 8) + 4;
            } else {
                locals.saved_value_candidate = *(short *)(search_nodes + 8) + 3;
            }
            locals.saved_value = column;
            locals.saved_value_limit = row;
            absolute_delta = integer_absolute((int)parent_node[2] - (int)locals.column);
            absolute_delta_next = integer_absolute((int)parent_node[3] - (int)locals.row);
            locals.saved_value_part =
                ((short)(absolute_delta >> 3) + (short)(absolute_delta_next >> 2)) * 4;
            locals.saved_value_saved = locals.saved_value_candidate + locals.saved_value_part;
            pathfinding_result = 0;
            if (g_world_pathfinding_state_10 < 500) {
                bytes_copy_forward(&g_world_pathfinding_state_remaining +
                                       (uint32_t)g_world_pathfinding_state_10 * 0x14,
                                   (uint8_t *)&locals.saved_value, 0x14);
                pathfinding_result = 1;
                (&g_world_pathfinding_state_7)[(uint32_t)g_world_pathfinding_state_10 * 0x14] = 1;
                g_world_pathfinding_state_10 = g_world_pathfinding_state_10 + 1;
            }
        }
    }
    return pathfinding_result;
}

/**
 * 扩展当前瓦片周边的基础方向节点。
 */
static uint32_t path_expand_cardinal_neighbors(uint16_t *search_node)
{
    uint16_t world_position;
    uint32_t pathfinding_result;
    uint16_t column;

    path_expand_diagonal_neighbors(*search_node, search_node[1] - 2, (int)search_node, '\x01');
    path_expand_diagonal_neighbors(*search_node - 1, search_node[1], (int)search_node, '\x02');
    path_expand_diagonal_neighbors(*search_node + 1, search_node[1], (int)search_node, '\x03');
    path_expand_diagonal_neighbors(*search_node, search_node[1] + 2, (int)search_node, '\x04');
    column = search_node[1];
    if ((column & 1) == 0) {
        path_expand_diagonal_neighbors(*search_node, column - 1, (int)search_node, '\x05');
        path_expand_diagonal_neighbors(*search_node + 1, search_node[1] - 1, (int)search_node,
                                       '\x06');
        path_expand_diagonal_neighbors(*search_node, search_node[1] + 1, (int)search_node, '\a');
        world_position = search_node[1];
        column = *search_node + 1;
    } else {
        path_expand_diagonal_neighbors(*search_node - 1, column - 1, (int)search_node, '\x05');
        path_expand_diagonal_neighbors(*search_node, search_node[1] - 1, (int)search_node, '\x06');
        path_expand_diagonal_neighbors(*search_node - 1, search_node[1] + 1, (int)search_node,
                                       '\a');
        world_position = search_node[1];
        column = *search_node;
    }
    pathfinding_result =
        path_expand_diagonal_neighbors(column, world_position + 1, (int)search_node, '\b');
    return pathfinding_result;
}

/**
 * 按交错行位置扩展斜向相邻节点。
 */
static uint32_t path_expand_diagonal_neighbors(short column, short row, int search_nodes,
                                               uint8_t entity_kind)
{
    uint16_t pathfinding_term;
    uint16_t pathfinding_term_next;
    short pathfinding_term_previous;
    uint16_t pathfinding_term_candidate;
    uint32_t pathfinding_term_limit;
    uint32_t tile_value;
    int pathfinding_term_part;
    short row_next;
    short column_next;

    pathfinding_term_limit = path_tile_walkable(column, row);
    if (pathfinding_term_limit == 0) {
        return 0;
    }
    switch (entity_kind) {
    case '\0':
        break;
    case '\x01':
        column_next = *(short *)(search_nodes + 4);
        row_next = *(short *)(search_nodes + 6) + -0x10;
        break;
    case '\x02':
        row_next = *(short *)(search_nodes + 6);
        column_next = *(short *)(search_nodes + 4) + -0x20;
        break;
    case '\x03':
        row_next = *(short *)(search_nodes + 6);
        column_next = *(short *)(search_nodes + 4) + 0x20;
        break;
    case '\x04':
        column_next = *(short *)(search_nodes + 4);
        row_next = *(short *)(search_nodes + 6) + 0x10;
        break;
    case '\x05':
        pathfinding_term_previous = *(short *)(search_nodes + 6);
        column_next = *(short *)(search_nodes + 4) + -0x10;
        goto continue_pathfinding;
    case '\x06':
        pathfinding_term_previous = *(short *)(search_nodes + 6);
        column_next = *(short *)(search_nodes + 4) + 0x10;
    continue_pathfinding:
        row_next = pathfinding_term_previous + -8;
        break;
    case '\a':
        pathfinding_term_previous = *(short *)(search_nodes + 6);
        column_next = *(short *)(search_nodes + 4) + -0x10;
        goto continue_pathfinding_next;
    case '\b':
        pathfinding_term_previous = *(short *)(search_nodes + 6);
        column_next = *(short *)(search_nodes + 4) + 0x10;
    continue_pathfinding_next:
        row_next = pathfinding_term_previous + 8;
        break;
    default:
        goto continue_pathfinding_previous;
    }
continue_pathfinding_previous:
    if(!path_segment_walkable((const uint16_t *)(uintptr_t)search_nodes,column,row,column_next,row_next))return 0;
    tile_value = path_find_node(0, column_next, row_next, -0x7c341840);
    pathfinding_term_limit = 0xffff;
    if ((tile_value == 0xffff) &&
        (pathfinding_term_limit = path_find_node(0, column_next, row_next, -0x7c322fc0),
         pathfinding_term_limit != 0xffff)) {
        if (entity_kind < 5) {
            pathfinding_term_candidate = *(short *)(search_nodes + 8) + 4;
        } else {
            pathfinding_term_candidate = *(short *)(search_nodes + 8) + 3;
        }
        pathfinding_term_part = pathfinding_term_limit * 0x14;
        pathfinding_term_limit = 0;
        if ((int)(uint32_t)pathfinding_term_candidate <
            (int)*(short *)(&g_world_pathfinding_state_4 + pathfinding_term_part)) {
            pathfinding_term = *(uint16_t *)(search_nodes + 6);
            pathfinding_term_next = *(uint16_t *)(search_nodes + 4);
            pathfinding_term_limit =
                (uint32_t)pathfinding_term_candidate +
                (uint32_t)*(uint16_t *)(&g_world_pathfinding_state_5 + pathfinding_term_part);
            *(short *)(&g_world_pathfinding_state_6 + pathfinding_term_part) =
                (short)pathfinding_term_limit;
            *(uint16_t *)(&g_world_pathfinding_state_8 + pathfinding_term_part) =
                pathfinding_term_next;
            *(uint16_t *)(&g_world_pathfinding_state_9 + pathfinding_term_part) = pathfinding_term;
            *(uint16_t *)(&g_world_pathfinding_state_4 + pathfinding_term_part) =
                pathfinding_term_candidate;
        }
    }
    return pathfinding_term_limit;
}

/**
 * 检查瓦片边界、图层和不可通行标志。
 */
static uint32_t path_tile_walkable(short column, short row)
{
    short *pathfinding_term;
    int world_position;
    int world_position_next;
    uint32_t pathfinding_result;

    world_position = (int)column;
    pathfinding_result = 0;
    world_position_next = (int)row;
    if ((((-1 < world_position) && (-1 < world_position_next)) &&
         (world_position <= (int)(FIELD2(g_map_dimensions_word, 2) - 1))) &&
        (world_position_next <= (int)(g_map_rows - 1))) {
        pathfinding_term =
            (short *)((world_position_next * (uint32_t)FIELD2(g_map_dimensions_word, 2) +
                       world_position) *
                          4 +
                      g_map_tiles);
        pathfinding_result = 1;
        if (((*pathfinding_term < 0) || (pathfinding_term[1] < 0)) ||
            ((pathfinding_term[1] & 0x2000U) != 0)) {
            pathfinding_result = 0;
        }
    }
    return pathfinding_result;
}

/**
 * 判断目标瓦片周围是否存在可通行节点。
 */
static uint32_t path_has_walkable_neighbor(short column, int row)
{
    int pathfinding_term;
    uint32_t pathfinding_result;
    uint32_t tile_value;
    uint32_t tile_value_next;
    uint32_t pathfinding_term_next;
    short row_next;
    short column_next;
    short column_previous;
    uint32_t tile_value_previous;

    pathfinding_term = row * 0x10000;
    tile_value_previous = pathfinding_term >> 0x10;
    pathfinding_result =
        path_tile_walkable(column, (short)((uint32_t)(pathfinding_term + -0x20000) >> 0x10));
    column_previous = column + -1;
    row_next = (short)((uint32_t)pathfinding_term >> 0x10);
    tile_value = path_tile_walkable(column_previous, row_next);
    column_next = column + 1;
    tile_value_next = path_tile_walkable(column_next, row_next);
    pathfinding_term_next =
        path_tile_walkable(column, (short)((tile_value_previous + 2) * 0x10000 >> 0x10));
    pathfinding_term_next =
        pathfinding_result | tile_value | tile_value_next | pathfinding_term_next;
    row_next = (short)((tile_value_previous - 1) * 0x10000 >> 0x10);
    if ((tile_value_previous & 1) == 0) {
        tile_value = path_tile_walkable(column, row_next);
        tile_value_next = path_tile_walkable(column_next, row_next);
        column_previous = (short)((tile_value_previous + 1) * 0x10000 >> 0x10);
        tile_value_previous = path_tile_walkable(column, column_previous);
        pathfinding_result = path_tile_walkable(column_next, column_previous);
        pathfinding_result = pathfinding_term_next | tile_value | tile_value_next |
                             tile_value_previous | pathfinding_result;
    } else {
        tile_value = path_tile_walkable(column_previous, row_next);
        tile_value_next = path_tile_walkable(column, row_next);
        column_next = (short)((tile_value_previous + 1) * 0x10000 >> 0x10);
        tile_value_previous = path_tile_walkable(column_previous, column_next);
        pathfinding_result = path_tile_walkable(column, column_next);
        pathfinding_result = pathfinding_term_next | tile_value | tile_value_next |
                             tile_value_previous | pathfinding_result;
    }
    return pathfinding_result;
}

/**
 * 沿父节点关系回溯并写出最终路径。
 * 修改状态：g_world_pathfinding_state_part, g_world_pathfinding_state_saved,
 * g_world_pathfinding_state_scaled, g_world_pathfinding_state_converted。
 */
static uint32_t path_reconstruct(short *target_node, int search_nodes, uint16_t *path_out,
                                 uint8_t *path_count_out, uint8_t entity_kind)
{
    uint16_t pathfinding_term;
    uint16_t world_position;
    uint32_t pathfinding_index;
    uint32_t masked_value;
    short pathfinding_term_next;
    int pathfinding_term_previous;
    short *pathfinding_term_candidate;
    uint32_t tile_value;

    *path_count_out = '\0';
    tile_value = (uint32_t)entity_kind;
    bytes_fill((uint8_t *)&g_world_pathfinding_state_part, 0xff, 2000);
    bytes_fill((uint8_t *)path_out, 0xff, 0x28);
    g_world_pathfinding_state_part = *(uint16_t *)(search_nodes + 4);
    g_world_pathfinding_state_saved = *(uint16_t *)(search_nodes + 6);
    pathfinding_index = path_find_node(0, *(short *)(search_nodes + 0x10),
                                       *(short *)(search_nodes + 0x12), -0x7c322fc0);
    if (pathfinding_index == 0xffff) {
        pathfinding_index = path_find_node(0, *(short *)(search_nodes + 0x10),
                                           *(short *)(search_nodes + 0x12), -0x7c341840);
        if (pathfinding_index == 0xffff) {
            return 0;
        }
        pathfinding_term_candidate =
            (short *)(&g_world_pathfinding_state + pathfinding_index * 0x14);
        g_world_pathfinding_state_scaled =
            *(uint16_t *)(&g_world_pathfinding_state_next + pathfinding_index * 0x14);
    } else {
        pathfinding_term_candidate =
            (short *)(&g_world_pathfinding_state_remaining + pathfinding_index * 0x14);
        g_world_pathfinding_state_scaled =
            *(uint16_t *)(&g_world_pathfinding_state_2 + pathfinding_index * 0x14);
    }
    pathfinding_term = g_world_pathfinding_state_saved;
    g_world_pathfinding_state_converted = pathfinding_term_candidate[3];
    pathfinding_index = 2;
    if ((*target_node == *pathfinding_term_candidate) &&
        (target_node[1] == pathfinding_term_candidate[1])) {
        path_out[2] = g_world_pathfinding_state_part;
        world_position = g_world_pathfinding_state_scaled;
        path_out[3] = pathfinding_term;
        pathfinding_term = g_world_pathfinding_state_converted;
        *path_out = world_position;
        path_out[1] = pathfinding_term;
        *path_count_out = '\x01';
    } else {
        do {
            masked_value = path_find_node(0, pathfinding_term_candidate[8],
                                          pathfinding_term_candidate[9], -0x7c322fc0);
            pathfinding_term_previous = masked_value * 0x14;
            if (masked_value == 0xffff) {
                masked_value = path_find_node(0, pathfinding_term_candidate[8],
                                              pathfinding_term_candidate[9], -0x7c341840);
                pathfinding_term_previous = masked_value * 0x14;
                pathfinding_term_candidate =
                    (short *)(&g_world_pathfinding_state + pathfinding_term_previous);
                if (masked_value == 0xffff) {
                    return 0;
                }
                (&g_world_pathfinding_state_part)[pathfinding_index * 2] =
                    *(uint16_t *)(&g_world_pathfinding_state_next + pathfinding_term_previous);
                (&g_world_pathfinding_state_saved)[pathfinding_index * 2] =
                    *(uint16_t *)(&g_world_pathfinding_state_previous + pathfinding_term_previous);
                pathfinding_term_next = *target_node;
            } else {
                pathfinding_term_candidate =
                    (short *)(&g_world_pathfinding_state_remaining + pathfinding_term_previous);
                (&g_world_pathfinding_state_part)[pathfinding_index * 2] =
                    *(uint16_t *)(&g_world_pathfinding_state_2 + pathfinding_term_previous);
                (&g_world_pathfinding_state_saved)[pathfinding_index * 2] =
                    *(uint16_t *)(&g_world_pathfinding_state_3 + pathfinding_term_previous);
                pathfinding_term_next = *target_node;
            }
            pathfinding_index = pathfinding_index + 1 & 0xffff;
        } while ((pathfinding_term_next != *pathfinding_term_candidate) ||
                 (target_node[1] != pathfinding_term_candidate[1]));
        if (tile_value < 2) {
            tile_value = 2;
        }
        if (10 < tile_value) {
            tile_value = 10;
        }
        masked_value = pathfinding_index - 1 & 0xffff;
        pathfinding_index = masked_value;
        do {
            pathfinding_term_previous = masked_value - pathfinding_index;
            pathfinding_term = (&g_world_pathfinding_state_part)[pathfinding_index * 2];
            (path_out + pathfinding_term_previous * 2)[1] =
                (&g_world_pathfinding_state_saved)[pathfinding_index * 2];
            path_out[pathfinding_term_previous * 2] = pathfinding_term;
            if (pathfinding_index == 0)
                break;
            pathfinding_index = pathfinding_index - 1 & 0xffff;
        } while (pathfinding_term_previous != tile_value - 1);
        *path_count_out = (uint8_t)pathfinding_term_previous;
    }
    return 1;
}
