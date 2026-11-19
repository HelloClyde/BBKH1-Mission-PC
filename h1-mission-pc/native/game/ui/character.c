/** @file character.c
 * ui/character：按职责组织的原生 C 实现。
 */
#include "game/ui/character.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/audio/playback.h"
#include "game/character/equipment_bonuses.h"
#include "game/character/stats.h"
#include "game/core/events.h"
#include "game/items/inventory.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "game/resources/records.h"
#include "game/script/execution.h"
#include "game/ui/hud.h"
#include "game/ui/inventory.h"

/**
 * 绘制角色属性、装备图标及状态提示。
 * @param actor_address 角色记录的 32 位原生地址。
 * 修改状态：g_persistence_savegame_state_previous, g_ui_character_state_part。
 */
uint32_t character_draw_status_panel(int actor_address)
{
    uint8_t character_term;
    short character_term_next;
    int character_term_previous;
    uint32_t character_term_candidate;

    image_draw_blended((uint32_t)g_background_resource, k_ui_character_data,
                       k_ui_character_data_next, k_ui_character_data_previous,
                       k_ui_character_data_candidate, 0, 0, g_map_canvas, 1, 0x46);
    image_draw_blended((uint32_t)g_ui_character_state_saved, k_ui_character_data_8,
                       k_ui_character_data_9, k_ui_character_data_10, k_ui_character_data_11, 0, 0,
                       g_map_canvas, 1, 100);
    character_term_candidate = (uint32_t)actor_record(actor_address)->max_health;
    if (character_term_candidate == 0) {
        trap(7);
    }
    image_draw_blended(
        (uint32_t)g_ui_character_state_limit, k_ui_character_data_limit, k_ui_character_data_part,
        k_ui_character_data_saved,
        (short)((int)((character_term_candidate - actor_record(actor_address)->health) *
                      (int)k_ui_character_data_scaled) /
                (int)character_term_candidate),
        0, 0, g_map_canvas, 1, 0x46);
    character_term_candidate = (uint32_t)actor_record(actor_address)->max_spirit;
    if (character_term_candidate == 0) {
        trap(7);
    }
    image_draw_blended(
        (uint32_t)g_ui_character_state_limit, k_ui_character_data_converted,
        k_ui_character_data_remaining, k_ui_character_data_2,
        (short)((int)((character_term_candidate - actor_record(actor_address)->spirit) *
                      (int)k_ui_character_data_3) /
                (int)character_term_candidate),
        0, 0, g_map_canvas, 1, 0x46);
    if (*(uint32_t *)(actor_address + 0x44) == 0) {
        trap(7);
    }
    image_draw((uint32_t)g_ui_character_state_candidate, k_ui_character_data_4,
               k_ui_character_data_5,
               (short)((uint32_t)((int)actor_record(actor_address)->level_experience *
                                  (int)k_ui_character_data_6) /
                       *(uint32_t *)(actor_address + 0x44)),
               k_ui_character_data_7, 0, 0, g_map_canvas, 0);
    image_draw((uint32_t)g_ui_character_state_next, k_ui_character_data_18, k_ui_character_data_19,
               k_ui_character_data_20_overlap_word, k_ui_character_data_21_overlap_word, 0,
               (short)((actor_record(actor_address)->level / 10) * 0xc0000 >> 0x10), g_map_canvas,
               0);
    image_draw((uint32_t)g_ui_character_state_next, k_ui_character_data_22, k_ui_character_data_23,
               k_ui_inventory_data_6_overlap_word, k_ui_character_data_21_overlap_word, 0,
               (short)(((uint32_t)actor_record(actor_address)->level % 10) * 0xc0000 >> 0x10),
               g_map_canvas, 0);
    if (g_quick_health_item != 0) {
        image_draw((uint32_t)g_quick_health_amount, k_ui_character_data_24, k_ui_character_data_25,
                   0x20, 0x20, 0, 0, g_map_canvas, 1);
    }
    if (g_quick_skill_item == 0) {
        character_term = actor_record(actor_address)->selected_equipment_slot;
    } else {
        image_draw((uint32_t)g_quick_skill_amount, k_ui_character_data_26, k_ui_character_data_27,
                   0x20, 0x20, 0, 0, g_map_canvas, 1);
        character_term = actor_record(actor_address)->selected_equipment_slot;
    }
    character_term_previous = (uint32_t)character_term * 0x48 + actor_address;
    if ((*(short *)(character_term_previous + 0x204) == 0) ||
        (image_draw((uint32_t)*(uint16_t *)(character_term_previous + 0x220),
                    k_ui_character_data_28, k_ui_character_data_29, 0x18, 0x18, 0, 0, g_map_canvas,
                    1),
         *(short *)((uint32_t)actor_record(actor_address)->selected_equipment_slot * 0x48 +
                    actor_address + 0x206) == 0)) {
        character_term_next = (short)actor_record(actor_address)->attribute_points;
    } else {
        image_draw((uint32_t)g_ui_character_state_previous, k_ui_character_data_28,
                   k_ui_character_data_29, 0x18, 0x18, 0, 0, g_map_canvas, 1);
        character_term_next = (short)actor_record(actor_address)->attribute_points;
    }
    if ((character_term_next != 0) || (*(int *)(actor_address + 0x74) != 0)) {
        image_draw((uint32_t)g_ui_character_state, k_ui_character_data_72, k_ui_character_data_73,
                   0x18, 0x18, 0, 0x18, g_map_canvas, 1);
    }
    if (g_ui_quests_state == 1) {
        image_draw((uint32_t)g_ui_character_state, k_ui_character_data_72,
                   k_ui_character_data_73 + -0x1c, 0x18, 0x18, 0, 0, g_map_canvas, 1);
    }
    if (g_persistence_savegame_state_previous == 1) {
        hud_draw_location_label(
            (int)g_persistence_savegame_state_converted, (int)g_persistence_savegame_state_next,
            (int)g_persistence_savegame_state_5, 0x20, 0x83c7e7b0, g_map_canvas);
        g_ui_character_state_part = g_ui_character_state_part + 1;
        if (g_ui_character_state_part == 500) {
            g_ui_character_state_part = 0;
            g_persistence_savegame_state_previous = 0;
        }
    }
    character_term_candidate = 1;
    if (g_core_session_state_next == 1) {
        item_draw_tooltip();
        character_term_candidate =
            image_draw((uint32_t)g_ui_character_state_scaled, k_ui_character_data_14,
                       k_ui_character_data_15, 0x1a, 0x12, 0, 0, g_map_canvas, 1);
    }
    return character_term_candidate;
}

/**
 * 从背包中查找恢复类物品，更新角色的快捷使用物品。
 * @param actor_address 角色记录的 32 位原生地址。
 * 修改状态：g_quick_health_amount, g_quick_skill_amount, g_quick_health_item, g_quick_skill_item。
 */
uint32_t actor_refresh_quick_items(int actor_address)
{
    uint32_t capacity;
    uint32_t draw_value;
    int item_records;

    capacity = inventory_container_capacity(actor_address, 1);
    item_records = actor_address + 0xb8;
    draw_value = inventory_find_matching_record(item_records, capacity, '\x02', '\x01', '\x01');
    if (draw_value == 0xffff) {
        draw_value = inventory_find_matching_record(item_records, capacity, '\x02', '\x01', '\x02');
        if (draw_value == 0xffff) {
            draw_value =
                inventory_find_matching_record(item_records, capacity, '\x02', '\x01', '\x03');
            if (draw_value == 0xffff) {
                g_quick_health_item = 0;
            } else {
                g_quick_health_item = *(uint16_t *)(draw_value * 4 + actor_address + 0xba);
                draw_value = item_definition_get((uint32_t)g_quick_health_item);
                g_quick_health_amount = *(uint16_t *)(draw_value + 0x12);
            }
        } else {
            g_quick_health_item = *(uint16_t *)(draw_value * 4 + actor_address + 0xba);
            draw_value = item_definition_get((uint32_t)g_quick_health_item);
            g_quick_health_amount = *(uint16_t *)(draw_value + 0x12);
        }
    } else {
        g_quick_health_item = *(uint16_t *)(draw_value * 4 + actor_address + 0xba);
        draw_value = item_definition_get((uint32_t)g_quick_health_item);
        g_quick_health_amount = *(uint16_t *)(draw_value + 0x12);
    }
    draw_value = inventory_find_matching_record(item_records, capacity, '\x02', '\x02', '\x01');
    if (draw_value == 0xffff) {
        draw_value = inventory_find_matching_record(item_records, capacity, '\x02', '\x02', '\x02');
        if (draw_value == 0xffff) {
            capacity =
                inventory_find_matching_record(item_records, capacity, '\x02', '\x02', '\x03');
            if (capacity == 0xffff) {
                g_quick_skill_item = 0;
                return 0x3fffc;
            }
            g_quick_skill_item = *(uint16_t *)(capacity * 4 + actor_address + 0xba);
            capacity = item_definition_get((uint32_t)g_quick_skill_item);
            g_quick_skill_amount = *(uint16_t *)(capacity + 0x12);
        } else {
            g_quick_skill_item = *(uint16_t *)(draw_value * 4 + actor_address + 0xba);
            capacity = item_definition_get((uint32_t)g_quick_skill_item);
            g_quick_skill_amount = *(uint16_t *)(capacity + 0x12);
        }
    } else {
        g_quick_skill_item = *(uint16_t *)(draw_value * 4 + actor_address + 0xba);
        capacity = item_definition_get((uint32_t)g_quick_skill_item);
        g_quick_skill_amount = *(uint16_t *)(capacity + 0x12);
    }
    return (uint32_t)g_quick_skill_amount;
}

/**
 * 处理角色属性、加点及装备状态窗口。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t character_dialog_run(int actor_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[208];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[92];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[96];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[100];
            uint32_t destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[108];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[104];
            int saved_value_candidate;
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
            uint8_t padding_before_resource_id[84];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[88];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value[112];
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[80];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[132];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[136];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_next[116];
            uint32_t value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_previous[120];
            uint32_t value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[140];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_candidate[124];
            uint32_t value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_limit[128];
            uint32_t value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[144];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[148];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_code[4];
            uint32_t event_code;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 92, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 100, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 108,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 104,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 88, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value) == 112, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 132, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 136, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_next) == 116, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_previous) == 120, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 140, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_candidate) == 124, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_limit) == 128, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 144, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 148,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    bool character_term;
    uint16_t digit_resource;
    short character_term_next;
    uint32_t canvas;
    uint32_t canvas_next;
    int shifted_value;
    int character_term_previous;
    char *character_term_candidate;
    uint32_t character_index;
    int character_term_limit;
    int character_term_part;
    uint32_t draw_value;
    uint32_t character_index_next;
    uint32_t resource_id;

    canvas = (*h1_gui->canvas_create)();
    if (canvas == 0) {
        canvas = 0;
    } else {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->font_select)(0, canvas);
        canvas_next = (*h1_gui->canvas_create)();
        if (canvas_next == 0) {
            canvas = (*h1_gui->canvas_release)(canvas);
        } else {
            (*h1_gui->text_foreground_set)(0x15f9fc, canvas_next);
            locals.saved_value = 1;
            (*h1_gui->text_background_set)(0, canvas_next);
            locals.saved_value_next = 1;
            locals.destination_x = 0xff;
            (*h1_gui->font_select)(0, canvas_next);
            locals.saved_value_previous = 0xff;
            locals.saved_value_candidate = 0;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 9);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            locals.value = 0;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            script_run_resource(99, '\x01', 0x11);
            resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x12);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x10);
            digit_resource = g_selected_resource;
            locals.saved_value_limit = (uint32_t)actor_record(actor_address)->physique;
            locals.event = 0x144;
            locals.saved_value_part = (uint32_t)actor_record(actor_address)->agility;
            locals.value_next = 0;
            locals.value_previous = 0;
            locals.saved_value_saved = (uint32_t)*(uint16_t *)(actor_address + 0x20);
            locals.value_candidate = 0;
            locals.value_limit = 0;
            locals.saved_value_scaled = (uint32_t)actor_record(actor_address)->spirit_points;
            draw_value = (uint32_t)g_selected_resource;
            character_index_next = (uint32_t)actor_record(actor_address)->attribute_points;
            locals.saved_value_converted = (uint32_t)actor_record(actor_address)->skill_points;
            (*h1_gui->event_post)(0x144, locals.event_code, locals.event_position);
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 2) {
                    character_term_limit = (int)(short)locals.event_position;
                    locals.destination_x = 0xff;
                    locals.saved_value_next = 1;
                    character_term_part = (int)locals.event_position >> 0x10;
                    if ((((k_ui_character_data_30 + 0x12e < character_term_limit) &&
                          (character_term_limit < k_ui_character_data_30 + 0x14e)) &&
                         (k_ui_character_data_31 + 3 < character_term_part)) &&
                        (character_term_part < k_ui_character_data_31 + 0x18)) {
                        locals.event = 0x10;
                        locals.event_code = 1;
                        (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    } else {
                        if (((0x1de < character_term_limit - 1U) || (character_term_part < 0xff)) ||
                            (character_index = 1, 0x10f < character_term_part)) {
                        continue_character:
                            character_index = 0;
                            shifted_value = 0;
                        continue_character_next:
                            character_term_previous =
                                (int)k_ui_character_data_30 +
                                (int)*(short *)((int)&k_ui_character_data_70 + shifted_value);
                            if ((((character_term_limit <= character_term_previous) ||
                                  (character_term_previous + 0x10 <= character_term_limit)) ||
                                 (shifted_value =
                                      (int)k_ui_character_data_31 +
                                      (int)*(short *)((int)&k_ui_character_data_71 + shifted_value),
                                  character_term_part <= shifted_value)) ||
                                (shifted_value + 0x10 <= character_term_part))
                                goto continue_character_remaining;
                            switch (character_index) {
                            case 0:
                                if (character_index_next == 0)
                                    goto continue_character_scaled;
                                character_index_next = character_index_next - 1;
                                character_index = locals.value + 1;
                                break;
                            case 1:
                                character_index = locals.value - 1;
                                if (locals.value == 0)
                                    goto continue_character_scaled;
                                character_index_next = character_index_next + 1;
                                break;
                            case 2:
                                if (character_index_next != 0) {
                                    locals.value_next = locals.value_next + 1 & 0xffff;
                                    character_index_next = character_index_next - 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next =
                                        (short)locals.value_next + (short)locals.saved_value_part;
                                    goto continue_character_previous;
                                }
                                goto continue_character_scaled;
                            case 3:
                                if (locals.value_next != 0) {
                                    locals.value_next = locals.value_next - 1 & 0xffff;
                                    character_index_next = character_index_next + 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next =
                                        (short)locals.value_next + (short)locals.saved_value_part;
                                continue_character_previous:
                                    character_index_next = character_index_next & 0xffff;
                                    actor_record(actor_address)->agility = character_term_next;
                                    goto continue_character_saved;
                                }
                                goto continue_character_scaled;
                            case 4:
                                if (character_index_next != 0) {
                                    locals.value_previous = locals.value_previous + 1 & 0xffff;
                                    character_index_next = character_index_next - 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next = (short)locals.value_previous +
                                                          (short)locals.saved_value_saved;
                                    goto continue_character_candidate;
                                }
                                goto continue_character_scaled;
                            case 5:
                                if (locals.value_previous != 0) {
                                    locals.value_previous = locals.value_previous - 1 & 0xffff;
                                    character_index_next = character_index_next + 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next = (short)locals.value_previous +
                                                          (short)locals.saved_value_saved;
                                continue_character_candidate:
                                    character_index_next = character_index_next & 0xffff;
                                    *(short *)(actor_address + 0x20) = character_term_next;
                                    goto continue_character_saved;
                                }
                                goto continue_character_scaled;
                            case 6:
                                if (character_index_next != 0) {
                                    locals.value_candidate = locals.value_candidate + 1 & 0xffff;
                                    character_index_next = character_index_next - 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next = (short)locals.value_candidate +
                                                          (short)locals.saved_value_scaled;
                                    goto continue_character_limit;
                                }
                                goto continue_character_scaled;
                            case 7:
                                if (locals.value_candidate != 0) {
                                    locals.value_candidate = locals.value_candidate - 1 & 0xffff;
                                    character_index_next = character_index_next + 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next = (short)locals.value_candidate +
                                                          (short)locals.saved_value_scaled;
                                continue_character_limit:
                                    character_index_next = character_index_next & 0xffff;
                                    actor_record(actor_address)->spirit_points =
                                        character_term_next;
                                    goto continue_character_saved;
                                }
                                goto continue_character_scaled;
                            case 8:
                                if (character_index_next != 0) {
                                    locals.value_limit = locals.value_limit + 1 & 0xffff;
                                    character_index_next = character_index_next - 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next = (short)locals.value_limit +
                                                          (short)locals.saved_value_converted;
                                    goto continue_character_part;
                                }
                                goto continue_character_scaled;
                            case 9:
                                if (locals.value_limit != 0) {
                                    locals.value_limit = locals.value_limit - 1 & 0xffff;
                                    character_index_next = character_index_next + 1;
                                    actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                                    character_term_next = (short)locals.value_limit +
                                                          (short)locals.saved_value_converted;
                                continue_character_part:
                                    character_index_next = character_index_next & 0xffff;
                                    actor_record(actor_address)->skill_points = character_term_next;
                                    goto continue_character_saved;
                                }
                                goto continue_character_scaled;
                            default:
                                goto continue_character_converted;
                            }
                            locals.value = character_index & 0xffff;
                            character_index_next = character_index_next & 0xffff;
                            actor_apply_equipment_bonuses(actor_address, '\n', '\0');
                            actor_record(actor_address)->physique =
                                (short)locals.value + (short)locals.saved_value_limit;
                        continue_character_saved:
                            actor_rebuild_derived_stats(actor_address);
                            actor_apply_equipment_bonuses(actor_address, '\n', '\x01');
                            goto continue_character_scaled;
                        }
                        shifted_value = 4;
                        do {
                            if (((*(short *)(shifted_value + -0x7c39552c) < character_term_limit) &&
                                 (character_term_limit <
                                  *(short *)(shifted_value + -0x7c39552c) + 0x1a)) &&
                                ((*(short *)(shifted_value + -0x7c39552a) < character_term_part &&
                                  (character_term_part <
                                   *(short *)(shifted_value + -0x7c39552a) + 0x12))))
                                break;
                            character_index = character_index + 1 & 0xff;
                            shifted_value = character_index << 2;
                        } while (character_index < 8);
                        if (6 < character_index - 1)
                            goto continue_character;
                        if ((character_index != 3) || (locals.saved_value_candidate != 0)) {
                            locals.event = 0x10;
                            locals.event_code = 1;
                            (*h1_gui->event_post)(0x10, 1, locals.event_position);
                            audio_play_sample(4, locals.sample_descriptor, 1, 1);
                            locals.saved_value_previous = character_index;
                            goto continue_character;
                        }
                        locals.saved_value_candidate = 1;
                    }
                } else {
                    if (locals.event < 3) {
                        character_term_limit = (int)(short)locals.event_position;
                        if (locals.event == 1) {
                            character_term_part = (int)FIELD2(locals.event_position, 2);
                            if (((k_ui_character_data_30 + 0x91 < character_term_limit) &&
                                 (character_term_limit < k_ui_character_data_30 + 0xb0)) &&
                                ((k_ui_character_data_31 + 0x55 < character_term_part &&
                                  (character_index = 0,
                                   character_term_part < k_ui_character_data_31 + 0xb8)))) {
                                shifted_value = 0;
                                do {
                                    character_term_previous =
                                        (int)k_ui_character_data_30 +
                                        (int)*(short *)((int)&k_ui_character_data_70 +
                                                        shifted_value);
                                    if (((character_term_previous < character_term_limit) &&
                                         (character_term_limit < character_term_previous + 0x10)) &&
                                        ((shifted_value =
                                              (int)k_ui_character_data_31 +
                                              (int)*(short *)((int)&k_ui_character_data_71 +
                                                              shifted_value),
                                          shifted_value < character_term_part &&
                                              (character_term_part < shifted_value + 0x10)))) {
                                        locals.saved_value_next = 1;
                                        locals.destination_x = character_index;
                                        audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                                    }
                                    character_index = character_index + 1 & 0xff;
                                    shifted_value = character_index << 2;
                                } while (character_index < 10);
                            }
                        }
                    } else if (locals.event == 0x10) {
                        if (g_core_session_state_scaled == locals.event_code) {
                            locals.event_code = 1;
                            (*h1_gui->event_post)(0x10, 1, locals.event_position);
                            goto continue_character_converted;
                        }
                        if (locals.event_code == 1) {
                            locals.saved_value = 0;
                            actor_record(actor_address)->attribute_points =
                                (short)actor_record(actor_address)->attribute_points -
                                ((short)locals.value + (short)locals.value_next +
                                 (short)locals.value_previous + (short)locals.value_candidate +
                                 (short)locals.value_limit);
                        }
                    }
                continue_character_scaled:
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_next == 1) {
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0,
                                           canvas_next, 0, 0x28);
                        image_draw(resource_id, k_ui_character_data_30, k_ui_character_data_31,
                                   k_ui_character_data_32, k_ui_character_data_33, 0, 0,
                                   canvas_next, 1);
                        image_draw(locals.resource_id_next, k_ui_character_data_12,
                                   k_ui_character_data_13, 0x1a, 0x12, k_ui_character_data_16,
                                   k_ui_character_data_17, canvas_next, 1);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_34,
                                        k_ui_character_data_31 + k_ui_character_data_35,
                                        (uint32_t)actor_record(actor_address)->physique,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_36,
                                        k_ui_character_data_31 + k_ui_character_data_37,
                                        (uint32_t)actor_record(actor_address)->agility,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_38,
                                        k_ui_character_data_31 + k_ui_character_data_39,
                                        (uint32_t)*(uint16_t *)(actor_address + 0x20),
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_40,
                                        k_ui_character_data_31 + k_ui_character_data_41,
                                        (uint32_t)actor_record(actor_address)->spirit_points,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_42,
                                        k_ui_character_data_31 + k_ui_character_data_43,
                                        (uint32_t)actor_record(actor_address)->skill_points,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_44,
                                        k_ui_character_data_31 + k_ui_character_data_45,
                                        (uint32_t)actor_record(actor_address)->max_health,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + (short)k_ui_character_data_46,
                                        k_ui_character_data_31 + FIELD2(k_ui_character_data_46, 2),
                                        (uint32_t)actor_record(actor_address)->level,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_47,
                                        k_ui_character_data_31 + k_ui_character_data_48,
                                        actor_record(actor_address)->experience, digit_resource,
                                        k_ui_inventory_data_6, (uint32_t)k_ui_inventory_data_7,
                                        '\a', '\x01', '\0', canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_49,
                                        k_ui_character_data_31 + k_ui_character_data_50,
                                        (uint32_t)actor_record(actor_address)->attack_max,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_51,
                                        k_ui_character_data_31 + k_ui_character_data_52,
                                        (uint32_t)actor_record(actor_address)->hit_rating,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_53,
                                        k_ui_character_data_31 + k_ui_character_data_54,
                                        (uint32_t)actor_record(actor_address)->defense,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_55,
                                        k_ui_character_data_31 + k_ui_character_data_56,
                                        (uint32_t)actor_record(actor_address)->evasion_rating,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_57,
                                        k_ui_character_data_31 + k_ui_character_data_58,
                                        (uint32_t)actor_record(actor_address)->max_spirit,
                                        digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\a', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_59,
                                        k_ui_character_data_31 + k_ui_character_data_60,
                                        character_index_next, digit_resource,
                                        k_ui_character_data_20, (uint32_t)k_ui_character_data_21,
                                        '\x02', '\0', '\x01', canvas_next);
                        hud_draw_number(k_ui_character_data_30 + (short)k_ui_character_data_61,
                                        k_ui_character_data_31 + FIELD2(k_ui_character_data_61, 2),
                                        locals.value, digit_resource, k_ui_character_data_20,
                                        (uint32_t)k_ui_character_data_21, '\x02', '\0', '\x01',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_62,
                                        k_ui_character_data_31 + k_ui_character_data_63,
                                        locals.value_next, digit_resource, k_ui_character_data_20,
                                        (uint32_t)k_ui_character_data_21, '\x02', '\0', '\x01',
                                        canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_64,
                                        k_ui_character_data_31 + k_ui_character_data_65,
                                        locals.value_previous, digit_resource,
                                        k_ui_character_data_20, (uint32_t)k_ui_character_data_21,
                                        '\x02', '\0', '\x01', canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_66,
                                        k_ui_character_data_31 + k_ui_character_data_67,
                                        locals.value_candidate, digit_resource,
                                        k_ui_character_data_20, (uint32_t)k_ui_character_data_21,
                                        '\x02', '\0', '\x01', canvas_next);
                        hud_draw_number(k_ui_character_data_30 + k_ui_character_data_68,
                                        k_ui_character_data_31 + k_ui_character_data_69,
                                        locals.value_limit, digit_resource, k_ui_character_data_20,
                                        (uint32_t)k_ui_character_data_21, '\x02', '\0', '\x01',
                                        canvas_next);
                        locals.saved_value_next = 0;
                        if (locals.destination_x != 0xff) {
                            image_draw(locals.resource_id_previous,
                                       k_ui_character_data_30 +
                                           (&k_ui_character_data_70)[locals.destination_x * 2],
                                       k_ui_character_data_31 +
                                           (&k_ui_character_data_71)[locals.destination_x * 2],
                                       0x10, 0x10, 0, ((uint16_t)locals.destination_x & 1) * 0x11,
                                       canvas_next, 0);
                        }
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                }
            continue_character_converted:
            } while (locals.saved_value != 0);
            (*h1_gui->canvas_copy)(0, canvas);
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if ((&g_image_is_decoded)[resource_id] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                (&g_image_is_decoded)[resource_id] = '\0';
            }
            character_term_candidate = &g_image_is_decoded + locals.resource_id_previous;
            if (*character_term_candidate != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                *character_term_candidate = '\0';
            }
            character_term_candidate = &g_image_is_decoded + locals.resource_id;
            if (*character_term_candidate != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *character_term_candidate = '\0';
            }
            if ((&g_image_is_decoded)[draw_value] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + draw_value * 0xc));
                (&g_image_is_decoded)[draw_value] = '\0';
            }
            character_term_candidate = &g_image_is_decoded + locals.resource_id_next;
            if (*character_term_candidate != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *character_term_candidate = '\0';
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2715);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            canvas = resource_release(0x2714);
            if (((locals.saved_value_previous - 1 & 0xff) < 7) &&
                (canvas = 0x10, locals.saved_value_previous != 3)) {
                character_term = locals.saved_value_previous < 8;
                locals.event = 0x10;
                switch (locals.saved_value_previous) {
                case 1:
                    locals.event_code = (uint32_t)g_core_session_state_converted;
                    break;
                case 2:
                    locals.event_code = (uint32_t)g_core_session_state_saved;
                    break;
                case 4:
                    locals.event_code = (uint32_t)g_core_session_state_4;
                    break;
                case 5:
                    locals.event_code = (uint32_t)g_core_session_state_3;
                    break;
                case 6:
                    locals.event_code = 1;
                    break;
                case 7:
                    locals.event_code = (uint32_t)g_core_session_state_8;
                }
                (*h1_gui->event_post)(0x10, locals.event_code, locals.event_position);
                locals.event = 2;
                if (character_term) {
                    /* The eight-way click location switch at 0x83c0859c.
                     * Recovered directly from its six coordinate-building branches. */
                    static const uint16_t button_x[8] = {0,     0x2b,  0x46,  0,
                                                         0x17c, 0x19a, 0x1b6, 0x1d1};
                    locals.event_position = ((uint32_t)(*(int16_t *)0x83c6aaceu + 8) << 16) +
                                            *(int16_t *)0x83c6aaccu +
                                            button_x[locals.saved_value_previous];
                    canvas = (*h1_gui->event_post)(2, locals.event_code, locals.event_position);
                    return canvas;
                }
                canvas = (*h1_gui->event_post)(2, locals.event_code, locals.event_position);
            }
        }
    }
    return canvas;
continue_character_remaining:
    character_index = character_index + 1 & 0xff;
    shifted_value = character_index << 2;
    if (9 < character_index)
        goto continue_character_converted;
    goto continue_character_next;
}
