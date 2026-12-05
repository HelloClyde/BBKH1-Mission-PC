/** @file rendering.c
 * world/rendering：按职责组织的原生 C 实现。
 */
#include "game/world/rendering.h"
#include "compat/data_layout.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/ui/character.h"
#include "game/world/map_loading.h"
#include "game/world/npcs.h"
#include "game/world/render_order.h"
#include "platform/runtime.h"
#include "platform/gpu_scene.h"
#include "platform/terrain.h"
#include "platform/map_view.h"
#include "platform/minimap.h"
#include "game/world/minimap_markers.h"
#include "platform/weather.h"
#include <string.h>

static uint32_t player_draw_transition_effect(void);
static uint32_t world_draw_entities(void);
static uint32_t world_draw_health_bars(void);
static uint32_t world_draw_entity_labels(void);
static uint32_t map_draw_objects(short viewport_x, short viewport_y);
static uint32_t map_sync_viewport(void);
static uint32_t map_draw_tile_region(short first_column, short first_row, short last_column,
                                     short last_row);

/**
 * 推进玩家转场效果的组合图片帧，并释放过期帧缓存。
 * 修改状态：g_actors_record_field_90。
 */
static uint32_t player_draw_transition_effect(void)
{
    uint32_t frame_index;

    frame_index = g_actors_record_field_90 & 0x7f;
    if ((char)g_actors_record_field_90 < '\0') {
        if (frame_index < 0xf) {
            world_draw_sprite_group(0x50, 0, 0, (uint16_t)frame_index, g_map_canvas);
            if (g_sdl_runtime.render_only)
                return frame_index;
            frame_index = g_actors_record_field_90 + 1 & 0x7f;
            g_actors_record_field_90 = (uint8_t)(g_actors_record_field_90 + 1);
            if ((&g_world_rendering_state_candidate)[frame_index] != '\0') {
                frame_index = (*h1_gui->image_release)(
                    (uint32_t)(&g_world_rendering_state_limit + frame_index * 0xc));
                (&g_world_rendering_state_candidate)[g_actors_record_field_90 & 0x7f] = 0;
            }
        } else {
            if (!g_sdl_runtime.render_only) g_actors_record_field_90 = 0;
            frame_index = 0;
        }
    }
    return frame_index;
}

/**
 * 根据资源帧描述绘制场景实体。
 */
static uint32_t world_draw_entities(void)
{
    uint16_t *rendering_term;
    int rendering_term_next;
    uint32_t frame_index;
    int world_position;
    int rendering_term_previous;
    uint32_t masked_value;
    int shifted_value;

    masked_value = 0;
    shifted_value = 0;
    do {
        rendering_term_next = shifted_value * 0x10 + masked_value * 0x15;
        rendering_term_previous = rendering_term_next * 8;
        if (((&g_enemies_id)[rendering_term_next * 4] != 0) &&
            ((&g_enemies_health)[rendering_term_next * 4] == 0)) {
            if ((&g_enemies_record_field_34)[rendering_term_previous] == '\0') {
                if (!g_sdl_runtime.render_only)
                    bytes_fill((uint8_t *)(&g_enemies_id + rendering_term_next * 4), '\0', 0x1a8);
            } else {
                if (!g_sdl_runtime.render_only)
                    (&g_enemies_record_field_34)[rendering_term_previous] =
                        (&g_enemies_record_field_34)[rendering_term_previous] + -1;
                rendering_term = (uint16_t *)entity_descriptor_get(
                    *(short *)(&g_enemies_record_field_44 + rendering_term_previous));
                if (rendering_term == (uint16_t *)0x0) {
                    return 0;
                }
                frame_index = 7;
                if (((&g_enemies_record_field_8)[rendering_term_previous] != '\x01') &&
                    (frame_index = 0x10,
                     (&g_enemies_record_field_8)[rendering_term_previous] != '\x03')) {
                    frame_index =
                        (uint32_t)(uint8_t)(&g_enemies_record_field_2d)[rendering_term_previous] +
                            (uint32_t)(uint8_t)(&g_enemies_record_field_2c)
                                    [rendering_term_previous] *
                                8 &
                        0xff;
                }
                rendering_term_next = ((((int)(short)(&g_enemies_world_x)[masked_value * 0x54 +
                                                                          shifted_value * 0x40] -
                                         (uint32_t)*rendering_term) -
                                        (uint32_t)g_camera_x) +
                                       -0x10) *
                                      0x10000;
                rendering_term_previous = rendering_term_next >> 0x10;
                shifted_value = ((((int)(short)(&g_enemies_world_y)[masked_value * 0x54 +
                                                                    shifted_value * 0x40] -
                                   (uint32_t)rendering_term[1]) -
                                  (uint32_t)g_camera_y) +
                                 -8) *
                                0x10000;
                world_position = shifted_value >> 0x10;
                if ((((rendering_term_previous < map_view_right(&g_sdl_runtime) + 1) && (world_position < map_view_bottom(&g_sdl_runtime) - 23)) &&
                     (map_view_left(&g_sdl_runtime) - 1 < (int)(rendering_term_previous + (uint32_t)rendering_term[2]))) &&
                    (map_view_top(&g_sdl_runtime) - 1 < (int)(world_position + (uint32_t)rendering_term[3]))) {
                    image_frame_draw((uint32_t)rendering_term[4], rendering_term[2],
                                     rendering_term[3], frame_index,
                                     (short)((uint32_t)rendering_term_next >> 0x10),
                                     (short)((uint32_t)shifted_value >> 0x10), g_map_canvas, 1);
                }
            }
        }
        frame_index = masked_value + 1;
        masked_value = frame_index & 0xffff;
        shifted_value = masked_value << 1;
    } while (masked_value < 0x32);
    return frame_index;
}

/**
 * 在场景实体附近绘制生命条及选中标记。
 */
static uint32_t world_draw_health_bars(void)
{
    short rendering_term;
    uint32_t top;
    int rendering_term_next;
    short world_position;
    int rendering_term_previous;
    int rendering_term_candidate;
    uint32_t x1;
    int shifted_value;
    short bottom;
    uint16_t *rendering_term_limit;
    uint32_t masked_value;
    int world_position_next;
    uint32_t color;

    masked_value = 0;
    shifted_value = 0;
    do {
        rendering_term_previous = shifted_value * 0x10 + masked_value * 0x15;
        rendering_term_candidate = rendering_term_previous * 8;
        if ((((&g_enemies_id)[rendering_term_previous * 4] != 0) &&
             (rendering_term_limit = &g_enemies_health + rendering_term_previous * 4,
              *rendering_term_limit != 0)) &&
            (top = entity_descriptor_get(
                 *(short *)(&g_enemies_record_field_44 + rendering_term_candidate)),
             top != 0)) {
            rendering_term_next =
                ((((uint32_t)(uint16_t)(&g_enemies_world_y)[rendering_term_previous * 4] -
                   (uint32_t)*(uint16_t *)(top + 2)) -
                  (uint32_t)g_camera_y) +
                 -0x1e) *
                0x10000;
            rendering_term_previous =
                ((uint32_t)(uint16_t)(&g_enemies_world_x)[rendering_term_previous * 4] -
                 (uint32_t)g_camera_x) *
                0x10000;
            world_position_next = rendering_term_previous >> 0x10;
            top = rendering_term_next >> 0x10;
            if (((&g_enemies_record_field_8)[rendering_term_candidate] == '\x01') ||
                ((&g_enemies_record_field_8)[rendering_term_candidate] == '\x03')) {
                if ((world_position_next + 30 >= map_view_left(&g_sdl_runtime) && world_position_next - 30 < map_view_right(&g_sdl_runtime)) &&
                    ((map_view_top(&g_sdl_runtime) - 1 < (int)(top + 7) && ((int)top < map_view_bottom(&g_sdl_runtime))))) {
                    if (*(uint16_t *)(&g_enemies_max_health + rendering_term_candidate) == 0) {
                        trap(7);
                    }
                    rendering_term = (short)(((uint32_t)*rendering_term_limit * 0x3c) /
                                             (uint32_t)*(uint16_t *)(&g_enemies_max_health +
                                                                     rendering_term_candidate)) +
                                     -0x1e;
                    goto continue_rendering;
                }
            } else if (((world_position_next + 20 >= map_view_left(&g_sdl_runtime) && world_position_next - 20 < map_view_right(&g_sdl_runtime)) &&
                        (map_view_top(&g_sdl_runtime) - 1 < (int)(top + 5))) &&
                       ((int)top < map_view_bottom(&g_sdl_runtime))) {
                if (*(uint16_t *)(&g_enemies_max_health + rendering_term_candidate) == 0) {
                    trap(7);
                }
                rendering_term = (short)(((uint32_t)*rendering_term_limit * 0x28) /
                                         (uint32_t)*(uint16_t *)(&g_enemies_max_health +
                                                                 rendering_term_candidate)) +
                                 -0x14;
            continue_rendering:
                bottom = (short)((uint32_t)rendering_term_next >> 0x10);
                world_position = (short)((uint32_t)rendering_term_previous >> 0x10);
                if (((&g_enemies_record_field_8)[shifted_value * 0x80 + masked_value * 0xa8] ==
                     '\x01') ||
                    ((&g_enemies_record_field_8)[shifted_value * 0x80 + masked_value * 0xa8] ==
                     '\x03')) {
                    (*h1_gui->rectangle_outline)(
                        (world_position_next + -0x1e) * 0x10000 >> 0x10, top,
                        (world_position_next + 0x1e) * 0x10000 >> 0x10,
                        (int)((top + 7) * 0x10000) >> 0x10, 0, 0, g_map_canvas);
                    bottom = bottom + 6;
                    world_position = world_position + -0x1d;
                    color = 0xaf00;
                } else {
                    (*h1_gui->rectangle_outline)(
                        (world_position_next + -0x14) * 0x10000 >> 0x10, top,
                        (world_position_next + 0x14) * 0x10000 >> 0x10,
                        (int)((top + 5) * 0x10000) >> 0x10, 0, 0, g_map_canvas);
                    color = 0xe6;
                    bottom = bottom + 4;
                    world_position = world_position + -0x13;
                }
                x1 = (world_position_next + rendering_term) * 0x10000 >> 0x10;
                top = (int)((top + 1) * 0x10000) >> 0x10;
                (*h1_gui->rectangle_fill)((int)world_position, top, x1, (int)bottom, color,
                                          g_map_canvas);
                (*h1_gui->line_draw)(x1, top, x1, (int)bottom, 0, 0, g_map_canvas);
            }
        }
        top = masked_value + 1;
        masked_value = top & 0xffff;
        shifted_value = masked_value << 1;
        if (0x31 < masked_value) {
            return top;
        }
    } while (true);
}

/**
 * 绘制场景实体名称等文字标签。
 */
static uint32_t world_draw_entity_labels(void)
{
    char rendering_flag;
    int rendering_term;
    uint32_t y;
    char *text;
    int text_length;
    uint32_t masked_value;
    uint32_t rendering_index;
    uint32_t x;

    rendering_index = 0;
    y = 0;
    do {
        rendering_term = y * 0x10 + rendering_index * 0x15;
        if (((((&g_enemies_id)[rendering_term * 4] != 0) &&
              ((&g_enemies_health)[rendering_term * 4] != 0)) &&
             (((&g_enemies_record_field_8)[rendering_term * 8] == '\x01' ||
               ((&g_enemies_record_field_8)[rendering_term * 8] == '\x03')))) &&
            (y = entity_descriptor_get(*(short *)(&g_enemies_record_field_44 + rendering_term * 8)),
             y != 0)) {
            text =
                (char *)resource_data_get((uint32_t)(uint16_t)(&g_enemies_id)[rendering_term * 4]);
            if (text == (char *)0x0) {
                return 0;
            }
            text_length = string_length(text);
            masked_value = text_length * 3 & 0xff;
            x = (int)((((uint32_t)(uint16_t)(&g_enemies_world_x)[rendering_term * 4] -
                        (uint32_t)g_camera_x) -
                       masked_value) *
                      0x10000) >>
                0x10;
            y = (int)(((((uint32_t)(uint16_t)(&g_enemies_world_y)[rendering_term * 4] -
                         (uint32_t)*(uint16_t *)(y + 2)) -
                        (uint32_t)g_camera_y) +
                       -0x14) *
                      0x10000) >>
                0x10;
            if (((((int)x < map_view_right(&g_sdl_runtime)) && ((int)y < map_view_bottom(&g_sdl_runtime))) && (map_view_left(&g_sdl_runtime) - 1 < (int)(x + masked_value * 2))) &&
                (map_view_top(&g_sdl_runtime) - 1 < (int)(y + 0xf))) {
                rendering_flag = text[0xc];
                text[0xc] = '\0';
                (*h1_gui->text_foreground_set)(0, g_map_canvas);
                (*h1_gui->text_draw_mode)((int)((x + 1) * 0x10000) >> 0x10,
                                          (int)((y + 1) * 0x10000) >> 0x10, (uint32_t)text,
                                          g_map_canvas, 1);
                (*h1_gui->text_foreground_set)(0x15f9fc, g_map_canvas);
                (*h1_gui->text_draw_mode)(x, y, (uint32_t)text, g_map_canvas, 1);
                text[0xc] = rendering_flag;
            }
        }
        rendering_index = rendering_index + 1 & 0xffff;
        y = rendering_index << 1;
    } while (rendering_index < 0x32);
    return y;
}

/**
 * 绘制地图中的静态物体和对应图片帧。
 */
static uint32_t map_draw_objects(short viewport_x, short viewport_y)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t world_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_y[2];
            uint16_t world_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), world_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_y) == 2, "local record offset");
    uint16_t *rendering_term;
    short *rendering_term_next;
    uint32_t tile_value;
    int rendering_term_previous;
    int rendering_term_candidate;
    int world_position;
    int rendering_term_limit;
    uint32_t frame_index;
    uint32_t rendering_index;

    rendering_index = 0;
    if ((uint16_t)g_world_map_loading_state_limit != 0) {
        do {
            rendering_term = (uint16_t *)entity_descriptor_get(
                *(short *)(rendering_index * 8 + g_world_map_loading_state_converted + 4));
            if (rendering_term == (uint16_t *)0x0) {
                return 0;
            }
            rendering_term_limit = rendering_index * 4;
            frame_index =
                (uint32_t)*(uint8_t *)(rendering_term_limit + g_world_map_loading_state_next);
            if (!g_sdl_runtime.render_only && ((uint8_t *)(rendering_term_limit + g_world_map_loading_state_next))[1] == 0) {
                frame_index = frame_index + 1 & 0xff;
                tile_value = image_count_grid_frames((uint32_t)rendering_term[4],
                                                     (uint32_t)rendering_term[2],
                                                     (uint32_t)rendering_term[3], 1);
                if (tile_value <= frame_index) {
                    frame_index = 0;
                    *(char *)(rendering_term_limit + g_world_map_loading_state_next + 1) =
                        (char)rendering_term[7];
                }
                if (*(char *)(rendering_term_limit + g_world_map_loading_state_next + 1) == '\0') {
                    *(uint8_t *)(rendering_term_limit + g_world_map_loading_state_next + 1) =
                        *(uint8_t *)((int)rendering_term + 0xf);
                }
                *(char *)(rendering_term_limit + g_world_map_loading_state_next) =
                    (char)frame_index;
            }
            rendering_term_next =
                (short *)(rendering_index * 8 + g_world_map_loading_state_converted);
            map_tile_to_world((int)*rendering_term_next, rendering_term_next[1],
                              (short *)&locals.world_x, (short *)locals.world_y);
            rendering_term_previous =
                (((uint32_t)locals.world_x - (int)viewport_x) - (uint32_t)*rendering_term) + -0x10;
            rendering_term_candidate = rendering_term_previous * 0x10000;
            world_position = rendering_term_candidate >> 0x10;
            rendering_term_limit =
                (((uint32_t)locals.world_y[0] - (int)viewport_y) - (uint32_t)rendering_term[1]) +
                -8;
            locals.world_x = (uint16_t)rendering_term_previous;
            locals.world_y[0] = (uint16_t)rendering_term_limit;
            if (world_position < map_view_right(&g_sdl_runtime) + 1) {
                rendering_term_limit = rendering_term_limit * 0x10000;
                rendering_term_previous = rendering_term_limit >> 0x10;
                if (((rendering_term_previous < map_view_bottom(&g_sdl_runtime) + 1) &&
                     (map_view_left(&g_sdl_runtime) - 1 < (int)(world_position + (uint32_t)rendering_term[2]))) &&
                    (map_view_top(&g_sdl_runtime) - 1 < (int)(rendering_term_previous + (uint32_t)rendering_term[3]))) {
                    image_frame_draw(
                        (uint32_t)rendering_term[4], rendering_term[2], rendering_term[3],
                        frame_index, (short)((uint32_t)rendering_term_candidate >> 0x10),
                        (short)((uint32_t)rendering_term_limit >> 0x10), g_map_canvas, 1);
                }
            }
            rendering_index = rendering_index + 1 & 0xffff;
        } while (rendering_index < (uint16_t)g_world_map_loading_state_limit);
    }
    return 0;
}

/**
 * 按视口变化滚动画布，补绘新增地图区域。
 * 修改状态：g_previous_camera_x, g_previous_camera_y。
 */
static uint32_t map_sync_viewport(void)
{
    /* 连续地表只替换背景合成；实体排序、原地图格和脚本仍使用原游戏流程。 */
    if (sdl_terrain_draw(&g_sdl_runtime, FIELD2(g_core_lifecycle_state_part, 2),
                         g_camera_x, g_camera_y, FIELD2(g_map_dimensions_word, 2), g_map_rows,
                         (const uint32_t *)(uintptr_t)g_map_tiles, g_scene_canvas)) {
        g_previous_camera_x = g_camera_x;
        g_previous_camera_y = g_camera_y;
        return (uint32_t)g_camera_x;
    }
    if (g_sdl_runtime.display.map_view_percent > 100) {
        uint16_t column, row;
        map_world_to_tile(g_camera_x + map_view_left(&g_sdl_runtime),
                          g_camera_y + map_view_top(&g_sdl_runtime), &column, &row);
        int first_column = (short)column - 3, first_row = ((short)row & ~3) - 6;
        sdl_canvas_clear(&g_sdl_runtime, g_map_canvas);
        map_draw_tile_region(first_column, first_row,
            first_column + (display_logical_width(&g_sdl_runtime) + 63) / 32 + 6,
            first_row + (display_logical_height(&g_sdl_runtime) + 31) / 8 + 12);
        (*h1_gui->canvas_copy)(g_scene_canvas, g_map_canvas);
        g_previous_camera_x = g_camera_x;
        g_previous_camera_y = g_camera_y;
        return (uint32_t)g_camera_x;
    }
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t first_column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_first_row[2];
            uint16_t first_row[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), first_column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), first_row) == 2, "local record offset");
    uint16_t first_row;
    int absolute_delta;
    uint16_t rendering_term;
    int rendering_term_next;
    uint32_t destination_x;
    uint32_t destination_y;
    short last_column;
    short last_row;

    map_world_to_tile(g_camera_x, g_camera_y, &locals.first_column, locals.first_row);
    rendering_term_next = (((short)locals.first_row[0] + 4 >> 2) + -1) * 4;
    rendering_term = locals.first_column - 1;
    absolute_delta = rendering_term_next + -2;
    locals.first_row[0] = (uint16_t)absolute_delta;
    if (g_map_redraw_required != 0) {
        last_column = locals.first_column + 0x11;
        last_row = (short)((uint32_t)((rendering_term_next + 0x28) * 0x10000) >> 0x10);
        first_row = (uint16_t)((uint32_t)(absolute_delta * 0x10000) >> 0x10);
        locals.first_column = rendering_term;
        goto continue_rendering_next;
    }
    destination_y = (int)(((uint32_t)g_previous_camera_y - (uint32_t)g_camera_y) * 0x10000) >> 0x10;
    destination_x = (int)(((uint32_t)g_previous_camera_x - (uint32_t)g_camera_x) * 0x10000) >> 0x10;
    locals.first_column = rendering_term;
    (*h1_gui->canvas_copy_region)(destination_x, destination_y, 0x1e0, 0x110, 0, 0, g_map_canvas,
                                  g_scene_canvas);
    if (((int)destination_y < 1) || (destination_x != 0)) {
        if ((-1 < (int)destination_y) || (destination_x != 0)) {
            if ((int)destination_x < 1) {
                first_row = locals.first_row[0];
                if (-1 < (int)destination_x)
                    goto continue_rendering_next;
                absolute_delta = integer_absolute(destination_x);
                rendering_term_next = (locals.first_column + 0x12) * 0x10000;
                last_column = (short)((uint32_t)rendering_term_next >> 0x10);
                last_row = locals.first_row[0] + 0x2a;
                absolute_delta = ((rendering_term_next >> 0x10) -
                                  ((9 - (0x21f - absolute_delta >> 6)) * 0x10000 >> 0xf)) +
                                 -2;
                locals.first_column = (uint16_t)absolute_delta;
                first_row = locals.first_row[0];
                if (destination_y == 0)
                    goto continue_rendering_next;
                map_draw_tile_region((short)((uint32_t)(absolute_delta * 0x10000) >> 0x10),
                                     locals.first_row[0], last_column, last_row);
                locals.first_column = rendering_term;
            } else {
                absolute_delta = integer_absolute(destination_x);
                last_row = locals.first_row[0] + 0x2a;
                last_column = (short)(((uint32_t)locals.first_column +
                                       ((absolute_delta + 0x3f) * 0x400 >> 0x10) * 2 + 2) *
                                          0x10000 >>
                                      0x10);
                first_row = locals.first_row[0];
                if (destination_y == 0)
                    goto continue_rendering_next;
                map_draw_tile_region(locals.first_column, locals.first_row[0], last_column,
                                     last_row);
            }
            if (-1 < (int)destination_y)
                goto continue_rendering;
        }
        absolute_delta = integer_absolute(destination_y);
        last_row = locals.first_row[0] + 0x2a;
        last_column = locals.first_column + 0x12;
        locals.first_row[0] =
            last_row - ((short)((0xb - (0x12f - absolute_delta >> 5)) * 0x10000 >> 0xe) + 4);
        first_row = locals.first_row[0];
    } else {
    continue_rendering:
        absolute_delta = integer_absolute(destination_y);
        last_column = locals.first_column + 0x12;
        last_row = (short)(((uint32_t)locals.first_row[0] +
                            ((absolute_delta + 0x1f) * 0x800 >> 0x10) * 4 + 4) *
                               0x10000 >>
                           0x10);
        first_row = locals.first_row[0];
    }
continue_rendering_next:
    map_draw_tile_region(locals.first_column, first_row, last_column, last_row);
    (*h1_gui->canvas_copy)(g_scene_canvas, g_map_canvas);
    g_previous_camera_x = g_camera_x;
    g_previous_camera_y = g_camera_y;
    return (uint32_t)g_camera_x;
}

/**
 * 遍历视口中的瓦片并提交绘制。
 * 修改状态：g_camera_x, g_camera_y。
 */
uint32_t map_draw_viewport_tiles(short viewport_x, short viewport_y)
{
    short world_position;
    uint32_t tile_value;
    short world_position_next;
    int column;

    column = (int)viewport_x;
    if ((column < 0) || ((int)(uint32_t)FIELD2(g_map_dimensions_word, 2) < column)) {
        column = 9;
        if (FIELD2(g_map_dimensions_word, 2) < 0x12) {
            column = (int)((FIELD2(g_map_dimensions_word, 2) - 0x12) * 0x8000) >> 0x10;
        }
    }
    if ((viewport_y < 0) || ((int)(uint32_t)g_map_rows < (int)viewport_y)) {
        viewport_y = 0x15;
        if (g_map_rows < 0x2a) {
            viewport_y = (short)((g_map_rows - 0x2a) * 0x8000 >> 0x10);
        }
    }
    map_tile_to_world(column, viewport_y, &g_camera_x, &g_camera_y);
    tile_value = (uint32_t)g_active_actor_slot;
    world_position_next = g_camera_x - g_world_rendering_state;
    world_position = g_camera_y - g_world_rendering_state_next;
    (&g_actors_world_y)[tile_value * 0x3ec] = g_camera_y;
    (&g_actors_world_x)[tile_value * 0x3ec] = g_camera_x;
    g_camera_x = world_position_next;
    g_camera_y = world_position;
    return 1;
}

/**
 * 将场景像素坐标转换为交错等距瓦片坐标。
 */
uint32_t map_world_to_tile(short world_x, short world_y, uint16_t *tile_x_out, uint16_t *tile_y_out)
{
    uint8_t rendering_term;
    int absolute_delta;
    int absolute_delta_next;
    uint32_t shifted_value;
    uint16_t shifted_value_next;
    int rendering_term_next;
    int rendering_term_previous;

    rendering_term_previous = (int)world_x;
    absolute_delta_next = rendering_term_previous + 0x1f;
    if (-1 < rendering_term_previous) {
        absolute_delta_next = rendering_term_previous;
    }
    rendering_term_next = (int)world_y;
    absolute_delta = integer_absolute(
        (rendering_term_previous + (absolute_delta_next >> 5) * -0x20) * 0x10000 >> 0x10);
    absolute_delta_next = rendering_term_next + 0xf;
    if (-1 < rendering_term_next) {
        absolute_delta_next = rendering_term_next;
    }
    absolute_delta_next = integer_absolute(
        (rendering_term_next + (absolute_delta_next >> 4) * -0x10) * 0x10000 >> 0x10);
    if (rendering_term_previous < 0) {
        rendering_term_previous = (rendering_term_previous + -0x1f) * 0x10000 >> 0x10;
    }
    rendering_term_previous = rendering_term_previous >> 5;
    if (rendering_term_next < 0) {
        rendering_term_next = (rendering_term_next + -0xf) * 0x10000 >> 0x10;
    }
    rendering_term =
        (&k_world_rendering_data)[(short)absolute_delta_next * 0x20 + (int)(short)absolute_delta];
    rendering_term_next = rendering_term_next >> 4;
    shifted_value_next = (uint16_t)rendering_term_next;
    if (rendering_term == 2) {
        shifted_value = rendering_term_next * 0x20000 - 0x10000;
        shifted_value_next = (uint16_t)(shifted_value >> 0x10);
    } else if (rendering_term < 3) {
        shifted_value = rendering_term_previous - 1;
        if (rendering_term == 1) {
            shifted_value = shifted_value * 0x10000;
            rendering_term_previous = (int)shifted_value >> 0x10;
            shifted_value_next = (uint16_t)((uint32_t)(rendering_term_next << 0x11) >> 0x10);
        }
    } else {
        shifted_value = rendering_term_next << 0x11;
        if (rendering_term != 3) {
            shifted_value = rendering_term_next * 0x20000;
            if (rendering_term != 4)
                goto continue_rendering;
            shifted_value = shifted_value + 0x10000;
        }
        shifted_value_next = (uint16_t)(shifted_value >> 0x10);
    }
continue_rendering:
    *tile_x_out = (uint16_t)rendering_term_previous;
    *tile_y_out = shifted_value_next;
    return shifted_value;
}

/**
 * 绘制指定瓦片范围内的地图图层。
 */
static uint32_t map_draw_tile_region(short first_column, short first_row, short last_column,
                                     short last_row)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            short world_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_world_y[2];
            short world_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), world_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), world_y) == 2, "local record offset");
    uint32_t column;
    uint32_t row;
    int rendering_term;
    uint32_t tile_value;

    row = (uint32_t)first_row;
    tile_value = (uint32_t)first_column;
    column = 0;
    do {
        if ((int)last_row <= (int)row) {
            return column;
        }
        if ((-1 < (int)row) && ((row & 1) == 0)) {
            column = (uint32_t)((int)tile_value < (int)last_column);
            if ((int)(g_map_rows - 1) < (int)row) {
                return column;
            }
            if (column != 0) {
                rendering_term = (tile_value + row * FIELD2(g_map_dimensions_word, 2)) * 4;
                column = tile_value;
                do {
                    if ((row & 3) == 0) {
                        if ((-1 < (int)column) && ((column & 1) == 0)) {
                        continue_rendering:
                            if ((int)(FIELD2(g_map_dimensions_word, 2) - 1) < (int)column)
                                break;
                            map_tile_to_world(column, (short)row, &locals.world_x, locals.world_y);
                            locals.world_x = (locals.world_x + -0x20) - g_camera_x;
                            locals.world_y[0] = (locals.world_y[0] + -8) - g_camera_y;
                            if (locals.world_x + 64 >= map_view_left(&g_sdl_runtime) && locals.world_x < map_view_right(&g_sdl_runtime)) {
                                image_frame_draw(
                                    (uint32_t)FIELD2(g_core_lifecycle_state_part, 2),
                                    (uint16_t)g_world_rendering_state_previous,
                                    FIELD2(g_world_rendering_state_previous, 2),
                                    *(uint16_t *)(rendering_term + g_map_tiles) & 0x7fff,
                                    locals.world_x, locals.world_y[0], g_map_canvas, 1);
                            }
                        }
                    } else if ((-1 < (int)column) && ((column & 1) != 0))
                        goto continue_rendering;
                    column = (uint32_t)(short)((short)column + 1);
                    rendering_term = rendering_term + 4;
                } while ((int)column < (int)last_column);
            }
        }
        column = (row + 1) * 0x10000;
        row = (int)column >> 0x10;
    } while (true);
}

/**
 * 将交错等距瓦片坐标转换为世界像素坐标。
 */
uint32_t map_tile_to_world(int column, short row, short *world_x_out, short *world_y_out)
{
    int world_position;

    world_position = (row + 1) / 2;
    *world_x_out = (short)((column << 0x10) >> 0xb) +
                   ((short)(row + 1) + (short)world_position * -2) * 0x10 + 0x10;
    *world_y_out = row * 8 + 8;
    return world_position * 2;
}

/**
 * 按绘制顺序合成地图、实体、名称和状态条，并提交画布。
 * 修改状态：g_camera_x, g_map_redraw_required, g_camera_y。
 */
uint32_t world_render_frame(void)
{
    int world_position;
    uint32_t rendering_term;
    int world_position_next;

    sdl_gpu_scene_begin(&g_sdl_runtime, g_map_canvas, g_scene_canvas);
    g_sdl_runtime.world_projection = 1;
    if(g_map_redraw_required)
        minimap_set_map(&g_sdl_runtime,g_map_resource_id,FIELD2(g_core_lifecycle_state_part,2),
            FIELD2(g_map_dimensions_word,2),g_map_rows,(const uint32_t *)(uintptr_t)g_map_tiles);
    if (g_sdl_runtime.rendered_map_view_percent != g_sdl_runtime.display.map_view_percent) {
        g_sdl_runtime.rendered_map_view_percent = g_sdl_runtime.display.map_view_percent;
        g_map_redraw_required = 1;
        if (g_sdl_runtime.trace_log)
            fprintf(g_sdl_runtime.trace_log, "MAP_VIEW_FRAME percent=%d logical=%dx%d\n",
                g_sdl_runtime.display.map_view_percent, display_logical_width(&g_sdl_runtime),
                display_logical_height(&g_sdl_runtime));
    }

    world_position_next = (int)g_camera_x;
    world_position = (int)g_camera_y;
    g_camera_x =
        (short)((uint32_t)(uint16_t)(&g_actors_world_x)[(uint32_t)g_active_actor_slot * 0x3ec] -
                (uint32_t)g_world_rendering_state);
    g_camera_y =
        (short)((uint32_t)(uint16_t)(&g_actors_world_y)[(uint32_t)g_active_actor_slot * 0x3ec] -
                (uint32_t)g_world_rendering_state_next);
    if ((((int)(((uint32_t)(uint16_t)(&g_actors_world_x)[(uint32_t)g_active_actor_slot * 0x3ec] -
                 (uint32_t)g_world_rendering_state) *
                0x10000) >>
              0x10 !=
          world_position_next) ||
         ((int)(((uint32_t)(uint16_t)(&g_actors_world_y)[(uint32_t)g_active_actor_slot * 0x3ec] -
                 (uint32_t)g_world_rendering_state_next) *
                0x10000) >>
              0x10 !=
          world_position)) ||
        (g_map_redraw_required != 0) || g_sdl_runtime.gpu_building) {
        if (g_sdl_runtime.gpu_building) g_map_redraw_required = 1;
        map_sync_viewport();
        g_map_redraw_required = 0;
    }
    (*h1_gui->canvas_copy)(g_map_canvas, g_scene_canvas);
    map_draw_objects(g_camera_x, g_camera_y);
    world_draw_entities();
    render_order_draw_objects(g_camera_x, g_camera_y);
    npcs_draw_names();
    world_draw_entity_labels();
    world_draw_health_bars();
    weather_set_scene(&g_sdl_runtime,g_map_resource_id,(int16_t)g_camera_x,(int16_t)g_camera_y,g_map_canvas);
    g_sdl_runtime.world_projection = 0;
    player_draw_transition_effect();
    character_draw_status_panel((int)(&g_actors_id + (uint32_t)g_active_actor_slot * 0x3ec));
    world_update_minimap_markers();
    minimap_draw(&g_sdl_runtime,g_map_canvas,
        (int16_t)(&g_actors_world_x)[(uint32_t)g_active_actor_slot*0x3ec],
        (int16_t)(&g_actors_world_y)[(uint32_t)g_active_actor_slot*0x3ec],
        (&g_actors_facing)[(uint32_t)g_active_actor_slot*0x7d8],(int16_t)g_camera_x,(int16_t)g_camera_y);
    rendering_term = (*h1_gui->canvas_copy)(0, g_map_canvas);
    sdl_gpu_scene_finish(&g_sdl_runtime, g_map_canvas);
    return rendering_term;
}

/**
 * 解析组合图片帧中的子图片，裁剪后绘制到目标画布。
 * @param resource_id 资源索引中的编号。
 * @param canvas 目标画布编号。
 */
uint32_t world_draw_sprite_group(uint16_t resource_id, short x, short y, uint16_t frame_index,
                                 uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint16_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            uint16_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[10];
            uint16_t byte_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[2];
            uint16_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[6];
            uint16_t saved_value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 6, "local record offset");
    uint8_t *allocation;
    uint32_t masked_value;
    uint8_t *allocation_next;
    int *rendering_term;
    uint16_t rendering_index;
    short rendering_term_next;
    int rendering_term_previous;
    int world_position;
    uint32_t rendering_term_candidate;
    uint32_t rendering_term_limit;
    short rendering_term_part;
    short rendering_term_saved;
    uint16_t *rendering_term_scaled;
    uint16_t *tile_value;
    uint32_t rendering_index_next;

    allocation = (uint8_t *)resource_data_get((uint32_t)resource_id);
    masked_value = 0;
    if (allocation != (uint8_t *)0x0) {
        bytes_copy_forward((uint8_t *)&locals.saved_value, allocation, 0xc);
        masked_value = 0;
        if (locals.saved_value_next < 0x65) {
            masked_value = 0;
            if (locals.byte_count < 0x65) {
                rendering_term_scaled = (uint16_t *)(allocation + 0xc);
                rendering_index = 0;
                tile_value = rendering_term_scaled;
                if (frame_index != 0) {
                    do {
                        rendering_index = rendering_index + 1;
                        rendering_term_scaled =
                            rendering_term_scaled + (uint32_t)*rendering_term_scaled * 10 + 1;
                        tile_value = rendering_term_scaled;
                    } while (rendering_index < frame_index);
                }
                for (; rendering_index < locals.saved_value_next;
                     rendering_index = rendering_index + 1) {
                    rendering_term_scaled =
                        rendering_term_scaled + (uint32_t)*rendering_term_scaled * 10 + 1;
                }
                allocation = (uint8_t *)(*h1_gui->heap_allocate)((uint32_t)locals.byte_count << 1);
                masked_value = 0;
                if (allocation != (uint8_t *)0x0) {
                    bytes_copy_forward(allocation, (uint8_t *)rendering_term_scaled,
                                       (uint32_t)locals.byte_count << 1);
                    masked_value = (uint32_t)*tile_value;
                    allocation_next = allocation;
                    if (masked_value != 0) {
                        allocation_next = (uint8_t *)(*h1_gui->heap_allocate)(masked_value * 0x14);
                        if (allocation_next == (uint8_t *)0x0) {
                        continue_rendering:
                            (*h1_gui->heap_release)((uint32_t)allocation);
                            return 0;
                        }
                        bytes_copy_forward(allocation_next, (uint8_t *)(tile_value + 1),
                                           masked_value * 0x14);
                        rendering_index_next = 1;
                        if (masked_value != 0) {
                            world_position = -1;
                            do {
                                world_position = masked_value + world_position;
                                rendering_term = (int *)(allocation_next + world_position * 0x14);
                                rendering_term_candidate = (uint32_t)locals.saved_value;
                                rendering_term_previous = *rendering_term + -100;
                                if ((((rendering_term_previous <= (int)rendering_term_candidate) &&
                                      (rendering_term_limit = (uint32_t)locals.saved_value_previous,
                                       -1 < *rendering_term + rendering_term[2] + -100)) &&
                                     (rendering_term[1] + -100 <= (int)rendering_term_limit)) &&
                                    (-1 < rendering_term[1] + rendering_term[3] + -100)) {
                                    rendering_term_saved = 0;
                                    if (rendering_term_previous < 0) {
                                        rendering_term_saved = 100 - (short)*rendering_term;
                                    }
                                    rendering_term_part = 0;
                                    if (*(int *)(allocation_next + world_position * 0x14 + 4) +
                                            -100 <
                                        0) {
                                        rendering_term_part =
                                            100 -
                                            *(short *)(allocation_next + world_position * 0x14 + 4);
                                    }
                                    rendering_term_scaled =
                                        (uint16_t *)(allocation_next + world_position * 0x14);
                                    if ((int)rendering_term_candidate <
                                        *(int *)rendering_term_scaled +
                                            *(int *)(rendering_term_scaled + 4) + -100) {
                                        rendering_index = (uint16_t)(((rendering_term_candidate -
                                                                       *rendering_term_scaled) +
                                                                      100) *
                                                                         0x10000 >>
                                                                     0x10);
                                    } else {
                                        rendering_index = rendering_term_scaled[4];
                                    }
                                    if ((int)rendering_term_limit <
                                        *(int *)(allocation_next + world_position * 0x14 + 4) +
                                            *(int *)(allocation_next + world_position * 0x14 +
                                                     0xc) +
                                            -100) {
                                        rendering_term_next =
                                            (short)(((rendering_term_limit -
                                                      *(uint16_t *)(allocation_next +
                                                                    world_position * 0x14 + 4)) +
                                                     100) *
                                                        0x10000 >>
                                                    0x10);
                                    } else {
                                        rendering_term_next = *(
                                            short *)(allocation_next + world_position * 0x14 + 0xc);
                                    }
                                    rendering_term_candidate = image_frame_draw(
                                        (uint32_t)*(uint16_t *)(allocation +
                                                                *(int *)(allocation_next +
                                                                         world_position * 0x14 +
                                                                         0x10) *
                                                                    2),
                                        rendering_index - rendering_term_saved,
                                        rendering_term_next - rendering_term_part, 0, x, y, canvas,
                                        1);
                                    if (rendering_term_candidate == 0) {
                                        (*h1_gui->heap_release)((uint32_t)allocation);
                                        allocation = allocation_next;
                                        goto continue_rendering;
                                    }
                                }
                                rendering_index_next = rendering_index_next + 1 & 0xffff;
                                world_position = -rendering_index_next;
                            } while (rendering_index_next <= masked_value);
                        }
                        (*h1_gui->heap_release)((uint32_t)allocation);
                    }
                    (*h1_gui->heap_release)((uint32_t)allocation_next);
                    masked_value =
                        (uint32_t)locals.saved_value_next * (locals.saved_value_candidate / 100) &
                        0xffff;
                }
            }
        }
    }
    return masked_value;
}
