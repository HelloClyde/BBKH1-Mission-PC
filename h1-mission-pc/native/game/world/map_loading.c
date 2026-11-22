/** @file map_loading.c
 * world/map_loading：按职责组织的原生 C 实现。
 */
#include "game/world/map_loading.h"
#include "compat/data_layout.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/world/movement.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"
#include "platform/minimap.h"
#include "platform/runtime.h"

static uint32_t map_load(uint16_t map_id);
static uint32_t map_prepare_object_frames(void);
static uint32_t world_spawn_map_object(void);

/**
 * 执行地图切换脚本，重建图层、实体和场景资源。
 * 修改状态：g_selected_resource, g_scene_script_flag, g_script_opcodes_world_state, g_script_mode。
 */
/* WARNING: Removing unreachable block (ram,0x83c2b614) */
/* WARNING: Removing unreachable block (ram,0x83c2b518) */
/* WARNING: Removing unreachable block (ram,0x83c2b400) */
/* WARNING: Removing unreachable block (ram,0x83c2b254) */
/* WARNING: Removing unreachable block (ram,0x83c2b108) */
/* WARNING: Removing unreachable block (ram,0x83c2b164) */
/* WARNING: Removing unreachable block (ram,0x83c2b39c) */
/* WARNING: Removing unreachable block (ram,0x83c2b4a8) */
/* WARNING: Removing unreachable block (ram,0x83c2b58c) */
/* WARNING: Removing unreachable block (ram,0x83c2b690) */

uint32_t map_enter(uint16_t map_id, short x, short y)
{
    int wait_ticks;
    uint32_t entry_index;
    int map_loading_term;
    int map_loading_term_next;
    uint32_t masked_value;
    uint32_t map_loading_index;
    uint32_t resource_id;
    uint32_t resource_id_next;

    entry_index = (uint32_t)g_script_opcodes_world_state;
    if (entry_index == 0) {
        entry_index = 1;
        g_script_opcodes_world_state = 1;
    }
    if (0x50 < entry_index) {
        g_script_opcodes_world_state = 0x50;
        entry_index = 0x50;
    }
    wait_ticks = (int)(entry_index - 1) >> 0x1f;
    map_loading_term = (int)(entry_index - 1) / 0x14 + wait_ticks;
    map_loading_term_next = map_loading_term - wait_ticks;
    if (map_loading_term_next == 1) {
        entry_index = 0x20;
    } else if (map_loading_term_next < 2) {
        if (map_loading_term != wait_ticks) {
        continue_map_loading:
            g_selected_resource = 0;
            goto continue_map_loading_next;
        }
        entry_index = 0x1f;
    } else if (map_loading_term_next == 2) {
        entry_index = 0x21;
    } else {
        if (map_loading_term_next != 3)
            goto continue_map_loading;
        entry_index = 0x22;
    }
    script_run_resource(99, '\x01', entry_index);
continue_map_loading_next:
    resource_id_next = (uint32_t)g_selected_resource;
    script_run_resource(99, '\x01', 0x23);
    resource_id = (uint32_t)g_selected_resource;
    image_draw(resource_id_next, 0, 0, 0x1e0, 0x110, 0, 0, 0, 0);
    image_draw(resource_id, 0xa5, 0xf8, 0xf, 4, 0, 0, 0, 0);
    entry_index = runtime_random();
    map_loading_index = 0;
    wait_ticks = integer_absolute((int)entry_index % 5);
    dialog_wait_key(wait_ticks);
    world_release_entity_cache();
    image_draw(resource_id, 0xb4, 0xf8, 0xf, 4, 0, 0, 0, 0);
    entry_index = runtime_random();
    wait_ticks = integer_absolute((int)entry_index % 5);
    dialog_wait_key(wait_ticks);
    wait_ticks = 0;
    do {
        bytes_fill((uint8_t *)(&g_npcs_id + map_loading_index * 0xe + wait_ticks * 0x10), '\0',
                   0x5c);
        map_loading_index = map_loading_index + 1 & 0xffff;
        wait_ticks = map_loading_index << 1;
    } while (map_loading_index < 0x14);
    entry_index = 0;
    do {
        bytes_fill((uint8_t *)(&g_enemies_id + entry_index * 0xd4), '\0', 0x1a8);
        entry_index = entry_index + 1 & 0xffff;
    } while (entry_index < 0x32);
    bytes_fill(&g_skills_casting_state, '\0', 12000);
    image_draw(resource_id, 0xc3, 0xf8, 0xf, 4, 0, 0, 0, 0);
    entry_index = runtime_random();
    wait_ticks = integer_absolute((int)entry_index % 5);
    dialog_wait_key(wait_ticks);
    g_scene_script_flag = 0;
    g_script_mode = 0;
    entry_index = 0;
    wait_ticks = 0;
    do {
        wait_ticks = wait_ticks * 4 + entry_index * -5;
        map_loading_term = wait_ticks * 8;
        (&g_actors_record_field_ab)[map_loading_term] = 10;
        (&g_actors_selected_skill)[map_loading_term] = 0;
        (&g_actors_record_field_aa)[map_loading_term] = 1;
        (&g_actors_record_field_89)[map_loading_term] = 0;
        (&g_actors_record_field_7ab)[map_loading_term] = 0;
        (&g_actors_spirit_regen_amount)[map_loading_term] = 0;
        (&g_actors_record_field_a0)[map_loading_term] = 1;
        map_loading_index = 0;
        do {
            map_loading_term_next = map_loading_term + map_loading_index * 0x48;
            masked_value = map_loading_index + 1 & 0xff;
            (&g_actors_record_field_208)[map_loading_term_next] = 0;
            (&g_actors_record_field_20a)[map_loading_term_next] = 0;
            (&g_actors_record_field_206)[map_loading_index * 0x24 + wait_ticks * 4] = 0;
            map_loading_index = masked_value;
        } while (masked_value < 0x14);
        entry_index = entry_index + 1 & 0xff;
        wait_ticks = entry_index << 6;
    } while (entry_index < 5);
    bytes_fill((uint8_t *)&g_audio_playback_state_scaled, '\0', 80000);
    image_draw(resource_id, 0xd2, 0xf8, 0xf, 4, 0, 0, 0, 0);
    entry_index = runtime_random();
    wait_ticks = integer_absolute((int)entry_index % 5);
    dialog_wait_key(wait_ticks);
    image_draw(resource_id, 0xe1, 0xf8, 0xf, 4, 0, 0, 0, 0);
    entry_index = runtime_random();
    wait_ticks = integer_absolute((int)entry_index % 5);
    dialog_wait_key(wait_ticks);
    entry_index = map_load(map_id);
    map_loading_index = 0;
    if (entry_index != 0) {
        image_draw(resource_id, 0xf0, 0xf8, 0xf, 4, 0, 0, 0, 0);
        entry_index = runtime_random();
        wait_ticks = integer_absolute((int)entry_index % 5);
        dialog_wait_key(wait_ticks);
        map_draw_viewport_tiles(x, y);
        image_draw(resource_id, 0xff, 0xf8, 0xf, 4, 0, 0, 0, 0);
        entry_index = runtime_random();
        wait_ticks = integer_absolute((int)entry_index % 5);
        dialog_wait_key(wait_ticks);
        entry_index = map_prepare_object_frames();
        map_loading_index = 0;
        if (entry_index != 0) {
            image_draw(resource_id, 0x10e, 0xf8, 0xf, 4, 0, 0, 0, 0);
            entry_index = runtime_random();
            wait_ticks = integer_absolute((int)entry_index % 5);
            dialog_wait_key(wait_ticks);
            entry_index = render_order_initialize(
                FIELD2(g_world_map_loading_state_candidate, 2) + 0x36b, 15000);
            map_loading_index = 0;
            if (entry_index != 0) {
                image_draw(resource_id, 0x11d, 0xf8, 0xf, 4, 0, 0, 0, 0);
                entry_index = runtime_random();
                wait_ticks = integer_absolute((int)entry_index % 5);
                dialog_wait_key(wait_ticks);
                entry_index = world_spawn_map_object();
                map_loading_index = 0;
                if (entry_index != 0) {
                    image_draw(resource_id, 300, 0xf8, 0xf, 4, 0, 0, 0, 0);
                    entry_index = runtime_random();
                    wait_ticks = integer_absolute((int)entry_index % 5);
                    dialog_wait_key(wait_ticks);
                    if ((&g_image_is_decoded)[resource_id_next] != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + resource_id_next * 0xc));
                        (&g_image_is_decoded)[resource_id_next] = '\0';
                    }
                    if ((&g_image_is_decoded)[resource_id] != '\0') {
                        (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                        (&g_image_is_decoded)[resource_id] = '\0';
                    }
                    map_loading_index = 1;
                }
            }
        }
    }
    return map_loading_index;
}

/**
 * 读取地图资源并初始化图层与瓦片记录。
 * 修改状态：g_script_error, g_map_redraw_required, g_map_tiles, g_world_map_loading_state_scaled。
 */
static uint32_t map_load(uint16_t map_id)
{
    uint32_t *map_loading_term;
    uint32_t *tile_value;
    uint32_t byte_count;
    uint32_t world_position;
    uint32_t world_position_next;
    uint32_t world_position_previous;
    uint32_t *map_loading_term_next;
    uint32_t byte_count_next;

    map_loading_term_next = &g_core_lifecycle_state_part;
    map_release();
    g_map_redraw_required = 1;
    bytes_fill((uint8_t *)&g_core_lifecycle_state_part, '\0', 0x24);
    g_map_tiles = (uint8_t *)0x0;
    g_world_map_loading_state_scaled = (uint8_t *)0x0;
    map_loading_term = (uint32_t *)resource_data_get((uint32_t)map_id);
    if (map_loading_term == (uint32_t *)0x0) {
        dialog_notice_show(0x83c6bb80, 100, 0);
        byte_count = 0;
    } else {
        tile_value = map_loading_term;
        do {
            world_position = tile_value[1];
            world_position_next = tile_value[2];
            world_position_previous = tile_value[3];
            *map_loading_term_next = *tile_value;
            map_loading_term_next[1] = world_position;
            map_loading_term_next[2] = world_position_next;
            map_loading_term_next[3] = world_position_previous;
            tile_value = tile_value + 4;
            map_loading_term_next = map_loading_term_next + 4;
        } while (tile_value != map_loading_term + 8);
        *map_loading_term_next = *tile_value;
        byte_count_next = (uint32_t)FIELD2(g_map_dimensions_word, 2) * (uint32_t)g_map_rows * 4;
        byte_count = 0;
        if (byte_count_next != 0) {
            g_map_tiles = (uint8_t *)(*h1_gui->heap_allocate)(byte_count_next);
            byte_count = 0;
            if (g_map_tiles != (uint8_t *)0x0) {
                bytes_copy_forward(g_map_tiles, (uint8_t *)(map_loading_term + 9), byte_count_next);
                byte_count = (uint32_t)FIELD2(g_world_map_loading_state_candidate, 2) << 3;
                if (FIELD2(g_world_map_loading_state_candidate, 2) != 0) {
                    g_world_map_loading_state_scaled =
                        (uint8_t *)(*h1_gui->heap_allocate)(byte_count);
                    if (g_world_map_loading_state_scaled == (uint8_t *)0x0) {
                        g_script_error = 2;
                        return 0;
                    }
                    bytes_copy_forward(
                        g_world_map_loading_state_scaled,
                        (uint8_t *)((int)map_loading_term + g_world_map_loading_state_part),
                        byte_count);
                }
                byte_count = (uint32_t)(uint16_t)g_world_map_loading_state_limit << 3;
                if ((uint16_t)g_world_map_loading_state_limit != 0) {
                    g_world_map_loading_state_converted =
                        (uint8_t *)(*h1_gui->heap_allocate)(byte_count);
                    if (g_world_map_loading_state_converted == (uint8_t *)0x0) {
                        return 0;
                    }
                    bytes_copy_forward(
                        g_world_map_loading_state_converted,
                        (uint8_t *)((int)map_loading_term + g_world_map_loading_state_saved),
                        byte_count);
                }
                minimap_set_map(&g_sdl_runtime,map_id,FIELD2(g_core_lifecycle_state_part,2),
                    FIELD2(g_map_dimensions_word,2),g_map_rows,(const uint32_t *)(uintptr_t)g_map_tiles);
                resource_release((uint32_t)map_id);
                byte_count = 1;
            }
        }
    }
    return byte_count;
}

/**
 * 释放当前地图图层和临时瓦片缓存。
 * 修改状态：g_world_map_loading_state, g_map_redraw_required, g_world_map_loading_state_next,
 * g_map_tiles。
 */
uint32_t map_release(void)
{
    minimap_clear_map(&g_sdl_runtime);
    if (g_map_tiles != 0) {
        (*h1_gui->heap_release)(g_map_tiles);
        g_map_tiles = 0;
    }
    if (g_world_map_loading_state_scaled != 0) {
        (*h1_gui->heap_release)(g_world_map_loading_state_scaled);
        g_world_map_loading_state_scaled = 0;
    }
    if (g_world_map_loading_state_converted != 0) {
        (*h1_gui->heap_release)(g_world_map_loading_state_converted);
        g_world_map_loading_state_converted = 0;
    }
    if (g_world_map_loading_state != 0) {
        (*h1_gui->heap_release)(g_world_map_loading_state);
        g_world_map_loading_state = 0;
    }
    if (g_world_map_loading_state_next != 0) {
        (*h1_gui->heap_release)(g_world_map_loading_state_next);
        g_world_map_loading_state_next = 0;
    }
    g_map_redraw_required = 1;
    return 1;
}

/**
 * 为地图物件准备资源帧描述。
 * 修改状态：g_world_map_loading_state_next。
 */
static uint32_t map_prepare_object_frames(void)
{
    uint8_t *map_loading_term;
    uint32_t map_loading_term_next;
    int world_position;
    int map_loading_term_previous;
    int map_loading_term_candidate;
    uint32_t map_loading_index;

    map_loading_term_next = 1;
    if ((uint16_t)g_world_map_loading_state_limit != 0) {
        g_world_map_loading_state_next =
            (*h1_gui->heap_allocate)((uint32_t)(uint16_t)g_world_map_loading_state_limit << 2);
        map_loading_term_next = 0;
        if (g_world_map_loading_state_next != 0) {
            map_loading_index = 0;
            if ((uint16_t)g_world_map_loading_state_limit == 0) {
                map_loading_term_next = 1;
            } else {
                do {
                    map_loading_term_candidate = map_loading_index * 8;
                    map_loading_term_next =
                        entity_descriptor_get(*(short *)(map_loading_term_candidate +
                                                         g_world_map_loading_state_converted + 4));
                    map_loading_term_previous = map_loading_index * 4;
                    if (map_loading_term_next == 0) {
                        return 0;
                    }
                    world_position =
                        map_loading_term_candidate + g_world_map_loading_state_converted;
                    map_loading_term =
                        (uint8_t *)(map_loading_term_previous + g_world_map_loading_state_next);
                    *(uint16_t *)(map_loading_term + 2) = *(uint16_t *)(world_position + 4);
                    *map_loading_term = *(uint8_t *)(world_position + 6);
                    if (*(char *)(map_loading_term_next + 0x10) == '\x01') {
                        *(uint8_t *)(map_loading_term_previous + g_world_map_loading_state_next +
                                     1) = 0xff;
                    } else {
                        *(uint8_t *)(map_loading_term_previous + g_world_map_loading_state_next +
                                     1) = *(uint8_t *)(map_loading_term_candidate +
                                                       g_world_map_loading_state_converted + 7);
                    }
                    map_loading_index = map_loading_index + 1 & 0xffff;
                    map_loading_term_next = 1;
                } while (map_loading_index < (uint16_t)g_world_map_loading_state_limit);
            }
        }
    }
    return map_loading_term_next;
}

/**
 * 释放当前场景实体描述缓存。
 * 修改状态：g_world_map_loading_state_previous。
 */
uint32_t world_release_entity_cache(void)
{
    uint32_t inherited_result;
    uint32_t allocation;
    uint32_t tile_value;
    uint32_t map_loading_index;

    tile_value = (uint32_t)g_world_map_loading_state_previous;
    map_loading_index = 0;
    if (tile_value != 0) {
        inherited_result = 0;
        do {
            allocation = *(uint32_t *)((int)&g_world_map_loading_state_2 + inherited_result);
            if (allocation != 0) {
                (*h1_gui->heap_release)(allocation);
                tile_value = (uint32_t)g_world_map_loading_state_previous;
                *(uint32_t *)((int)&g_world_map_loading_state_2 + inherited_result) = 0;
            }
            map_loading_index = map_loading_index + 1 & 0xffff;
            inherited_result = map_loading_index << 3;
        } while (map_loading_index < tile_value);
    }
    g_world_map_loading_state_previous = 0;
    return inherited_result;
}

/**
 * 按资源编号取得实体外观、碰撞与动画描述。
 * @param resource_id 资源索引中的编号。
 * 修改状态：g_world_map_loading_state_previous。
 */
uint32_t entity_descriptor_get(short resource_id)
{
    int shifted_value;
    uint8_t *map_loading_term;
    uint32_t tile_value;
    uint32_t allocation;
    uint32_t map_loading_index;

    allocation = (uint32_t)g_world_map_loading_state_previous;
    map_loading_index = 0;
    if (allocation < 800) {
        map_loading_index = 0;
        if (allocation != 0) {
            shifted_value = 0;
            do {
                map_loading_index = map_loading_index + 1 & 0xffff;
                if ((uint32_t)*(uint16_t *)((int)&g_world_map_loading_state_3 + shifted_value) ==
                    (uint32_t)(uint16_t)resource_id) {
                    return *(uint32_t *)((int)&g_world_map_loading_state_2 + shifted_value);
                }
                shifted_value = map_loading_index << 3;
            } while (map_loading_index < allocation);
        }
        map_loading_term = (uint8_t *)resource_data_get((uint32_t)(uint16_t)resource_id);
        map_loading_index = 0;
        if (map_loading_term != (uint8_t *)0x0) {
            map_loading_index = (uint32_t)g_world_map_loading_state_previous;
            allocation = (*h1_gui->heap_allocate)((uint32_t)map_loading_term[0x11] * 4 + 0x14);
            tile_value = (uint32_t)g_world_map_loading_state_previous;
            (&g_world_map_loading_state_2)[map_loading_index * 2] = allocation;
            map_loading_index = 0;
            if ((uint8_t *)(&g_world_map_loading_state_2)[tile_value * 2] != (uint8_t *)0x0) {
                bytes_copy_forward((uint8_t *)(&g_world_map_loading_state_2)[tile_value * 2],
                                   map_loading_term, (uint32_t)map_loading_term[0x11] * 4 + 0x14);
                map_loading_index =
                    *(uint32_t *)(&g_world_map_loading_state_remaining +
                                  (uint32_t)(uint16_t)(g_world_map_loading_state_previous + 1) * 8);
                (&g_world_map_loading_state_3)[(uint32_t)g_world_map_loading_state_previous * 4] =
                    resource_id;
                g_world_map_loading_state_previous = g_world_map_loading_state_previous + 1;
            }
        }
    }
    return map_loading_index;
}

/**
 * 创建地图中的静态物体并注册绘制对象。
 * 修改状态：g_world_map_loading_state。
 */
static uint32_t world_spawn_map_object(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[2];
            uint16_t row[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 2, "local record offset");
    uint8_t *object_data;
    uint32_t sprite_descriptor;
    int world_position;
    int map_loading_term;
    int map_loading_term_next;
    uint16_t *map_loading_term_previous;
    int map_loading_term_candidate;
    uint8_t *object_data_next;

    g_world_map_loading_state =
        (*h1_gui->heap_allocate)((uint32_t)FIELD2(g_world_map_loading_state_candidate, 2) << 2);
    sprite_descriptor = 0;
    if (g_world_map_loading_state != 0) {
        map_loading_term_candidate = 0;
        if (FIELD2(g_world_map_loading_state_candidate, 2) != 0) {
            do {
                map_loading_term_next = map_loading_term_candidate * 8;
                sprite_descriptor = entity_descriptor_get(
                    *(short *)(map_loading_term_next + g_world_map_loading_state_scaled + 4));
                map_loading_term = map_loading_term_candidate * 4;
                if (sprite_descriptor == 0) {
                    return 0;
                }
                world_position = map_loading_term_next + g_world_map_loading_state_scaled;
                object_data = (uint8_t *)(map_loading_term + g_world_map_loading_state);
                *(uint16_t *)(object_data + 2) = *(uint16_t *)(world_position + 4);
                *object_data = *(uint8_t *)(world_position + 6);
                if (*(char *)(sprite_descriptor + 0x10) == '\x01') {
                    *(uint8_t *)(map_loading_term + g_world_map_loading_state + 1) = 0xff;
                } else {
                    *(uint8_t *)(map_loading_term + g_world_map_loading_state + 1) =
                        *(uint8_t *)(map_loading_term_next + g_world_map_loading_state_scaled + 7);
                }
                render_order_add_object(
                    '\x01', *(uint16_t *)(map_loading_term_next + g_world_map_loading_state_scaled),
                    ((uint16_t *)(map_loading_term_next + g_world_map_loading_state_scaled))[1],
                    sprite_descriptor, g_world_map_loading_state + map_loading_term);
                map_loading_term_candidate = (map_loading_term_candidate + 1) * 0x10000 >> 0x10;
            } while (map_loading_term_candidate <
                     (int)(uint32_t)FIELD2(g_world_map_loading_state_candidate, 2));
        }
        object_data = &g_actors_animation_frame;
        map_loading_term_candidate = 0;
        map_loading_term_previous = (uint16_t *)&g_actors_record_field_ac;
        do {
            if (map_loading_term_previous[3] != 0) {
                sprite_descriptor = entity_descriptor_get(map_loading_term_previous[3]);
                if (sprite_descriptor == 0) {
                    return 0;
                }
                map_world_to_tile(map_loading_term_previous[1], map_loading_term_previous[2],
                                  &locals.column, locals.row);
                world_mark_entity_tile(locals.column, locals.row[0]);
                map_loading_term = render_order_add_object(
                    '\x02', locals.column, locals.row[0], sprite_descriptor, (uint32_t)object_data);
                *map_loading_term_previous = (short)map_loading_term;
            }
            map_loading_term_candidate = (map_loading_term_candidate + 1) * 0x10000 >> 0x10;
            map_loading_term_previous = map_loading_term_previous + 0x3ec;
            object_data = object_data + 0x7d8;
        } while (map_loading_term_candidate < 5);
        object_data_next = &g_npcs_record_field_4;
        map_loading_term_candidate = 0;
        map_loading_term_previous = (uint16_t *)&g_npcs_record_field_18;
        do {
            if (map_loading_term_previous[-0xc] != 0) {
                sprite_descriptor = entity_descriptor_get(map_loading_term_previous[3]);
                if (sprite_descriptor == 0) {
                    return 0;
                }
                map_world_to_tile(map_loading_term_previous[1], map_loading_term_previous[2],
                                  &locals.column, locals.row);
                world_mark_entity_tile(locals.column, locals.row[0]);
                map_loading_term =
                    render_order_add_object('\x05', locals.column, locals.row[0], sprite_descriptor,
                                            (uint32_t)object_data_next);
                *map_loading_term_previous = (short)map_loading_term;
            }
            map_loading_term_candidate = (map_loading_term_candidate + 1) * 0x10000 >> 0x10;
            map_loading_term_previous = map_loading_term_previous + 0x2e;
            object_data_next = object_data_next + 0x5c;
        } while (map_loading_term_candidate < 0x14);
        object_data_next = &g_enemies_record_field_2c;
        map_loading_term_candidate = 0;
        map_loading_term_previous = (uint16_t *)&g_enemies_record_field_3e;
        do {
            if (map_loading_term_previous[-0x1f] != 0) {
                sprite_descriptor = entity_descriptor_get(map_loading_term_previous[3]);
                if (sprite_descriptor == 0) {
                    return 0;
                }
                map_world_to_tile(map_loading_term_previous[1], map_loading_term_previous[2],
                                  &locals.column, locals.row);
                world_mark_entity_tile(locals.column, locals.row[0]);
                map_loading_term =
                    render_order_add_object('\x06', locals.column, locals.row[0], sprite_descriptor,
                                            (uint32_t)object_data_next);
                *map_loading_term_previous = (short)map_loading_term;
            }
            map_loading_term_candidate = (map_loading_term_candidate + 1) * 0x10000 >> 0x10;
            map_loading_term_previous = map_loading_term_previous + 0xd4;
            object_data_next = object_data_next + 0x1a8;
        } while (map_loading_term_candidate < 0x32);
        sprite_descriptor = 1;
    }
    return sprite_descriptor;
}
