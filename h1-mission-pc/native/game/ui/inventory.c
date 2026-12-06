/** @file inventory.c
 * ui/inventory：按职责组织的原生 C 实现。
 */
#include "game/ui/inventory.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/character/equipment_bonuses.h"
#include "game/core/events.h"
#include "game/items/crafting.h"
#include "game/items/equipment.h"
#include "game/items/inventory.h"
#include "game/network/trade.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "game/resources/records.h"
#include "runtime/formatting.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/ui/hud.h"
#include "game/ui/story.h"

static int item_display_name(short item_id);
static uint32_t inventory_draw_bag_item(int item_records, uint32_t capacity, uint32_t first_slot,
                                        uint32_t canvas);
static uint32_t inventory_draw_storage_item(int item_records, uint32_t capacity,
                                            uint32_t first_slot, uint32_t canvas);
static uint32_t inventory_draw_shop_item(int item_records, uint32_t capacity, uint32_t first_slot,
                                         uint32_t canvas);
static uint32_t inventory_draw_trade_item(int item_records, uint32_t capacity, uint32_t first_slot,
                                          uint32_t canvas);
static uint32_t inventory_draw_selected_item(int item_records, uint32_t capacity,
                                             uint32_t first_slot, uint32_t canvas);
static uint32_t inventory_discard_item(uint32_t slot_index, char container_kind);
static uint32_t inventory_draw_item_icon(int item_records, uint32_t slot_index);

/**
 * 处理背包、装备槽、物品选择、使用和拖动。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t inventory_dialog_run(int actor_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[288];
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[16];
            int sample_descriptor[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_next[48];
            int sample_descriptor_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_previous[80];
            int sample_descriptor_previous[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_candidate[112];
            int sample_descriptor_candidate[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[164];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[168];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[176];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_candidate[148];
            uint32_t resource_id_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[184];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_limit[152];
            uint32_t resource_id_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[156];
            uint32_t image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_part[160];
            uint32_t resource_id_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[180];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id[208];
            short *item_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id_next[212];
            uint32_t item_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[192];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[196];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[144];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[216];
            int saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[188];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[204];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[200];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_list[172];
            uint32_t record_list;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_code[4];
            uint32_t event_code;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[220];
            int saved_value_remaining;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id_previous[224];
            int item_id_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 80,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_candidate) == 112,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 164, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 168, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 176,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 148,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 184, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_limit) == 152, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 156, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_part) == 160, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 180, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id) == 208, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id_next) == 212, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 192,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 196,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 144, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 216, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 188, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 204, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 200,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_list) == 172, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 220,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id_previous) == 224, "local record offset");
    bool inventory_term;
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t item_id;
    uint16_t *inventory_term_next;
    int shifted_value;
    uint16_t effect_id;
    int detail_mode;
    uint8_t *message;
    short destination_x;
    int *sample_descriptor;
    short destination_y;
    short layout_position;
    uint32_t entry_index;
    short *default_slot;
    short destination_x_next;
    char *inventory_term_previous;
    int height;
    short *item_definition;
    short height_next;
    short source_x;
    uint32_t draw_flags;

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
            (*h1_gui->text_background_set)(0, canvas_next);
            (*h1_gui->font_select)(0, canvas_next);
            (*h1_gui->canvas_copy)(canvas_next, 0);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_previous);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_candidate);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 9);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x3f);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            if (*(char *)(actor_address + 0x34) == '\0') {
                entry_index = 0xd;
            } else {
                entry_index = 0x13;
            }
            script_run_resource(99, '\x01', entry_index);
            locals.resource_id_candidate = (uint32_t)g_selected_resource;
            locals.saved_value = 0xff;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            script_run_resource(99, '\x01', 0xe);
            locals.resource_id_limit = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x1d);
            locals.image_descriptor = (uint32_t)g_selected_resource;
            default_slot = (short *)0xf;
            script_run_resource(99, '\x01', 0xf);
            locals.resource_id_part = (uint32_t)g_selected_resource;
            entry_index = inventory_find_ui_slot(actor_address, '\x01', (int)default_slot);
            locals.saved_value_next = 0xff;
            locals.item_id = (short *)0x0;
            locals.item_id_next = 0;
            locals.saved_value_previous = 0;
            locals.saved_value_candidate = 0xff;
            locals.saved_value_limit = 1;
            locals.saved_value_part = 1;
            locals.saved_value_saved = 0;
            locals.saved_value_scaled = (int)(entry_index + 2) / 3 & 0xffff;
            locals.saved_value_converted = entry_index;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 2) {
                    height = (int)(short)locals.event_position;
                    detail_mode = (int)FIELD2(locals.event_position, 2);
                    locals.saved_value_next = 0xff;
                    locals.saved_value_part = 1;
                    locals.saved_value_saved = 0;
                    if (((((short)k_ui_inventory_data + 0x70 < height) &&
                          (height < (short)k_ui_inventory_data + 0x7e)) &&
                         ((short)k_ui_inventory_data_next + 0x26 < detail_mode)) &&
                        (detail_mode < (short)k_ui_inventory_data_next + 0x35)) {
                        if (locals.item_id != (short *)0x0) {
                            locals.item_id =
                                (short *)((uint32_t)((int)locals.item_id + -3) & 0xffff);
                        continue_inventory:
                            locals.saved_value_part = 1;
                        continue_inventory_next:
                            if (locals.saved_value == 1) {
                                shifted_value =
                                    (int)((int)locals.item_id + locals.item_id_next) * 4 +
                                    actor_address;
                                item_id = (uint32_t)*(uint16_t *)(shifted_value + 0xba);
                                if (((item_id != 0) &&
                                     (item_definition = (short *)item_definition_get(item_id),
                                      item_definition != (short *)0x0)) &&
                                    ((char)*item_definition != '\x04')) {
                                    effect_id = *(uint16_t *)(shifted_value + 0xba);
                                continue_inventory_previous:
                                    locals.record_list = (uint32_t)effect_id;
                                    locals.saved_value_converted = entry_index;
                                    goto continue_inventory_candidate;
                                }
                            } else {
                                if (locals.saved_value != 2) {
                                continue_inventory_candidate:
                                    if ((((short)k_ui_inventory_data + 0x86 < height) &&
                                         (height < (short)k_ui_inventory_data + 0xb4)) &&
                                        (((short)k_ui_inventory_data_next + 0x25 < detail_mode &&
                                          (detail_mode <
                                           (short)k_ui_inventory_data_next + 0x45)))) {
                                        if (locals.saved_value == 1) {
                                            default_slot = (short *)0x1;
                                            entry_index =
                                                item_use(actor_address,
                                                         *(short *)((int)((int)locals.item_id +
                                                                          locals.item_id_next) *
                                                                        4 +
                                                                    actor_address + 0xba),
                                                         '\x01');
                                            effect_id = (uint16_t)locals.record_list;
                                        joined_r0x83c44778:
                                            if (entry_index != 0) {
                                                default_slot = (short *)0x0;
                                                audio_play_positional_effect(
                                                    effect_id, (int)item_definition, 0,
                                                    &g_ui_inventory_state);
                                            }
                                        }
                                    } else if (((((short)k_ui_inventory_data + 0x80 < height) &&
                                                 (height < (short)k_ui_inventory_data + 0xb4)) &&
                                                ((short)k_ui_inventory_data_next + 0x47 <
                                                 detail_mode)) &&
                                               (detail_mode <
                                                (short)k_ui_inventory_data_next + 0x67)) {
                                        if (locals.saved_value == 2) {
                                            entry_index = equipment_unequip(
                                                actor_address, *(short *)(locals.item_id_next * 2 +
                                                                          actor_address + 8));
                                            effect_id = (uint16_t)locals.record_list;
                                            goto joined_r0x83c44778;
                                        }
                                    } else if ((((short)k_ui_inventory_data + 0x80 < height) &&
                                                (height < (short)k_ui_inventory_data + 0xb4)) &&
                                               (((short)k_ui_inventory_data_next + 0x6b <
                                                     detail_mode &&
                                                 (detail_mode <
                                                  (short)k_ui_inventory_data_next + 0x86)))) {
                                        if (locals.saved_value == 1) {
                                            height =
                                                (int)((int)locals.item_id + locals.item_id_next) *
                                                    4 +
                                                actor_address;
                                            item_definition = (short *)item_definition_get(
                                                (uint32_t)*(uint16_t *)(height + 0xba));
                                            if ((item_definition == (short *)0x0) ||
                                                ((char)*item_definition == '\x04'))
                                                goto continue_inventory_7;
                                            default_slot = (short *)0x1;
                                            inventory_remove_item_by_id(
                                                actor_address, *(short *)(height + 0xba), 1, 1);
                                        } else {
                                            default_slot = (short *)0x0;
                                            if (locals.saved_value == 2) {
                                                actor_apply_equipment_bonuses(
                                                    actor_address,
                                                    *(char *)((int)item_definition + 1) + 0xff,
                                                    '\0');
                                                *(uint16_t *)((uint32_t)*(
                                                                  uint8_t *)((int)item_definition +
                                                                             1) *
                                                                  2 +
                                                              actor_address + 6) = 0;
                                            }
                                        }
                                        if (locals.saved_value - 1U < 2) {
                                            if ((&g_image_is_decoded)[(
                                                    uint16_t)item_definition[9]] != '\0') {
                                                (*h1_gui->image_release)(
                                                    (uint32_t)(&g_decoded_images +
                                                               (uint32_t)(uint16_t)
                                                                       item_definition[9] *
                                                                   0xc));
                                                (&g_image_is_decoded)[(
                                                    uint16_t)item_definition[9]] = 0;
                                            }
                                            item_record_list_release(locals.record_list);
                                        }
                                    } else if ((((short)k_ui_inventory_data + 0x80 < height) &&
                                                (height < (short)k_ui_inventory_data + 0xb4)) &&
                                               (((short)k_ui_inventory_data_next + 0xc2 <
                                                     detail_mode &&
                                                 (detail_mode <
                                                  (short)k_ui_inventory_data_next + 0xdc)))) {
                                        if (locals.saved_value == 1) {
                                            message = &k_ui_inventory_data_89;
                                            if ((char)*item_definition != '\x05') {
                                                default_slot = item_definition;
                                                trade_complete_purchase(
                                                    actor_address,
                                                    *(uint16_t *)((int)((int)locals.item_id +
                                                                        locals.item_id_next) *
                                                                      4 +
                                                                  actor_address + 0xba),
                                                    (int)item_definition);
                                                goto continue_inventory_limit;
                                            }
                                        } else if (locals.saved_value == 2) {
                                            message = &k_ui_inventory_data_88;
                                        } else {
                                            message = &k_ui_inventory_data_87;
                                        }
                                        default_slot = (short *)0x0;
                                        dialog_notice_show((uint32_t)message, 100, 0);
                                        goto continue_inventory_7;
                                    }
                                continue_inventory_limit:
                                    entry_index = inventory_find_ui_slot(actor_address, '\x01',
                                                                         (int)default_slot);
                                    inventory_term = entry_index < locals.saved_value_converted;
                                    locals.saved_value_scaled = (int)(entry_index + 2) / 3 & 0xffff;
                                    locals.saved_value_converted = entry_index;
                                    if (((inventory_term) && (entry_index % 3 == 0)) &&
                                        (locals.item_id != (short *)0x0)) {
                                        locals.item_id =
                                            (short *)((uint32_t)((int)locals.item_id + -3) &
                                                      0xffff);
                                    }
                                    goto continue_inventory_scaled;
                                }
                                shifted_value = locals.item_id_next * 2 + actor_address;
                                item_id = (uint32_t)*(uint16_t *)(shifted_value + 8);
                                if (((item_id != 0) &&
                                     (item_definition = (short *)item_definition_get(item_id),
                                      item_definition != (short *)0x0)) &&
                                    ((char)*item_definition != '\x04')) {
                                    effect_id = *(uint16_t *)(shifted_value + 8);
                                    goto continue_inventory_previous;
                                }
                            }
                        }
                    } else if ((((short)k_ui_inventory_data + 0x70 < height) &&
                                (height < (short)k_ui_inventory_data + 0x7e)) &&
                               (((short)k_ui_inventory_data_next + 0xba < detail_mode &&
                                 (detail_mode < (short)k_ui_inventory_data_next + 0xc9)))) {
                        if ((int)((uint32_t)locals.item_id / 3 & 0xffff) <
                            (int)(locals.saved_value_scaled - 5)) {
                            locals.item_id =
                                (short *)((uint32_t)((int)locals.item_id + 3) & 0xffff);
                            goto continue_inventory;
                        }
                    } else {
                        if (((height <= (short)k_ui_inventory_data + 0x12e) ||
                             ((short)k_ui_inventory_data + 0x14e <= height)) ||
                            ((detail_mode <= (short)k_ui_inventory_data_next + 3 ||
                              ((short)k_ui_inventory_data_next + 0x18 <= detail_mode)))) {
                            if (((height - 1U < 0x1df) && (0xfe < detail_mode)) &&
                                (detail_mode < 0x110)) {
                                item_id = 1;
                                shifted_value = 4;
                                do {
                                    if (((*(short *)(shifted_value + -0x7c39552c) < height) &&
                                         (height <
                                          *(short *)(shifted_value + -0x7c39552c) + 0x1a)) &&
                                        ((*(short *)(shifted_value + -0x7c39552a) < detail_mode &&
                                          (detail_mode <
                                           *(short *)(shifted_value + -0x7c39552a) + 0x12))))
                                        break;
                                    item_id = item_id + 1 & 0xff;
                                    shifted_value = item_id << 2;
                                } while (item_id < 8);
                                if (item_id - 1 < 7) {
                                    if ((item_id == 1) && (locals.saved_value_previous == 0)) {
                                        locals.saved_value_previous = 1;
                                        goto continue_inventory_7;
                                    }
                                    locals.event = 0x10;
                                    locals.event_code = 1;
                                    (*h1_gui->event_post)(0x10, 1, (uint32_t)locals.event_position);
                                    default_slot = (short *)0x1;
                                    locals.saved_value_candidate = item_id;
                                    audio_play_sample(4, locals.sample_descriptor, 1, 1);
                                }
                            } else {
                                if (height <= (short)k_ui_inventory_data + 0x80)
                                    goto continue_inventory;
                                if (((height < (short)k_ui_inventory_data + 0xb4) &&
                                     ((short)k_ui_inventory_data_next + 0xa0 < detail_mode)) &&
                                    (detail_mode < (short)k_ui_inventory_data_next + 0xba)) {
                                    trade_begin_offer(actor_address);
                                }
                            }
                            goto continue_inventory_next;
                        }
                        locals.event = 0x10;
                        locals.event_code = 1;
                        (*h1_gui->event_post)(0x10, 1, (uint32_t)locals.event_position);
                        default_slot = (short *)0x1;
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    }
                    goto continue_inventory_7;
                }
                if (locals.event < 3) {
                    height = (int)(short)locals.event_position;
                    if (locals.event == 1) {
                        detail_mode = (int)FIELD2(locals.event_position, 2);
                        if ((((short)k_ui_inventory_data + 0xd < height) &&
                             (height < (short)k_ui_inventory_data + 0x6e)) &&
                            (((short)k_ui_inventory_data_next + 0x27 < detail_mode &&
                              (item_id = 0,
                               detail_mode < (short)k_ui_inventory_data_next + 0xca)))) {
                            shifted_value = 0;
                            do {
                                default_slot =
                                    (short *)((int)&k_ui_inventory_data_limit + shifted_value);
                                if ((((int)(short)k_ui_inventory_data + (int)*default_slot <
                                      height) &&
                                     (height < (int)(short)k_ui_inventory_data +
                                                   (int)*default_slot + 0x20)) &&
                                    ((shifted_value =
                                          (int)(short)k_ui_inventory_data_next +
                                          (int)*(short *)((int)&k_ui_inventory_data_part +
                                                          shifted_value),
                                      shifted_value < detail_mode &&
                                          (detail_mode < shifted_value + 0x20)))) {
                                    if (*(short *)((int)((int)locals.item_id + item_id) * 4 +
                                                   actor_address + 0xba) == 0) {
                                        locals.saved_value = 0xff;
                                        locals.saved_value_part = 1;
                                    } else {
                                        default_slot = (short *)0x1;
                                        locals.saved_value = 1;
                                        locals.saved_value_part = 1;
                                        locals.saved_value_saved = 1;
                                        locals.item_id_next = item_id;
                                        audio_play_sample(7, locals.sample_descriptor_candidate, 1,
                                                          1);
                                    }
                                }
                                item_id = item_id + 1 & 0xff;
                                shifted_value = item_id << 2;
                            } while (item_id < 0xf);
                            goto continue_inventory_saved;
                        }
                        if (((((short)k_ui_inventory_data + 0x70 < height) &&
                              (height < (short)k_ui_inventory_data + 0x7e)) &&
                             ((short)k_ui_inventory_data_next + 0x26 < detail_mode)) &&
                            (detail_mode < (short)k_ui_inventory_data_next + 0x35)) {
                            item_id = 6;
                            sample_descriptor = locals.sample_descriptor_previous;
                            locals.saved_value_next = 1;
                        continue_inventory_part:
                            default_slot = (short *)0x1;
                            locals.saved_value_part = 1;
                            audio_play_sample(item_id, sample_descriptor, 1, 1);
                        } else {
                            if ((((short)k_ui_inventory_data + 0x70 < height) &&
                                 (height < (short)k_ui_inventory_data + 0x7e)) &&
                                (((short)k_ui_inventory_data_next + 0xba < detail_mode &&
                                  (default_slot = (short *)0x1,
                                   detail_mode < (short)k_ui_inventory_data_next + 0xc9)))) {
                                item_id = 6;
                                sample_descriptor = locals.sample_descriptor_previous;
                                locals.saved_value_next = 2;
                                goto continue_inventory_part;
                            }
                            if ((((short)k_ui_inventory_data + 0x86 < height) &&
                                 (height < (short)k_ui_inventory_data + 0xb4)) &&
                                (((short)k_ui_inventory_data_next + 0x25 < detail_mode &&
                                  (detail_mode < (short)k_ui_inventory_data_next + 0x45)))) {
                                locals.saved_value_next = 3;
                                locals.saved_value_part = 1;
                            } else {
                                if ((((height <= (short)k_ui_inventory_data + 0x80) ||
                                      ((short)k_ui_inventory_data + 0xb4 <= height)) ||
                                     (detail_mode <= (short)k_ui_inventory_data_next + 0x47)) ||
                                    ((short)k_ui_inventory_data_next + 0x67 <= detail_mode)) {
                                    if (((((short)k_ui_inventory_data + 0x80 < height) &&
                                          (height < (short)k_ui_inventory_data + 0xb4)) &&
                                         ((short)k_ui_inventory_data_next + 0x6b < detail_mode)) &&
                                        (default_slot = (short *)0x1,
                                         detail_mode < (short)k_ui_inventory_data_next + 0x86)) {
                                        item_id = 5;
                                        sample_descriptor = locals.sample_descriptor_next;
                                        locals.saved_value_next = 5;
                                    } else if ((((short)k_ui_inventory_data + 0x80 < height) &&
                                                (height < (short)k_ui_inventory_data + 0xb4)) &&
                                               (((short)k_ui_inventory_data_next + 0xa0 <
                                                     detail_mode &&
                                                 (detail_mode <
                                                  (short)k_ui_inventory_data_next + 0xba)))) {
                                        item_id = 5;
                                        sample_descriptor = locals.sample_descriptor_next;
                                        locals.saved_value_next = 6;
                                    } else {
                                        if ((((height <= (short)k_ui_inventory_data + 0x80) ||
                                              ((short)k_ui_inventory_data + 0xb4 <= height)) ||
                                             (detail_mode <=
                                              (short)k_ui_inventory_data_next + 0xc2)) ||
                                            (default_slot = (short *)0x1,
                                             (short)k_ui_inventory_data_next + 0xdc <=
                                                 detail_mode)) {
                                            if ((((short)k_ui_inventory_data + 0xb5 < height) &&
                                                 (height < (short)k_ui_inventory_data + 0x147)) &&
                                                (((short)k_ui_inventory_data_next + 0x26 <
                                                      detail_mode &&
                                                  (item_id = 0,
                                                   detail_mode <
                                                       (short)k_ui_inventory_data_next + 0xdb)))) {
                                                shifted_value = 0;
                                                do {
                                                    default_slot =
                                                        (short *)((int)&k_ui_inventory_data_saved +
                                                                  shifted_value);
                                                    if ((((int)(short)k_ui_inventory_data +
                                                              (int)*default_slot <
                                                          height) &&
                                                         (height < (int)(short)k_ui_inventory_data +
                                                                       (int)*default_slot +
                                                                       0x20)) &&
                                                        ((shifted_value =
                                                              (int)(short)k_ui_inventory_data_next +
                                                              (int)*(
                                                                  short
                                                                      *)((int)&k_ui_inventory_data_scaled +
                                                                         shifted_value),
                                                          shifted_value < detail_mode &&
                                                              (detail_mode <
                                                               shifted_value + 0x20)))) {
                                                        if (*(short *)(item_id * 2 + actor_address +
                                                                       8) == 0) {
                                                            locals.saved_value = 0xff;
                                                            locals.saved_value_part = 1;
                                                        } else {
                                                            default_slot = (short *)0x1;
                                                            locals.saved_value = 2;
                                                            locals.saved_value_part = 1;
                                                            locals.saved_value_saved = 1;
                                                            locals.item_id_next = item_id;
                                                            audio_play_sample(
                                                                7,
                                                                locals.sample_descriptor_candidate,
                                                                1, 1);
                                                        }
                                                    }
                                                    item_id = item_id + 1 & 0xff;
                                                    shifted_value = item_id << 2;
                                                } while (item_id < 10);
                                            }
                                            goto continue_inventory_saved;
                                        }
                                        item_id = 5;
                                        sample_descriptor = locals.sample_descriptor_next;
                                        locals.saved_value_next = 7;
                                    }
                                    goto continue_inventory_part;
                                }
                                locals.saved_value_next = 4;
                                locals.saved_value_part = 1;
                            }
                        }
                    continue_inventory_saved:
                        if (locals.saved_value_part != 1) {
                            locals.saved_value = 0xff;
                            locals.saved_value_next = 0xff;
                        }
                    }
                } else if (locals.event == 0x10) {
                    if (g_core_session_state_converted == locals.event_code) {
                        locals.event_code = 1;
                        default_slot = locals.event_position;
                        (*h1_gui->event_post)(0x10, 1, (uint32_t)locals.event_position);
                        goto continue_inventory_7;
                    }
                    if (locals.event_code == 1) {
                        locals.saved_value_limit = 0;
                    }
                }
            continue_inventory_scaled:
                event_handle_common_shortcuts(&locals.event);
                if (locals.saved_value_part != 1)
                    goto continue_inventory_7;
                locals.saved_value_part = 0;
                (*h1_gui->canvas_copy)(canvas_next, canvas);
                image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0,
                                   0x28);
                image_draw(locals.resource_id_next, k_ui_inventory_data_converted,
                           k_ui_inventory_data_remaining, 0x1a, 0x12, k_ui_inventory_data_2,
                           k_ui_inventory_data_3, canvas_next, 1);
                image_draw(locals.resource_id_candidate, k_ui_inventory_data,
                           k_ui_inventory_data_next, k_ui_inventory_data_previous,
                           k_ui_inventory_data_candidate, 0, 0, canvas_next, 1);
                image_draw(locals.resource_id_previous,
                           k_ui_inventory_data + k_ui_inventory_data_71,
                           k_ui_inventory_data_next + k_ui_inventory_data_72,
                           k_ui_inventory_data_73, k_ui_inventory_data_74, k_ui_inventory_data_79,
                           k_ui_inventory_data_80, canvas_next, 1);
                image_draw(locals.resource_id_previous,
                           k_ui_inventory_data + k_ui_inventory_data_75,
                           k_ui_inventory_data_next + k_ui_inventory_data_76,
                           k_ui_inventory_data_77, k_ui_inventory_data_78, k_ui_inventory_data_83,
                           k_ui_inventory_data_84, canvas_next, 1);
                default_slot = locals.item_id;
                inventory_draw_bag_item(actor_address + 0xb8, entry_index, (uint32_t)locals.item_id,
                                        canvas_next);
                inventory_draw_item_icon(actor_address, canvas_next);
                if (5 < locals.saved_value_scaled) {
                    if (locals.saved_value_scaled - 5 == 0) {
                        trap(7);
                    }
                    height = ((uint32_t)k_ui_inventory_data_next +
                              (int)(((uint32_t)locals.item_id / 3 & 0xffff) * 0x7a) /
                                  (int)(locals.saved_value_scaled - 5) +
                              0x37) *
                             0x10000;
                    default_slot = (short *)(height >> 0x10);
                    image_draw(locals.resource_id_part, k_ui_inventory_data + 0x70,
                               (short)((uint32_t)height >> 0x10), k_ui_inventory_data_44,
                               k_ui_inventory_data_45, k_ui_inventory_data_42,
                               k_ui_inventory_data_43, canvas_next, 0);
                }
                item_id = locals.image_descriptor;
                switch (locals.saved_value_next) {
                default:
                    goto continue_inventory_4;
                case 1:
                    layout_position = k_ui_inventory_data_next + 0x26;
                    height_next = k_ui_inventory_data_37;
                    source_x = k_ui_inventory_data_34;
                    destination_x_next = k_ui_inventory_data_36;
                    destination_y = k_ui_inventory_data_35;
                    break;
                case 2:
                    layout_position = k_ui_inventory_data_next + 0xba;
                    height_next = k_ui_inventory_data_41;
                    source_x = k_ui_inventory_data_38;
                    destination_x_next = k_ui_inventory_data_40;
                    destination_y = k_ui_inventory_data_39;
                    break;
                case 3:
                    destination_x = k_ui_inventory_data + 0x86;
                    default_slot =
                        (short *)((int)((k_ui_inventory_data_next + 0x25) * 0x10000) >> 0x10);
                    destination_x_next = 0x2e;
                    height_next = 0x20;
                    source_x = 0;
                    destination_y = 0;
                    goto continue_inventory_2;
                case 4:
                    height = k_ui_inventory_data_next + 0x47;
                    destination_y = 0x21;
                    height_next = 0x20;
                    goto continue_inventory_converted;
                case 5:
                    height = k_ui_inventory_data_next + 0x6b;
                    height_next = 0x1b;
                    destination_y = 0x42;
                continue_inventory_converted:
                    destination_x = k_ui_inventory_data + 0x80;
                    destination_x_next = 0x34;
                    default_slot = (short *)(height * 0x10000 >> 0x10);
                    source_x = 0;
                    goto continue_inventory_2;
                case 6:
                    destination_x_next = k_ui_inventory_data_73;
                    height_next = k_ui_inventory_data_74;
                    source_x = k_ui_inventory_data_81;
                    destination_y = k_ui_inventory_data_82;
                    layout_position = k_ui_inventory_data_72;
                    destination_x = k_ui_inventory_data_71;
                    goto continue_inventory_remaining;
                case 7:
                    destination_x_next = k_ui_inventory_data_77;
                    height_next = k_ui_inventory_data_78;
                    source_x = k_ui_inventory_data_85;
                    destination_y = k_ui_inventory_data_86;
                    layout_position = k_ui_inventory_data_76;
                    destination_x = k_ui_inventory_data_75;
                continue_inventory_remaining:
                    destination_x = k_ui_inventory_data + destination_x;
                    default_slot =
                        (short *)(int)(short)(k_ui_inventory_data_next + layout_position);
                    draw_flags = 1;
                    item_id = locals.resource_id_previous;
                    goto continue_inventory_3;
                }
                destination_x = k_ui_inventory_data + 0x70;
                default_slot = (short *)(int)layout_position;
                item_id = locals.resource_id_part;
            continue_inventory_2:
                draw_flags = 0;
            continue_inventory_3:
                image_draw(item_id, destination_x, (short)default_slot, destination_x_next,
                           height_next, source_x, destination_y, canvas_next, draw_flags);
            continue_inventory_4:
                if (locals.saved_value == 1) {
                    if (*(short *)((int)((int)locals.item_id + locals.item_id_next) * 4 +
                                   actor_address + 0xba) != 0) {
                        inventory_term_next = &k_ui_inventory_data_limit + locals.item_id_next * 2;
                        effect_id = *inventory_term_next;
                        goto continue_inventory_5;
                    }
                } else if ((locals.saved_value == 2) &&
                           (*(short *)(locals.item_id_next * 2 + actor_address + 8) != 0)) {
                    inventory_term_next = &k_ui_inventory_data_saved + locals.item_id_next * 2;
                    effect_id = *inventory_term_next;
                continue_inventory_5:
                    default_slot = (short *)((int)(((uint32_t)k_ui_inventory_data +
                                                    (uint32_t)effect_id + 0x20) *
                                                   0x10000) >>
                                             0x10);
                    (*h1_gui->rectangle_outline)(
                        (int)(((uint32_t)k_ui_inventory_data + (uint32_t)effect_id + -1) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_ui_inventory_data_next +
                               (uint32_t)inventory_term_next[1] + -1) *
                              0x10000) >>
                            0x10,
                        (uint32_t)default_slot,
                        (int)(((uint32_t)k_ui_inventory_data_next +
                               (uint32_t)inventory_term_next[1] + 0x20) *
                              0x10000) >>
                            0x10,
                        0xffffff, 0, canvas_next);
                }
                if (locals.saved_value_saved != 0) {
                    if (locals.saved_value == 1) {
                        height =
                            (int)((int)locals.item_id + locals.item_id_next) * 4 + actor_address;
                        locals.saved_value_remaining = height + 0xb8;
                        item_id = item_details_draw('\0', *(uint16_t *)(height + 0xba), 0, 0, 0, 0,
                                                    0, '\0', '\0', '\0');
                        detail_mode =
                            (uint32_t)k_ui_inventory_data +
                            (uint32_t)(uint16_t)(&k_ui_inventory_data_limit)[locals.item_id_next *
                                                                             2];
                        height = (detail_mode + 0x20) * 0x10000;
                        destination_x_next = (short)((uint32_t)height >> 0x10);
                        if (0x1e0 <
                            (int)(short)k_ui_inventory_data +
                                (int)(short)(&k_ui_inventory_data_limit)[locals.item_id_next * 2] +
                                0x11a) {
                            destination_x_next =
                                (short)((uint32_t)((((height >> 0x10) - detail_mode) + 0xc6) *
                                                   0x10000) >>
                                        0x10);
                        }
                        height = (int)((item_id * 0xd + 0x14) * 0x10000) >> 0x10;
                        if (height < 0x78) {
                            height = 0x78;
                        }
                        detail_mode = (int)(((uint32_t)k_ui_inventory_data_next +
                                             (uint32_t)(uint16_t)(&k_ui_inventory_data_part)
                                                 [locals.item_id_next * 2]) *
                                            0x10000) >>
                                      0x10;
                        if (0x110 < detail_mode + height) {
                            detail_mode =
                                ((detail_mode - (detail_mode + height)) + 0x110) * 0x10000 >> 0x10;
                        }
                        destination_y = (short)detail_mode;
                        image_draw_blended(locals.resource_id_limit, destination_x_next,
                                           destination_y, 0xfa, (short)height, 0, 0, canvas_next, 0,
                                           0x50);
                        source_x = *(short *)(locals.saved_value_remaining + 2);
                        detail_mode = 2;
                    } else {
                        if (locals.saved_value != 2)
                            goto continue_inventory_6;
                        locals.item_id_previous = locals.item_id_next * 2 + actor_address;
                        item_id =
                            item_details_draw('\0', *(uint16_t *)(locals.item_id_previous + 8), 0,
                                              0, 0, 0, 0, '\0', '\0', '\0');
                        detail_mode =
                            (uint32_t)k_ui_inventory_data +
                            (uint32_t)(uint16_t)(&k_ui_inventory_data_saved)[locals.item_id_next *
                                                                             2];
                        height = (detail_mode + 0x20) * 0x10000;
                        destination_x_next = (short)((uint32_t)height >> 0x10);
                        if (0x1e0 <
                            (int)(short)k_ui_inventory_data +
                                (int)(short)(&k_ui_inventory_data_saved)[locals.item_id_next * 2] +
                                0x11a) {
                            destination_x_next =
                                (short)((uint32_t)((((height >> 0x10) - detail_mode) + 0xc6) *
                                                   0x10000) >>
                                        0x10);
                        }
                        height = (int)((item_id * 0xd + 0x14) * 0x10000) >> 0x10;
                        if (height < 0x78) {
                            height = 0x78;
                        }
                        detail_mode = (int)(((uint32_t)k_ui_inventory_data_next +
                                             (uint32_t)(uint16_t)(&k_ui_inventory_data_scaled)
                                                 [locals.item_id_next * 2]) *
                                            0x10000) >>
                                      0x10;
                        if (0x110 < detail_mode + height) {
                            detail_mode =
                                ((detail_mode - (detail_mode + height)) + 0x110) * 0x10000 >> 0x10;
                        }
                        destination_y = (short)detail_mode;
                        image_draw_blended(locals.resource_id_limit, destination_x_next,
                                           destination_y, 0xfa, (short)height, 0, 0, canvas_next, 0,
                                           0x50);
                        source_x = *(short *)(locals.item_id_previous + 8);
                        detail_mode = locals.saved_value;
                    }
                    default_slot = (short *)0xfa;
                    inventory_draw_item_entry(destination_x_next, destination_y, 0xfa,
                                              (short)height, source_x, canvas_next,
                                              (uint8_t)detail_mode, (uint8_t)item_id, 0, '\0');
                }
            continue_inventory_6:
                (*h1_gui->canvas_copy)(0, canvas_next);
            continue_inventory_7:
            } while (locals.saved_value_limit != 0);
            inventory_term_previous = &g_image_is_decoded + locals.resource_id_candidate;
            (*h1_gui->canvas_copy)(0, canvas);
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                *inventory_term_previous = '\0';
            }
            inventory_term_previous = &g_image_is_decoded + locals.resource_id;
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *inventory_term_previous = '\0';
            }
            inventory_term_previous = &g_image_is_decoded + locals.resource_id_limit;
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_limit * 0xc));
                *inventory_term_previous = '\0';
            }
            inventory_term_previous = &g_image_is_decoded + locals.image_descriptor;
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.image_descriptor * 0xc));
                *inventory_term_previous = '\0';
            }
            inventory_term_previous = &g_image_is_decoded + locals.resource_id_part;
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_part * 0xc));
                *inventory_term_previous = '\0';
            }
            inventory_term_previous = &g_image_is_decoded + locals.resource_id_next;
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *inventory_term_previous = '\0';
            }
            inventory_term_previous = &g_image_is_decoded + locals.resource_id_previous;
            if (*inventory_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                *inventory_term_previous = '\0';
            }
            canvas = 0;
            if (entry_index != 0) {
                height = 0;
                do {
                    canvas_next = (uint32_t)*(uint16_t *)(height + actor_address + 0xba);
                    if (((canvas_next != 0) &&
                         (canvas_next = item_definition_get(canvas_next), canvas_next != 0)) &&
                        ((&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] != '\0')) {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images +
                                       (uint32_t)*(uint16_t *)(canvas_next + 0x12) * 0xc));
                        (&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] = 0;
                    }
                    canvas = canvas + 1 & 0xff;
                    height = canvas << 2;
                } while (canvas < entry_index);
            }
            canvas = 0;
            height = 0;
            do {
                canvas_next = (uint32_t)*(uint16_t *)(height + actor_address + 8);
                if (((canvas_next != 0) &&
                     (canvas_next = item_definition_get(canvas_next), canvas_next != 0)) &&
                    ((&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] != '\0')) {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images +
                                   (uint32_t)*(uint16_t *)(canvas_next + 0x12) * 0xc));
                    (&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] = 0;
                }
                canvas = canvas + 1 & 0xff;
                height = canvas << 1;
            } while (canvas < 10);
            canvas = 0;
            if (entry_index != 0) {
                height = 0;
                do {
                    item_record_list_release(
                        (uint32_t)*(uint16_t *)(height + actor_address + 0xba));
                    canvas = canvas + 1 & 0xff;
                    height = canvas << 2;
                } while (canvas < entry_index);
            }
            canvas = 0;
            do {
                item_record_list_release((uint32_t)*(uint16_t *)(canvas * 2 + actor_address + 8));
                canvas = canvas + 1 & 0xff;
            } while (canvas < 10);
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2715);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2714);
            audio_play_sample(6, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_previous);
            resource_release(0x2717);
            audio_play_sample(7, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_candidate);
            canvas = resource_release(0x2716);
            if ((locals.saved_value_candidate - 2 & 0xff) < 6) {
                inventory_term = locals.saved_value_candidate < 8;
                locals.event = 0x10;
                switch (locals.saved_value_candidate) {
                case 2:
                    locals.event_code = (uint32_t)g_core_session_state_saved;
                    break;
                case 3:
                    locals.event_code = (uint32_t)g_core_session_state_scaled;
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
                (*h1_gui->event_post)(0x10, locals.event_code, (uint32_t)locals.event_position);
                locals.event = 2;
                if (inventory_term) {
                    /* WARNING: Switch is manually overridden */
                    switch (locals.saved_value_candidate) {
                    case 2:
                        locals.event_position = (short *)((k_ui_character_data_9 + 8) * 0x10000 +
                                                          (int)k_ui_character_data_8 + 0x46);
                        break;
                    case 3:
                        locals.event_position = (short *)((k_ui_character_data_9 + 8) * 0x10000 +
                                                          (int)k_ui_character_data_8 + 100);
                        break;
                    case 4:
                        locals.event_position = (short *)((k_ui_character_data_9 + 8) * 0x10000 +
                                                          (int)k_ui_character_data_8 + 0x17c);
                        break;
                    case 5:
                        locals.event_position = (short *)((k_ui_character_data_9 + 8) * 0x10000 +
                                                          (int)k_ui_character_data_8 + 0x19a);
                        break;
                    case 6:
                        locals.event_position = (short *)((k_ui_character_data_9 + 8) * 0x10000 +
                                                          (int)k_ui_character_data_8 + 0x1b6);
                        break;
                    case 7:
                        locals.event_position = (short *)((k_ui_character_data_9 + 8) * 0x10000 +
                                                          (int)k_ui_character_data_8 + 0x1d1);
                    }
                }
                canvas =
                    (*h1_gui->event_post)(2, locals.event_code, (uint32_t)locals.event_position);
            }
        }
    }
    return canvas;
}

/**
 * 处理背包与公共容器之间的物品移动。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t storage_dialog_run(int actor_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[320];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[200];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[196];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_first_slot[232];
            uint32_t first_slot;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[32];
            int sample_descriptor[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_next[64];
            int sample_descriptor_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_previous[96];
            int sample_descriptor_previous[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_candidate[128];
            int sample_descriptor_candidate[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[184];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[168];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_first_slot_next[236];
            uint32_t first_slot_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[240];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[172];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[176];
            uint32_t image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_candidate[180];
            uint32_t resource_id_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_digit_resource[188];
            uint32_t digit_resource;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y[228];
            uint32_t destination_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value[164];
            uint32_t value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[208];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[212];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[160];
            int saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[244];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[204];
            int saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y_next[220];
            uint32_t destination_y_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[216];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[224];
            uint32_t saved_value_remaining;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_2[4];
            int saved_value_2;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[15];
            uint8_t record_buffer[17];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_3[248];
            int saved_value_3;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_page[256];
            uint32_t page;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_4[252];
            int saved_value_4;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id[192];
            uint32_t item_id;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 200, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 196, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), first_slot) == 232, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 64,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 96,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_candidate) == 128,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 184, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 168, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), first_slot_next) == 236, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 240,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 172,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 176, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 180,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), digit_resource) == 188, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y) == 228, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value) == 164, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 208,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 212, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 160, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 244, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 204, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y_next) == 220, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 216,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 224,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_2) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 15, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_3) == 248, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), page) == 256, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_4) == 252, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id) == 192, "local record offset");
    short height;
    short source_x;
    short inventory_term;
    short inventory_term_next;
    bool inventory_term_previous;
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t capacity;
    uint32_t default_slot;
    uint16_t *inventory_term_candidate;
    int shifted_value;
    int inventory_term_limit;
    char enabled;
    uint16_t item_id;
    uint32_t channel;
    int *sample_descriptor;
    short destination_y;
    int default_slot_next;
    short destination_x;
    char *inventory_term_part;
    uint32_t item_id_next;
    uint8_t *text;
    int height_next;
    char *item_definition;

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
            (*h1_gui->text_background_set)(0, canvas_next);
            locals.saved_value = 0xff;
            (*h1_gui->font_select)(0, canvas_next);
            locals.saved_value_next = 0xff;
            locals.first_slot = 0;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_previous);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_candidate);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0, 0x28);
            script_run_resource(99, '\x01', 0x33);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            image_draw(locals.resource_id_next, k_ui_inventory_data_47, k_ui_inventory_data_48,
                       k_ui_inventory_data_49, k_ui_inventory_data_50, 0, 0, canvas_next, 1);
            locals.first_slot_next = 0;
            locals.saved_value_previous = 0;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            script_run_resource(99, '\x01', 0xe);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x34);
            locals.image_descriptor = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xf);
            locals.resource_id_candidate = (uint32_t)g_selected_resource;
            default_slot_next = 0x10;
            script_run_resource(99, '\x01', 0x10);
            locals.digit_resource = (uint32_t)g_selected_resource;
            capacity = inventory_find_ui_slot(actor_address, '\x02', default_slot_next);
            height_next = capacity + 3;
            if ((int)(capacity + 3) < 0) {
                height_next = capacity + 6;
            }
            locals.destination_y = height_next >> 2 & 0xffff;
            default_slot = inventory_find_ui_slot(actor_address, '\x01', default_slot_next);
            locals.value = 1000;
            locals.saved_value_candidate = 0;
            locals.saved_value_limit = 0;
            locals.saved_value_part = 1;
            locals.saved_value_saved = 1;
            locals.saved_value_scaled = 0;
            locals.destination_y_next = (int)(default_slot + 2) / 3 & 0xffff;
            locals.saved_value_converted = default_slot;
            locals.saved_value_remaining = capacity;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 0x10) {
                    if (locals.saved_value_2 == 1) {
                        locals.saved_value_part = 0;
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    } else if (locals.saved_value_2 == 0x6f) {
                        if (locals.saved_value_candidate != 0) {
                            text = locals.record_buffer + 1;
                            bytes_fill(text, '\0', 10);
                            (*h1_gui->integer_format)(locals.value, (uint32_t)text, 10);
                            item_id_next = string_length((char *)text);
                            if ((item_id_next & 0xff) != 0) {
                                locals.record_buffer[item_id_next & 0xff] = '\0';
                                locals.value = string_to_decimal((uint32_t)text);
                                goto continue_inventory_limit;
                            }
                        }
                        goto continue_inventory_6;
                    }
                continue_inventory:
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_saved == 1) {
                        locals.saved_value_saved = 0;
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        inventory_draw_storage_item(actor_address + 0x184, capacity,
                                                    locals.first_slot_next, canvas_next);
                        inventory_draw_shop_item(actor_address + 0xb8, default_slot,
                                                 locals.first_slot, canvas_next);
                        hud_draw_number(k_ui_inventory_data_47 + 0xc, k_ui_inventory_data_48 + 0xc6,
                                        *(uint32_t *)(actor_address + 0x7a4),
                                        (uint16_t)locals.digit_resource, k_ui_inventory_data_6,
                                        (uint32_t)k_ui_inventory_data_7, '\n', '\x01', '\0',
                                        canvas_next);
                        hud_draw_number(
                            k_ui_inventory_data_47 + 0xf5, k_ui_inventory_data_48 + 0xc6,
                            *(uint32_t *)(actor_address + 4), (uint16_t)locals.digit_resource,
                            k_ui_inventory_data_6, (uint32_t)k_ui_inventory_data_7, '\n', '\x01',
                            '\0', canvas_next);
                        hud_draw_number(
                            k_ui_inventory_data_47 + 0x91, k_ui_inventory_data_48 + 0xc6,
                            locals.value, (uint16_t)locals.digit_resource, k_ui_inventory_data_6,
                            (uint32_t)k_ui_inventory_data_7, '\x06', '\x01', '\0', canvas_next);
                        if ((locals.saved_value_candidate != 0) &&
                            (locals.saved_value_limit == 0xf)) {
                            (*h1_gui->canvas_clear_region)(
                                (int)((k_ui_inventory_data_47 + 0xc2) * 0x10000) >> 0x10,
                                (int)((k_ui_inventory_data_48 + 199) * 0x10000) >> 0x10,
                                (int)((k_ui_inventory_data_47 + 0xc3) * 0x10000) >> 0x10,
                                (int)((k_ui_inventory_data_48 + 0xd1) * 0x10000) >> 0x10,
                                canvas_next);
                        }
                        if (4 < locals.destination_y) {
                            if (locals.destination_y - 4 == 0) {
                                trap(7);
                            }
                            image_draw(locals.resource_id_candidate, k_ui_inventory_data_47 + 0x90,
                                       (short)(((uint32_t)k_ui_inventory_data_48 +
                                                (int)((locals.first_slot_next >> 2) * 0x59) /
                                                    (int)(locals.destination_y - 4) +
                                                0x37) *
                                                   0x10000 >>
                                               0x10),
                                       k_ui_inventory_data_44, k_ui_inventory_data_45,
                                       k_ui_inventory_data_42, k_ui_inventory_data_43, canvas_next,
                                       0);
                        }
                        if (4 < locals.destination_y_next) {
                            if (locals.destination_y_next - 4 == 0) {
                                trap(7);
                            }
                            image_draw(locals.resource_id_candidate, k_ui_inventory_data_47 + 0x138,
                                       (short)(((uint32_t)k_ui_inventory_data_48 +
                                                (int)((locals.first_slot / 3 & 0xffff) * 0x59) /
                                                    (int)(locals.destination_y_next - 4) +
                                                0x37) *
                                                   0x10000 >>
                                               0x10),
                                       k_ui_inventory_data_44, k_ui_inventory_data_45,
                                       k_ui_inventory_data_42, k_ui_inventory_data_43, canvas_next,
                                       0);
                        }
                        if (locals.saved_value_next != 0xff) {
                            if (locals.saved_value_next < 5) {
                                inventory_term =
                                    (&k_ui_inventory_data_55)[locals.saved_value_next * 4];
                                inventory_term_next =
                                    (&k_ui_inventory_data_56)[locals.saved_value_next * 4];
                                height = (&k_ui_inventory_data_58)[locals.saved_value_next * 4];
                                destination_y =
                                    *(short *)(locals.saved_value_next * 4 + -0x7c395202);
                                destination_x =
                                    (&k_ui_inventory_data_57)[locals.saved_value_next * 4];
                                source_x = *(short *)(locals.saved_value_next * 4 + -0x7c395204);
                                item_id_next = locals.image_descriptor;
                            } else {
                                height_next = (int)(locals.saved_value_next + 1) % 2;
                                inventory_term =
                                    (&k_ui_inventory_data_55)[locals.saved_value_next * 4];
                                inventory_term_next =
                                    (&k_ui_inventory_data_56)[locals.saved_value_next * 4];
                                destination_y = (&k_ui_inventory_data_35)[height_next * 8];
                                source_x = (&k_ui_inventory_data_34)[height_next * 8];
                                height = (&k_ui_inventory_data_37)[height_next * 8];
                                destination_x = (&k_ui_inventory_data_36)[height_next * 8];
                                item_id_next = locals.resource_id_candidate;
                            }
                            image_draw(item_id_next, k_ui_inventory_data_47 + inventory_term,
                                       k_ui_inventory_data_48 + inventory_term_next, destination_x,
                                       height, source_x, destination_y, canvas_next, 0);
                        }
                        if (locals.saved_value == 1) {
                            if (*(short *)((locals.first_slot_next + locals.saved_value_previous) *
                                               4 +
                                           actor_address + 0x186) != 0) {
                                inventory_term_candidate =
                                    &k_ui_inventory_data_51 + locals.saved_value_previous * 2;
                                item_id = *inventory_term_candidate;
                                goto continue_inventory_next;
                            }
                        } else if ((locals.saved_value == 2) &&
                                   (*(short *)((locals.first_slot + locals.saved_value_previous) *
                                                   4 +
                                               actor_address + 0xba) != 0)) {
                            inventory_term_candidate =
                                &k_ui_inventory_data_53 + locals.saved_value_previous * 2;
                            item_id = *inventory_term_candidate;
                        continue_inventory_next:
                            (*h1_gui->rectangle_outline)(
                                (int)(((uint32_t)k_ui_inventory_data_47 + (uint32_t)item_id + -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_inventory_data_48 +
                                       (uint32_t)inventory_term_candidate[1] + -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_inventory_data_47 + (uint32_t)item_id +
                                       0x20) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_inventory_data_48 +
                                       (uint32_t)inventory_term_candidate[1] + 0x20) *
                                      0x10000) >>
                                    0x10,
                                0xffffff, 0, canvas_next);
                        }
                        if (locals.saved_value_scaled != 0) {
                            if (locals.saved_value == 1) {
                                height_next =
                                    (locals.first_slot_next + locals.saved_value_previous) * 4 +
                                    actor_address;
                                locals.saved_value_3 = height_next + 0x180;
                                locals.page =
                                    item_details_draw('\0', *(uint16_t *)(height_next + 0x186), 0,
                                                      0, 0, 0, 0, '\0', '\0', '\0');
                                default_slot_next = (uint32_t)k_ui_inventory_data_47 +
                                                    (uint32_t)(uint16_t)(&k_ui_inventory_data_51)
                                                        [locals.saved_value_previous * 2];
                                height_next = (default_slot_next + 0x20) * 0x10000;
                                destination_x = (short)((uint32_t)height_next >> 0x10);
                                if (0x1e0 < (int)(short)k_ui_inventory_data_47 +
                                                (int)(short)(&k_ui_inventory_data_51)
                                                    [locals.saved_value_previous * 2] +
                                                0x11a) {
                                    destination_x = (short)((uint32_t)((((height_next >> 0x10) -
                                                                         default_slot_next) +
                                                                        0xc6) *
                                                                       0x10000) >>
                                                            0x10);
                                }
                                height_next = (int)((locals.page * 0xd + 0x14) * 0x10000) >> 0x10;
                                if (height_next < 0x78) {
                                    height_next = 0x78;
                                }
                                default_slot_next =
                                    (int)(((uint32_t)k_ui_inventory_data_48 +
                                           (uint32_t)(uint16_t)(&k_ui_inventory_data_52)
                                               [locals.saved_value_previous * 2]) *
                                          0x10000) >>
                                    0x10;
                                if (0x110 < default_slot_next + height_next) {
                                    default_slot_next =
                                        ((default_slot_next - (default_slot_next + height_next)) +
                                         0x110) *
                                            0x10000 >>
                                        0x10;
                                }
                                destination_y = (short)default_slot_next;
                                image_draw_blended(locals.resource_id_previous, destination_x,
                                                   destination_y, 0xfa, (short)height_next, 0, 0,
                                                   canvas_next, 0, 0x50);
                                height = *(short *)(locals.saved_value_3 + 6);
                                default_slot_next = 2;
                            } else {
                                if (locals.saved_value != 2)
                                    goto continue_inventory_previous;
                                height_next =
                                    (locals.first_slot + locals.saved_value_previous) * 4 +
                                    actor_address;
                                locals.saved_value_4 = height_next + 0xb8;
                                locals.page =
                                    item_details_draw('\0', *(uint16_t *)(height_next + 0xba), 0, 0,
                                                      0, 0, 0, '\0', '\0', '\0');
                                default_slot_next = (uint32_t)k_ui_inventory_data_47 +
                                                    (uint32_t)(uint16_t)(&k_ui_inventory_data_53)
                                                        [locals.saved_value_previous * 2];
                                height_next = (default_slot_next + 0x20) * 0x10000;
                                destination_x = (short)((uint32_t)height_next >> 0x10);
                                if (0x1e0 < (int)(short)k_ui_inventory_data_47 +
                                                (int)(short)(&k_ui_inventory_data_53)
                                                    [locals.saved_value_previous * 2] +
                                                0x11a) {
                                    destination_x = (short)((uint32_t)((((height_next >> 0x10) -
                                                                         default_slot_next) +
                                                                        0xc6) *
                                                                       0x10000) >>
                                                            0x10);
                                }
                                height_next = (int)((locals.page * 0xd + 0x14) * 0x10000) >> 0x10;
                                if (height_next < 0x78) {
                                    height_next = 0x78;
                                }
                                default_slot_next =
                                    (int)(((uint32_t)k_ui_inventory_data_48 +
                                           (uint32_t)(uint16_t)(&k_ui_inventory_data_54)
                                               [locals.saved_value_previous * 2]) *
                                          0x10000) >>
                                    0x10;
                                if (0x110 < default_slot_next + height_next) {
                                    default_slot_next =
                                        ((default_slot_next - (default_slot_next + height_next)) +
                                         0x110) *
                                            0x10000 >>
                                        0x10;
                                }
                                destination_y = (short)default_slot_next;
                                image_draw_blended(locals.resource_id_previous, destination_x,
                                                   destination_y, 0xfa, (short)height_next, 0, 0,
                                                   canvas_next, 0, 0x50);
                                height = *(short *)(locals.saved_value_4 + 2);
                                default_slot_next = locals.saved_value;
                            }
                            inventory_draw_item_entry(destination_x, destination_y, 0xfa,
                                                      (short)height_next, height, canvas_next,
                                                      (uint8_t)default_slot_next,
                                                      (uint8_t)locals.page, 0, '\0');
                        }
                    continue_inventory_previous:
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                } else {
                    if (0x10 < locals.event) {
                        if (locals.event == 0x11) {
                            if (locals.saved_value_candidate == 0)
                                goto continue_inventory_6;
                            text = locals.record_buffer + 1;
                            bytes_fill(text, '\0', 10);
                            (*h1_gui->integer_format)(locals.value, (uint32_t)text, 10);
                            item_id_next = string_length((char *)text);
                            if ((((item_id_next & 0xff) < 6) && (locals.saved_value_2 < 0x80)) &&
                                (locals.saved_value_2 - 0x30U < 10)) {
                                text[item_id_next & 0xff] = (uint8_t)locals.saved_value_2;
                                locals.value = string_to_decimal((uint32_t)text);
                            continue_inventory_candidate:
                                locals.saved_value_saved = 1;
                            }
                        } else if (locals.event == 0x144) {
                            locals.saved_value_limit = locals.saved_value_limit + 1 & 0xff;
                            if (locals.saved_value_limit == 0xf) {
                            continue_inventory_limit:
                                locals.saved_value_saved = 1;
                            } else if (locals.saved_value_limit == 0x1e) {
                                locals.saved_value_limit = 0;
                                goto continue_inventory_candidate;
                            }
                        }
                        goto continue_inventory;
                    }
                    if (locals.event == 1) {
                        height_next = (int)(short)locals.event_position;
                        default_slot_next = (int)FIELD2(locals.event_position, 2);
                        item_id = k_ui_inventory_data_47;
                        if ((((short)k_ui_inventory_data_47 + 0xb < height_next) &&
                             (height_next < (short)k_ui_inventory_data_47 + 0x8f)) &&
                            (((short)k_ui_inventory_data_48 + 0x25 < default_slot_next &&
                              (item_id_next = 0,
                               default_slot_next < (short)k_ui_inventory_data_48 + 0xa9)))) {
                            shifted_value = 0;
                            do {
                                inventory_term_limit =
                                    (int)(short)item_id +
                                    (int)*(short *)((int)&k_ui_inventory_data_51 + shifted_value);
                                if (((inventory_term_limit < height_next) &&
                                     (height_next < inventory_term_limit + 0x20)) &&
                                    ((shifted_value = (int)(short)k_ui_inventory_data_48 +
                                                      (int)*(short *)((int)&k_ui_inventory_data_52 +
                                                                      shifted_value),
                                      shifted_value < default_slot_next &&
                                          (default_slot_next < shifted_value + 0x20)))) {
                                    locals.saved_value = 1;
                                    locals.saved_value_saved = 1;
                                    if (*(short *)((locals.first_slot_next + item_id_next) * 4 +
                                                   actor_address + 0x186) == 0) {
                                        locals.saved_value = 0xff;
                                        locals.saved_value_saved = 1;
                                    } else {
                                        audio_play_sample(7, locals.sample_descriptor_candidate, 1,
                                                          1);
                                        locals.saved_value_scaled = 1;
                                        item_id = k_ui_inventory_data_47;
                                        locals.saved_value_previous = item_id_next;
                                    }
                                }
                                item_id_next = item_id_next + 1 & 0xff;
                                shifted_value = item_id_next << 2;
                            } while (item_id_next < 0x10);
                        continue_inventory_part:
                            item_id_next = 0;
                            shifted_value = 0;
                        } else {
                            item_id_next = 0;
                            if (height_next <= (short)k_ui_inventory_data_47 + 0xd4)
                                goto continue_inventory_part;
                            shifted_value = 0;
                            if (height_next < (short)k_ui_inventory_data_47 + 0x137) {
                                shifted_value = 0;
                                if (((short)k_ui_inventory_data_48 + 0x25 < default_slot_next) &&
                                    (shifted_value = 0,
                                     default_slot_next < (short)k_ui_inventory_data_48 + 0xa9)) {
                                    item_id_next = 0;
                                    shifted_value = 0;
                                    do {
                                        inventory_term_limit =
                                            (int)(short)item_id +
                                            (int)*(short *)((int)&k_ui_inventory_data_53 +
                                                            shifted_value);
                                        if ((((inventory_term_limit < height_next) &&
                                              (height_next < inventory_term_limit + 0x20)) &&
                                             (shifted_value =
                                                  (int)(short)k_ui_inventory_data_48 +
                                                  (int)*(short *)((int)&k_ui_inventory_data_54 +
                                                                  shifted_value),
                                              shifted_value < default_slot_next)) &&
                                            (default_slot_next < shifted_value + 0x20)) {
                                            locals.saved_value = 2;
                                            locals.saved_value_saved = 1;
                                            if (*(short *)((locals.first_slot + item_id_next) * 4 +
                                                           actor_address + 0xba) == 0) {
                                                locals.saved_value = 0xff;
                                                locals.saved_value_saved = 1;
                                            } else {
                                                audio_play_sample(
                                                    7, locals.sample_descriptor_candidate, 1, 1);
                                                locals.saved_value_scaled = 1;
                                                item_id = k_ui_inventory_data_47;
                                                locals.saved_value_previous = item_id_next;
                                            }
                                        }
                                        item_id_next = item_id_next + 1 & 0xff;
                                        shifted_value = item_id_next << 2;
                                    } while (item_id_next < 0xc);
                                    goto continue_inventory_part;
                                }
                            }
                        }
                        do {
                            inventory_term_limit =
                                (int)(short)item_id +
                                (int)*(short *)((int)&k_ui_inventory_data_55 + shifted_value);
                            if (((inventory_term_limit < height_next) &&
                                 (height_next <
                                  inventory_term_limit +
                                      *(short *)((int)&k_ui_inventory_data_57 + shifted_value))) &&
                                ((inventory_term_limit =
                                      (int)(short)k_ui_inventory_data_48 +
                                      (int)*(short *)((int)&k_ui_inventory_data_56 + shifted_value),
                                  inventory_term_limit < default_slot_next &&
                                      (default_slot_next <
                                       inventory_term_limit +
                                           *(short *)((int)&k_ui_inventory_data_58 +
                                                      shifted_value))))) {
                                locals.saved_value_saved = 1;
                                locals.saved_value_next = item_id_next;
                                if (item_id_next == 2) {
                                    channel = 5;
                                    sample_descriptor = locals.sample_descriptor_next;
                                } else {
                                    channel = 6;
                                    if (item_id_next < 5)
                                        break;
                                    sample_descriptor = locals.sample_descriptor_previous;
                                }
                                audio_play_sample(channel, sample_descriptor, 1, 1);
                                item_id = k_ui_inventory_data_47;
                                break;
                            }
                            item_id_next = item_id_next + 1 & 0xff;
                            shifted_value = item_id_next << 3;
                        } while (item_id_next < 9);
                        locals.saved_value_candidate = 0;
                        if (((((short)item_id + 0x8d < height_next) &&
                              (height_next < (short)item_id + 0xc4)) &&
                             ((short)k_ui_inventory_data_48 + 0xc5 < default_slot_next)) &&
                            (default_slot_next < (short)k_ui_inventory_data_48 + 0xd3)) {
                            locals.saved_value_candidate = 1;
                            locals.saved_value_saved = 1;
                            audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                        }
                        if (locals.saved_value_saved == 0) {
                            locals.saved_value_next = 0xff;
                            locals.saved_value = 0xff;
                        }
                        goto continue_inventory;
                    }
                    height_next = (int)(short)locals.event_position;
                    if (locals.event != 2)
                        goto continue_inventory;
                    default_slot_next = (int)locals.event_position >> 0x10;
                    locals.saved_value_next = 0xff;
                    locals.saved_value_saved = 1;
                    locals.saved_value_scaled = 0;
                    if ((((short)k_ui_inventory_data_47 + 0x12e < height_next) &&
                         (height_next < (short)k_ui_inventory_data_47 + 0x14e)) &&
                        (((short)k_ui_inventory_data_48 + 3 < default_slot_next &&
                          (default_slot_next < (short)k_ui_inventory_data_48 + 0x18)))) {
                        locals.event = 0x10;
                        locals.saved_value_2 = 1;
                        (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    } else {
                        item_id_next = 5;
                        shifted_value = 0x28;
                        do {
                            inventory_term_limit =
                                (int)(short)k_ui_inventory_data_47 +
                                (int)*(short *)((int)&k_ui_inventory_data_55 + shifted_value);
                            if (((inventory_term_limit < height_next) &&
                                 (height_next <
                                  inventory_term_limit +
                                      *(short *)((int)&k_ui_inventory_data_57 + shifted_value))) &&
                                ((inventory_term_limit =
                                      (int)(short)k_ui_inventory_data_48 +
                                      (int)*(short *)((int)&k_ui_inventory_data_56 + shifted_value),
                                  inventory_term_limit < default_slot_next &&
                                      (default_slot_next <
                                       inventory_term_limit +
                                           *(short *)((int)&k_ui_inventory_data_58 +
                                                      shifted_value)))))
                                break;
                            item_id_next = item_id_next + 1 & 0xff;
                            shifted_value = item_id_next << 3;
                        } while (item_id_next < 9);
                        if (item_id_next == 6) {
                            if ((int)(locals.first_slot_next >> 2) <
                                (int)(locals.destination_y - 4)) {
                                item_id_next = locals.first_slot_next + 4;
                            continue_inventory_saved:
                                locals.first_slot_next = item_id_next & 0xffff;
                                goto continue_inventory_converted;
                            }
                        } else if (item_id_next < 7) {
                            if (item_id_next != 5)
                                goto continue_inventory_converted;
                            item_id_next = locals.first_slot_next - 4;
                            if (locals.first_slot_next != 0)
                                goto continue_inventory_saved;
                        } else if (item_id_next == 7) {
                            if (locals.first_slot != 0) {
                                locals.first_slot = locals.first_slot - 3;
                            continue_inventory_scaled:
                                locals.first_slot = locals.first_slot & 0xffff;
                                goto continue_inventory_converted;
                            }
                        } else if (item_id_next == 8) {
                            if ((int)(locals.first_slot / 3 & 0xffff) <
                                (int)(locals.destination_y_next - 4)) {
                                locals.first_slot = locals.first_slot + 3;
                                goto continue_inventory_scaled;
                            }
                        } else {
                        continue_inventory_converted:
                            item_id_next = 3;
                            shifted_value = 0x18;
                            do {
                                inventory_term_limit =
                                    (int)(short)k_ui_inventory_data_47 +
                                    (int)*(short *)((int)&k_ui_inventory_data_55 + shifted_value);
                                if ((((inventory_term_limit < height_next) &&
                                      (height_next < inventory_term_limit +
                                                         *(short *)((int)&k_ui_inventory_data_57 +
                                                                    shifted_value))) &&
                                     (inventory_term_limit =
                                          (int)(short)k_ui_inventory_data_48 +
                                          (int)*(short *)((int)&k_ui_inventory_data_56 +
                                                          shifted_value),
                                      inventory_term_limit < default_slot_next)) &&
                                    (default_slot_next <
                                     inventory_term_limit +
                                         *(short *)((int)&k_ui_inventory_data_58 + shifted_value)))
                                    break;
                                item_id_next = item_id_next + 1 & 0xff;
                                shifted_value = item_id_next << 3;
                            } while (item_id_next < 5);
                            if (item_id_next == 3) {
                                enabled = '\b';
                            continue_inventory_remaining:
                                story_update_music(enabled, locals.value);
                            } else {
                                enabled = '\a';
                                if (item_id_next == 4)
                                    goto continue_inventory_remaining;
                            }
                            if (locals.saved_value == 1) {
                                shifted_value =
                                    (locals.first_slot_next + locals.saved_value_previous) * 4 +
                                    actor_address;
                                item_id_next = (uint32_t)*(uint16_t *)(shifted_value + 0x186);
                                if (((item_id_next != 0) &&
                                     (item_definition = (char *)item_definition_get(item_id_next),
                                      item_definition != (char *)0x0)) &&
                                    (*item_definition != '\x04')) {
                                    item_id = *(uint16_t *)(shifted_value + 0x186);
                                    locals.saved_value_remaining = capacity;
                                continue_inventory_2:
                                    locals.item_id = (uint32_t)item_id;
                                continue_inventory_3:
                                    capacity = 0;
                                    shifted_value = 0;
                                    do {
                                        inventory_term_limit =
                                            (int)(short)k_ui_inventory_data_47 +
                                            (int)*(short *)((int)&k_ui_inventory_data_55 +
                                                            shifted_value);
                                        default_slot = capacity + 1;
                                        if ((((inventory_term_limit < height_next) &&
                                              (height_next <
                                               inventory_term_limit +
                                                   *(short *)((int)&k_ui_inventory_data_57 +
                                                              shifted_value))) &&
                                             (inventory_term_limit =
                                                  (int)(short)k_ui_inventory_data_48 +
                                                  (int)*(short *)((int)&k_ui_inventory_data_56 +
                                                                  shifted_value),
                                              inventory_term_limit < default_slot_next)) &&
                                            (default_slot_next <
                                             inventory_term_limit +
                                                 *(short *)((int)&k_ui_inventory_data_58 +
                                                            shifted_value)))
                                            break;
                                        capacity = default_slot & 0xff;
                                        shifted_value = capacity << 3;
                                    } while (capacity < 3);
                                    item_id = (uint16_t)locals.item_id;
                                    if (capacity == 1) {
                                        if (locals.saved_value == 2) {
                                            default_slot = 2;
                                            capacity = equipment_equip_item(actor_address, item_id,
                                                                            '\x02');
                                            if (capacity != 0) {
                                                inventory_remove_item_by_id(
                                                    actor_address, (short)locals.item_id, 1, 1);
                                                item_id = (uint16_t)locals.item_id;
                                            continue_inventory_4:
                                                default_slot = 0;
                                                audio_play_positional_effect(
                                                    item_id, (int)item_definition, 0,
                                                    &g_ui_inventory_state);
                                            }
                                        }
                                    } else if (capacity < 2) {
                                        if ((capacity == 0) && (locals.saved_value == 1)) {
                                            default_slot = 1;
                                            capacity = equipment_equip_item(actor_address, item_id,
                                                                            '\x01');
                                            if (capacity != 0) {
                                                inventory_remove_item_by_id(
                                                    actor_address, (short)locals.item_id, 2, 1);
                                                item_id = (uint16_t)locals.item_id;
                                                goto continue_inventory_4;
                                            }
                                        }
                                    } else if (capacity == 2) {
                                        if (locals.saved_value == 1) {
                                            default_slot = 2;
                                        } else {
                                            if (locals.saved_value != 2)
                                                goto continue_inventory_5;
                                            default_slot = 1;
                                        }
                                        inventory_remove_item_by_id(actor_address, item_id,
                                                                    default_slot, 1);
                                        if ((&g_image_is_decoded)[*(uint16_t *)(item_definition +
                                                                                0x12)] != '\0') {
                                            (*h1_gui->image_release)(
                                                (uint32_t)(&g_decoded_images +
                                                           (uint32_t)*(uint16_t *)(item_definition +
                                                                                   0x12) *
                                                               0xc));
                                            (&g_image_is_decoded)[*(uint16_t *)(item_definition +
                                                                                0x12)] = 0;
                                        }
                                        item_record_list_release(locals.item_id);
                                    }
                                continue_inventory_5:
                                    capacity =
                                        inventory_find_ui_slot(actor_address, '\x02', default_slot);
                                    height_next = capacity + 3;
                                    if ((int)(capacity + 3) < 0) {
                                        height_next = capacity + 6;
                                    }
                                    locals.destination_y = height_next >> 2 & 0xffff;
                                    if (((capacity < locals.saved_value_remaining) &&
                                         ((capacity & 3) == 0)) &&
                                        (locals.first_slot_next != 0)) {
                                        locals.first_slot_next =
                                            locals.first_slot_next - 4 & 0xffff;
                                    }
                                    default_slot =
                                        inventory_find_ui_slot(actor_address, '\x01', default_slot);
                                    inventory_term_previous =
                                        default_slot < locals.saved_value_converted;
                                    locals.destination_y_next =
                                        (int)(default_slot + 2) / 3 & 0xffff;
                                    locals.saved_value_converted = default_slot;
                                    locals.saved_value_remaining = capacity;
                                    if (((inventory_term_previous) && (default_slot % 3 == 0)) &&
                                        (locals.first_slot != 0)) {
                                        locals.first_slot = locals.first_slot - 3 & 0xffff;
                                    }
                                    goto continue_inventory;
                                }
                            } else {
                                if (locals.saved_value != 2)
                                    goto continue_inventory_3;
                                shifted_value =
                                    (locals.first_slot + locals.saved_value_previous) * 4 +
                                    actor_address;
                                item_id_next = (uint32_t)*(uint16_t *)(shifted_value + 0xba);
                                if (((item_id_next != 0) &&
                                     (item_definition = (char *)item_definition_get(item_id_next),
                                      item_definition != (char *)0x0)) &&
                                    (*item_definition != '\x04')) {
                                    item_id = *(uint16_t *)(shifted_value + 0xba);
                                    locals.saved_value_converted = default_slot;
                                    goto continue_inventory_2;
                                }
                            }
                        }
                    }
                }
            continue_inventory_6:
            } while (locals.saved_value_part != 0);
            inventory_term_part = &g_image_is_decoded + locals.resource_id_next;
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if (*inventory_term_part != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *inventory_term_part = '\0';
            }
            inventory_term_part = &g_image_is_decoded + locals.resource_id;
            if (*inventory_term_part != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *inventory_term_part = '\0';
            }
            inventory_term_part = &g_image_is_decoded + locals.resource_id_previous;
            if (*inventory_term_part != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                *inventory_term_part = '\0';
            }
            inventory_term_part = &g_image_is_decoded + locals.image_descriptor;
            if (*inventory_term_part != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.image_descriptor * 0xc));
                *inventory_term_part = '\0';
            }
            inventory_term_part = &g_image_is_decoded + locals.resource_id_candidate;
            if (*inventory_term_part != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                *inventory_term_part = '\0';
            }
            inventory_term_part = &g_image_is_decoded + locals.digit_resource;
            if (*inventory_term_part != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.digit_resource * 0xc));
                *inventory_term_part = '\0';
            }
            canvas = 0;
            if (capacity != 0) {
                height_next = 0;
                do {
                    canvas_next = (uint32_t)*(uint16_t *)(height_next + actor_address + 0x186);
                    if (((canvas_next != 0) &&
                         (canvas_next = item_definition_get(canvas_next), canvas_next != 0)) &&
                        ((&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] != '\0')) {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images +
                                       (uint32_t)*(uint16_t *)(canvas_next + 0x12) * 0xc));
                        (&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] = 0;
                    }
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < capacity);
            }
            canvas = 0;
            if (default_slot != 0) {
                height_next = 0;
                do {
                    canvas_next = (uint32_t)*(uint16_t *)(height_next + actor_address + 0xba);
                    if (((canvas_next != 0) &&
                         (canvas_next = item_definition_get(canvas_next), canvas_next != 0)) &&
                        ((&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] != '\0')) {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images +
                                       (uint32_t)*(uint16_t *)(canvas_next + 0x12) * 0xc));
                        (&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x12)] = 0;
                    }
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < default_slot);
            }
            canvas = 0;
            if (capacity != 0) {
                height_next = 0;
                do {
                    item_record_list_release(
                        (uint32_t)*(uint16_t *)(height_next + actor_address + 0x186));
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < capacity);
            }
            canvas = 0;
            if (default_slot != 0) {
                height_next = 0;
                do {
                    item_record_list_release(
                        (uint32_t)*(uint16_t *)(height_next + actor_address + 0xba));
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < default_slot);
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2715);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2714);
            audio_play_sample(6, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_previous);
            resource_release(0x2717);
            audio_play_sample(7, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_candidate);
            canvas = resource_release(0x2716);
        }
    }
    return canvas;
}

/**
 * 处理商店商品列表、价格和买卖操作。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t shop_dialog_run(int actor_address, uint32_t shop_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[296];
        struct __attribute__((packed)) {
            uint8_t padding_before_detail_mode[180];
            int detail_mode;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[176];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_first_slot[204];
            uint32_t first_slot;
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
            uint8_t padding_before_sample_descriptor_previous[80];
            int sample_descriptor_previous[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_candidate[112];
            int sample_descriptor_candidate[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[164];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[148];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_first_slot_next[208];
            uint32_t first_slot_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id[212];
            uint32_t item_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[152];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[156];
            uint32_t image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_candidate[160];
            uint32_t resource_id_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_digit_resource[168];
            uint32_t digit_resource;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y[192];
            uint32_t destination_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[144];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[216];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[184];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y_next[200];
            uint32_t destination_y_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[188];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[196];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[4];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor_next[220];
            char *image_descriptor_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id_next[172];
            uint32_t item_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_pointer[224];
            uint16_t *saved_pointer;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_page[232];
            uint32_t page;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[228];
            int saved_value_scaled;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), detail_mode) == 180, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 176, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), first_slot) == 204, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 80,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_candidate) == 112,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 164, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 148, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), first_slot_next) == 208, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id) == 212, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 152,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 156, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 160,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), digit_resource) == 168, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y) == 192, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 144, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 216,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 184,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y_next) == 200, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 188, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 196, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor_next) == 220,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id_next) == 172, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_pointer) == 224, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), page) == 232, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 228, "local record offset");
    short height;
    short source_x;
    short inventory_term;
    short inventory_term_next;
    bool inventory_term_previous;
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t capacity;
    uint32_t capacity_next;
    uint16_t *inventory_term_candidate;
    int shifted_value;
    int shifted_value_next;
    int inventory_term_limit;
    int *sample_descriptor;
    short destination_y;
    int default_slot;
    short item_id;
    uint16_t inventory_term_part;
    char *inventory_term_saved;
    uint32_t item_id_next;
    uint32_t default_slot_next;
    int height_next;
    uint32_t masked_value;

    masked_value = shop_index & 0xff;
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
            (*h1_gui->text_background_set)(0, canvas_next);
            locals.detail_mode = 0xff;
            (*h1_gui->font_select)(0, canvas_next);
            locals.saved_value = 0xff;
            locals.first_slot = 0;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_previous);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_candidate);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0, 0x28);
            script_run_resource(99, '\x01', 0x27);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            image_draw(locals.resource_id_next, k_ui_inventory_data_59, k_ui_inventory_data_60,
                       k_ui_inventory_data_61, k_ui_inventory_data_62, 0, 0, canvas_next, 1);
            locals.first_slot_next = 0;
            locals.item_id = 0;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            script_run_resource(99, '\x01', 0xe);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x28);
            locals.image_descriptor = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xf);
            locals.resource_id_candidate = (uint32_t)g_selected_resource;
            default_slot = 0x10;
            script_run_resource(99, '\x01', 0x10);
            locals.digit_resource = (uint32_t)g_selected_resource;
            capacity = inventory_find_ui_slot(actor_address, (uint8_t)shop_index, default_slot);
            height_next = capacity + 3;
            if ((int)(capacity + 3) < 0) {
                height_next = capacity + 6;
            }
            locals.destination_y = height_next >> 2 & 0xffff;
            capacity_next = inventory_find_ui_slot(actor_address, '\x01', default_slot);
            locals.saved_value_next = 1;
            locals.saved_value_previous = 1;
            locals.saved_value_candidate = 0;
            locals.destination_y_next = (int)(capacity_next + 2) / 3 & 0xffff;
            locals.saved_value_limit = capacity;
            locals.saved_value_part = capacity_next;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 2) {
                    height_next = (int)(short)locals.event_position;
                    locals.saved_value = 0xff;
                    default_slot = (int)locals.event_position >> 0x10;
                    locals.saved_value_previous = 1;
                    locals.saved_value_candidate = 0;
                    if (((((short)k_ui_inventory_data_59 + 0x12e < height_next) &&
                          (height_next < (short)k_ui_inventory_data_59 + 0x14e)) &&
                         ((short)k_ui_inventory_data_60 + 3 < default_slot)) &&
                        (default_slot < (short)k_ui_inventory_data_60 + 0x18)) {
                        locals.event = 0x10;
                        locals.saved_value_saved = 1;
                        (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    } else {
                        item_id_next = 3;
                        shifted_value = 0x18;
                        do {
                            shifted_value_next =
                                (int)(short)k_ui_inventory_data_59 +
                                (int)*(short *)((int)&k_ui_inventory_data_67 + shifted_value);
                            if (((shifted_value_next < height_next) &&
                                 (height_next <
                                  shifted_value_next +
                                      *(short *)((int)&k_ui_inventory_data_69 + shifted_value))) &&
                                ((shifted_value_next =
                                      (int)(short)k_ui_inventory_data_60 +
                                      (int)*(short *)((int)&k_ui_inventory_data_68 + shifted_value),
                                  shifted_value_next < default_slot &&
                                      (default_slot < shifted_value_next +
                                                          *(short *)((int)&k_ui_inventory_data_70 +
                                                                     shifted_value)))))
                                break;
                            item_id_next = item_id_next + 1 & 0xff;
                            shifted_value = item_id_next << 3;
                        } while (item_id_next < 7);
                        if (item_id_next == 4) {
                            if ((int)(locals.first_slot >> 2) < (int)(locals.destination_y - 4)) {
                                locals.first_slot = locals.first_slot + 4;
                            continue_inventory:
                                locals.first_slot = locals.first_slot & 0xffff;
                                goto continue_inventory_previous;
                            }
                        } else if (item_id_next < 5) {
                            if (item_id_next != 3)
                                goto continue_inventory_previous;
                            if (locals.first_slot != 0) {
                                locals.first_slot = locals.first_slot - 4;
                                goto continue_inventory;
                            }
                        } else if (item_id_next == 5) {
                            if (locals.first_slot_next != 0) {
                                locals.first_slot_next = locals.first_slot_next - 3;
                            continue_inventory_next:
                                locals.first_slot_next = locals.first_slot_next & 0xffff;
                                goto continue_inventory_previous;
                            }
                        } else if (item_id_next == 6) {
                            if ((int)(locals.first_slot_next / 3 & 0xffff) <
                                (int)(locals.destination_y_next - 4)) {
                                locals.first_slot_next = locals.first_slot_next + 3;
                                goto continue_inventory_next;
                            }
                        } else {
                        continue_inventory_previous:
                            if (locals.detail_mode == 1) {
                                shifted_value =
                                    (locals.first_slot + locals.item_id) * 4 + masked_value * 0xb6;
                                if (((*(uint16_t *)(&g_ui_inventory_state_next + shifted_value) !=
                                      0) &&
                                     (locals.image_descriptor_next = (char *)item_definition_get(
                                          (uint32_t)*(uint16_t *)(&g_ui_inventory_state_next +
                                                                  shifted_value)),
                                      locals.image_descriptor_next != (char *)0x0)) &&
                                    (*locals.image_descriptor_next != '\x04')) {
                                    inventory_term_part =
                                        *(uint16_t *)(&g_ui_inventory_state_next + shifted_value);
                                    locals.saved_value_limit = capacity;
                                continue_inventory_candidate:
                                    locals.item_id_next = (uint32_t)inventory_term_part;
                                continue_inventory_limit:
                                    item_id_next = 0;
                                    shifted_value = 0;
                                    do {
                                        shifted_value_next =
                                            (int)(short)k_ui_inventory_data_59 +
                                            (int)*(short *)((int)&k_ui_inventory_data_67 +
                                                            shifted_value);
                                        default_slot_next = item_id_next + 1;
                                        if (((shifted_value_next < height_next) &&
                                             (height_next <
                                              shifted_value_next +
                                                  *(short *)((int)&k_ui_inventory_data_69 +
                                                             shifted_value))) &&
                                            ((shifted_value_next =
                                                  (int)(short)k_ui_inventory_data_60 +
                                                  (int)*(short *)((int)&k_ui_inventory_data_68 +
                                                                  shifted_value),
                                              shifted_value_next < default_slot &&
                                                  (default_slot <
                                                   shifted_value_next +
                                                       *(short *)((int)&k_ui_inventory_data_70 +
                                                                  shifted_value)))))
                                            break;
                                        item_id_next = default_slot_next & 0xff;
                                        shifted_value = item_id_next << 3;
                                    } while (item_id_next < 3);
                                    item_id = (short)locals.item_id_next;
                                    if (item_id_next == 1) {
                                        if (locals.detail_mode == 2) {
                                            default_slot_next = inventory_find_item_in_records(
                                                actor_address + 0xb8, capacity_next, item_id);
                                            default_slot_next = default_slot_next & 0xff;
                                            capacity = inventory_release_item(
                                                actor_address, (short)locals.item_id_next,
                                                default_slot_next);
                                            if (capacity != 0) {
                                                audio_play_music_resource(0x2712);
                                            }
                                        }
                                    } else if (item_id_next < 2) {
                                        if ((item_id_next == 0) && (locals.detail_mode == 1)) {
                                            default_slot_next = inventory_find_item_in_records(
                                                (int)(&g_ui_inventory_state_previous +
                                                      masked_value * 0xb6),
                                                capacity, item_id);
                                            default_slot_next = default_slot_next & 0xff;
                                            capacity = shop_buy_item(
                                                actor_address, (short)locals.item_id_next,
                                                default_slot_next, masked_value - 0xb & 0xff);
                                            if (capacity != 0) {
                                                default_slot_next = 0;
                                                audio_play_positional_effect(
                                                    (uint16_t)locals.item_id_next,
                                                    (int)locals.image_descriptor_next, 0,
                                                    &g_ui_inventory_state);
                                            }
                                        }
                                    } else if (((item_id_next == 2) && (locals.detail_mode != 1)) &&
                                               (locals.detail_mode == 2)) {
                                        default_slot_next = 1;
                                        inventory_remove_item_by_id(actor_address, item_id, 1, 1);
                                        if ((&g_image_is_decoded)[*(
                                                uint16_t *)(locals.image_descriptor_next + 0x12)] !=
                                            '\0') {
                                            (*h1_gui->image_release)(
                                                (uint32_t)(&g_decoded_images +
                                                           (uint32_t)*(
                                                               uint16_t
                                                                   *)(locals.image_descriptor_next +
                                                                      0x12) *
                                                               0xc));
                                            (&g_image_is_decoded)[*(
                                                uint16_t *)(locals.image_descriptor_next + 0x12)] =
                                                0;
                                        }
                                        item_record_list_release(locals.item_id_next);
                                    }
                                    capacity = inventory_find_ui_slot(
                                        actor_address, (uint8_t)shop_index, default_slot_next);
                                    height_next = capacity + 3;
                                    if ((int)(capacity + 3) < 0) {
                                        height_next = capacity + 6;
                                    }
                                    locals.destination_y = height_next >> 2 & 0xffff;
                                    if (((capacity < locals.saved_value_limit) &&
                                         ((capacity & 3) == 0)) &&
                                        (locals.first_slot != 0)) {
                                        locals.first_slot = locals.first_slot - 4 & 0xffff;
                                    }
                                    capacity_next = inventory_find_ui_slot(actor_address, '\x01',
                                                                           default_slot_next);
                                    inventory_term_previous =
                                        capacity_next < locals.saved_value_part;
                                    locals.destination_y_next =
                                        (int)(capacity_next + 2) / 3 & 0xffff;
                                    locals.saved_value_limit = capacity;
                                    locals.saved_value_part = capacity_next;
                                    if (((inventory_term_previous) && (capacity_next % 3 == 0)) &&
                                        (locals.first_slot_next != 0)) {
                                        locals.first_slot_next =
                                            locals.first_slot_next - 3 & 0xffff;
                                    }
                                    goto continue_inventory_saved;
                                }
                            } else {
                                if (locals.detail_mode != 2)
                                    goto continue_inventory_limit;
                                shifted_value =
                                    (locals.first_slot_next + locals.item_id) * 4 + actor_address;
                                item_id_next = (uint32_t)*(uint16_t *)(shifted_value + 0xba);
                                if (((item_id_next != 0) &&
                                     (locals.image_descriptor_next =
                                          (char *)item_definition_get(item_id_next),
                                      locals.image_descriptor_next != (char *)0x0)) &&
                                    (*locals.image_descriptor_next != '\x04')) {
                                    inventory_term_part = *(uint16_t *)(shifted_value + 0xba);
                                    locals.saved_value_part = capacity_next;
                                    goto continue_inventory_candidate;
                                }
                            }
                        }
                    }
                } else {
                    if (locals.event < 3) {
                        height_next = (int)(short)locals.event_position;
                        if (locals.event == 1) {
                            default_slot = (int)FIELD2(locals.event_position, 2);
                            if (((((short)k_ui_inventory_data_59 + 0xc < height_next) &&
                                  (height_next < (short)k_ui_inventory_data_59 + 0x90)) &&
                                 ((short)k_ui_inventory_data_60 + 0x26 < default_slot)) &&
                                (item_id_next = 0,
                                 default_slot < (short)k_ui_inventory_data_60 + 0xaa)) {
                                shifted_value = 0;
                                inventory_term_part = k_ui_inventory_data_59;
                                do {
                                    shifted_value_next =
                                        (int)(short)inventory_term_part +
                                        (int)*(short *)((int)&k_ui_inventory_data_63 +
                                                        shifted_value);
                                    if ((((shifted_value_next < height_next) &&
                                          (height_next < shifted_value_next + 0x20)) &&
                                         (shifted_value =
                                              (int)(short)k_ui_inventory_data_60 +
                                              (int)*(short *)((int)&k_ui_inventory_data_64 +
                                                              shifted_value),
                                          shifted_value < default_slot)) &&
                                        (default_slot < shifted_value + 0x20)) {
                                        locals.detail_mode = 1;
                                        locals.saved_value_previous = 1;
                                        if (*(short *)(&g_ui_inventory_state_next +
                                                       (locals.first_slot + item_id_next) * 4 +
                                                       masked_value * 0xb6) == 0) {
                                            locals.detail_mode = 0xff;
                                            locals.saved_value_previous = 1;
                                        } else {
                                            audio_play_sample(7, locals.sample_descriptor_candidate,
                                                              1, 1);
                                            locals.saved_value_candidate = 1;
                                            inventory_term_part = k_ui_inventory_data_59;
                                            locals.item_id = item_id_next;
                                        }
                                    }
                                    item_id_next = item_id_next + 1 & 0xff;
                                    shifted_value = item_id_next << 2;
                                } while (item_id_next < 0x10);
                                shifted_value = (uint32_t)inventory_term_part << 0x10;
                            } else {
                                shifted_value = (uint32_t)k_ui_inventory_data_59 << 0x10;
                                if (((short)k_ui_inventory_data_59 + 0xd5 < height_next) &&
                                    (shifted_value = (uint32_t)k_ui_inventory_data_59 << 0x10,
                                     height_next < (short)k_ui_inventory_data_59 + 0x138)) {
                                    shifted_value = (uint32_t)k_ui_inventory_data_59 << 0x10;
                                    if (((short)k_ui_inventory_data_60 + 0x26 < default_slot) &&
                                        (shifted_value = (uint32_t)k_ui_inventory_data_59 << 0x10,
                                         default_slot < (short)k_ui_inventory_data_60 + 0xaa)) {
                                        item_id_next = 0;
                                        inventory_term_part = k_ui_inventory_data_59;
                                        do {
                                            if ((((int)(short)inventory_term_part +
                                                      (int)(short)(&k_ui_inventory_data_65)
                                                          [item_id_next * 2] <
                                                  height_next) &&
                                                 (height_next <
                                                  (int)(short)inventory_term_part +
                                                      (int)(short)(&k_ui_inventory_data_65)
                                                          [item_id_next * 2] +
                                                      0x20)) &&
                                                (((int)(short)k_ui_inventory_data_60 +
                                                          (int)(short)(&k_ui_inventory_data_66)
                                                              [item_id_next * 2] <
                                                      default_slot &&
                                                  (default_slot <
                                                   (int)(short)k_ui_inventory_data_60 +
                                                       (int)(short)(&k_ui_inventory_data_66)
                                                           [item_id_next * 2] +
                                                       0x20)))) {
                                                locals.detail_mode = 2;
                                                locals.saved_value_previous = 1;
                                                if (*(short *)((locals.first_slot_next +
                                                                item_id_next) *
                                                                   4 +
                                                               actor_address + 0xba) == 0) {
                                                    locals.detail_mode = 0xff;
                                                    locals.saved_value_previous = 1;
                                                } else {
                                                    audio_play_sample(
                                                        7, locals.sample_descriptor_candidate, 1,
                                                        1);
                                                    locals.saved_value_candidate = 1;
                                                    inventory_term_part = k_ui_inventory_data_59;
                                                    locals.item_id = item_id_next;
                                                }
                                            }
                                            item_id_next = item_id_next + 1 & 0xff;
                                            shifted_value = (uint32_t)inventory_term_part << 0x10;
                                        } while (item_id_next < 0xc);
                                    }
                                }
                            }
                            default_slot_next = 0;
                            shifted_value_next = 0;
                            do {
                                inventory_term_limit =
                                    (shifted_value >> 0x10) +
                                    (int)*(short *)((int)&k_ui_inventory_data_67 +
                                                    shifted_value_next);
                                if (((inventory_term_limit < height_next) &&
                                     (height_next < inventory_term_limit +
                                                        *(short *)((int)&k_ui_inventory_data_69 +
                                                                   shifted_value_next))) &&
                                    ((inventory_term_limit =
                                          (int)(short)k_ui_inventory_data_60 +
                                          (int)*(short *)((int)&k_ui_inventory_data_68 +
                                                          shifted_value_next),
                                      inventory_term_limit < default_slot &&
                                          (default_slot <
                                           inventory_term_limit +
                                               *(short *)((int)&k_ui_inventory_data_70 +
                                                          shifted_value_next))))) {
                                    locals.saved_value_previous = 1;
                                    locals.saved_value = default_slot_next;
                                    if (default_slot_next == 2) {
                                        item_id_next = 5;
                                        sample_descriptor = locals.sample_descriptor_next;
                                    } else {
                                        item_id_next = 6;
                                        if (default_slot_next < 3)
                                            goto continue_inventory_saved;
                                        sample_descriptor = locals.sample_descriptor_previous;
                                    }
                                    goto continue_inventory_part;
                                }
                                default_slot_next = default_slot_next + 1 & 0xff;
                                shifted_value_next = default_slot_next << 3;
                            } while (default_slot_next < 7);
                            if (locals.saved_value_previous == 0) {
                                locals.saved_value = 0xff;
                                locals.detail_mode = 0xff;
                            }
                        }
                    } else if (locals.event == 0x10) {
                        item_id_next = 4;
                        if (locals.saved_value_saved == 1) {
                            locals.saved_value_next = 0;
                        }
                        sample_descriptor = locals.sample_descriptor;
                    continue_inventory_part:
                        audio_play_sample(item_id_next, sample_descriptor, 1, 1);
                    }
                continue_inventory_saved:
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_previous == 1) {
                        locals.saved_value_previous = 0;
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        inventory_draw_trade_item(
                            (int)(&g_ui_inventory_state_previous + masked_value * 0xb6), capacity,
                            locals.first_slot, canvas_next);
                        inventory_draw_selected_item(actor_address + 0xb8, capacity_next,
                                                     locals.first_slot_next, canvas_next);
                        hud_draw_number(
                            k_ui_inventory_data_59 + 0x85, k_ui_inventory_data_60 + 0xc6,
                            *(uint32_t *)(actor_address + 4), (uint16_t)locals.digit_resource,
                            k_ui_inventory_data_6, (uint32_t)k_ui_inventory_data_7, '\n', '\x01',
                            '\0', canvas_next);
                        if (4 < locals.destination_y) {
                            if (locals.destination_y - 4 == 0) {
                                trap(7);
                            }
                            image_draw(locals.resource_id_candidate, k_ui_inventory_data_59 + 0x91,
                                       (short)(((uint32_t)k_ui_inventory_data_60 +
                                                (int)((locals.first_slot >> 2) * 0x5b) /
                                                    (int)(locals.destination_y - 4) +
                                                0x37) *
                                                   0x10000 >>
                                               0x10),
                                       k_ui_inventory_data_44, k_ui_inventory_data_45,
                                       k_ui_inventory_data_42, k_ui_inventory_data_43, canvas_next,
                                       0);
                        }
                        if (4 < locals.destination_y_next) {
                            if (locals.destination_y_next - 4 == 0) {
                                trap(7);
                            }
                            image_draw(
                                locals.resource_id_candidate, k_ui_inventory_data_59 + 0x139,
                                (short)(((uint32_t)k_ui_inventory_data_60 +
                                         (int)((locals.first_slot_next / 3 & 0xffff) * 0x5b) /
                                             (int)(locals.destination_y_next - 4) +
                                         0x37) *
                                            0x10000 >>
                                        0x10),
                                k_ui_inventory_data_44, k_ui_inventory_data_45,
                                k_ui_inventory_data_42, k_ui_inventory_data_43, canvas_next, 0);
                        }
                        if (locals.saved_value != 0xff) {
                            if (locals.saved_value < 3) {
                                inventory_term = (&k_ui_inventory_data_67)[locals.saved_value * 4];
                                inventory_term_next =
                                    (&k_ui_inventory_data_68)[locals.saved_value * 4];
                                height = (&k_ui_inventory_data_70)[locals.saved_value * 4];
                                destination_y = *(short *)(locals.saved_value * 4 + -0x7c39513e);
                                item_id = (&k_ui_inventory_data_69)[locals.saved_value * 4];
                                source_x = *(short *)(locals.saved_value * 4 + -0x7c395140);
                                item_id_next = locals.image_descriptor;
                            } else {
                                height_next = (int)(locals.saved_value + 1) % 2;
                                inventory_term = (&k_ui_inventory_data_67)[locals.saved_value * 4];
                                inventory_term_next =
                                    (&k_ui_inventory_data_68)[locals.saved_value * 4];
                                destination_y = (&k_ui_inventory_data_35)[height_next * 8];
                                source_x = (&k_ui_inventory_data_34)[height_next * 8];
                                height = (&k_ui_inventory_data_37)[height_next * 8];
                                item_id = (&k_ui_inventory_data_36)[height_next * 8];
                                item_id_next = locals.resource_id_candidate;
                            }
                            image_draw(item_id_next, k_ui_inventory_data_59 + inventory_term,
                                       k_ui_inventory_data_60 + inventory_term_next, item_id,
                                       height, source_x, destination_y, canvas_next, 0);
                        }
                        if (locals.detail_mode == 1) {
                            if (*(short *)(&g_ui_inventory_state_next +
                                           (locals.first_slot + locals.item_id) * 4 +
                                           masked_value * 0xb6) != 0) {
                                inventory_term_candidate =
                                    &k_ui_inventory_data_63 + locals.item_id * 2;
                                inventory_term_part = *inventory_term_candidate;
                                goto continue_inventory_scaled;
                            }
                        } else if ((locals.detail_mode == 2) &&
                                   (*(short *)((locals.first_slot_next + locals.item_id) * 4 +
                                               actor_address + 0xba) != 0)) {
                            inventory_term_candidate = &k_ui_inventory_data_65 + locals.item_id * 2;
                            inventory_term_part = *inventory_term_candidate;
                        continue_inventory_scaled:
                            (*h1_gui->rectangle_outline)(
                                (int)(((uint32_t)k_ui_inventory_data_59 +
                                       (uint32_t)inventory_term_part + -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_inventory_data_60 +
                                       (uint32_t)inventory_term_candidate[1] + -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_inventory_data_59 +
                                       (uint32_t)inventory_term_part + 0x20) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_ui_inventory_data_60 +
                                       (uint32_t)inventory_term_candidate[1] + 0x20) *
                                      0x10000) >>
                                    0x10,
                                0xffffff, 0, canvas_next);
                        }
                        if (locals.saved_value_candidate != 0) {
                            if (locals.detail_mode == 1) {
                                locals.saved_pointer = &g_script_opcodes_world_state_previous +
                                                       masked_value * 0x5b +
                                                       (locals.first_slot + locals.item_id) * 2;
                                locals.page = item_details_draw(
                                    '\0',
                                    *(uint16_t *)(&g_ui_inventory_state_next +
                                                  (locals.first_slot + locals.item_id) * 4 +
                                                  masked_value * 0xb6),
                                    0, 0, 0, 0, 0, '\0', '\0', '\0');
                                default_slot =
                                    (uint32_t)k_ui_inventory_data_59 +
                                    (uint32_t)(uint16_t)(&k_ui_inventory_data_63)[locals.item_id *
                                                                                  2];
                                height_next = (default_slot + 0x20) * 0x10000;
                                item_id = (short)((uint32_t)height_next >> 0x10);
                                if (0x1e0 <
                                    (int)(short)k_ui_inventory_data_59 +
                                        (int)(short)(&k_ui_inventory_data_63)[locals.item_id * 2] +
                                        0x11a) {
                                    item_id =
                                        (short)((uint32_t)((((height_next >> 0x10) - default_slot) +
                                                            0xc6) *
                                                           0x10000) >>
                                                0x10);
                                }
                                height_next = (int)((locals.page * 0xd + 0x14) * 0x10000) >> 0x10;
                                if (height_next < 0x78) {
                                    height_next = 0x78;
                                }
                                default_slot = (int)(((uint32_t)k_ui_inventory_data_60 +
                                                      (uint32_t)(uint16_t)(&k_ui_inventory_data_64)
                                                          [locals.item_id * 2]) *
                                                     0x10000) >>
                                               0x10;
                                if (0x110 < default_slot + height_next) {
                                    default_slot =
                                        ((default_slot - (default_slot + height_next)) + 0x110) *
                                            0x10000 >>
                                        0x10;
                                }
                                destination_y = (short)default_slot;
                                image_draw_blended(locals.resource_id_previous, item_id,
                                                   destination_y, 0xfa, (short)height_next, 0, 0,
                                                   canvas_next, 0, 0x50);
                                height = locals.saved_pointer[-0x3e9];
                            } else {
                                if (locals.detail_mode != 2)
                                    goto continue_inventory_converted;
                                height_next =
                                    (locals.first_slot_next + locals.item_id) * 4 + actor_address;
                                locals.saved_value_scaled = height_next + 0xb8;
                                locals.page =
                                    item_details_draw('\0', *(uint16_t *)(height_next + 0xba), 0, 0,
                                                      0, 0, 0, '\0', '\0', '\0');
                                default_slot =
                                    (uint32_t)k_ui_inventory_data_59 +
                                    (uint32_t)(uint16_t)(&k_ui_inventory_data_65)[locals.item_id *
                                                                                  2];
                                height_next = (default_slot + 0x20) * 0x10000;
                                item_id = (short)((uint32_t)height_next >> 0x10);
                                if (0x1e0 <
                                    (int)(short)k_ui_inventory_data_59 +
                                        (int)(short)(&k_ui_inventory_data_65)[locals.item_id * 2] +
                                        0x11a) {
                                    item_id =
                                        (short)((uint32_t)((((height_next >> 0x10) - default_slot) +
                                                            0xc6) *
                                                           0x10000) >>
                                                0x10);
                                }
                                height_next = (int)((locals.page * 0xd + 0x14) * 0x10000) >> 0x10;
                                if (height_next < 0x78) {
                                    height_next = 0x78;
                                }
                                default_slot = (int)(((uint32_t)k_ui_inventory_data_60 +
                                                      (uint32_t)(uint16_t)(&k_ui_inventory_data_66)
                                                          [locals.item_id * 2]) *
                                                     0x10000) >>
                                               0x10;
                                if (0x110 < default_slot + height_next) {
                                    default_slot =
                                        ((default_slot - (default_slot + height_next)) + 0x110) *
                                            0x10000 >>
                                        0x10;
                                }
                                destination_y = (short)default_slot;
                                image_draw_blended(locals.resource_id_previous, item_id,
                                                   destination_y, 0xfa, (short)height_next, 0, 0,
                                                   canvas_next, 0, 0x50);
                                height = *(short *)(locals.saved_value_scaled + 2);
                            }
                            inventory_draw_item_entry(item_id, destination_y, 0xfa,
                                                      (short)height_next, height, canvas_next,
                                                      (uint8_t)locals.detail_mode,
                                                      (uint8_t)locals.page, 0, '\0');
                        }
                    continue_inventory_converted:
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                }
            } while (locals.saved_value_next != 0);
            inventory_term_saved = &g_image_is_decoded + locals.resource_id_next;
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if (*inventory_term_saved != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *inventory_term_saved = '\0';
            }
            inventory_term_saved = &g_image_is_decoded + locals.resource_id;
            if (*inventory_term_saved != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *inventory_term_saved = '\0';
            }
            inventory_term_saved = &g_image_is_decoded + locals.resource_id_previous;
            if (*inventory_term_saved != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                *inventory_term_saved = '\0';
            }
            inventory_term_saved = &g_image_is_decoded + locals.image_descriptor;
            if (*inventory_term_saved != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.image_descriptor * 0xc));
                *inventory_term_saved = '\0';
            }
            inventory_term_saved = &g_image_is_decoded + locals.resource_id_candidate;
            if (*inventory_term_saved != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                *inventory_term_saved = '\0';
            }
            inventory_term_saved = &g_image_is_decoded + locals.digit_resource;
            if (*inventory_term_saved != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.digit_resource * 0xc));
                *inventory_term_saved = '\0';
            }
            canvas = 0;
            if (capacity != 0) {
                height_next = 0;
                do {
                    if (((*(uint16_t *)(&g_ui_inventory_state_next + height_next +
                                        masked_value * 0xb6) != 0) &&
                         (locals.image_descriptor_next = (char *)item_definition_get(
                              (uint32_t)*(uint16_t *)(&g_ui_inventory_state_next + height_next +
                                                      masked_value * 0xb6)),
                          locals.image_descriptor_next != (char *)0x0)) &&
                        ((&g_image_is_decoded)[*(uint16_t *)(locals.image_descriptor_next +
                                                             0x12)] != '\0')) {
                        (*h1_gui->image_release)((
                            uint32_t)(&g_decoded_images +
                                      (uint32_t)*(uint16_t *)(locals.image_descriptor_next + 0x12) *
                                          0xc));
                        (&g_image_is_decoded)[*(uint16_t *)(locals.image_descriptor_next + 0x12)] =
                            0;
                    }
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < capacity);
            }
            canvas = 0;
            if (capacity_next != 0) {
                height_next = 0;
                do {
                    canvas_next = (uint32_t)*(uint16_t *)(height_next + actor_address + 0xba);
                    if (((canvas_next != 0) &&
                         (locals.image_descriptor_next = (char *)item_definition_get(canvas_next),
                          locals.image_descriptor_next != (char *)0x0)) &&
                        ((&g_image_is_decoded)[*(uint16_t *)(locals.image_descriptor_next +
                                                             0x12)] != '\0')) {
                        (*h1_gui->image_release)((
                            uint32_t)(&g_decoded_images +
                                      (uint32_t)*(uint16_t *)(locals.image_descriptor_next + 0x12) *
                                          0xc));
                        (&g_image_is_decoded)[*(uint16_t *)(locals.image_descriptor_next + 0x12)] =
                            0;
                    }
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < capacity_next);
            }
            canvas = 0;
            if (capacity != 0) {
                height_next = 0;
                do {
                    item_record_list_release((uint32_t)*(uint16_t *)(&g_ui_inventory_state_next +
                                                                     height_next +
                                                                     masked_value * 0xb6));
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < capacity);
            }
            canvas = 0;
            if (capacity_next != 0) {
                height_next = 0;
                do {
                    item_record_list_release(
                        (uint32_t)*(uint16_t *)(height_next + actor_address + 0xba));
                    canvas = canvas + 1 & 0xff;
                    height_next = canvas << 2;
                } while (canvas < capacity_next);
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2715);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2714);
            audio_play_sample(6, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_previous);
            resource_release(0x2717);
            audio_play_sample(7, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_candidate);
            canvas = resource_release(0x2716);
        }
    }
    return canvas;
}

/**
 * 绘制物品图标、名称、数量和选中状态。
 * @param item_id 原物品或动态物品编号。
 * @param canvas 目标画布编号。
 */
uint32_t inventory_draw_item_entry(short x, short y, short width, short height, short item_id,
                                   uint32_t canvas, uint8_t detail_mode, uint8_t page,
                                   uint32_t quantity, char show_quantity)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint8_t padding_before_line_offset[32];
            uint32_t line_offset;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_page[28];
            uint32_t page;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right[24];
            int right;
        };
        struct __attribute__((packed)) {
            uint8_t record_buffer[16];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[16];
            uint8_t record_buffer_next[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), line_offset) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), page) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 16, "local record offset");
    uint16_t layout_position;
    char *text;
    int text_length;
    uint16_t inherited_result;
    int text_length_next;
    uint32_t inventory_term;
    uint32_t y_next;
    int layout_position_next;
    int layout_position_previous;

    locals.line_offset = (uint32_t)page;
    locals.page = (uint32_t)detail_mode;
    locals.right = (int)width;
    layout_position_next = (int)x;
    layout_position_previous = (int)y;
    inventory_term = 0;
    if (item_id != 0) {
        text = (char *)item_display_name(item_id);
        inventory_term = 0;
        if (text != (char *)0x0) {
            text_length = string_length(text);
            y_next = (layout_position_previous + 0x10) * 0x10000 >> 0x10;
            (*h1_gui->text_draw_mode)(
                (int)((layout_position_next + (text_length * -6 + 100U >> 1)) * 0x10000) >> 0x10,
                y_next, (uint32_t)text, canvas, 1);
            layout_position = item_icon_resource(item_id);
            inventory_term = 0;
            if (CONCAT22(inherited_result, layout_position) != 0xffff) {
                text_length = (y_next + 0x1d) * 0x10000;
                image_draw(CONCAT22(inherited_result, layout_position),
                           (short)((uint32_t)((layout_position_next + 0x1a) * 0x10000) >> 0x10),
                           (short)((uint32_t)text_length >> 0x10), 0x2f, 0x2f, 0, 0x2f, canvas, 1);
                if (show_quantity != '\0') {
                    bytes_fill(locals.record_buffer, '\0', 10);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_90);
                    bytes_fill(locals.record_buffer_next, '\0', 5);
                    (*h1_gui->integer_format)(quantity & 0xffff,
                                              (uint32_t)locals.record_buffer_next, 10);
                    string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
                    text_length_next = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((layout_position_next + (text_length_next * -6 + 100U >> 1)) *
                              0x10000) >>
                            0x10,
                        ((text_length >> 0x10) + 0x37) * 0x10000 >> 0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
                inventory_term = item_details_draw(
                    '\x01', item_id, canvas,
                    (short)((uint32_t)((layout_position_next + 100) * 0x10000) >> 0x10),
                    (short)((uint32_t)((layout_position_previous + 10) * 0x10000) >> 0x10),
                    (short)((uint32_t)((layout_position_next + locals.right) * 0x10000) >> 0x10),
                    (short)((uint32_t)((layout_position_previous + height + -10) * 0x10000) >>
                            0x10),
                    '\0', (char)locals.page, (uint8_t)locals.line_offset);
            }
        }
    }
    return inventory_term;
}

/**
 * 从物品定义返回用于界面显示的名称。
 * @param item_id 原物品或动态物品编号。
 */
static int item_display_name(short item_id)
{
    uint32_t draw_value;
    int inventory_result;

    inventory_result = 0;
    if (item_id != 0) {
        draw_value = item_definition_get((uint32_t)(uint16_t)item_id);
        inventory_result = draw_value + 4;
        if (draw_value == 0) {
            inventory_result = 0;
        }
    }
    return inventory_result;
}

/**
 * 绘制背包列表中的一个物品条目。
 * @param canvas 目标画布编号。
 */
static uint32_t inventory_draw_bag_item(int item_records, uint32_t capacity, uint32_t first_slot,
                                        uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short item_id;
    uint16_t inventory_term;
    uint32_t masked_value;
    uint16_t inherited_result;
    int text_length;
    uint32_t inventory_index;
    uint32_t inventory_index_next;

    inventory_index = first_slot & 0xffff;
    inventory_index_next = 0;
    masked_value = 0;
    if (inventory_index < (capacity & 0xffff)) {
        masked_value = inventory_index << 2;
        do {
            item_id = ((uint16_t *)(masked_value + item_records))[1];
            if (item_id != 0) {
                inventory_term = item_icon_resource(item_id);
                if (CONCAT22(inherited_result, inventory_term) != 0xffff) {
                    image_draw(CONCAT22(inherited_result, inventory_term),
                               k_ui_inventory_data +
                                   (&k_ui_inventory_data_limit)[inventory_index_next * 2],
                               k_ui_inventory_data_next +
                                   (&k_ui_inventory_data_part)[inventory_index_next * 2],
                               0x2f, 0x2f, 0, 0, canvas, 1);
                    bytes_fill(locals.record_buffer, '\0', 5);
                    (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(masked_value + item_records),
                                              (uint32_t)locals.record_buffer, 10);
                    inventory_term = (&k_ui_inventory_data_limit)[inventory_index_next * 2];
                    masked_value = (uint32_t)k_ui_inventory_data;
                    text_length = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((masked_value + inventory_term + (2 - text_length) * 6 + 0x14) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_ui_inventory_data_next +
                               (uint32_t)(uint16_t)(&k_ui_inventory_data_part)
                                   [inventory_index_next * 2] +
                               0x14) *
                              0x10000) >>
                            0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            inventory_index_next = inventory_index_next + 1 & 0xffff;
            inventory_index = inventory_index + 1 & 0xffff;
            masked_value = 0;
        } while ((inventory_index_next < 0xf) &&
                 (masked_value = inventory_index << 2, inventory_index < (capacity & 0xffff)));
    }
    return masked_value;
}

/**
 * 绘制存储列表中的一个物品条目。
 * @param canvas 目标画布编号。
 */
static uint32_t inventory_draw_storage_item(int item_records, uint32_t capacity,
                                            uint32_t first_slot, uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short item_id;
    uint16_t inventory_term;
    uint32_t masked_value;
    uint16_t inherited_result;
    int text_length;
    uint32_t inventory_index;
    uint32_t inventory_index_next;

    inventory_index = first_slot & 0xffff;
    inventory_index_next = 0;
    masked_value = 0;
    if (inventory_index < (capacity & 0xffff)) {
        masked_value = inventory_index << 2;
        do {
            item_id = ((uint16_t *)(masked_value + item_records))[1];
            if (item_id != 0) {
                inventory_term = item_icon_resource(item_id);
                if (CONCAT22(inherited_result, inventory_term) != 0xffff) {
                    image_draw(CONCAT22(inherited_result, inventory_term),
                               k_ui_inventory_data_47 +
                                   (&k_ui_inventory_data_51)[inventory_index_next * 2],
                               k_ui_inventory_data_48 +
                                   (&k_ui_inventory_data_52)[inventory_index_next * 2],
                               0x2f, 0x2f, 0, 0, canvas, 1);
                    bytes_fill(locals.record_buffer, '\0', 5);
                    (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(masked_value + item_records),
                                              (uint32_t)locals.record_buffer, 10);
                    inventory_term = (&k_ui_inventory_data_51)[inventory_index_next * 2];
                    masked_value = (uint32_t)k_ui_inventory_data_47;
                    text_length = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((masked_value + inventory_term + (2 - text_length) * 6 + 0x14) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_ui_inventory_data_48 +
                               (uint32_t)(uint16_t)(&k_ui_inventory_data_52)[inventory_index_next *
                                                                             2] +
                               0x14) *
                              0x10000) >>
                            0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            inventory_index_next = inventory_index_next + 1 & 0xffff;
            inventory_index = inventory_index + 1 & 0xffff;
            masked_value = 0;
        } while ((inventory_index_next < 0x10) &&
                 (masked_value = inventory_index << 2, inventory_index < (capacity & 0xffff)));
    }
    return masked_value;
}

/**
 * 绘制商店列表中的一个物品条目。
 * @param canvas 目标画布编号。
 */
static uint32_t inventory_draw_shop_item(int item_records, uint32_t capacity, uint32_t first_slot,
                                         uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short item_id;
    uint16_t inventory_term;
    uint32_t masked_value;
    uint16_t inherited_result;
    int text_length;
    uint32_t inventory_index;
    uint32_t inventory_index_next;

    inventory_index = first_slot & 0xffff;
    inventory_index_next = 0;
    masked_value = 0;
    if (inventory_index < (capacity & 0xffff)) {
        masked_value = inventory_index << 2;
        do {
            item_id = ((uint16_t *)(masked_value + item_records))[1];
            if (item_id != 0) {
                inventory_term = item_icon_resource(item_id);
                if (CONCAT22(inherited_result, inventory_term) != 0xffff) {
                    image_draw(CONCAT22(inherited_result, inventory_term),
                               k_ui_inventory_data_47 +
                                   (&k_ui_inventory_data_53)[inventory_index_next * 2],
                               k_ui_inventory_data_48 +
                                   (&k_ui_inventory_data_54)[inventory_index_next * 2],
                               0x2f, 0x2f, 0, 0, canvas, 1);
                    bytes_fill(locals.record_buffer, '\0', 5);
                    (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(masked_value + item_records),
                                              (uint32_t)locals.record_buffer, 10);
                    inventory_term = (&k_ui_inventory_data_53)[inventory_index_next * 2];
                    masked_value = (uint32_t)k_ui_inventory_data_47;
                    text_length = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((masked_value + inventory_term + (2 - text_length) * 6 + 0x14) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_ui_inventory_data_48 +
                               (uint32_t)(uint16_t)(&k_ui_inventory_data_54)[inventory_index_next *
                                                                             2] +
                               0x14) *
                              0x10000) >>
                            0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            inventory_index_next = inventory_index_next + 1 & 0xffff;
            inventory_index = inventory_index + 1 & 0xffff;
            masked_value = 0;
        } while ((inventory_index_next < 0xc) &&
                 (masked_value = inventory_index << 2, inventory_index < (capacity & 0xffff)));
    }
    return masked_value;
}

/**
 * 绘制交易列表中的一个物品条目。
 * @param canvas 目标画布编号。
 */
static uint32_t inventory_draw_trade_item(int item_records, uint32_t capacity, uint32_t first_slot,
                                          uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short item_id;
    uint16_t inventory_term;
    uint32_t masked_value;
    uint16_t inherited_result;
    int text_length;
    uint32_t inventory_index;
    uint32_t inventory_index_next;

    inventory_index = first_slot & 0xffff;
    inventory_index_next = 0;
    masked_value = 0;
    if (inventory_index < (capacity & 0xffff)) {
        masked_value = inventory_index << 2;
        do {
            item_id = ((uint16_t *)(masked_value + item_records))[1];
            if (item_id != 0) {
                inventory_term = item_icon_resource(item_id);
                if (CONCAT22(inherited_result, inventory_term) != 0xffff) {
                    image_draw(CONCAT22(inherited_result, inventory_term),
                               k_ui_inventory_data_59 +
                                   (&k_ui_inventory_data_63)[inventory_index_next * 2],
                               k_ui_inventory_data_60 +
                                   (&k_ui_inventory_data_64)[inventory_index_next * 2],
                               0x2f, 0x2f, 0, 0, canvas, 1);
                    bytes_fill(locals.record_buffer, '\0', 5);
                    (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(masked_value + item_records),
                                              (uint32_t)locals.record_buffer, 10);
                    inventory_term = (&k_ui_inventory_data_63)[inventory_index_next * 2];
                    masked_value = (uint32_t)k_ui_inventory_data_59;
                    text_length = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((masked_value + inventory_term + (2 - text_length) * 6 + 0x14) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_ui_inventory_data_60 +
                               (uint32_t)(uint16_t)(&k_ui_inventory_data_64)[inventory_index_next *
                                                                             2] +
                               0x14) *
                              0x10000) >>
                            0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            inventory_index_next = inventory_index_next + 1 & 0xffff;
            inventory_index = inventory_index + 1 & 0xffff;
            masked_value = 0;
        } while ((inventory_index_next < 0x10) &&
                 (masked_value = inventory_index << 2, inventory_index < (capacity & 0xffff)));
    }
    return masked_value;
}

/**
 * 绘制选择列表中的一个物品条目。
 * @param canvas 目标画布编号。
 */
static uint32_t inventory_draw_selected_item(int item_records, uint32_t capacity,
                                             uint32_t first_slot, uint32_t canvas)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short item_id;
    uint16_t inventory_term;
    uint32_t masked_value;
    uint16_t inherited_result;
    int text_length;
    uint32_t inventory_index;
    uint32_t inventory_index_next;

    inventory_index = first_slot & 0xffff;
    inventory_index_next = 0;
    masked_value = 0;
    if (inventory_index < (capacity & 0xffff)) {
        masked_value = inventory_index << 2;
        do {
            item_id = ((uint16_t *)(masked_value + item_records))[1];
            if (item_id != 0) {
                inventory_term = item_icon_resource(item_id);
                if (CONCAT22(inherited_result, inventory_term) != 0xffff) {
                    image_draw(CONCAT22(inherited_result, inventory_term),
                               k_ui_inventory_data_59 +
                                   (&k_ui_inventory_data_65)[inventory_index_next * 2],
                               k_ui_inventory_data_60 +
                                   (&k_ui_inventory_data_66)[inventory_index_next * 2],
                               0x2f, 0x2f, 0, 0, canvas, 1);
                    bytes_fill(locals.record_buffer, '\0', 5);
                    (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(masked_value + item_records),
                                              (uint32_t)locals.record_buffer, 10);
                    inventory_term = (&k_ui_inventory_data_65)[inventory_index_next * 2];
                    masked_value = (uint32_t)k_ui_inventory_data_59;
                    text_length = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((masked_value + inventory_term + (2 - text_length) * 6 + 0x14) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_ui_inventory_data_60 +
                               (uint32_t)(uint16_t)(&k_ui_inventory_data_66)[inventory_index_next *
                                                                             2] +
                               0x14) *
                              0x10000) >>
                            0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            inventory_index_next = inventory_index_next + 1 & 0xffff;
            inventory_index = inventory_index + 1 & 0xffff;
            masked_value = 0;
        } while ((inventory_index_next < 0xc) &&
                 (masked_value = inventory_index << 2, inventory_index < (capacity & 0xffff)));
    }
    return masked_value;
}

/**
 * 从物品定义读取界面图标资源编号。
 * @param item_id 原物品或动态物品编号。
 */
uint16_t item_icon_resource(short item_id)
{
    uint32_t draw_value;
    uint16_t inventory_term;

    inventory_term = 0xffff;
    if (item_id != 0) {
        draw_value = item_definition_get((uint32_t)(uint16_t)item_id);
        inventory_term = 0xffff;
        if (draw_value != 0) {
            inventory_term = *(uint16_t *)(draw_value + 0x12);
        }
    }
    return inventory_term;
}

/**
 * 显示物品选择列表并返回选中的物品。
 * 修改状态：g_core_session_state_next。
 */
uint32_t item_selection_dialog_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[248];
        struct __attribute__((packed)) {
            uint8_t padding_before_canvas[184];
            uint32_t canvas;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[176];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[148];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[24];
            int sample_descriptor[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_next[56];
            int sample_descriptor_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_previous[88];
            int sample_descriptor_previous[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y[164];
            uint32_t destination_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_slot_index[156];
            uint32_t slot_index;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[128];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[152];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[140];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[132];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_candidate[120];
            uint32_t resource_id_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_limit[124];
            uint32_t resource_id_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[16];
            short destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y_next[18];
            uint16_t destination_y_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[22];
            uint16_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[136];
            uint32_t image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[20];
            uint16_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_code[4];
            uint32_t event_code;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[144];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[180];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[172];
            int saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[160];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_container_kind[168];
            int container_kind;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), canvas) == 184, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 176, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 148, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 56,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 88,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y) == 164, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), slot_index) == 156, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 128, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 152,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 140, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 132,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 120,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_limit) == 124, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y_next) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 22,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 136, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 144, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 180, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 172, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 160,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), container_kind) == 168, "local record offset");
    short height;
    uint32_t canvas;
    int height_next;
    uint32_t text;
    uint32_t draw_value;
    int inventory_term;
    H1GuiApi_event_post_Fn *draw_value_next;
    short source_x;
    int destination_y;
    short destination_x;
    int *sample_descriptor;
    short destination_y_next;
    int layout_position;
    short width;
    int inventory_term_next;
    short destination_x_next;
    uint32_t channel;
    char *inventory_term_previous;
    uint32_t inventory_index;

    canvas = (*h1_gui->canvas_create)();
    if (canvas != 0) {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->font_select)(0, canvas);
        locals.canvas = (*h1_gui->canvas_create)();
        if (locals.canvas != 0) {
            (*h1_gui->text_foreground_set)(0x15f9fc, locals.canvas);
            (*h1_gui->text_background_set)(0, locals.canvas);
            locals.saved_value = 1;
            locals.saved_value_next = 0;
            (*h1_gui->font_select)(0, locals.canvas);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_previous);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            locals.destination_y = 0;
            locals.slot_index = 0;
            (*h1_gui->canvas_copy)(canvas, 0);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0, 0x28);
            locals.saved_value_previous = 0xff;
            (*h1_gui->canvas_copy)(locals.canvas, canvas);
            script_run_resource(99, '\x01', 9);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xb);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xe);
            locals.resource_id_candidate = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xf);
            locals.resource_id_limit = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xc);
            locals.destination_x = k_ui_inventory_data_12 + 0x51;
            locals.destination_y_next = k_ui_inventory_data_13 + 0x15;
            locals.saved_value_candidate = 0x20;
            locals.image_descriptor = (uint32_t)g_selected_resource;
            locals.saved_value_limit = 0xf;
            locals.event = 0x144;
            (*h1_gui->event_post)(0x144, locals.event_code, locals.event_position);
            do {
                locals.saved_value_part = 1;
                locals.saved_value_saved = 1;
                locals.saved_value_scaled = 1;
                inventory_index = 0;
                channel = 0;
                do {
                    if ((&g_loot_item_ids)[channel * 2] == 0)
                        break;
                    channel = channel + 1 & 0xff;
                    inventory_index = inventory_index + 1 & 0xff;
                } while (channel < 0x14);
                if (inventory_index == 0) {
                    locals.saved_value = 0;
                } else {
                    do {
                        locals.saved_value_converted = locals.slot_index;
                        (*h1_gui->event_poll)((uint32_t)&locals.event);
                        /* 整理列表沿用原拾取/丢弃流程；X/方块为丢弃，整理键再次关闭。 */
                        if (locals.event == 0x10) {
                            if (locals.event_code == g_core_session_state_7) locals.event_code = 1;
                            else if (locals.event_code == 0x1e) locals.event_code = 0x6f;
                        }
                        if (locals.event != 2) {
                            if (2 < locals.event) {
                                if (locals.event == 0x10) {
                                    if (locals.event_code == 0x68) {
                                        if ((5 < inventory_index) && (locals.destination_y != 0)) {
                                            locals.destination_y = locals.destination_y - 1 & 0xff;
                                            locals.saved_value_saved = 1;
                                            goto continue_inventory_previous;
                                        }
                                    } else {
                                        if ((int)locals.event_code < 0x69) {
                                            if (locals.event_code == 0x1c) {
                                                locals.container_kind = 0;
                                            continue_inventory:
                                                locals.saved_value_scaled = 0;
                                            } else if ((int)locals.event_code < 0x1d) {
                                                if (locals.event_code == 1) {
                                                    locals.saved_value_scaled = 0;
                                                    locals.saved_value = 0;
                                                }
                                            } else if (locals.event_code == 0x67) {
                                                if (inventory_index < 6) {
                                                    if (locals.slot_index == 0)
                                                        goto continue_inventory_5;
                                                continue_inventory_next:
                                                    locals.slot_index =
                                                        locals.slot_index - 1 & 0xff;
                                                } else {
                                                    if (locals.slot_index != 0)
                                                        goto continue_inventory_next;
                                                    if (locals.destination_y == 0)
                                                        goto continue_inventory_5;
                                                    locals.destination_y =
                                                        locals.destination_y - 1 & 0xff;
                                                }
                                                locals.saved_value_saved = 1;
                                            }
                                        continue_inventory_previous:
                                            channel = 6;
                                            sample_descriptor = locals.sample_descriptor_previous;
                                            goto continue_inventory_scaled;
                                        }
                                        if (locals.event_code != 0x6d) {
                                            if ((int)locals.event_code < 0x6e) {
                                                if (locals.event_code == 0x6c) {
                                                    if (inventory_index < 6) {
                                                        if ((int)(inventory_index - 1) <=
                                                            (int)locals.slot_index)
                                                            goto continue_inventory_5;
                                                    } else if (3 < locals.slot_index)
                                                        goto continue_inventory_candidate;
                                                    locals.slot_index =
                                                        locals.slot_index + 1 & 0xff;
                                                    goto continue_inventory_limit;
                                                }
                                            } else if (locals.event_code == 0x6f) {
                                                locals.container_kind = 1;
                                                goto continue_inventory;
                                            }
                                            goto continue_inventory_previous;
                                        }
                                        if (5 < inventory_index) {
                                        continue_inventory_candidate:
                                            if ((int)(locals.destination_y + 5) <
                                                (int)inventory_index) {
                                                locals.destination_y =
                                                    locals.destination_y + 1 & 0xff;
                                            continue_inventory_limit:
                                                locals.saved_value_saved = 1;
                                                goto continue_inventory_previous;
                                            }
                                        }
                                    }
                                } else if ((locals.event == 0x144) && (inventory_index != 0)) {
                                    if (0x13 < locals.saved_value_part) {
                                        locals.saved_value_part = 0;
                                        locals.saved_value_next =
                                            locals.saved_value_next + 1 & 0xff;
                                        if (0xf9 < locals.saved_value_next) {
                                            locals.saved_value_next = 0;
                                        }
                                        locals.saved_value_saved = 1;
                                        goto continue_inventory_converted;
                                    }
                                    locals.saved_value_part = locals.saved_value_part + 1 & 0xff;
                                }
                                goto continue_inventory_5;
                            }
                            height_next = (int)(short)locals.event_position;
                            if (locals.event != 1)
                                goto continue_inventory_5;
                            destination_y = (int)(short)k_ui_inventory_data_12;
                            inventory_term_next = (int)FIELD2(locals.event_position, 2);
                            if ((destination_y < height_next) &&
                                (height_next < destination_y + 0x50)) {
                                layout_position = (int)(short)k_ui_inventory_data_13;
                                if ((layout_position < inventory_term_next) &&
                                    (inventory_term_next < layout_position + 0x4e)) {
                                    text = 0;
                                    do {
                                        if ((((destination_y + 4 < height_next) &&
                                              (height_next < destination_y + 0x4f)) &&
                                             (inventory_term = layout_position + text * 0xf,
                                              inventory_term + 4 < inventory_term_next)) &&
                                            (inventory_term_next < inventory_term + 0x12)) {
                                            channel = 6;
                                            if (text < 5) {
                                                locals.slot_index = text & 0xff;
                                                sample_descriptor =
                                                    locals.sample_descriptor_previous;
                                                goto continue_inventory_saved;
                                            }
                                            break;
                                        }
                                        text = text + 1 & 0xffff;
                                    } while (text < 5);
                                    goto continue_inventory_converted;
                                }
                            }
                            if ((((short)k_ui_inventory_data_12 + 0x51 < height_next) &&
                                 (height_next < (short)k_ui_inventory_data_12 + 0x60)) &&
                                (((short)k_ui_inventory_data_13 + 4 < inventory_term_next &&
                                  (inventory_term_next < (short)k_ui_inventory_data_13 + 0x14)))) {
                                channel = 5;
                                sample_descriptor = locals.sample_descriptor_next;
                                locals.saved_value_previous = 1;
                            } else if ((((short)k_ui_inventory_data_12 + 0x51 < height_next) &&
                                        (height_next < (short)k_ui_inventory_data_12 + 0x60)) &&
                                       (((short)k_ui_inventory_data_13 + 0x3e <
                                             inventory_term_next &&
                                         (inventory_term_next <
                                          (short)k_ui_inventory_data_13 + 0x4d)))) {
                                locals.saved_value_previous = 2;
                            continue_inventory_part:
                                sample_descriptor = locals.sample_descriptor_next;
                                channel = 5;
                            } else if (((((short)k_ui_inventory_data_12 + 6 < height_next) &&
                                         (height_next < (short)k_ui_inventory_data_12 + 0x1d)) &&
                                        ((short)k_ui_inventory_data_13 + 0x50 <
                                         inventory_term_next)) &&
                                       (inventory_term_next <
                                        (short)k_ui_inventory_data_13 + 0x5c)) {
                                channel = 5;
                                sample_descriptor = locals.sample_descriptor_next;
                                locals.saved_value_previous = 3;
                            } else {
                                if ((((short)k_ui_inventory_data_12 + 0x26 < height_next) &&
                                     (height_next < (short)k_ui_inventory_data_12 + 0x3d)) &&
                                    (((short)k_ui_inventory_data_13 + 0x50 < inventory_term_next &&
                                      (inventory_term_next <
                                       (short)k_ui_inventory_data_13 + 0x5c)))) {
                                    locals.saved_value_previous = 4;
                                    goto continue_inventory_part;
                                }
                                if (((height_next <= (short)k_ui_inventory_data_12 + 0x46) ||
                                     ((short)k_ui_inventory_data_12 + 0x5d <= height_next)) ||
                                    ((inventory_term_next <= (short)k_ui_inventory_data_13 + 0x50 ||
                                      ((short)k_ui_inventory_data_13 + 0x5c <=
                                       inventory_term_next)))) {
                                    locals.saved_value_previous = 0xff;
                                    goto continue_inventory_5;
                                }
                                channel = 5;
                                sample_descriptor = locals.sample_descriptor_next;
                                locals.saved_value_previous = 5;
                            }
                        continue_inventory_saved:
                            locals.saved_value_saved = 1;
                        continue_inventory_scaled:
                            audio_play_sample(channel, sample_descriptor, 1, 1);
                        continue_inventory_converted:
                            event_handle_common_shortcuts(&locals.event);
                            channel = locals.destination_y;
                            if (locals.saved_value_saved != 1)
                                goto continue_inventory_5;
                            locals.saved_value_saved = 0;
                            (*h1_gui->canvas_copy)(canvas, locals.canvas);
                            image_draw(locals.resource_id_next, k_ui_character_data_14,
                                       k_ui_character_data_15, 0x1a, 0x12, k_ui_inventory_data_4,
                                       k_ui_inventory_data_5, canvas, 1);
                            image_draw(locals.resource_id_previous, k_ui_inventory_data_12,
                                       k_ui_inventory_data_13, k_ui_inventory_data_14,
                                       k_ui_inventory_data_15, 0, 0, canvas, 1);
                            height_next = locals.destination_y + 5;
                            do {
                                if ((&g_loot_item_ids)[channel * 2] == 0)
                                    break;
                                text = item_display_name((&g_loot_item_ids)[channel * 2]);
                                if (text != 0) {
                                    (*h1_gui->text_draw_mode)(
                                        (int)((k_ui_inventory_data_12 + 5) * 0x10000) >> 0x10,
                                        (int)(((uint32_t)k_ui_inventory_data_13 +
                                               (channel - locals.destination_y) * 0xf + 5) *
                                              0x10000) >>
                                            0x10,
                                        text, canvas, 1);
                                }
                                channel = channel + 1 & 0xff;
                            } while ((int)channel < height_next);
                            if (5 < inventory_index) {
                                if (inventory_index - 5 == 0) {
                                    trap(7);
                                }
                                image_draw(locals.resource_id_limit, locals.destination_x,
                                           (short)(((uint32_t)locals.destination_y_next +
                                                    (int)(locals.destination_y << 5) /
                                                        (int)(inventory_index - 5)) *
                                                       0x10000 >>
                                                   0x10),
                                           0xf, 8, k_ui_inventory_data_42, k_ui_inventory_data_43,
                                           canvas, 0);
                            }
                            channel = locals.image_descriptor;
                            switch (locals.saved_value_previous) {
                            case 0:
                                goto continue_inventory_3;
                            case 1:
                                destination_y_next = k_ui_inventory_data_13 + 4;
                                height = k_ui_inventory_data_37;
                                source_x = k_ui_inventory_data_34;
                                width = k_ui_inventory_data_36;
                                destination_x_next = k_ui_inventory_data_35;
                                goto continue_inventory_remaining;
                            case 2:
                                destination_y_next = k_ui_inventory_data_13 + 0x3e;
                                height = k_ui_inventory_data_41;
                                source_x = k_ui_inventory_data_38;
                                width = k_ui_inventory_data_40;
                                destination_x_next = k_ui_inventory_data_39;
                            continue_inventory_remaining:
                                destination_x = k_ui_inventory_data_12 + 0x51;
                                channel = locals.resource_id_limit;
                                break;
                            case 3:
                                width = k_ui_inventory_data_18;
                                destination_x = k_ui_inventory_data_16;
                                destination_y_next = k_ui_inventory_data_17;
                                height = k_ui_inventory_data_19;
                                source_x = k_ui_inventory_data_28;
                                destination_x_next = k_ui_inventory_data_29;
                                break;
                            case 4:
                                width = k_ui_inventory_data_22;
                                destination_x = k_ui_inventory_data_20;
                                destination_y_next = k_ui_inventory_data_21;
                                height = k_ui_inventory_data_23;
                                source_x = k_ui_inventory_data_30;
                                destination_x_next = k_ui_inventory_data_31;
                                break;
                            case 5:
                                width = k_ui_inventory_data_26;
                                destination_x = k_ui_inventory_data_24;
                                destination_y_next = k_ui_inventory_data_25;
                                height = k_ui_inventory_data_27;
                                source_x = k_ui_inventory_data_32;
                                destination_x_next = k_ui_inventory_data_33;
                                break;
                            default:
                            continue_inventory_2:
                                inventory_term_next = locals.destination_y + locals.slot_index;
                                destination_y = locals.slot_index * 4;
                                destination_x_next = *(short *)(destination_y + -0x7c3953cc);
                                channel = item_details_draw(
                                    '\0', (&g_loot_item_ids)[inventory_term_next * 2], 0, 0, 0, 0,
                                    0, '\0', '\0', '\0');
                                height_next = (int)((channel * 0xd + 0x14) * 0x10000) >> 0x10;
                                if (height_next < 0x78) {
                                    height_next = 0x78;
                                }
                                destination_y =
                                    (int)(((uint32_t)*(uint16_t *)(&k_ui_inventory_data_46 +
                                                                   destination_y) -
                                           height_next) *
                                          0x10000) >>
                                    0x10;
                                if (destination_y < 0) {
                                    destination_y = 0;
                                }
                                image_draw_blended(locals.resource_id_candidate, destination_x_next,
                                                   (short)destination_y, 0xfa, (short)height_next,
                                                   0, 0, canvas, 0, 0x50);
                                inventory_draw_item_entry(
                                    destination_x_next, (short)destination_y, 0xfa,
                                    (short)height_next, (&g_loot_item_ids)[inventory_term_next * 2],
                                    canvas, '\x02', (uint8_t)channel,
                                    (uint32_t)(uint16_t)(&g_loot_quantities)[inventory_term_next *
                                                                             2],
                                    '\x01');
                                if ((locals.saved_value_next & 1) == 0) {
                                    height_next =
                                        (uint32_t)k_ui_inventory_data_13 + locals.slot_index * 0xf;
                                    channel = 0xffffff;
                                } else {
                                    channel = 0;
                                    height_next = (uint32_t)k_ui_inventory_data_13 +
                                                  locals.saved_value_converted * 0xf;
                                }
                                (*h1_gui->rectangle_outline)(
                                    (int)((k_ui_inventory_data_12 + 4) * 0x10000) >> 0x10,
                                    (height_next + 4) * 0x10000 >> 0x10,
                                    (int)((k_ui_inventory_data_12 + 0x4f) * 0x10000) >> 0x10,
                                    (height_next + 0x11) * 0x10000 >> 0x10, channel, 0, canvas);
                                (*h1_gui->canvas_copy)(0, canvas);
                                goto continue_inventory_5;
                            }
                            image_draw(channel, destination_x, destination_y_next, width, height,
                                       source_x, destination_x_next, canvas, 0);
                        continue_inventory_3:
                            goto continue_inventory_2;
                        }
                        height_next = (int)(short)locals.event_position;
                        locals.saved_value_previous = 0xff;
                        locals.saved_value_saved = 1;
                        destination_y = (int)locals.event_position >> 0x10;
                        if (((((short)k_ui_inventory_data_12 + 0x51 < height_next) &&
                              (height_next < (short)k_ui_inventory_data_12 + 0x60)) &&
                             ((short)k_ui_inventory_data_13 + 4 < destination_y)) &&
                            (destination_y < (short)k_ui_inventory_data_13 + 0x14)) {
                            channel = 0x68;
                            draw_value_next = h1_gui->event_post;
                            locals.event_code = 0x68;
                        } else {
                            if (((height_next <= (short)k_ui_inventory_data_12 + 0x51) ||
                                 ((short)k_ui_inventory_data_12 + 0x60 <= height_next)) ||
                                ((destination_y <= (short)k_ui_inventory_data_13 + 0x3e ||
                                  ((short)k_ui_inventory_data_13 + 0x4d <= destination_y)))) {
                                if ((((short)k_ui_inventory_data_12 + 6 < height_next) &&
                                     (height_next < (short)k_ui_inventory_data_12 + 0x1d)) &&
                                    (((short)k_ui_inventory_data_13 + 0x50 < destination_y &&
                                      (destination_y < (short)k_ui_inventory_data_13 + 0x5c)))) {
                                    locals.container_kind = 0;
                                } else {
                                    if ((((height_next <= (short)k_ui_inventory_data_12 + 0x26) ||
                                          ((short)k_ui_inventory_data_12 + 0x3d <= height_next)) ||
                                         (destination_y <= (short)k_ui_inventory_data_13 + 0x50)) ||
                                        ((short)k_ui_inventory_data_13 + 0x5c <= destination_y)) {
                                        if (((height_next <=
                                              (short)k_ui_inventory_data_12 + 0x46) ||
                                             ((short)k_ui_inventory_data_12 + 0x5d <=
                                              height_next)) ||
                                            ((destination_y <=
                                                  (short)k_ui_inventory_data_13 + 0x50 ||
                                              ((short)k_ui_inventory_data_13 + 0x5c <=
                                               destination_y))))
                                            goto continue_inventory_converted;
                                        draw_value_next = h1_gui->event_post;
                                        locals.event_code = 1;
                                        channel = 1;
                                        goto continue_inventory_4;
                                    }
                                    locals.container_kind = 1;
                                }
                                locals.saved_value_scaled = 0;
                                goto continue_inventory_converted;
                            }
                            draw_value_next = h1_gui->event_post;
                            channel = 0x6d;
                            locals.event_code = 0x6d;
                        }
                    continue_inventory_4:
                        locals.event = 0x10;
                        (*draw_value_next)(0x10, channel, locals.event_position);
                    continue_inventory_5:
                    } while (locals.saved_value_scaled != 0);
                }
                if (locals.saved_value == 1) {
                    channel = (uint32_t)(uint16_t)(&g_loot_item_ids)[(locals.destination_y +
                                                                      locals.slot_index) *
                                                                     2];
                    if (channel != 0) {
                        text =
                            inventory_discard_item(locals.destination_y + locals.slot_index & 0xff,
                                                   (char)locals.container_kind);
                        draw_value = item_definition_get(channel);
                        if (draw_value != 0) {
                            if ((&g_image_is_decoded)[*(uint16_t *)(draw_value + 0x12)] != '\0') {
                                (*h1_gui->image_release)(
                                    (uint32_t)(&g_decoded_images +
                                               (uint32_t)*(uint16_t *)(draw_value + 0x12) * 0xc));
                                (&g_image_is_decoded)[*(uint16_t *)(draw_value + 0x12)] = 0;
                            }
                            item_record_list_release(channel);
                            if (((locals.container_kind != 0xfe) && (text == locals.saved_value)) &&
                                ((int)(inventory_index - 1) < (int)(locals.destination_y + 5))) {
                                if (locals.destination_y == 0) {
                                    if (locals.slot_index != 0) {
                                        locals.slot_index = locals.slot_index - 1 & 0xff;
                                    }
                                } else {
                                    locals.destination_y = locals.destination_y - 1 & 0xff;
                                }
                            }
                        }
                    }
                }
                if (locals.saved_value == 0) {
                    inventory_term_previous = &g_image_is_decoded + locals.resource_id_candidate;
                    (*h1_gui->canvas_release)(canvas);
                    (*h1_gui->canvas_release)(locals.canvas);
                    if (*inventory_term_previous != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                        *inventory_term_previous = '\0';
                    }
                    inventory_term_previous = &g_image_is_decoded + locals.resource_id;
                    if (*inventory_term_previous != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                        *inventory_term_previous = '\0';
                    }
                    inventory_term_previous = &g_image_is_decoded + locals.resource_id_previous;
                    if (*inventory_term_previous != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                        *inventory_term_previous = '\0';
                    }
                    inventory_term_previous = &g_image_is_decoded + locals.resource_id_limit;
                    if (*inventory_term_previous != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + locals.resource_id_limit * 0xc));
                        *inventory_term_previous = '\0';
                    }
                    inventory_term_previous = &g_image_is_decoded + locals.image_descriptor;
                    if (*inventory_term_previous != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + locals.image_descriptor * 0xc));
                        *inventory_term_previous = '\0';
                    }
                    inventory_term_previous = &g_image_is_decoded + locals.resource_id_next;
                    if (*inventory_term_previous != '\0') {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                        *inventory_term_previous = '\0';
                    }
                    canvas = 0;
                    if (inventory_index != 0) {
                        height_next = 0;
                        do {
                            if (((*(uint16_t *)((int)&g_loot_item_ids + height_next) != 0) &&
                                 (channel = item_definition_get(
                                      (uint32_t)*(uint16_t *)((int)&g_loot_item_ids + height_next)),
                                  channel != 0)) &&
                                ((&g_image_is_decoded)[*(uint16_t *)(channel + 0x12)] != '\0')) {
                                (*h1_gui->image_release)(
                                    (uint32_t)(&g_decoded_images +
                                               (uint32_t)*(uint16_t *)(channel + 0x12) * 0xc));
                                (&g_image_is_decoded)[*(uint16_t *)(channel + 0x12)] = 0;
                            }
                            canvas = canvas + 1 & 0xffff;
                            height_next = canvas << 2;
                        } while (canvas < inventory_index);
                    }
                    canvas = 0;
                    if (inventory_index != 0) {
                        height_next = 0;
                        do {
                            item_record_list_release(
                                (uint32_t)*(uint16_t *)((int)&g_loot_item_ids + height_next));
                            canvas = canvas + 1 & 0xffff;
                            height_next = canvas << 2;
                        } while (canvas < inventory_index);
                    }
                    audio_play_sample(4, (int *)0x0, 0, 0);
                    (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
                    resource_release(0x2715);
                    audio_play_sample(5, (int *)0x0, 0, 0);
                    (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
                    resource_release(0x2717);
                    audio_play_sample(6, (int *)0x0, 0, 0);
                    (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_previous);
                    canvas = resource_release(0x2716);
                    g_core_session_state_next = 0;
                    return canvas;
                }
            } while (true);
        }
    }
    return 0;
}

/**
 * 校验物品是否允许丢弃并更新对应容器。
 * 修改状态：g_loot_notification_page, g_loot_notification_count, g_loot_last_quantity,
 * g_loot_last_item_id。
 */
static uint32_t inventory_discard_item(uint32_t slot_index, char container_kind)
{
    uint8_t inventory_term;
    short inventory_term_next;
    bool condition_met;
    char inventory_flag;
    char *inventory_term_previous;
    uint8_t *inventory_term_candidate;
    uint32_t masked_value;
    uint32_t inventory_index;
    uint32_t masked_value_next;

    masked_value_next = slot_index & 0xff;
    inventory_index = 0xff;
    if (container_kind != -2) {
        inventory_term_previous = (char *)item_definition_get(
            (uint32_t)(uint16_t)(&g_loot_item_ids)[masked_value_next * 2]);
        inventory_index = 0xff;
        if (inventory_term_previous != (char *)0x0) {
            condition_met = false;
            if (container_kind == '\x01') {
                inventory_index = masked_value_next;
                if (*inventory_term_previous == '\x04') {
                    dialog_notice_show(0x83c6c544, 0x32, 0);
                    return 0xff;
                }
                for (; inventory_index < 0x13; inventory_index = inventory_index + 1 & 0xff) {
                    bytes_copy_forward((uint8_t *)(&g_loot_quantities + inventory_index * 2),
                                       (uint8_t *)(&g_world_loot_state + inventory_index * 2), 4);
                }
                g_loot_last_item_id = 0;
                g_loot_last_quantity = 0;
                condition_met = true;
            }
            if (container_kind == '\0') {
                inventory_term_candidate = (uint8_t *)(&g_loot_quantities + masked_value_next * 2);
                inventory_term = *inventory_term_candidate;
                inventory_index = 0;
                if (inventory_term != 0) {
                    do {
                        masked_value = equipment_equip_item(
                            (uint32_t)(&g_actors_id + (uint32_t)g_active_actor_slot * 0x3ec),
                            (&g_loot_item_ids)[masked_value_next * 2], '\x01');
                        if (masked_value != 1)
                            break;
                        inventory_term_next = *(short *)inventory_term_candidate;
                        *(short *)inventory_term_candidate = inventory_term_next + -1;
                        masked_value = masked_value_next;
                        if ((short)(inventory_term_next + -1) == 0) {
                            while (inventory_index = masked_value, inventory_index < 0x13) {
                                bytes_copy_forward(
                                    (uint8_t *)(&g_loot_quantities + inventory_index * 2),
                                    (uint8_t *)(&g_world_loot_state + inventory_index * 2), 4);
                                masked_value = inventory_index + 1 & 0xff;
                            }
                            g_loot_last_item_id = 0;
                            g_loot_last_quantity = 0;
                            condition_met = true;
                        }
                        inventory_index = inventory_index + 1 & 0xff;
                    } while (inventory_index < inventory_term);
                }
            }
            inventory_index = 0;
            if (condition_met) {
                inventory_flag = g_loot_notification_page + -1;
                if ((g_loot_notification_page == '\0') &&
                    (inventory_flag = g_loot_notification_page,
                     g_loot_notification_count != '\0')) {
                    inventory_index = 1;
                    g_loot_notification_count = g_loot_notification_count + -1;
                } else {
                    g_loot_notification_page = inventory_flag;
                    inventory_index = 1;
                }
            }
        }
    }
    return inventory_index;
}

/**
 * 读取图标资源并在指定矩形绘制。
 */
static uint32_t inventory_draw_item_icon(int item_records, uint32_t slot_index)
{
    uint32_t item_id;
    uint32_t masked_value;

    masked_value = 0;
    do {
        if (masked_value != 5) {
            item_id = (uint32_t)*(uint16_t *)(masked_value * 2 + item_records + 8);
            if (item_id == 0) {
                (*h1_gui->rectangle_fill)(
                    (int)(((uint32_t)k_ui_inventory_data +
                           (uint32_t)(uint16_t)(&k_ui_inventory_data_saved)[masked_value * 2]) *
                          0x10000) >>
                        0x10,
                    (int)(((uint32_t)k_ui_inventory_data_next +
                           (uint32_t)(uint16_t)(&k_ui_inventory_data_scaled)[masked_value * 2]) *
                          0x10000) >>
                        0x10,
                    (int)(((uint32_t)k_ui_inventory_data +
                           (uint32_t)(uint16_t)(&k_ui_inventory_data_saved)[masked_value * 2] +
                           0x1f) *
                          0x10000) >>
                        0x10,
                    (int)(((uint32_t)k_ui_inventory_data_next +
                           (uint32_t)(uint16_t)(&k_ui_inventory_data_scaled)[masked_value * 2] +
                           0x1f) *
                          0x10000) >>
                        0x10,
                    0, slot_index);
            } else {
                item_id = item_definition_get(item_id);
                if (item_id != 0) {
                    image_draw((uint32_t)*(uint16_t *)(item_id + 0x12),
                               k_ui_inventory_data + (&k_ui_inventory_data_saved)[masked_value * 2],
                               k_ui_inventory_data_next +
                                   (&k_ui_inventory_data_scaled)[masked_value * 2],
                               0x20, 0x20, 0, 0, slot_index, 1);
                }
            }
        }
        item_id = masked_value + 1;
        masked_value = item_id & 0xff;
    } while (masked_value < 10);
    return item_id;
}

/**
 * 分行绘制品质、属性、要求与附加效果说明。
 * @param item_id 原物品或动态物品编号。
 * @param canvas 目标画布编号。
 */
uint32_t item_details_draw(char draw_enabled, uint16_t item_id, uint32_t canvas, short left,
                           short top, short right, short bottom, uint8_t detail_mode, char page,
                           uint8_t line_offset)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[136];
        struct __attribute__((packed)) {
            uint8_t padding_before_y[56];
            int y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[60];
            int x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[64];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[68];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[72];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[24];
            uint8_t record_buffer[32];
        };
        struct __attribute__((packed)) {
            uint8_t record_buffer_next[16];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[76];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_previous[16];
            uint8_t record_buffer_previous[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), y) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 68, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 76,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_previous) == 16,
                   "local record offset");
    uint8_t inventory_term;
    uint16_t *allocation;
    uint32_t first_argument;
    int text_length;
    uint8_t *text;
    uint32_t text_length_next;
    char inventory_term_next;
    short top_next;
    char *draw_value;
    uint32_t second_argument;
    uint32_t draw_value_next;
    int layout_position;
    uint32_t masked_value;
    uint32_t item_id_next;

    locals.y = (int)top;
    locals.x = (int)right;
    second_argument = (uint32_t)(uint16_t)left << 0x10;
    item_id_next = (uint32_t)item_id;
    layout_position = (int)second_argument >> 0x10;
    masked_value = (uint32_t)detail_mode;
    draw_value_next = (uint32_t)line_offset;
    if (item_id == 0) {
        return 0;
    }
    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    if (allocation == (uint16_t *)0x0) {
        return 0;
    }
    bytes_fill((uint8_t *)allocation, '\0', 0x6e);
    first_argument = item_definition_read(allocation, item_id_next);
    if (first_argument == 0) {
        (*h1_gui->heap_release)((uint32_t)allocation);
        return 0;
    }
    locals.saved_value = 0;
    if ((item_id & 0xc000) != 0) {
        locals.saved_value = item_extra_record_get(item_id_next & 0x3fff);
    }
    locals.saved_value_next = 0;
    if ((char)allocation[2] != '\x04') {
        if (page == '\x01') {
            if (draw_enabled != '\0') {
                locals.saved_value_previous = 0 % draw_value_next;
                if (draw_value_next == 0) {
                    trap(7);
                }
                if (masked_value == 0) {
                    bytes_fill(locals.record_buffer, '\0', 0x1e);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_138);
                    format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                     (uint32_t)allocation[0x10] * 100, second_argument);
                    string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
                    text_length_next = string_length((char *)locals.record_buffer);
                    first_argument = locals.saved_value_previous;
                    goto continue_inventory;
                }
            }
        } else if (draw_enabled != '\0') {
            locals.saved_value_candidate = 0 % draw_value_next;
            if (draw_value_next == 0) {
                trap(7);
            }
            if (masked_value == 0) {
                bytes_fill(locals.record_buffer, '\0', 0x1e);
                string_copy((char *)locals.record_buffer, &k_ui_inventory_data_137);
                format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                 (uint32_t)allocation[0x10] * 0x32, second_argument);
                string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
                text_length_next = string_length((char *)locals.record_buffer);
                first_argument = locals.saved_value_candidate;
            continue_inventory:
                if (draw_value_next == 0) {
                    trap(7);
                }
                second_argument = canvas;
                (*h1_gui->text_draw_mode)(
                    (layout_position +
                     ((int)((locals.x - layout_position) + (text_length_next & 0xff) * -6) >> 1)) *
                            0x10000 >>
                        0x10,
                    (int)((locals.y + (first_argument & 0xff) * 0xd) * 0x10000) >> 0x10,
                    (uint32_t)locals.record_buffer, canvas, 1);
            }
        }
        locals.saved_value_next = 1;
    }
    item_rebuild_upgrade_bonuses(item_id_next, (int)allocation);
    inventory_term_next = (char)allocation[2];
    if (inventory_term_next == '\x01') {
        if (draw_enabled == '\0') {
        continue_inventory_next:
            inventory_term_next = *(char *)((int)allocation + 5);
        } else {
            if (draw_value_next == 0) {
                trap(7);
            }
            item_id_next = locals.saved_value_next % draw_value_next;
            if (masked_value != (locals.saved_value_next / draw_value_next & 0xff))
                goto continue_inventory_next;
            bytes_fill(locals.record_buffer, '\0', 0x1e);
            string_copy((char *)locals.record_buffer, &k_ui_inventory_data_136);
            format_to_buffer(locals.record_buffer_next, 0x83c6c6bc, (uint32_t)allocation[0xc],
                             second_argument);
            string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
            first_argument = string_length((char *)locals.record_buffer);
            if (draw_value_next == 0) {
                trap(7);
            }
            second_argument = canvas;
            (*h1_gui->text_draw_mode)(
                (layout_position +
                 ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >> 1)) *
                        0x10000 >>
                    0x10,
                (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                (uint32_t)locals.record_buffer, canvas, 1);
            inventory_term_next = *(char *)((int)allocation + 5);
        }
        locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
        if ((uint8_t)(inventory_term_next - 1U) < 4) {
            if (draw_enabled != '\0') {
                item_id_next = locals.saved_value_next % draw_value_next;
                if (draw_value_next == 0) {
                    trap(7);
                }
                if (masked_value == locals.saved_value_next / draw_value_next) {
                    bytes_fill(locals.record_buffer, '\0', 0x1e);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_135);
                    format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                     (uint32_t)allocation[0xd], second_argument);
                    string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
                    first_argument = string_length((char *)locals.record_buffer);
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    second_argument = canvas;
                    (*h1_gui->text_draw_mode)(
                        (layout_position +
                         ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                          1)) * 0x10000 >>
                            0x10,
                        (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x23] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_119);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x25] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_134);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x25], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                inventory_term_next = (char)allocation[2];
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
                goto continue_inventory_previous;
            }
        }
        inventory_term_next = (char)allocation[2];
    }
continue_inventory_previous:
    item_id_next = locals.saved_value_next;
    switch (inventory_term_next) {
    default:
        goto continue_inventory_3;
    case '\x01':
        switch (*(uint8_t *)((int)allocation + 5)) {
        case 0:
            goto continue_inventory_remaining;
        case 1:
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_97);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x29] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_96);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x29], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_94);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2e], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2f] == 0)
                break;
            if (draw_enabled != '\0') {
                if (draw_value_next == 0) {
                    trap(7);
                }
                item_id_next = locals.saved_value_next % draw_value_next;
                if (masked_value != (locals.saved_value_next / draw_value_next & 0xff))
                    goto continue_inventory_converted;
                bytes_fill(locals.record_buffer, '\0', 0x1e);
                string_copy((char *)locals.record_buffer, &k_ui_inventory_data_93);
                first_argument = (uint32_t)allocation[0x2f];
                goto continue_inventory_scaled;
            }
            goto continue_inventory_converted;
        case 2:
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_100);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x29] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_99);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x29], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] == 0)
                break;
            if (draw_enabled == '\0')
                goto continue_inventory_converted;
            if (draw_value_next == 0) {
                trap(7);
            }
            item_id_next = locals.saved_value_next % draw_value_next;
            if (masked_value != (locals.saved_value_next / draw_value_next & 0xff))
                goto continue_inventory_converted;
            bytes_fill(locals.record_buffer, '\0', 0x1e);
            draw_value = &k_ui_inventory_data_98;
            goto continue_inventory_saved;
        case 3:
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_102;
                    continue_inventory_candidate:
                        string_copy((char *)locals.record_buffer, draw_value);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + (item_id_next % draw_value_next) * 0xd) * 0x10000) >>
                                0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
            continue_inventory_limit:
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            goto continue_inventory_part;
        case 4:
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_103;
                        goto continue_inventory_candidate;
                    }
                }
                goto continue_inventory_limit;
            }
        continue_inventory_part:
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_101;
                    continue_inventory_saved:
                        string_copy((char *)locals.record_buffer, draw_value);
                        first_argument = (uint32_t)allocation[0x2e];
                    continue_inventory_scaled:
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc, first_argument,
                                         second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        second_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (second_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
            continue_inventory_converted:
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            break;
        case 5:
            if (draw_enabled != '\0') {
                if (draw_value_next == 0) {
                    trap(7);
                }
                item_id_next = locals.saved_value_next % draw_value_next;
                if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                    bytes_fill(locals.record_buffer, '\0', 0x1e);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_113);
                    format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                     (uint32_t)allocation[0xe], second_argument);
                    string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
                    first_argument = string_length((char *)locals.record_buffer);
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    second_argument = canvas;
                    (*h1_gui->text_draw_mode)(
                        (layout_position +
                         ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                          1)) * 0x10000 >>
                            0x10,
                        (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            if (draw_enabled != '\0') {
                item_id_next = locals.saved_value_next % draw_value_next;
                if (draw_value_next == 0) {
                    trap(7);
                }
                if (masked_value == locals.saved_value_next / draw_value_next) {
                    bytes_fill(locals.record_buffer, '\0', 0x1e);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_112);
                    format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                     (uint32_t)allocation[0xf], second_argument);
                    string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
                    first_argument = string_length((char *)locals.record_buffer);
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    second_argument = canvas;
                    (*h1_gui->text_draw_mode)(
                        (layout_position +
                         ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                          1)) * 0x10000 >>
                            0x10,
                        (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if ((allocation[0x23] != 0) || (allocation[0x24] != 0)) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_109);
                        bytes_fill(locals.record_buffer_next, '\0', 0xf);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        bytes_fill(locals.record_buffer_previous, '\0', 6);
                        format_to_buffer(locals.record_buffer_previous, 0x83c6c6bc,
                                         (uint32_t)allocation[0x24], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        string_append((char *)locals.record_buffer, &k_ui_inventory_data_110);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_previous);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x25] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_108);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x25], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_106);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x29] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_105);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x29], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == locals.saved_value_next / draw_value_next) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_104;
                        goto continue_inventory_saved;
                    }
                }
                goto continue_inventory_converted;
            }
            break;
        case 6:
            if (allocation[0x11] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_120);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x11], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x23] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_109);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x25] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_119);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x25], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_106);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x29] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_100);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x29], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2a] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_118);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2a], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2b] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_97);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2b], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2c] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_96);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2c], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_117);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2e], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2f] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_116);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2f], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x30] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_115);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x30], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x31] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_114);
                        first_argument = (uint32_t)allocation[0x31];
                        goto continue_inventory_scaled;
                    }
                }
                goto continue_inventory_converted;
            }
            break;
        case 7:
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x23] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_123);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_122);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x29] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_121);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x29], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_116;
                        goto continue_inventory_saved;
                    }
                }
                goto continue_inventory_converted;
            }
            break;
        case 8:
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x23] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, (char *)&k_ui_inventory_data_125);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_118);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_124;
                        goto continue_inventory_saved;
                    }
                }
                goto continue_inventory_converted;
            }
            break;
        case 9:
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x23] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_109);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_106);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_126;
                        goto continue_inventory_saved;
                    }
                }
                goto continue_inventory_converted;
            }
            break;
        case 10:
            if (allocation[0x22] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_111);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x22], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x23] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_119);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x23], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x27] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_107);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x27], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x28] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_100);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x28], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2d] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        string_copy((char *)locals.record_buffer, &k_ui_inventory_data_95);
                        format_to_buffer(locals.record_buffer_next, 0x83c6c6bc,
                                         (uint32_t)allocation[0x2d], second_argument);
                        string_append((char *)locals.record_buffer,
                                      (char *)locals.record_buffer_next);
                        first_argument = string_length((char *)locals.record_buffer);
                        if (draw_value_next == 0) {
                            trap(7);
                        }
                        second_argument = canvas;
                        (*h1_gui->text_draw_mode)(
                            (layout_position +
                             ((int)((locals.x - layout_position) + (first_argument & 0xff) * -6) >>
                              1)) * 0x10000 >>
                                0x10,
                            (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                            (uint32_t)locals.record_buffer, canvas, 1);
                    }
                }
                locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
            }
            if (allocation[0x2e] != 0) {
                if (draw_enabled != '\0') {
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    item_id_next = locals.saved_value_next % draw_value_next;
                    if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                        bytes_fill(locals.record_buffer, '\0', 0x1e);
                        draw_value = &k_ui_inventory_data_115;
                        goto continue_inventory_saved;
                    }
                }
                goto continue_inventory_converted;
            }
            break;
        default:
            goto continue_inventory_2;
        }
        if (*(char *)((int)allocation + 7) != '\0') {
            if (draw_enabled != '\0') {
                if (draw_value_next == 0) {
                    trap(7);
                }
                item_id_next = locals.saved_value_next % draw_value_next;
                if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                    bytes_fill(locals.record_buffer, '\0', 0x1e);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_92);
                    second_argument = string_length((char *)locals.record_buffer);
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    (*h1_gui->text_draw_mode)(
                        (layout_position +
                         ((int)((locals.x - layout_position) + (second_argument & 0xff) * -6) >>
                          1)) * 0x10000 >>
                            0x10,
                        (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
        continue_inventory_remaining:
        }
    continue_inventory_2:
        if ((locals.saved_value != 0) && (*(char *)(locals.saved_value + 0x40) != '\0')) {
            if (draw_enabled != '\0') {
                if (draw_value_next == 0) {
                    trap(7);
                }
                item_id_next = locals.saved_value_next % draw_value_next;
                if (masked_value == (locals.saved_value_next / draw_value_next & 0xff)) {
                    bytes_fill(locals.record_buffer, '\0', 0x1e);
                    string_copy((char *)locals.record_buffer, &k_ui_inventory_data_91);
                    text_length = string_length((char *)locals.record_buffer);
                    bytes_copy_forward(locals.record_buffer + text_length,
                                       (uint8_t *)(locals.saved_value + 0x40), 0xc);
                    second_argument = string_length((char *)locals.record_buffer);
                    if (draw_value_next == 0) {
                        trap(7);
                    }
                    (*h1_gui->text_draw_mode)(
                        (layout_position +
                         ((int)((locals.x - layout_position) + (second_argument & 0xff) * -6) >>
                          1)) * 0x10000 >>
                            0x10,
                        (int)((locals.y + item_id_next * 0xd) * 0x10000) >> 0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            locals.saved_value_next = locals.saved_value_next + 1 & 0xff;
        }
        goto continue_inventory_3;
    case '\x02':
        inventory_term = *(uint8_t *)((int)allocation + 5);
        if (inventory_term == 2) {
            top_next = (short)((locals.y + locals.saved_value_next * 0xd + 4) * 0x10000 >> 0x10);
            text = &k_ui_inventory_data_129;
        } else if (inventory_term < 3) {
            if (inventory_term != 1)
                goto continue_inventory_3;
            text = &k_ui_inventory_data_127;
            top_next = (short)((locals.y + locals.saved_value_next * 0xd + 4) * 0x10000 >> 0x10);
        } else {
            if (inventory_term != 3)
                goto continue_inventory_3;
            top_next = (short)((locals.y + locals.saved_value_next * 0xd + 4) * 0x10000 >> 0x10);
            text = &k_ui_inventory_data_128;
        }
        break;
    case '\x04':
        top_next = (short)((uint32_t)((locals.y + 4) * 0x10000) >> 0x10);
        text = &k_ui_inventory_data_130;
        break;
    case '\x05':
        switch (*(uint8_t *)((int)allocation + 5)) {
        default:
            goto continue_inventory_3;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            top_next = (short)((locals.y + locals.saved_value_next * 0xd + 4) * 0x10000 >> 0x10);
            text = &k_ui_inventory_data_131;
            break;
        case 6:
            top_next = (short)((locals.y + locals.saved_value_next * 0xd + 4) * 0x10000 >> 0x10);
            text = &k_ui_inventory_data_132;
            break;
        case 7:
            top_next = (short)((locals.y + locals.saved_value_next * 0xd + 4) * 0x10000 >> 0x10);
            text = &k_ui_inventory_data_133;
        }
    }
    text_draw_wrapped(left, top_next, (short)locals.x, bottom, (int)text, '\0', canvas, '\0', 1);
continue_inventory_3:
    (*h1_gui->heap_release)((uint32_t)allocation);
    if (draw_enabled != '\0') {
        locals.saved_value_next = 0;
    }
    return locals.saved_value_next;
}

/**
 * 绘制物品悬浮提示的背景、名称和图标。
 */
uint32_t item_draw_tooltip(void)
{
    uint32_t text;
    uint32_t inventory_index;

    image_draw_blended((uint32_t)g_core_lifecycle_state_candidate, k_ui_inventory_data_8,
                       k_ui_inventory_data_9, k_ui_inventory_data_10, k_ui_inventory_data_11, 0, 0,
                       g_map_canvas, 1, 0x3c);
    inventory_index = (uint32_t)g_loot_notification_page;
    text = inventory_index << 2;
    do {
        if (*(short *)((int)&g_loot_item_ids + text) == 0) {
            return text;
        }
        text = item_display_name(*(short *)((int)&g_loot_item_ids + text));
        if (text != 0) {
            (*h1_gui->text_draw_mode)(
                (int)((k_ui_inventory_data_8 + 5) * 0x10000) >> 0x10,
                (int)(((uint32_t)k_ui_inventory_data_9 +
                       (inventory_index - g_loot_notification_page) * 0xf + 5) *
                      0x10000) >>
                    0x10,
                text, g_map_canvas, 1);
        }
        inventory_index = inventory_index + 1 & 0xff;
        text = inventory_index << 2;
    } while (inventory_index < g_loot_notification_page + 5);
    return text;
}
