/** @file story.c
 * ui/story：按职责组织的原生 C 实现。
 */
#include "game/ui/story.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/world/geometry.h"
#include "game/world/map_loading.h"
#include "game/world/movement.h"
#include "game/world/npcs.h"
#include "game/world/rendering.h"

/**
 * 显示场景角色头像与剧情文本，等待对话推进。
 * 修改状态：g_actors_record_field_89, g_actors_record_field_aa, g_actors_record_field_ab。
 */
uint32_t story_dialog_run(uint8_t actor_kind, short actor_id, uint32_t text)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_x_next[4];
            uint16_t tile_x_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y_next[6];
            uint16_t tile_y_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_x_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y_next) == 6, "local record offset");
    uint16_t story_term;
    bool condition_met;
    char story_flag;
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t inherited_result;
    int story_term_next;
    uint32_t resource_id;
    uint32_t story_index;
    uint32_t align;
    uint32_t resource_id_next;

    align = 0;
    if (actor_kind == '\x02') {
        story_index = 0;
        canvas = 0;
        while ((&g_enemies_id)[story_index * 0x54 + canvas * 0x40] != actor_id) {
            story_index = story_index + 1 & 0xffff;
            canvas = story_index << 1;
            if (0x31 < story_index) {
                return canvas;
            }
        }
        condition_met = story_index < 0x32;
    continue_story:
        if (!condition_met) {
            return 0;
        }
    } else if (actor_kind < 3) {
        if (actor_kind == '\x01') {
            story_index = 0;
            canvas = 0;
            while ((&g_actors_id)[(canvas * 4 + story_index * -5) * 4] != actor_id) {
                story_index = story_index + 1 & 0xffff;
                canvas = story_index << 6;
                if (4 < story_index) {
                    return canvas;
                }
            }
            condition_met = story_index < 5;
            goto continue_story;
        }
    } else if (actor_kind == '\x03') {
        story_index = 0;
        canvas = 0;
        while (true) {
            story_term_next = canvas * 8 + story_index * 7;
            if ((&g_npcs_id)[story_term_next * 2] == actor_id)
                break;
            story_index = story_index + 1 & 0xffff;
            canvas = story_index << 1;
            if (0x13 < story_index) {
                return canvas;
            }
        }
        entity_descriptor_get(*(short *)(&g_npcs_record_field_1e + story_term_next * 4));
        condition_met = story_index < 0x14;
        goto continue_story;
    }
    if (actor_kind == '\x03') {
        story_term_next = story_index * 0x5c;
        *(uint16_t *)(&g_npcs_record_field_26 + story_term_next) = 10;
        (&g_npcs_record_field_15)[story_term_next] = 1;
        (&g_npcs_record_field_11)[story_term_next] = 0;
        canvas = entity_descriptor_get(*(short *)(&g_npcs_record_field_1e + story_term_next));
        if (canvas == 0) {
            return 0;
        }
        canvas = image_count_grid_frames((uint32_t)*(uint16_t *)(canvas + 8),
                                         (uint32_t)*(uint16_t *)(canvas + 4),
                                         (uint32_t)*(uint16_t *)(canvas + 6), 1);
        if (3 < (canvas & 0xff) >> 3) {
            map_world_to_tile(*(short *)(&g_npcs_world_x + story_term_next),
                              *(short *)(&g_npcs_world_y + story_term_next), &locals.tile_x,
                              &locals.tile_y);
            map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.tile_x_next,
                              &locals.tile_y_next);
            canvas = direction_between_tiles(locals.tile_x, locals.tile_y, locals.tile_x_next,
                                             locals.tile_y_next);
            story_turn_npc(actor_id, (uint8_t)canvas);
        }
    }
    g_actors_record_field_ab = 10;
    g_actors_record_field_89 = 0;
    g_actors_record_field_aa = 1;
    world_render_frame();
    canvas = (*h1_gui->canvas_create)();
    if (canvas == 0) {
        return 0;
    }
    (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
    (*h1_gui->text_background_set)(0, canvas);
    (*h1_gui->font_select)(0, canvas);
    canvas_next = (*h1_gui->canvas_create)();
    if (canvas_next == 0) {
        return 0;
    }
    (*h1_gui->text_foreground_set)(0x15f9fc, canvas_next);
    (*h1_gui->text_background_set)(0, canvas_next);
    (*h1_gui->font_select)(0, canvas_next);
    (*h1_gui->canvas_copy)(canvas, 0);
    (*h1_gui->canvas_copy)(canvas_next, canvas);
    story_flag = text_measure_wrapped_lines(
        k_ui_story_data_5 + k_ui_story_data_11,
        (int)(((uint32_t)k_ui_story_data_6 + (uint32_t)k_ui_story_data_12) * 0x10000) >> 0x10,
        k_ui_story_data_5 + k_ui_story_data_13,
        (int)(((uint32_t)k_ui_story_data_6 + (uint32_t)k_ui_story_data_14) * 0x10000) >> 0x10, text,
        '\x03');
    script_run_resource(99, '\x01', 0x16);
    resource_id_next = (uint32_t)g_selected_resource;
    image_draw(resource_id_next, k_ui_story_data_5, k_ui_story_data_6, k_ui_story_data_7,
               k_ui_story_data_8, 0, 0, canvas, 1);
    if (actor_kind == '\x02') {
        story_term = *(uint16_t *)(&g_enemies_record_field_3c + story_index * 0x1a8);
    continue_story_next:
        resource_id = (uint32_t)story_term;
        if (resource_id == 0)
            goto continue_story_previous;
    } else {
        if (2 < actor_kind) {
            if (actor_kind != '\x03')
                goto continue_story_previous;
            story_term = *(uint16_t *)(&g_npcs_record_field_2c + story_index * 0x5c);
            goto continue_story_next;
        }
        if ((actor_kind != '\x01') ||
            (resource_id = (uint32_t)*(uint16_t *)(&g_actors_spawn_state + story_index * 0x7d8),
             *(short *)(&g_actors_spawn_state + story_index * 0x7d8) == 0))
            goto continue_story_previous;
    }
    image_draw(resource_id, k_ui_story_data_5 + k_ui_story_data_9,
               k_ui_story_data_6 + k_ui_story_data_10, 0x20, 0x20, 0, 0, canvas, 1);
continue_story_previous:
    (*h1_gui->text_foreground_set)(0, canvas);
    (*h1_gui->text_background_set)(0xffffff, canvas);
    if (CONCAT31(inherited_result, story_flag) != 0) {
        do {
            image_draw(resource_id_next, k_ui_story_data_5 + k_ui_story_data_11,
                       k_ui_story_data_6 + k_ui_story_data_12,
                       (k_ui_story_data_13 - k_ui_story_data_11) + 1,
                       (k_ui_story_data_14 - k_ui_story_data_12) + 1, k_ui_story_data_11,
                       k_ui_story_data_12, canvas, 1);
            (*h1_gui->text_foreground_set)(0, canvas);
            text_draw_wrapped(
                k_ui_story_data_5 + k_ui_story_data_11, k_ui_story_data_6 + k_ui_story_data_12,
                k_ui_story_data_5 + k_ui_story_data_13, k_ui_story_data_6 + k_ui_story_data_14,
                text, (uint8_t)align, canvas, '\x03', 1);
            (*h1_gui->text_foreground_set)(0, canvas);
            align = align + 6 & 0xff;
            (*h1_gui->canvas_copy)(0, canvas);
            dialog_wait_dismissal();
        } while (align < CONCAT31(inherited_result, story_flag));
    }
    (*h1_gui->canvas_copy)(0, canvas_next);
    (*h1_gui->canvas_release)(canvas);
    (*h1_gui->canvas_release)(canvas_next);
    if ((&g_image_is_decoded)[resource_id_next] != '\0') {
        (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_next * 0xc));
        (&g_image_is_decoded)[resource_id_next] = '\0';
    }
    if (actor_kind == '\x02') {
        align = story_index * 0x1a8;
        canvas = (uint32_t)*(uint16_t *)(&g_enemies_record_field_3c + align);
        if (canvas == 0) {
            return align;
        }
        if ((&g_image_is_decoded)[canvas] == '\0') {
            return 0;
        }
        canvas = (*h1_gui->image_release)((uint32_t)(&g_decoded_images + canvas * 0xc));
        align = (uint32_t)*(uint16_t *)(&g_enemies_record_field_3c + align);
    } else if (actor_kind < 3) {
        if (actor_kind != '\x01') {
            return 1;
        }
        align = story_index * 0x7d8;
        story_term_next = (int)*(short *)(&g_actors_spawn_state + align);
        if (story_term_next == 0) {
            return align;
        }
        if ((&g_image_is_decoded)[story_term_next] == '\0') {
            return 0;
        }
        canvas = (*h1_gui->image_release)((uint32_t)(&g_decoded_images + story_term_next * 0xc));
        align = (uint32_t)*(short *)(&g_actors_spawn_state + align);
    } else {
        if (actor_kind != '\x03') {
            return 3;
        }
        align = story_index * 0x5c;
        canvas = (uint32_t)*(uint16_t *)(&g_npcs_record_field_2c + align);
        if (canvas == 0) {
            return align;
        }
        if ((&g_image_is_decoded)[canvas] == '\0') {
            return 0;
        }
        canvas = (*h1_gui->image_release)((uint32_t)(&g_decoded_images + canvas * 0xc));
        align = (uint32_t)*(uint16_t *)(&g_npcs_record_field_2c + align);
    }
    (&g_image_is_decoded)[align] = 0;
    return canvas;
}

/**
 * 按剧情参数推进角色移动并在期间重绘场景。
 */
uint32_t story_move_npc(short actor_id, uint8_t action, short x, short y, uint32_t wait)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    uint32_t shifted_value;
    int absolute_delta;
    uint32_t npc_slot;

    npc_slot = 0;
    shifted_value = 0;
    while ((&g_npcs_id)[npc_slot * 0xe + shifted_value * 0x10] != actor_id) {
        npc_slot = npc_slot + 1 & 0xff;
        shifted_value = npc_slot << 1;
        if (0x13 < npc_slot) {
            return shifted_value;
        }
    }
    if (0x13 < npc_slot) {
        return 0;
    }
    absolute_delta = npc_slot * 0x5c;
    map_world_to_tile(*(short *)(&g_npcs_world_x + absolute_delta),
                      *(short *)(&g_npcs_world_y + absolute_delta), &locals.tile_x, locals.tile_y);
    (&g_npcs_record_field_10)[absolute_delta] = action;
    switch (action) {
    case '\0':
    case '\x04':
        absolute_delta = (int)y - (int)(short)locals.tile_y[0];
        break;
    case '\x01':
    case '\x02':
    case '\x03':
    case '\x05':
    case '\x06':
    case '\a':
        absolute_delta = (int)x - (int)(short)locals.tile_x;
        break;
    default:
        goto continue_story;
    }
    absolute_delta = integer_absolute(absolute_delta);
    (&g_npcs_record_field_12)[npc_slot * 0x5c] = (char)(absolute_delta << 2);
continue_story:
    absolute_delta = npc_slot * 0x5c;
    if ((&g_npcs_record_field_12)[absolute_delta] == '\0') {
        return (uint32_t)(&g_npcs_record_field_8 + absolute_delta);
    }
    do {
        npc_move_step(npc_slot);
        world_render_frame();
        dialog_wait_key(wait);
        shifted_value = (uint8_t)(&g_npcs_record_field_12)[absolute_delta] - 1;
        (&g_npcs_record_field_12)[absolute_delta] = (char)shifted_value;
    } while ((shifted_value & 0xff) != 0);
    return shifted_value;
}

/**
 * 改变剧情角色朝向并重绘场景。
 */
uint32_t story_turn_npc(short actor_id, uint8_t direction)
{
    uint32_t shifted_value;
    uint32_t story_index;

    story_index = 0;
    shifted_value = 0;
    do {
        if ((&g_npcs_id)[story_index * 0xe + shifted_value * 0x10] == actor_id) {
            if (0x13 < story_index) {
                return story_index * 2;
            }
            (&g_npcs_record_field_10)[story_index * 0x5c] = direction;
            shifted_value = world_render_frame();
            return shifted_value;
        }
        story_index = story_index + 1 & 0xff;
        shifted_value = story_index << 1;
    } while (story_index < 0x14);
    return shifted_value;
}

/**
 * 按剧情参数推进玩家移动并处理等待。
 */
uint32_t story_move_player(short actor_id, uint8_t action, short x, short y, uint32_t wait)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t tile_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_tile_y[2];
            uint16_t tile_y[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), tile_x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), tile_y) == 2, "local record offset");
    uint32_t shifted_value;
    int absolute_delta;
    uint32_t actor_slot;

    actor_slot = 0;
    shifted_value = 0;
    while ((&g_actors_id)[(shifted_value * 4 + actor_slot * -5) * 4] != actor_id) {
        actor_slot = actor_slot + 1 & 0xff;
        shifted_value = actor_slot << 6;
        if (4 < actor_slot) {
            return shifted_value;
        }
    }
    if (4 < actor_slot) {
        return 0;
    }
    map_world_to_tile((&g_actors_world_x)[actor_slot * 0x3ec],
                      (&g_actors_world_y)[actor_slot * 0x3ec], &locals.tile_x, locals.tile_y);
    (&g_actors_animation_frame)[actor_slot * 0x7d8] = action;
    switch (action) {
    case '\0':
    case '\x04':
        absolute_delta = (int)y - (int)(short)locals.tile_y[0];
        break;
    case '\x01':
    case '\x02':
    case '\x03':
    case '\x05':
    case '\x06':
    case '\a':
        absolute_delta = (int)x - (int)(short)locals.tile_x;
        break;
    default:
        goto continue_story;
    }
    absolute_delta = integer_absolute(absolute_delta);
    (&g_actors_record_field_8a)[actor_slot * 0x7d8] = (char)(absolute_delta << 2);
continue_story:
    absolute_delta = actor_slot * 0x7d8;
    if ((&g_actors_record_field_8a)[absolute_delta] == '\0') {
        return (uint32_t)(&g_actors_animation_frame + absolute_delta);
    }
    do {
        player_move_step(actor_slot, (&g_actors_animation_frame)[absolute_delta]);
        player_update_movement();
        world_render_frame();
        dialog_wait_key(wait);
        shifted_value = (uint8_t)(&g_actors_record_field_8a)[absolute_delta] - 1;
        (&g_actors_record_field_8a)[absolute_delta] = (char)shifted_value;
    } while ((shifted_value & 0xff) != 0);
    return shifted_value;
}

/**
 * 显示剧情输入窗口并收集玩家输入或选项。
 */
/* WARNING: Type propagation algorithm not settling */

uint32_t story_input_dialog_run(short dialog_id, uint32_t layout_resource, char *text,
                                int response_data)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[128];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[64];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[48];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[40];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[36];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[32];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_align[44];
            uint32_t align;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[52];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[56];
            int saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[60];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t x[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right[8];
            uint8_t right[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event[16];
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[20];
            int saved_value_scaled;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 32,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), align) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 20, "local record offset");
    uint8_t story_term;
    uint32_t resource_id;
    bool condition_met;
    char story_term_next;
    int text_length;
    uint8_t *allocation;
    uint32_t color;
    int text_length_next;
    uint32_t inherited_result;
    uint8_t *story_term_previous;
    H1GuiApi_text_draw_Fn *draw_value;
    short layout_position;
    short layout_position_next;
    H1GuiApi_text_foreground_set_Fn *draw_value_next;
    uint8_t *story_term_candidate;
    uint8_t *story_term_limit;
    uint32_t story_index;
    char *story_term_part;
    uint32_t *story_term_saved;
    uint32_t masked_value;
    uint32_t draw_value_previous;
    uint32_t x1;

    resource_id = (uint32_t)(uint16_t)dialog_id;
    masked_value = layout_resource & 0xff;
    story_index = 0;
    text_length = 0;
    while (*(uint16_t *)((int)&g_ui_quests_state_candidate + text_length) != resource_id) {
        story_index = story_index + 1 & 0xff;
        text_length = story_index << 4;
        if (0x27 < story_index) {
            return 0;
        }
    }
    if (0x27 < story_index) {
        return 0;
    }
    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x14);
    if (allocation == (uint8_t *)0x0) {
        return 0;
    }
    color = resource_data_get(resource_id);
    if (color == 0) {
        (*h1_gui->heap_release)((uint32_t)allocation);
        return 0;
    }
    locals.saved_value = story_index * 0x10;
    (&g_ui_quests_state_saved)[story_index * 4] = (char *)(color + 0xd);
    text_length_next = string_length((char *)(color + 0xd));
    text_length = locals.saved_value;
    draw_value_next = h1_gui->text_foreground_set;
    *(uint32_t *)((int)&g_ui_quests_state_scaled + locals.saved_value) =
        color + (text_length_next + 0xeU & 0xffff);
    (*draw_value_next)(0, 0);
    story_index = 0;
    (*h1_gui->text_background_set)(0xffffff, 0);
    script_run_resource(99, '\x01', 0x2b);
    locals.resource_id = (uint32_t)g_selected_resource;
    image_draw(locals.resource_id, k_ui_story_data, k_ui_story_data_next, k_ui_story_data_previous,
               k_ui_story_data_candidate, 0, 0, 0, 1);
    (*h1_gui->text_draw)((int)((k_ui_story_data + 0x40) * 0x10000) >> 0x10,
                         (int)((k_ui_story_data_next + 0x90) * 0x10000) >> 0x10, 0x83c6bf50, 0);
    (*h1_gui->text_draw)((int)((k_ui_story_data + 0x98) * 0x10000) >> 0x10,
                         (int)((k_ui_story_data_next + 0x90) * 0x10000) >> 0x10, 0x83c6bf58, 0);
    story_term_next = text_measure_wrapped_lines(
        k_ui_story_data + 0x10, (int)((k_ui_story_data_next + 0xc) * 0x10000) >> 0x10,
        k_ui_story_data + k_ui_story_data_previous + -0x10,
        (int)((k_ui_story_data_next + 0x4e) * 0x10000) >> 0x10,
        *(int *)((int)&g_ui_quests_state_scaled + text_length), '\0');
    locals.saved_value_next = CONCAT31(inherited_result, story_term_next);
    story_term = *text;
    color = 0;
    locals.saved_value_previous = 0;
    x1 = 0;
    locals.saved_value_candidate = 0;
    locals.align = 0;
    draw_value_previous = 0;
    locals.saved_value_limit = 1;
    locals.saved_value_part = 1;
    locals.saved_value_saved = 0;
    story_term_previous = (uint8_t *)text;
    while (story_term != '\0') {
        story_term_limit = allocation + color;
        if (*story_term_previous == ':') {
            *story_term_limit = ':';
            allocation[color + 1 & 0xff] = '\0';
            text_length = string_length((char *)allocation);
            locals.x[x1] = (uint8_t)text_length;
            locals.right[x1] = 0;
            (*h1_gui->text_draw)(
                (int)((k_ui_story_data + 0xc) * 0x10000) >> 0x10,
                (int)(((uint32_t)k_ui_story_data_next + x1 * 0xe + 0x54) * 0x10000) >> 0x10,
                (uint32_t)allocation, 0);
            bytes_fill(allocation, '\0', 0x14);
            x1 = x1 + 1 & 0xff;
            color = 0;
            if (masked_value <= x1)
                break;
        } else {
            color = color + 1 & 0xff;
            *story_term_limit = *story_term_previous;
        }
        story_index = story_index + 1 & 0xff;
        story_term_previous = (uint8_t *)(text + story_index);
        story_term = *story_term_previous;
    }
    condition_met = true;
    do {
        (*h1_gui->event_poll)((uint32_t)&locals.event);
        story_index = draw_value_previous;
        if (locals.event == 0x10) {
            if (locals.saved_value_scaled != 0x68) {
                if (locals.saved_value_scaled < 0x69) {
                    if (locals.saved_value_scaled == 0x1c) {
                        if (draw_value_previous < masked_value) {
                            story_term_saved =
                                (uint32_t *)(draw_value_previous * 4 + response_data);
                            (*h1_gui->text_input_dialog)(0x83c6bf60, *story_term_saved, 10);
                            locals.saved_value_saved = 1;
                            text_length = string_length((char *)*story_term_saved);
                            locals.right[draw_value_previous] = (uint8_t)text_length;
                        } else {
                        continue_story:
                            condition_met = false;
                        }
                    } else if (locals.saved_value_scaled < 0x1d) {
                        if (locals.saved_value_scaled == 1)
                            goto continue_story;
                    } else {
                        color = draw_value_previous + masked_value;
                        if (locals.saved_value_scaled == 0x67)
                            goto continue_story_next;
                    }
                } else if ((locals.saved_value_scaled == 0x6a) ||
                           (locals.saved_value_scaled < 0x6a)) {
                    locals.saved_value_candidate =
                        (int)(locals.saved_value_candidate + 1) % 2 & 0xff;
                    locals.saved_value_part = 1;
                    story_index = masked_value;
                } else if (locals.saved_value_scaled == 0x6c) {
                    color = draw_value_previous + 1;
                continue_story_next:
                    locals.saved_value_part = 1;
                    if (masked_value + 1 == 0) {
                        trap(7);
                    }
                    story_index = color % (masked_value + 1) & 0xff;
                } else if (locals.saved_value_scaled == 0x6d) {
                    if (locals.saved_value_next + -5 <= (int)locals.align)
                        goto continue_story_limit;
                    locals.align = locals.align + 1 & 0xff;
                    locals.saved_value_limit = 1;
                }
                goto continue_story_candidate;
            }
            if (locals.align != 0) {
                locals.align = locals.align - 1 & 0xff;
                locals.saved_value_limit = 1;
                goto continue_story_candidate;
            }
        } else {
            if (locals.event == 0x144) {
                color = 1;
                if (locals.saved_value_previous < 0x65) {
                    color = locals.saved_value_previous + 1 & 0xff;
                }
                locals.saved_value_previous = color;
                if (color < 0x32) {
                    if (draw_value_previous < masked_value) {
                        text_length = (uint32_t)k_ui_story_data +
                                      ((uint32_t)locals.x[draw_value_previous] +
                                       (uint32_t)locals.right[draw_value_previous]) *
                                          6;
                        text_length_next =
                            (uint32_t)k_ui_story_data_next + draw_value_previous * 0xe;
                        color = 0xffffff;
                    continue_story_previous:
                        x1 = (text_length + 0x12) * 0x10000 >> 0x10;
                        (*h1_gui->line_draw)(x1, (text_length_next + 0x54) * 0x10000 >> 0x10, x1,
                                             (text_length_next + 0x61) * 0x10000 >> 0x10, color, 0,
                                             0);
                    } else {
                        if (locals.saved_value_candidate == 0) {
                            layout_position_next = k_ui_story_data + 0x58;
                            layout_position = k_ui_story_data + 0x40;
                        } else {
                            layout_position_next = k_ui_story_data + 0xb0;
                            layout_position = k_ui_story_data + 0x98;
                        }
                        (*h1_gui->rectangle_fill)(
                            (int)layout_position,
                            (int)((k_ui_story_data_next + 0x90) * 0x10000) >> 0x10,
                            (int)layout_position_next,
                            (int)((k_ui_story_data_next + 0x9d) * 0x10000) >> 0x10, 0xffffff, 0);
                    }
                } else {
                    if (draw_value_previous < masked_value) {
                        text_length = (uint32_t)k_ui_story_data +
                                      ((uint32_t)locals.x[draw_value_previous] +
                                       (uint32_t)locals.right[draw_value_previous]) *
                                          6;
                        text_length_next =
                            (uint32_t)k_ui_story_data_next + draw_value_previous * 0xe;
                        color = 0;
                        goto continue_story_previous;
                    }
                    if (locals.saved_value_candidate == 0) {
                        text_length = k_ui_story_data + 0x40;
                        draw_value = h1_gui->text_draw;
                        story_term_candidate = &k_ui_story_data_15;
                    } else {
                        text_length = k_ui_story_data + 0x98;
                        draw_value = h1_gui->text_draw;
                        story_term_candidate = (uint8_t *)0x83c6bf58;
                    }
                    (*draw_value)(text_length * 0x10000 >> 0x10,
                                  (int)((k_ui_story_data_next + 0x90) * 0x10000) >> 0x10,
                                  (uint32_t)story_term_candidate, 0);
                }
            }
        continue_story_candidate:
            event_handle_common_shortcuts(&locals.event);
            if (locals.saved_value_part == 1) {
                locals.saved_value_part = 0;
                if (masked_value == draw_value_previous) {
                    (*h1_gui->text_draw)((int)((k_ui_story_data + 0x40) * 0x10000) >> 0x10,
                                         (int)((k_ui_story_data_next + 0x90) * 0x10000) >> 0x10,
                                         0x83c6bf50, 0);
                    (*h1_gui->text_draw)((int)((k_ui_story_data + 0x98) * 0x10000) >> 0x10,
                                         (int)((k_ui_story_data_next + 0x90) * 0x10000) >> 0x10,
                                         0x83c6bf58, 0);
                } else {
                    text_length = (uint32_t)k_ui_story_data_next + draw_value_previous * 0xe;
                    color = (int)(((uint32_t)k_ui_story_data +
                                   ((uint32_t)locals.x[draw_value_previous] +
                                    (uint32_t)locals.right[draw_value_previous]) *
                                       6 +
                                   0x12) *
                                  0x10000) >>
                            0x10;
                    (*h1_gui->line_draw)(color, (text_length + 0x54) * 0x10000 >> 0x10, color,
                                         (text_length + 0x61) * 0x10000 >> 0x10, 0xffffff, 0, 0);
                }
            }
            if (locals.saved_value_limit == 1) {
                (*h1_gui->rectangle_fill)(
                    (int)((k_ui_story_data + 0x10) * 0x10000) >> 0x10,
                    (int)((k_ui_story_data_next + 0xc) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_story_data + (uint32_t)k_ui_story_data_previous + -0x10) *
                          0x10000) >>
                        0x10,
                    (int)((k_ui_story_data_next + 0x4e) * 0x10000) >> 0x10, 0xffffff, 0);
                locals.saved_value_limit = 0;
                text_draw_wrapped(k_ui_story_data + 0x10, k_ui_story_data_next + 0xc,
                                  k_ui_story_data + k_ui_story_data_previous + -0x10,
                                  k_ui_story_data_next + 0x4e,
                                  *(int *)((int)&g_ui_quests_state_scaled + locals.saved_value),
                                  (uint8_t)locals.align, 0, '\0', 1);
            }
            draw_value_previous = story_index;
            if (locals.saved_value_saved == 1) {
                color = (uint32_t)locals.x[story_index];
                text_length = (uint32_t)k_ui_story_data_next + story_index * 0xe;
                (*h1_gui->rectangle_fill)(
                    (int)(((uint32_t)k_ui_story_data + color * 6 + 0x12) * 0x10000) >> 0x10,
                    (text_length + 0x54) * 0x10000 >> 0x10,
                    (int)(((uint32_t)k_ui_story_data + (color + locals.right[story_index]) * 6 +
                           0x12) *
                          0x10000) >>
                        0x10,
                    (text_length + 0x61) * 0x10000 >> 0x10, 0xffffff, 0);
                locals.saved_value_saved = 0;
                (*h1_gui->text_draw)(
                    (int)(((uint32_t)k_ui_story_data + (uint32_t)locals.x[story_index] * 6 + 0x12) *
                          0x10000) >>
                        0x10,
                    (int)(((uint32_t)k_ui_story_data_next + story_index * 0xe + 0x54) * 0x10000) >>
                        0x10,
                    *(uint32_t *)(story_index * 4 + response_data), 0);
            }
        }
    continue_story_limit:
        if (!condition_met) {
            story_term_part = &g_image_is_decoded + locals.resource_id;
            (*h1_gui->text_foreground_set)(0xffffff, 0);
            (*h1_gui->text_background_set)(0, 0);
            (*h1_gui->heap_release)((uint32_t)allocation);
            if (*story_term_part != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *story_term_part = '\0';
            }
            resource_release(resource_id);
            return locals.saved_value_candidate;
        }
    } while (true);
}

/**
 * 复制脚本提供的对话状态字段。
 */
uint32_t story_dialog_set_state(char dialog_mode, uint16_t dialog_id, uint16_t option_id,
                                uint32_t dialog_data)
{
    uint32_t masked_value;
    uint16_t layout_position;
    int shifted_value;
    uint8_t *story_term;
    uint32_t draw_value;
    uint32_t story_index;

    layout_position = g_scenario_script_id;
    story_index = 0;
    shifted_value = 0;
    do {
        shifted_value = shifted_value + story_index;
        story_index = story_index + 1 & 0xff;
        if ((&g_ui_story_state_saved)[shifted_value * 4] == dialog_mode) {
            return (uint32_t)(story_index < 0x28);
        }
        shifted_value = story_index << 2;
    } while (story_index < 0x28 != 0);
    story_index = (uint32_t)g_persistence_savegame_state_remaining * 10;
    draw_value = story_index + 10;
    do {
        masked_value = story_index & 0xff;
        if (draw_value <= masked_value)
            break;
        story_index = masked_value + 1;
    } while ((&g_ui_story_state_saved)[masked_value * 0x14] != '\0');
    story_term = (uint8_t *)0x0;
    if (masked_value < (uint32_t)g_persistence_savegame_state_remaining * 10 + 10) {
        shifted_value = masked_value * 0x14;
        (&g_ui_story_state_saved)[shifted_value] = (uint8_t)g_script_opcodes_world_state;
        *(uint16_t *)(&g_ui_story_state_next + shifted_value) = layout_position;
        *(uint16_t *)(&g_ui_story_state_previous + shifted_value) = dialog_id;
        *(uint16_t *)(&g_ui_story_state_candidate + shifted_value) = option_id;
        story_term = bytes_copy_forward(&g_ui_story_state_limit + shifted_value,
                                        (uint8_t *)dialog_data, 0xc);
        (&g_ui_story_state_part)[shifted_value] = 0;
    }
    return (uint32_t)story_term;
}

/**
 * 显示剧情选择列表并返回用户选择。
 * 修改状态：g_scenario_script_id。
 */
uint32_t story_choices_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[176];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[100];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_top[92];
            uint32_t top;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[104];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[16];
            int sample_descriptor[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_next[48];
            int sample_descriptor_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[80];
            uint32_t image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor_next[84];
            uint32_t image_descriptor_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[88];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[112];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[108];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[116];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left[96];
            uint32_t left;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[4];
            int saved_value_part;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 100, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), top) == 92, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 104, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor_next) == 84,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 88, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 112,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 108,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 116, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 4, "local record offset");
    bool story_term;
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t channel;
    int text_length;
    int story_term_next;
    int *sample_descriptor;
    int layout_position;
    int story_term_previous;
    char *story_term_candidate;
    int masked_value;
    uint32_t draw_value;
    uint16_t *story_term_limit;
    uint32_t resource_id;
    uint32_t masked_value_next;

    canvas = (*h1_gui->canvas_create)();
    canvas_next = 0;
    if (canvas != 0) {
        (*h1_gui->text_foreground_set)(0, canvas);
        (*h1_gui->font_select)(0, canvas);
        canvas_next = (*h1_gui->canvas_create)();
        if (canvas_next == 0) {
            canvas_next = (*h1_gui->canvas_release)(canvas);
        } else {
            (*h1_gui->text_foreground_set)(0, canvas_next);
            locals.saved_value = 1;
            locals.top = 0;
            (*h1_gui->font_select)(0, canvas_next);
            locals.saved_value_next = 1;
            (*h1_gui->canvas_copy)(canvas, 0);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_next);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x2c);
            locals.image_descriptor = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x2d);
            locals.image_descriptor_next = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0, 0x28);
            locals.saved_value_previous = (uint32_t)k_ui_story_data_3 << 0x10;
            locals.saved_value_candidate = locals.saved_value_previous >> 0x10;
            locals.saved_value_limit = (uint32_t)k_ui_story_data_4 << 0x10;
            resource_id = (int)(g_script_opcodes_world_state - 1) / 0x28;
            masked_value_next = resource_id & 0xff;
            locals.left = (resource_id & 0x7f) << 1;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                resource_id = locals.left;
                masked_value = locals.saved_value_limit >> 0x10;
                if (locals.event == 2) {
                    story_term_next = (int)(short)locals.event_position;
                    locals.saved_value_next = 1;
                    text_length = (int)locals.event_position >> 0x10;
                    if ((((short)k_ui_story_data_limit + 0xd2 < story_term_next) &&
                         (story_term_next < (short)k_ui_story_data_limit + 0xe6)) &&
                        (((short)k_ui_story_data_part + 5 < text_length &&
                          (text_length < (short)k_ui_story_data_part + 0x19)))) {
                        locals.event = 0x10;
                        locals.saved_value_part = 1;
                        (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        goto continue_story_remaining;
                    }
                    story_term_previous = (int)(short)k_ui_story_data_limit;
                    if ((((story_term_previous + 0x12 < story_term_next) &&
                          (story_term_next < story_term_previous + 0x69)) &&
                         (layout_position = (int)(short)k_ui_story_data_part,
                          layout_position + 0x20 < text_length)) &&
                        (text_length < layout_position + 200)) {
                        channel = 0;
                        do {
                            if (((story_term_previous + (short)k_ui_story_data_converted <
                                  story_term_next) &&
                                 (story_term_next < story_term_previous +
                                                        (short)k_ui_story_data_converted +
                                                        locals.saved_value_candidate)) &&
                                ((layout_position + (short)(&k_ui_story_data_2)[channel] <
                                      text_length &&
                                  ((text_length < layout_position +
                                                      (short)(&k_ui_story_data_2)[channel] +
                                                      masked_value &&
                                    ((&g_ui_story_state_saved)[((masked_value_next & 0x7f) * 0x14 +
                                                                channel) *
                                                               0x14] != '\0')))))) {
                                locals.saved_value = 0;
                                locals.left = (masked_value_next & 0x7f) * 2;
                            }
                            channel = channel + 1 & 0xff;
                            resource_id = locals.left;
                        } while (channel < 10);
                    } else {
                        story_term_previous = (int)(short)k_ui_story_data_limit;
                        if ((story_term_previous + 0x86 < story_term_next) &&
                            (story_term_next < story_term_previous + 0xdc)) {
                            layout_position = (int)(short)k_ui_story_data_part;
                            if ((layout_position + 0x1e < text_length) &&
                                (text_length < layout_position + 200)) {
                                channel = 0;
                                do {
                                    if ((((story_term_previous + (short)k_ui_story_data_remaining <
                                           story_term_next) &&
                                          (story_term_next < story_term_previous +
                                                                 (short)k_ui_story_data_remaining +
                                                                 locals.saved_value_candidate)) &&
                                         (layout_position + (short)(&k_ui_story_data_2)[channel] <
                                          text_length)) &&
                                        ((text_length < layout_position +
                                                            (short)(&k_ui_story_data_2)[channel] +
                                                            masked_value &&
                                          (resource_id = masked_value_next * 2 + 1 & 0xff,
                                           (&g_ui_story_state_saved)[(resource_id * 10 + channel) *
                                                                     0x14] != '\0')))) {
                                        locals.saved_value = 0;
                                        locals.left = resource_id;
                                    }
                                    channel = channel + 1 & 0xff;
                                    resource_id = locals.left;
                                } while (channel < 10);
                            }
                        }
                    }
                continue_story:
                    locals.left = resource_id;
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_next == 1) {
                        locals.saved_value_next = 0;
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        resource_id = locals.image_descriptor_next;
                        if (masked_value_next == 0) {
                            resource_id = locals.image_descriptor;
                        }
                        image_draw(resource_id, k_ui_story_data_limit, k_ui_story_data_part,
                                   k_ui_story_data_saved, k_ui_story_data_scaled, 0, 0, canvas_next,
                                   1);
                        resource_id = 0;
                        story_term_next = locals.saved_value_previous >> 0x10;
                        masked_value = masked_value_next * 0x14;
                        do {
                            if ((&g_ui_story_state_limit)[masked_value * 0x14] != '\0') {
                                draw_value = (uint32_t)k_ui_story_data_limit;
                                channel = (uint32_t)k_ui_story_data_converted;
                                text_length =
                                    string_length(&g_ui_story_state_limit + masked_value * 0x14);
                                (*h1_gui->text_draw_mode)(
                                    (int)((draw_value + channel +
                                           ((uint32_t)(story_term_next + text_length * -6) >> 1)) *
                                          0x10000) >>
                                        0x10,
                                    (int)(((uint32_t)k_ui_story_data_part +
                                           (uint32_t)(uint16_t)(&k_ui_story_data_2)[resource_id] +
                                           2) *
                                          0x10000) >>
                                        0x10,
                                    (uint32_t)(&g_ui_story_state_limit + masked_value * 0x14),
                                    canvas_next, 1);
                            }
                            resource_id = resource_id + 1 & 0xff;
                            masked_value = masked_value_next * 0x14 + resource_id;
                        } while (resource_id < 10);
                        resource_id = 0;
                        story_term_next = locals.saved_value_previous >> 0x10;
                        masked_value = masked_value_next * 0x14;
                        do {
                            if ((&g_ui_story_state_converted)[masked_value * 0x14] != '\0') {
                                draw_value = (uint32_t)k_ui_story_data_limit;
                                channel = (uint32_t)k_ui_story_data_remaining;
                                text_length = string_length(&g_ui_story_state_converted +
                                                            masked_value * 0x14);
                                (*h1_gui->text_draw_mode)(
                                    (int)((draw_value + channel +
                                           ((uint32_t)(story_term_next + text_length * -6) >> 1)) *
                                          0x10000) >>
                                        0x10,
                                    (int)(((uint32_t)k_ui_story_data_part +
                                           (uint32_t)(uint16_t)(&k_ui_story_data_2)[resource_id] +
                                           2) *
                                          0x10000) >>
                                        0x10,
                                    (uint32_t)(&g_ui_story_state_converted + masked_value * 0x14),
                                    canvas_next, 1);
                            }
                            resource_id = resource_id + 1 & 0xff;
                            masked_value = masked_value_next * 0x14 + resource_id;
                        } while (resource_id < 10);
                        if ((locals.top != 0xff) &&
                            ((&g_ui_story_state_limit)[(locals.left * 10 + locals.top) * 0x14] !=
                             '\0')) {
                            (*h1_gui->canvas_clear_region)(
                                (int)(((uint32_t)k_ui_story_data_limit +
                                       (uint32_t)(&k_ui_story_data_converted)[locals.left & 1]) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_story_data_part +
                                       (uint32_t)(uint16_t)(&k_ui_story_data_2)[locals.top]) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_story_data_3 +
                                       (uint32_t)k_ui_story_data_limit +
                                       (uint32_t)(&k_ui_story_data_converted)[locals.left & 1] +
                                       -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_story_data_4 +
                                       (uint32_t)k_ui_story_data_part +
                                       (uint32_t)(uint16_t)(&k_ui_story_data_2)[locals.top] + -1) *
                                      0x10000) >>
                                    0x10,
                                canvas_next);
                        }
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                } else {
                    if (locals.event < 3) {
                        story_term_next = (int)(short)locals.event_position;
                        if (locals.event == 1) {
                            text_length = (int)(short)k_ui_story_data_limit;
                            story_term_previous = (int)FIELD2(locals.event_position, 2);
                            if ((((text_length + 0x12 < story_term_next) &&
                                  (story_term_next < text_length + 0x69)) &&
                                 (layout_position = (int)(short)k_ui_story_data_part,
                                  layout_position + 0x20 < story_term_previous)) &&
                                (story_term_previous < layout_position + 200)) {
                                channel = 0;
                                do {
                                    if (((text_length + (short)k_ui_story_data_converted <
                                          story_term_next) &&
                                         (story_term_next < text_length +
                                                                (short)k_ui_story_data_converted +
                                                                locals.saved_value_candidate)) &&
                                        ((layout_position + (short)(&k_ui_story_data_2)[channel] <
                                              story_term_previous &&
                                          (story_term_previous <
                                           layout_position + (short)(&k_ui_story_data_2)[channel] +
                                               masked_value)))) {
                                        locals.left = (masked_value_next & 0x7f) * 2;
                                        masked_value = (masked_value_next & 0x7f) * 10;
                                        goto continue_story_previous;
                                    }
                                    channel = channel + 1 & 0xff;
                                } while (channel < 10);
                            } else {
                                text_length = (int)(short)k_ui_story_data_limit;
                                if ((text_length + 0x86 < story_term_next) &&
                                    (story_term_next < text_length + 0xdc)) {
                                    layout_position = (int)(short)k_ui_story_data_part;
                                    if ((layout_position + 0x1e < story_term_previous) &&
                                        (story_term_previous < layout_position + 200)) {
                                        channel = 0;
                                    continue_story_next:
                                        if ((((story_term_next <=
                                               text_length + (short)k_ui_story_data_remaining) ||
                                              (text_length + (short)k_ui_story_data_remaining +
                                                   locals.saved_value_candidate <=
                                               story_term_next)) ||
                                             (story_term_previous <=
                                              layout_position +
                                                  (short)(&k_ui_story_data_2)[channel])) ||
                                            (layout_position +
                                                 (short)(&k_ui_story_data_2)[channel] +
                                                 masked_value <=
                                             story_term_previous))
                                            goto continue_story_2;
                                        locals.left = masked_value_next * 2 + 1 & 0xff;
                                        masked_value = locals.left * 5;
                                    continue_story_previous:
                                        if ((&g_ui_story_state_saved)[(masked_value * 2 + channel) *
                                                                      0x14] != '\0') {
                                            locals.saved_value_next = 1;
                                            locals.top = channel;
                                            resource_id = locals.left;
                                        }
                                        goto continue_story;
                                    }
                                }
                                if ((((short)k_ui_story_data_limit + 0xb9 < story_term_next) &&
                                     (story_term_next < (short)k_ui_story_data_limit + 0xe1)) &&
                                    (((short)k_ui_story_data_part + 0xcb < story_term_previous &&
                                      (story_term_previous <
                                       (short)k_ui_story_data_part + 0xd8)))) {
                                    if (masked_value_next == 0) {
                                        masked_value_next = 1;
                                        channel = 5;
                                        sample_descriptor = locals.sample_descriptor_next;
                                        locals.left = 2;
                                        locals.top = 0;
                                    continue_story_candidate:
                                        locals.saved_value_next = 1;
                                        audio_play_sample(channel, sample_descriptor, 1, 1);
                                        resource_id = locals.left;
                                    }
                                } else if ((((short)k_ui_story_data_limit + 0xf <
                                             story_term_next) &&
                                            (story_term_next <
                                             (short)k_ui_story_data_limit + 0x37)) &&
                                           (((short)k_ui_story_data_part + 0xcb <
                                                 story_term_previous &&
                                             ((story_term_previous <
                                                   (short)k_ui_story_data_part + 0xd8 &&
                                               (channel = 5, masked_value_next == 1)))))) {
                                    sample_descriptor = locals.sample_descriptor_next;
                                    masked_value_next = 0;
                                    locals.left = 0;
                                    locals.top = 0;
                                    goto continue_story_candidate;
                                }
                            }
                        }
                        goto continue_story;
                    }
                    if (locals.event != 0x10)
                        goto continue_story;
                    if (locals.saved_value_part == 0x68) {
                        story_term = masked_value_next == 0;
                        masked_value_next = 0;
                        if (story_term)
                            goto continue_story_remaining;
                        locals.left = 0;
                    continue_story_limit:
                        locals.top = 0;
                        resource_id = locals.left;
                        goto continue_story_scaled;
                    }
                    if (locals.saved_value_part < 0x69) {
                        if (locals.saved_value_part == 0x1c) {
                        continue_story_part:
                            locals.saved_value = 0;
                        } else if (locals.saved_value_part < 0x1d) {
                            if (locals.saved_value_part == 1) {
                                locals.top = 0xff;
                                goto continue_story_part;
                            }
                        } else if (((locals.saved_value_part == 0x67) && (locals.top != 0)) &&
                                   ((&g_ui_story_state)[(locals.left * 10 + locals.top) * 0x14] !=
                                    '\0')) {
                            locals.top = locals.top - 1;
                        continue_story_saved:
                            locals.top = locals.top & 0xff;
                        }
                    continue_story_scaled:
                        locals.left = resource_id;
                        sample_descriptor = locals.sample_descriptor;
                        channel = 4;
                        goto continue_story_candidate;
                    }
                    if (locals.saved_value_part == 0x6a) {
                        channel = masked_value_next * 2 + 1 & 0xff;
                        story_term = locals.left != channel;
                        locals.left = channel;
                        if (story_term) {
                            masked_value = channel * 0x19;
                        continue_story_converted:
                            if ((&g_ui_story_state_saved)[masked_value * 8] == '\0')
                                goto continue_story_scaled;
                            goto continue_story_limit;
                        }
                    } else {
                        if (0x69 < locals.saved_value_part) {
                            if (locals.saved_value_part == 0x6c) {
                                if ((locals.top < 9) &&
                                    ((&g_ui_story_state_scaled)[(locals.left * 10 + locals.top) *
                                                                0x14] != '\0')) {
                                    locals.top = locals.top + 1;
                                    goto continue_story_saved;
                                }
                            } else if (locals.saved_value_part == 0x6d) {
                                story_term = masked_value_next != 1;
                                masked_value_next = 1;
                                if (story_term) {
                                    locals.left = 2;
                                    goto continue_story_limit;
                                }
                                goto continue_story_remaining;
                            }
                            goto continue_story_scaled;
                        }
                        channel = (masked_value_next & 0x7f) * 2;
                        story_term = locals.left != channel;
                        locals.left = channel;
                        if (story_term) {
                            masked_value = (masked_value_next & 0x7f) * 0x32;
                            goto continue_story_converted;
                        }
                    }
                }
            continue_story_remaining:
            } while (locals.saved_value != 0);
            story_term_candidate = &g_image_is_decoded + locals.image_descriptor;
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if (*story_term_candidate != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.image_descriptor * 0xc));
                *story_term_candidate = '\0';
            }
            story_term_candidate = &g_image_is_decoded + locals.image_descriptor_next;
            if (*story_term_candidate != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.image_descriptor_next * 0xc));
                *story_term_candidate = '\0';
            }
            story_term_candidate = &g_image_is_decoded + locals.resource_id;
            if (*story_term_candidate != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *story_term_candidate = '\0';
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2715);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2717);
            canvas_next = locals.top;
            if (locals.top != 0xff) {
                masked_value = (locals.left * 10 + locals.top) * 0x14;
                story_term_limit = (uint16_t *)(&g_ui_story_state_next + masked_value);
                canvas_next = (uint32_t)*story_term_limit;
                if (g_scenario_script_id != canvas_next) {
                    game_abort_to_title();
                    event_clear();
                    script_start_scenario(*story_term_limit);
                    g_scenario_script_id = *story_term_limit;
                    map_draw_viewport_tiles(*(short *)(&g_ui_story_state_previous + masked_value),
                                            *(short *)(&g_ui_story_state_candidate + masked_value));
                    canvas_next = (*h1_system->audio_device_resume)();
                }
            }
        }
    }
    return canvas_next;
continue_story_2:
    channel = channel + 1 & 0xff;
    if (9 < channel)
        goto continue_story;
    goto continue_story_next;
}

/**
 * 根据剧情声音状态切换或停止背景音乐。
 * @param resource_id 资源索引中的编号。
 * 修改状态：g_actors_money, g_actors_record_field_7a4。
 */
uint32_t story_update_music(char enabled, uint32_t resource_id)
{
    uint32_t story_result;
    int layout_position;

    if (enabled == '\a') {
        if (999999 < resource_id != 0) {
            return (uint32_t)(999999 < resource_id);
        }
        if ((int)g_actors_record_field_7a4 < (int)resource_id) {
            resource_id = g_actors_record_field_7a4;
        }
        layout_position = g_actors_money + resource_id;
        if (999999999 < layout_position) {
            resource_id = 999999999 - g_actors_money;
            layout_position = g_actors_money + resource_id;
        }
        g_actors_record_field_7a4 = g_actors_record_field_7a4 - resource_id;
        g_actors_money = layout_position;
    } else {
        if (enabled != '\b') {
            return 0xf0000;
        }
        if (999999 < resource_id != 0) {
            return (uint32_t)(999999 < resource_id);
        }
        if ((int)g_actors_money < (int)resource_id) {
            resource_id = g_actors_money;
        }
        layout_position = g_actors_record_field_7a4 + resource_id;
        if (999999999 < layout_position) {
            resource_id = 999999999 - g_actors_record_field_7a4;
            layout_position = g_actors_record_field_7a4 + resource_id;
        }
        g_actors_money = g_actors_money - resource_id;
        g_actors_record_field_7a4 = layout_position;
    }
    story_result = audio_play_music_resource(0x2712);
    return story_result;
}
