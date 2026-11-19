/** @file crafting.c
 * items/crafting：按职责组织的原生 C 实现。
 */
#include "game/items/crafting.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/items/generation.h"
#include "game/items/inventory.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/ui/inventory.h"

static uint32_t upgrade_draw_material_entry(int item_records, uint32_t capacity,
                                            uint32_t first_slot, uint32_t canvas);
static uint32_t item_upgrade(uint32_t actor_address, uint8_t container_kind,
                             uint32_t item_definition, uint16_t item_id, uint8_t upgrade_kind);
static uint32_t item_upgrade_primary_tier(uint32_t actor_address, uint8_t container_kind,
                                          int item_definition, uint16_t item_id);
static uint32_t item_upgrade_secondary_tier(uint32_t actor_address, uint8_t container_kind,
                                            int item_definition, uint16_t item_id);
static uint32_t item_upgrade_special_tier(uint32_t actor_address, uint8_t container_kind,
                                          int item_definition, uint16_t item_id);
static uint32_t item_upgrade_confirm_materials(uint8_t upgrade_kind, uint8_t upgrade_result,
                                               int record_kind, int actor_address,
                                               uint8_t container_kind, int item_definition,
                                               uint16_t item_id, uint8_t water_count,
                                               uint8_t wind_count, uint8_t fire_count,
                                               uint8_t earth_count, uint8_t auxiliary_count);
static uint32_t item_upgrade_apply_result(int actor_address, int record_kind, int extra_records,
                                          uint32_t item_index, uint8_t upgrade_kind,
                                          uint8_t upgrade_result);
static uint32_t item_upgrade_allowed(char *item_definition);
static uint32_t crafting_materials_available(uint32_t actor_address, uint16_t water_count,
                                             uint16_t wind_count, uint16_t fire_count,
                                             uint8_t earth_count, uint8_t auxiliary_count);
static uint32_t crafting_consume_materials(uint32_t actor_address, char water_count,
                                           char wind_count, char fire_count, char earth_count,
                                           char auxiliary_count);
static uint32_t item_synthesize_affix(uint32_t actor_address, uint8_t container_kind,
                                      uint32_t item_definition, uint16_t item_id,
                                      uint8_t affix_kind);
static uint32_t item_synthesize_first_affix(uint32_t actor_address, uint8_t container_kind,
                                            uint32_t item_definition, uint16_t item_id);
static uint32_t item_synthesize_second_affix(uint32_t actor_address, uint8_t container_kind,
                                             uint32_t item_definition, uint16_t item_id);
static uint32_t item_synthesize_third_affix(uint32_t actor_address, uint8_t container_kind,
                                            uint32_t item_definition, uint16_t item_id);
static uint32_t item_synthesize_fourth_affix(uint32_t actor_address, uint8_t container_kind,
                                             uint32_t item_definition, uint16_t item_id);
static uint32_t item_synthesize_fifth_affix(uint32_t actor_address, uint8_t container_kind,
                                            uint32_t item_definition, uint16_t item_id);
static uint32_t item_synthesis_confirm(uint8_t affix_kind, int record_kind, int actor_address,
                                       uint8_t container_kind, int item_definition,
                                       uint16_t item_id, uint8_t water_count, uint8_t wind_count,
                                       uint8_t fire_count, uint8_t earth_count,
                                       uint8_t auxiliary_count);
static uint32_t item_roll_synthesis_result(int actor_address, int extra_records,
                                           uint32_t item_index, uint8_t affix_kind);
static uint32_t item_roll_primary_affixes(int item_address);
static uint32_t item_roll_secondary_affixes(int item_address);
static uint32_t item_roll_special_affixes(int actor_address, int item_address);
static uint32_t item_can_synthesize_affix(short *item_address, uint8_t affix_kind);

/**
 * 显示普通强化和特殊属性合成界面，并校验材料。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t upgrade_dialog_run(int actor_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[256];
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[168];
            uint32_t destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left[180];
            uint32_t left;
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
            uint8_t padding_before_saved_value[144];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[184];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[152];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_candidate[156];
            uint32_t resource_id_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_limit[160];
            uint32_t resource_id_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[172];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y[176];
            uint32_t destination_y;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[4];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_definition[188];
            uint32_t item_definition;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id[192];
            int item_id;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 168, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left) == 180, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 80,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_candidate) == 112,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 164, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 148, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 144, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 184, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 152,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 156,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_limit) == 160, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 172,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y) == 176, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_definition) == 188, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id) == 192, "local record offset");
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t channel;
    uint32_t item_id;
    uint8_t *text;
    int shifted_value;
    int shifted_value_next;
    int crafting_term;
    int destination_y;
    uint16_t item_id_next;
    int *sample_descriptor;
    int height;
    char *crafting_term_next;
    uint32_t crafting_index;
    short destination_x;
    uint32_t first_slot;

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
            first_slot = 0;
            (*h1_gui->text_foreground_set)(0x15f9fc, canvas_next);
            (*h1_gui->text_background_set)(0, canvas_next);
            locals.destination_x = 0xff;
            (*h1_gui->font_select)(0, canvas_next);
            locals.left = 0xff;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_previous);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_candidate);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0, 0x28);
            script_run_resource(99, '\x01', 0x25);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            image_draw(locals.resource_id_next, k_items_crafting_data, k_items_crafting_data_next,
                       k_items_crafting_data_previous, k_items_crafting_data_candidate, 0, 0,
                       canvas_next, 1);
            locals.saved_value = 1;
            locals.saved_value_next = 1;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            script_run_resource(99, '\x01', 0xe);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x26);
            locals.resource_id_candidate = (uint32_t)g_selected_resource;
            height = 0xf;
            script_run_resource(99, '\x01', 0xf);
            locals.resource_id_limit = (uint32_t)g_selected_resource;
            channel = inventory_find_ui_slot(actor_address, '\x01', height);
            locals.saved_value_previous = 0;
            locals.destination_y = (int)(channel + 5) / 6 & 0xffff;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 2) {
                    height = (int)(short)locals.event_position;
                    locals.destination_x = 0xff;
                    destination_y = (int)locals.event_position >> 0x10;
                    locals.saved_value_next = 1;
                    locals.saved_value_previous = 0;
                    if (((((short)k_items_crafting_data + 0x12e < height) &&
                          (height < (short)k_items_crafting_data + 0x14e)) &&
                         ((short)k_items_crafting_data_next + 3 < destination_y)) &&
                        (destination_y < (short)k_items_crafting_data_next + 0x18)) {
                        locals.event = 0x10;
                        locals.saved_value_candidate = 1;
                        (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    } else {
                        item_id = 5;
                        shifted_value = 0x28;
                        do {
                            shifted_value_next =
                                (int)(short)k_items_crafting_data +
                                (int)*(short *)((int)&k_items_crafting_data_saved + shifted_value);
                            if (((shifted_value_next < height) &&
                                 (height < shifted_value_next +
                                               *(short *)((int)&k_items_crafting_data_converted +
                                                          shifted_value))) &&
                                ((shifted_value_next =
                                      (int)(short)k_items_crafting_data_next +
                                      (int)*(short *)((int)&k_items_crafting_data_scaled +
                                                      shifted_value),
                                  shifted_value_next < destination_y &&
                                      (destination_y <
                                       shifted_value_next +
                                           *(short *)((int)&k_items_crafting_data_remaining +
                                                      shifted_value)))))
                                break;
                            item_id = item_id + 1 & 0xff;
                            shifted_value = item_id << 3;
                        } while (item_id < 7);
                        if (item_id == 5) {
                            if (first_slot == 0)
                                goto continue_crafting_part;
                            first_slot = first_slot - 6 & 0xffff;
                        } else if (item_id == 6) {
                            if ((int)(locals.destination_y - 3) <= (int)(first_slot / 6))
                                goto continue_crafting_part;
                            first_slot = first_slot + 6 & 0xffff;
                        }
                        if (locals.left != 0xff) {
                            shifted_value = (first_slot + locals.left) * 4 + actor_address;
                            item_id = (uint32_t)*(uint16_t *)(shifted_value + 0xba);
                            if (((item_id != 0) &&
                                 (crafting_term_next = (char *)item_definition_get(item_id),
                                  crafting_term_next != (char *)0x0)) &&
                                (*crafting_term_next != '\x04')) {
                                item_id = (uint32_t)(short)k_items_crafting_data;
                                item_id_next = *(uint16_t *)(shifted_value + 0xba);
                                crafting_index = 0;
                                shifted_value = 0;
                                do {
                                    shifted_value_next =
                                        item_id +
                                        (int)*(short *)((int)&k_items_crafting_data_saved +
                                                        shifted_value);
                                    if ((((shifted_value_next < height) &&
                                          (height <
                                           shifted_value_next +
                                               *(short *)((int)&k_items_crafting_data_converted +
                                                          shifted_value))) &&
                                         (shifted_value_next =
                                              (int)(short)k_items_crafting_data_next +
                                              (int)*(short *)((int)&k_items_crafting_data_scaled +
                                                              shifted_value),
                                          shifted_value_next < destination_y)) &&
                                        (destination_y <
                                         shifted_value_next +
                                             *(short *)((int)&k_items_crafting_data_remaining +
                                                        shifted_value)))
                                        break;
                                    crafting_index = crafting_index + 1 & 0xff;
                                    shifted_value = crafting_index << 3;
                                } while (crafting_index < 5);
                                if (crafting_index < 3) {
                                    item_id = locals.item_definition;
                                    item_upgrade(actor_address, '\x01', locals.item_definition,
                                                 item_id_next, (char)crafting_index + '\x01');
                                } else if (crafting_index < 5) {
                                    item_id = locals.item_definition;
                                    item_synthesize_affix(actor_address, '\x01',
                                                          locals.item_definition, item_id_next,
                                                          (char)crafting_index + 0xfe);
                                }
                                item_id = inventory_find_ui_slot(actor_address, '\x01', item_id);
                                locals.destination_y = (int)(item_id + 5) / 6 & 0xffff;
                                if (((item_id < channel) && (item_id % 6 == 0)) &&
                                    (first_slot != 0)) {
                                    first_slot = first_slot - 6 & 0xffff;
                                }
                                goto continue_crafting_previous;
                            }
                        }
                    }
                } else {
                    item_id = channel;
                    if (locals.event < 3) {
                        height = (int)(short)locals.event_position;
                        if (locals.event == 1) {
                            destination_y = (int)FIELD2(locals.event_position, 2);
                            item_id_next = k_items_crafting_data;
                            if ((short)k_items_crafting_data + 0xb < height) {
                                shifted_value = (uint32_t)k_items_crafting_data << 0x10;
                                if (height < (short)k_items_crafting_data + 0xd1) {
                                    shifted_value = (uint32_t)k_items_crafting_data << 0x10;
                                    if (((short)k_items_crafting_data_next + 0x25 <
                                         destination_y) &&
                                        (shifted_value = (uint32_t)k_items_crafting_data << 0x10,
                                         destination_y <
                                             (short)k_items_crafting_data_next + 0x88)) {
                                        channel = 0;
                                        shifted_value = 0;
                                        do {
                                            shifted_value_next =
                                                (int)(short)item_id_next +
                                                (int)*(short *)((int)&k_items_crafting_data_limit +
                                                                shifted_value);
                                            if ((((shifted_value_next < height) &&
                                                  (height < shifted_value_next + 0x20)) &&
                                                 (shifted_value =
                                                      (int)(short)k_items_crafting_data_next +
                                                      (int)*(
                                                          short
                                                              *)((int)&k_items_crafting_data_part +
                                                                 shifted_value),
                                                  shifted_value < destination_y)) &&
                                                (destination_y < shifted_value + 0x20)) {
                                                shifted_value =
                                                    (first_slot + channel) * 4 + actor_address;
                                                if (*(short *)(shifted_value + 0xba) == 0) {
                                                    locals.left = 0xff;
                                                    locals.saved_value_next = 1;
                                                } else {
                                                    audio_play_sample(
                                                        7, locals.sample_descriptor_candidate, 1,
                                                        1);
                                                    locals.saved_value_next = 1;
                                                    locals.left = channel;
                                                    locals.item_definition =
                                                        item_definition_get((uint32_t)*(
                                                            uint16_t *)(shifted_value + 0xba));
                                                    locals.saved_value_previous = 1;
                                                    item_id_next = k_items_crafting_data;
                                                }
                                            }
                                            channel = channel + 1 & 0xff;
                                            shifted_value = channel << 2;
                                        } while (channel < 0x12);
                                        goto continue_crafting;
                                    }
                                }
                            } else {
                            continue_crafting:
                                shifted_value = (uint32_t)item_id_next << 0x10;
                            }
                            locals.destination_x = 0xff;
                            channel = 0;
                            shifted_value_next = 0;
                            do {
                                crafting_term = (shifted_value >> 0x10) +
                                                (int)*(short *)((int)&k_items_crafting_data_saved +
                                                                shifted_value_next);
                                if (((crafting_term < height) &&
                                     (height <
                                      crafting_term +
                                          *(short *)((int)&k_items_crafting_data_converted +
                                                     shifted_value_next))) &&
                                    ((crafting_term =
                                          (int)(short)k_items_crafting_data_next +
                                          (int)*(short *)((int)&k_items_crafting_data_scaled +
                                                          shifted_value_next),
                                      crafting_term < destination_y &&
                                          (destination_y <
                                           crafting_term +
                                               *(short *)((int)&k_items_crafting_data_remaining +
                                                          shifted_value_next))))) {
                                    locals.saved_value_next = 1;
                                    locals.destination_x = channel;
                                    if (channel < 5) {
                                        channel = 5;
                                        sample_descriptor = locals.sample_descriptor_next;
                                    } else {
                                        channel = 6;
                                        sample_descriptor = locals.sample_descriptor_previous;
                                    }
                                    goto continue_crafting_next;
                                }
                                channel = channel + 1 & 0xff;
                                shifted_value_next = channel << 3;
                            } while (channel < 7);
                            if (locals.saved_value_next == 0) {
                                locals.left = 0xff;
                                locals.destination_x = 0xff;
                            }
                        }
                    } else if (locals.event == 0x10) {
                        channel = 4;
                        if (locals.saved_value_candidate == 1) {
                            locals.saved_value = 0;
                        }
                        sample_descriptor = locals.sample_descriptor;
                    continue_crafting_next:
                        audio_play_sample(channel, sample_descriptor, 1, 1);
                    }
                continue_crafting_previous:
                    event_handle_common_shortcuts(&locals.event);
                    channel = item_id;
                    if (locals.saved_value_next == 1) {
                        locals.saved_value_next = 0;
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        upgrade_draw_material_entry(actor_address + 0xb8, item_id, first_slot,
                                                    canvas_next);
                        if (3 < locals.destination_y) {
                            if (locals.destination_y - 3 == 0) {
                                trap(7);
                            }
                            image_draw(locals.resource_id_limit, k_items_crafting_data + 0xd2,
                                       (short)(((uint32_t)k_items_crafting_data_next +
                                                (int)((first_slot / 6) * 0x38) /
                                                    (int)(locals.destination_y - 3) +
                                                0x37) *
                                                   0x10000 >>
                                               0x10),
                                       k_ui_inventory_data_44, k_ui_inventory_data_45,
                                       k_ui_inventory_data_42, k_ui_inventory_data_43, canvas_next,
                                       0);
                        }
                        item_id = locals.destination_x;
                        if (locals.destination_x != 0xff) {
                            if (locals.destination_x < 5) {
                                image_draw(
                                    locals.resource_id_candidate,
                                    k_items_crafting_data +
                                        (&k_items_crafting_data_saved)[locals.destination_x * 4],
                                    k_items_crafting_data_next +
                                        (&k_items_crafting_data_scaled)[locals.destination_x * 4],
                                    (&k_items_crafting_data_converted)[locals.destination_x * 4],
                                    (&k_items_crafting_data_remaining)[locals.destination_x * 4],
                                    *(short *)(locals.destination_x * 4 + -0x7c395330),
                                    *(short *)(locals.destination_x * 4 + -0x7c39532e), canvas_next,
                                    0);
                                if (locals.left != 0xff) {
                                    switch (item_id) {
                                    case 0:
                                        switch (*(uint16_t *)(locals.item_definition + 0x20)) {
                                        case 1:
                                        case 2:
                                        case 3:
                                        case 4:
                                        case 5:
                                        case 6:
                                            text = &k_items_crafting_data_2;
                                            break;
                                        case 7:
                                            text = &k_items_crafting_data_3;
                                            break;
                                        case 8:
                                            text = &k_items_crafting_data_4;
                                            break;
                                        case 9:
                                            text = &k_items_crafting_data_5;
                                            break;
                                        default:
                                            goto continue_crafting_limit;
                                        }
                                    continue_crafting_candidate:
                                        text_draw_wrapped(k_items_crafting_data + 0xf,
                                                          k_items_crafting_data_next + 0x93,
                                                          k_items_crafting_data + 0xdf,
                                                          k_items_crafting_data_next + 0xd5,
                                                          (int)text, '\0', canvas_next, '\0', 1);
                                        break;
                                    case 1:
                                        if (*(uint16_t *)(locals.item_definition + 0x2a) != 0) {
                                            text = &k_items_crafting_data_5 +
                                                   (uint32_t)*(uint16_t *)(locals.item_definition +
                                                                           0x2a) *
                                                       0x78;
                                            goto continue_crafting_candidate;
                                        }
                                        break;
                                    case 2:
                                        if (*(uint16_t *)(locals.item_definition + 0x36) != 0) {
                                            text =
                                                (uint8_t *)((uint32_t)*(
                                                                uint16_t *)(locals.item_definition +
                                                                            0x36) *
                                                                0x78 +
                                                            -0x7c394b44);
                                            goto continue_crafting_candidate;
                                        }
                                        break;
                                    case 3:
                                        if (*(short *)(locals.item_definition + 0x20) != 0) {
                                            text = &k_items_crafting_data_6;
                                            goto continue_crafting_candidate;
                                        }
                                        break;
                                    case 4:
                                        if (*(short *)(locals.item_definition + 0x2a) != 0) {
                                            text = &k_items_crafting_data_7;
                                            goto continue_crafting_candidate;
                                        }
                                    }
                                }
                            } else {
                                height = (int)(locals.destination_x + 1) % 2;
                                image_draw(
                                    locals.resource_id_limit,
                                    k_items_crafting_data +
                                        (&k_items_crafting_data_saved)[locals.destination_x * 4],
                                    k_items_crafting_data_next +
                                        (&k_items_crafting_data_scaled)[locals.destination_x * 4],
                                    (&k_ui_inventory_data_36)[height * 8],
                                    (&k_ui_inventory_data_37)[height * 8],
                                    (&k_ui_inventory_data_34)[height * 8],
                                    (&k_ui_inventory_data_35)[height * 8], canvas_next, 0);
                            }
                        }
                    continue_crafting_limit:
                        if ((locals.left != 0xff) && (*(short *)((first_slot + locals.left) * 4 +
                                                                 actor_address + 0xba) != 0)) {
                            (*h1_gui->rectangle_outline)(
                                (int)(((uint32_t)k_items_crafting_data +
                                       (uint32_t)(uint16_t)(&k_items_crafting_data_limit)
                                           [locals.left * 2] +
                                       -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_items_crafting_data_next +
                                       (uint32_t)(uint16_t)(&k_items_crafting_data_part)
                                           [locals.left * 2] +
                                       -1) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_items_crafting_data +
                                       (uint32_t)(uint16_t)(&k_items_crafting_data_limit)
                                           [locals.left * 2] +
                                       0x20) *
                                      0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_items_crafting_data_next +
                                       (uint32_t)(uint16_t)(&k_items_crafting_data_part)
                                           [locals.left * 2] +
                                       0x20) *
                                      0x10000) >>
                                    0x10,
                                0xffffff, 0, canvas_next);
                        }
                        if (locals.saved_value_previous != 0) {
                            height = (first_slot + locals.left) * 4 + actor_address;
                            locals.item_id = height + 0xb8;
                            item_id = item_details_draw('\0', *(uint16_t *)(height + 0xba), 0, 0, 0,
                                                        0, 0, '\0', '\0', '\0');
                            destination_y =
                                (uint32_t)k_items_crafting_data +
                                (uint32_t)(uint16_t)(&k_items_crafting_data_limit)[locals.left * 2];
                            height = (destination_y + 0x20) * 0x10000;
                            destination_x = (short)((uint32_t)height >> 0x10);
                            if (0x1e0 <
                                (int)(short)k_items_crafting_data +
                                    (int)(short)(&k_items_crafting_data_limit)[locals.left * 2] +
                                    0x11a) {
                                destination_x =
                                    (short)((uint32_t)((((height >> 0x10) - destination_y) + 0xc6) *
                                                       0x10000) >>
                                            0x10);
                            }
                            height = (int)((item_id * 0xd + 0x14) * 0x10000) >> 0x10;
                            if (height < 0x78) {
                                height = 0x78;
                            }
                            destination_y = (int)(((uint32_t)k_items_crafting_data_next +
                                                   (uint32_t)(uint16_t)(&k_items_crafting_data_part)
                                                       [locals.left * 2]) *
                                                  0x10000) >>
                                            0x10;
                            if (0x110 < destination_y + height) {
                                destination_y =
                                    ((destination_y - (destination_y + height)) + 0x110) *
                                        0x10000 >>
                                    0x10;
                            }
                            image_draw_blended(locals.resource_id_previous, destination_x,
                                               (short)destination_y, 0xfa, (short)height, 0, 0,
                                               canvas_next, 0, 0x50);
                            inventory_draw_item_entry(destination_x, (short)destination_y, 0xfa,
                                                      (short)height, *(short *)(locals.item_id + 2),
                                                      canvas_next, '\x02', (uint8_t)item_id, 0,
                                                      '\0');
                        }
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                }
            continue_crafting_part:
            } while (locals.saved_value != 0);
            crafting_term_next = &g_image_is_decoded + locals.resource_id_next;
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if (*crafting_term_next != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *crafting_term_next = '\0';
            }
            crafting_term_next = &g_image_is_decoded + locals.resource_id;
            if (*crafting_term_next != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *crafting_term_next = '\0';
            }
            crafting_term_next = &g_image_is_decoded + locals.resource_id_previous;
            if (*crafting_term_next != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                *crafting_term_next = '\0';
            }
            crafting_term_next = &g_image_is_decoded + locals.resource_id_candidate;
            if (*crafting_term_next != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                *crafting_term_next = '\0';
            }
            crafting_term_next = &g_image_is_decoded + locals.resource_id_limit;
            if (*crafting_term_next != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_limit * 0xc));
                *crafting_term_next = '\0';
            }
            canvas = 0;
            if (channel != 0) {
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
                } while (canvas < channel);
                canvas = 0;
                height = 0;
                do {
                    item_record_list_release(
                        (uint32_t)*(uint16_t *)(height + actor_address + 0xba));
                    canvas = canvas + 1 & 0xff;
                    height = canvas << 2;
                } while (canvas < channel);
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
 * 绘制强化界面中的材料图标和数量。
 * @param canvas 目标画布编号。
 */
static uint32_t upgrade_draw_material_entry(int item_records, uint32_t capacity,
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
    uint16_t crafting_term;
    uint32_t masked_value;
    uint16_t inherited_result;
    int text_length;
    uint32_t crafting_index;
    uint32_t crafting_index_next;

    crafting_index = first_slot & 0xffff;
    crafting_index_next = 0;
    masked_value = 0;
    if (crafting_index < (capacity & 0xffff)) {
        masked_value = crafting_index << 2;
        do {
            item_id = ((uint16_t *)(masked_value + item_records))[1];
            if (item_id != 0) {
                crafting_term = item_icon_resource(item_id);
                if (CONCAT22(inherited_result, crafting_term) != 0xffff) {
                    image_draw(CONCAT22(inherited_result, crafting_term),
                               k_items_crafting_data +
                                   (&k_items_crafting_data_limit)[crafting_index_next * 2],
                               k_items_crafting_data_next +
                                   (&k_items_crafting_data_part)[crafting_index_next * 2],
                               0x2f, 0x2f, 0, 0, canvas, 1);
                    bytes_fill(locals.record_buffer, '\0', 5);
                    (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(masked_value + item_records),
                                              (uint32_t)locals.record_buffer, 10);
                    crafting_term = (&k_items_crafting_data_limit)[crafting_index_next * 2];
                    masked_value = (uint32_t)k_items_crafting_data;
                    text_length = string_length((char *)locals.record_buffer);
                    (*h1_gui->text_draw_mode)(
                        (int)((masked_value + crafting_term + (2 - text_length) * 6 + 0x14) *
                              0x10000) >>
                            0x10,
                        (int)(((uint32_t)k_items_crafting_data_next +
                               (uint32_t)(uint16_t)(&k_items_crafting_data_part)
                                   [crafting_index_next * 2] +
                               0x14) *
                              0x10000) >>
                            0x10,
                        (uint32_t)locals.record_buffer, canvas, 1);
                }
            }
            crafting_index_next = crafting_index_next + 1 & 0xffff;
            crafting_index = crafting_index + 1 & 0xffff;
            masked_value = 0;
        } while ((crafting_index_next < 0x12) &&
                 (masked_value = crafting_index << 2, crafting_index < (capacity & 0xffff)));
    }
    return masked_value;
}

/**
 * 按物品类型分派强化操作。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_upgrade(uint32_t actor_address, uint8_t container_kind,
                             uint32_t item_definition, uint16_t item_id, uint8_t upgrade_kind)
{
    uint32_t crafting_term;
    uint32_t crafting_result;
    uint32_t item_value;

    crafting_term = item_upgrade_allowed((char *)item_definition);
    crafting_result = 0;
    if (crafting_term != 0) {
        if (upgrade_kind == '\x02') {
            crafting_result = item_upgrade_secondary_tier(actor_address, container_kind,
                                                          item_definition, item_id);
        } else {
            crafting_result = item_value;
            if (upgrade_kind < 3) {
                if (upgrade_kind == '\x01') {
                    crafting_result = item_upgrade_primary_tier(actor_address, container_kind,
                                                                item_definition, item_id);
                }
            } else if (upgrade_kind == '\x03') {
                crafting_result = item_upgrade_special_tier(actor_address, container_kind,
                                                            item_definition, item_id);
            }
        }
    }
    return crafting_result;
}

/**
 * 校验材料与概率并提升物品主强化等级。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_upgrade_primary_tier(uint32_t actor_address, uint8_t container_kind,
                                          int item_definition, uint16_t item_id)
{
    bool condition_met;
    uint32_t remainder;
    uint32_t random_value;
    int remainder_next;
    uint8_t *message;
    uint8_t upgrade_result;
    uint8_t water_count;

    remainder = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (remainder == 0xffff) {
        remainder = 0;
    } else {
        remainder = runtime_random();
        remainder = integer_absolute((int)remainder % 0x19);
        remainder = remainder & 0xffff;
    }
    switch (*(uint16_t *)(item_definition + 0x20)) {
    default:
        message = &k_items_crafting_data_9;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        random_value = crafting_materials_available(actor_address, 1, 0, 0, '\0', '\0');
        message = &k_items_crafting_data_8;
        if (random_value != 0) {
            random_value = runtime_random();
            remainder_next = integer_absolute((int)random_value % 100);
            condition_met = (int)(remainder + 0x4b) <= remainder_next;
            upgrade_result = '\x01';
            water_count = '\x01';
        continue_crafting:
            remainder = item_upgrade_confirm_materials(
                '\x01', upgrade_result, (uint32_t)!condition_met, actor_address, container_kind,
                item_definition, item_id, water_count, '\0', '\0', '\0', '\0');
            return remainder;
        }
        break;
    case 7:
        random_value = crafting_materials_available(actor_address, 2, 0, 0, '\0', '\0');
        message = &k_items_crafting_data_10;
        if (random_value != 0) {
            random_value = runtime_random();
            remainder_next = integer_absolute((int)random_value % 100);
            condition_met = (int)(remainder + 0x41) <= remainder_next;
            upgrade_result = '\x02';
            water_count = '\x02';
            goto continue_crafting;
        }
        break;
    case 8:
        random_value = crafting_materials_available(actor_address, 3, 0, 0, '\0', '\0');
        message = &k_items_crafting_data_11;
        if (random_value != 0) {
            random_value = runtime_random();
            remainder_next = integer_absolute((int)random_value % 100);
            condition_met = (int)(remainder + 0x37) <= remainder_next;
            upgrade_result = '\x03';
            water_count = '\x03';
            goto continue_crafting;
        }
        break;
    case 9:
        random_value = crafting_materials_available(actor_address, 4, 0, 0, '\0', '\0');
        message = &k_items_crafting_data_12;
        if (random_value != 0) {
            random_value = runtime_random();
            remainder_next = integer_absolute((int)random_value % 100);
            condition_met = (int)(remainder + 0x28) <= remainder_next;
            upgrade_result = '\x04';
            water_count = '\x04';
            goto continue_crafting;
        }
    }
    dialog_notice_show((uint32_t)message, 0, 0);
    return 0;
}

/**
 * 校验材料与概率并提升物品第二强化等级。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_upgrade_secondary_tier(uint32_t actor_address, uint8_t container_kind,
                                            int item_definition, uint16_t item_id)
{
    uint16_t wind_count;
    uint32_t record_kind;
    uint32_t random_value;
    int remainder;
    uint8_t *message;
    uint8_t upgrade_result;

    record_kind = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (record_kind == 0xffff) {
        record_kind = 0;
    } else {
        record_kind = runtime_random();
        record_kind = integer_absolute((int)record_kind % 0x19);
        record_kind = record_kind & 0xffff;
    }
    wind_count = *(uint16_t *)(item_definition + 0x2a);
    if (wind_count == 2) {
        random_value = crafting_materials_available(actor_address, 0, 2, 0, '\0', '\0');
        message = &k_items_crafting_data_16;
        if (random_value != 0) {
            random_value = runtime_random();
            remainder = integer_absolute((int)random_value % 100);
            record_kind = (uint32_t)(remainder < (int)(record_kind + 0x3c));
            upgrade_result = '\x02';
        continue_crafting:
            record_kind = item_upgrade_confirm_materials(
                '\x02', upgrade_result, record_kind, actor_address, container_kind, item_definition,
                item_id, '\0', (uint8_t)wind_count, '\0', '\0', '\0');
            return record_kind;
        }
    } else {
        if (wind_count < 3) {
            if (wind_count == 1) {
                random_value = crafting_materials_available(actor_address, 0, 1, 0, '\0', '\0');
                message = &k_items_crafting_data_14;
                if (random_value != 0) {
                    random_value = runtime_random();
                    remainder = integer_absolute((int)random_value % 100);
                    record_kind = (uint32_t)(remainder < (int)(record_kind + 0x4b));
                    upgrade_result = '\x01';
                    goto continue_crafting;
                }
                goto continue_crafting_next;
            }
        } else if (wind_count == 3) {
            random_value = crafting_materials_available(actor_address, 0, 3, 0, '\0', '\0');
            message = &k_items_crafting_data_15;
            if (random_value != 0) {
                random_value = runtime_random();
                remainder = integer_absolute((int)random_value % 100);
                record_kind = (uint32_t)(remainder < (int)(record_kind + 0x28));
                upgrade_result = '\x03';
                goto continue_crafting;
            }
            goto continue_crafting_next;
        }
        message = &k_items_crafting_data_13;
    }
continue_crafting_next:
    dialog_notice_show((uint32_t)message, 0, 0);
    return 0;
}

/**
 * 校验材料与概率并提升物品特殊强化等级。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_upgrade_special_tier(uint32_t actor_address, uint8_t container_kind,
                                          int item_definition, uint16_t item_id)
{
    uint16_t fire_count;
    uint32_t record_kind;
    uint32_t random_value;
    int remainder;
    uint8_t *message;
    uint8_t upgrade_result;

    record_kind = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (record_kind == 0xffff) {
        record_kind = 0;
    } else {
        record_kind = runtime_random();
        record_kind = integer_absolute((int)record_kind % 0x19);
        record_kind = record_kind & 0xffff;
    }
    fire_count = *(uint16_t *)(item_definition + 0x36);
    if (fire_count == 2) {
        random_value = crafting_materials_available(actor_address, 0, 0, 2, '\0', '\0');
        message = &k_items_crafting_data_20;
        if (random_value != 0) {
            random_value = runtime_random();
            remainder = integer_absolute((int)random_value % 100);
            record_kind = (uint32_t)(remainder < (int)(record_kind + 0x37));
            upgrade_result = '\x02';
        continue_crafting:
            record_kind = item_upgrade_confirm_materials(
                '\x03', upgrade_result, record_kind, actor_address, container_kind, item_definition,
                item_id, '\0', '\0', (uint8_t)fire_count, '\0', '\0');
            return record_kind;
        }
    } else {
        if (fire_count < 3) {
            if (fire_count == 1) {
                random_value = crafting_materials_available(actor_address, 0, 0, 1, '\0', '\0');
                message = &k_items_crafting_data_18;
                if (random_value != 0) {
                    random_value = runtime_random();
                    remainder = integer_absolute((int)random_value % 100);
                    record_kind = (uint32_t)(remainder < (int)(record_kind + 0x4b));
                    upgrade_result = '\x01';
                    goto continue_crafting;
                }
                goto continue_crafting_next;
            }
        } else if (fire_count == 3) {
            random_value = crafting_materials_available(actor_address, 0, 0, 3, '\0', '\0');
            message = &k_items_crafting_data_19;
            if (random_value != 0) {
                random_value = runtime_random();
                remainder = integer_absolute((int)random_value % 100);
                record_kind = (uint32_t)(remainder < (int)(record_kind + 0x23));
                upgrade_result = '\x03';
                goto continue_crafting;
            }
            goto continue_crafting_next;
        }
        message = &k_items_crafting_data_17;
    }
continue_crafting_next:
    dialog_notice_show((uint32_t)message, 0, 0);
    return 0;
}

/**
 * 构建材料清单，确认后扣除材料并写回强化结果。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_upgrade_confirm_materials(uint8_t upgrade_kind, uint8_t upgrade_result,
                                               int record_kind, int actor_address,
                                               uint8_t container_kind, int item_definition,
                                               uint16_t item_id, uint8_t water_count,
                                               uint8_t wind_count, uint8_t fire_count,
                                               uint8_t earth_count, uint8_t auxiliary_count)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[120];
        struct __attribute__((packed)) {
            uint8_t padding_before_wind_count[32];
            uint32_t wind_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_index[56];
            uint32_t item_index;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_fire_count[36];
            uint32_t fire_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_earth_count[40];
            uint32_t earth_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_auxiliary_count[44];
            uint32_t auxiliary_count;
        };
        struct __attribute__((packed)) {
            uint8_t record_buffer[24];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[24];
            uint8_t record_buffer_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_records[48];
            uint16_t *item_records;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_capacity[52];
            uint32_t capacity;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), wind_count) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_index) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), fire_count) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), earth_count) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), auxiliary_count) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_records) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), capacity) == 52, "local record offset");
    uint32_t item_index;
    uint8_t *message;
    uint8_t *message_next;

    locals.wind_count = (uint32_t)wind_count;
    locals.item_index = (uint32_t)item_id;
    locals.fire_count = (uint32_t)fire_count;
    locals.earth_count = (uint32_t)earth_count;
    locals.auxiliary_count = (uint32_t)auxiliary_count;
    if (*(int *)(actor_address + 4) <
        (int)((uint32_t)*(uint16_t *)(item_definition + 0x1c) * 0x14)) {
        bytes_fill(locals.record_buffer, '\0', 0x14);
        bytes_fill(locals.record_buffer_next, '\0', 6);
        string_copy((char *)locals.record_buffer, &k_items_crafting_data_25);
        (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(item_definition + 0x1c) * 0x14,
                                  (uint32_t)locals.record_buffer_next, 10);
        string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
        message = locals.record_buffer;
    } else {
        if ((item_id & 0xc000) != 0) {
            item_upgrade_apply_result(actor_address, record_kind, -0x7c33a6e0,
                                      locals.item_index & 0x3fff, upgrade_kind, upgrade_result);
        continue_crafting:
            crafting_consume_materials(actor_address, water_count, (char)locals.wind_count,
                                       (char)locals.fire_count, (char)locals.earth_count,
                                       (char)locals.auxiliary_count);
            message_next = &k_items_crafting_data_23;
            *(uint32_t *)(actor_address + 4) =
                *(int *)(actor_address + 4) +
                (uint32_t)*(uint16_t *)(item_definition + 0x1c) * -0x14;
            if (record_kind != 1) {
                message_next = &k_items_crafting_data_24;
            }
            dialog_notice_show((uint32_t)message_next, 100, 0);
            return 1;
        }
        locals.item_records = inventory_container_records(actor_address, container_kind);
        locals.capacity = inventory_container_capacity(actor_address, (uint32_t)container_kind);
        item_index = inventory_find_empty_record((int)locals.item_records, locals.capacity);
        message = &k_items_crafting_data_21;
        if (item_index != 0xffff) {
            item_index = item_id_find_free(-0x7c33f040, 100);
            if (item_index != 0) {
                message = (uint8_t *)item_extra_record_allocate();
                (&g_item_extra_records)[item_index] = message;
                if (message == (uint8_t *)0x0) {
                    return 0;
                }
                bytes_copy_forward(message, (uint8_t *)item_definition, 0x14);
                bytes_copy_forward((uint8_t *)((&g_item_extra_records)[item_index] + 0x14),
                                   (uint8_t *)(item_definition + 0x14), 0x2c);
                item_upgrade_apply_result(actor_address, record_kind, -0x7c33a6e0, item_index,
                                          upgrade_kind, upgrade_result);
                item_id_mark_used(-0x7c33f040, item_index);
                inventory_add_item_to_records((int)locals.item_records, (uint16_t)locals.capacity,
                                              item_index & 0xffff | 0x4000);
                inventory_remove_item_by_id(actor_address, (short)locals.item_index,
                                            (uint32_t)container_kind, 1);
                goto continue_crafting;
            }
            message = &k_items_crafting_data_22;
        }
    }
    dialog_notice_show((uint32_t)message, 100, 0);
    return 0;
}

/**
 * 根据强化类别写入成功或失败后的物品字段。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t item_upgrade_apply_result(int actor_address, int record_kind, int extra_records,
                                          uint32_t item_index, uint8_t upgrade_kind,
                                          uint8_t upgrade_result)
{
    uint16_t crafting_term;
    uint32_t *crafting_term_next;
    uint8_t *crafting_term_previous;
    short crafting_term_candidate;
    uint16_t item_position;
    uint32_t item_value;
    int crafting_term_limit;
    int shifted_value;
    uint32_t masked_value;

    masked_value = item_index & 0xffff;
    item_value = (uint32_t)upgrade_result;
    if (record_kind == 1) {
        if (upgrade_kind == '\x02') {
            if (item_value == 2) {
                crafting_term_limit = *(int *)(masked_value * 4 + extra_records);
                item_position = 3;
            continue_crafting:
                shifted_value = masked_value * 4;
                *(uint16_t *)(crafting_term_limit + 0x2a) = item_position;
            } else if (item_value < 3) {
                shifted_value = masked_value << 2;
                if (item_value == 1) {
                    crafting_term_next = (uint32_t *)(masked_value * 4 + extra_records);
                    *(uint16_t *)(*crafting_term_next + 0x2a) = 2;
                    goto continue_crafting_candidate;
                }
            } else {
                shifted_value = masked_value << 2;
                if (item_value == 3) {
                    crafting_term_limit = *(int *)(masked_value * 4 + extra_records);
                    item_position = 4;
                    goto continue_crafting;
                }
            }
        } else if (upgrade_kind < 3) {
            shifted_value = masked_value * 4;
            if (upgrade_kind == '\x01') {
                if (item_value == 2) {
                    crafting_term_limit = *(int *)(shifted_value + extra_records);
                    crafting_term_candidate = 8;
                } else if (item_value < 3) {
                    if (item_value != 1)
                        goto continue_crafting_previous;
                    crafting_term_limit = *(int *)(shifted_value + extra_records);
                    crafting_term_candidate = *(short *)(crafting_term_limit + 0x20) + 1;
                } else if (item_value == 3) {
                    crafting_term_limit = *(int *)(masked_value * 4 + extra_records);
                    crafting_term_candidate = 9;
                } else {
                    shifted_value = masked_value << 2;
                    if (item_value != 4)
                        goto continue_crafting_previous;
                    crafting_term_limit = *(int *)(masked_value * 4 + extra_records);
                    crafting_term_candidate = 10;
                }
            continue_crafting_next:
                shifted_value = masked_value * 4;
                *(short *)(crafting_term_limit + 0x20) = crafting_term_candidate;
            }
        } else {
            shifted_value = masked_value * 4;
            if (upgrade_kind == '\x03') {
                if (item_value == 2) {
                    crafting_term_next = (uint32_t *)(shifted_value + extra_records);
                    *(uint16_t *)(*crafting_term_next + 0x36) = 3;
                    goto continue_crafting_candidate;
                }
                if (item_value < 3) {
                    if (item_value == 1) {
                        crafting_term_next = (uint32_t *)(shifted_value + extra_records);
                        *(uint16_t *)(*crafting_term_next + 0x36) = 2;
                        goto continue_crafting_candidate;
                    }
                } else {
                    shifted_value = masked_value << 2;
                    if (item_value == 3) {
                        crafting_term_next = (uint32_t *)(masked_value * 4 + extra_records);
                        *(uint16_t *)(*crafting_term_next + 0x36) = 4;
                        goto continue_crafting_candidate;
                    }
                }
            }
        }
    } else if (upgrade_kind == '\x02') {
        shifted_value = masked_value * 4;
        if (item_value - 1 < 3) {
            crafting_term_next = (uint32_t *)(shifted_value + extra_records);
            *(uint16_t *)(*crafting_term_next + 0x2a) = 1;
            goto continue_crafting_candidate;
        }
    } else if (upgrade_kind < 3) {
        shifted_value = masked_value * 4;
        if (upgrade_kind == '\x01') {
            if (item_value == 1) {
                crafting_term = *(uint16_t *)(*(int *)(shifted_value + extra_records) + 0x20);
                crafting_term_next = (uint32_t *)(shifted_value + extra_records);
                if (crafting_term < 2)
                    goto continue_crafting_candidate;
                *(uint16_t *)(*(int *)(shifted_value + extra_records) + 0x20) = crafting_term - 1;
            } else {
                shifted_value = masked_value * 4;
                if (item_value != 0) {
                    crafting_term_next = (uint32_t *)(shifted_value + extra_records);
                    if (4 < item_value)
                        goto continue_crafting_candidate;
                    crafting_term_limit = *(int *)(masked_value * 4 + extra_records);
                    crafting_term_candidate = 1;
                    goto continue_crafting_next;
                }
            }
        }
    } else {
        shifted_value = masked_value * 4;
        if ((upgrade_kind == '\x03') && (item_value - 1 < 3)) {
            crafting_term_next = (uint32_t *)(shifted_value + extra_records);
            *(uint16_t *)(*crafting_term_next + 0x36) = 1;
            goto continue_crafting_candidate;
        }
    }
continue_crafting_previous:
    crafting_term_next = (uint32_t *)(shifted_value + extra_records);
continue_crafting_candidate:
    crafting_term_previous = (uint8_t *)*crafting_term_next;
    if (crafting_term_previous[0x40] == '\0') {
        crafting_term_previous = bytes_copy_forward(crafting_term_previous + 0x40,
                                                    (uint8_t *)(actor_address + 0x28), 0xc);
    }
    return (uint32_t)crafting_term_previous;
}

/**
 * 校验物品类别和可升级标志，不满足时显示提示。
 */
static uint32_t item_upgrade_allowed(char *item_definition)
{
    uint32_t crafting_term;

    if ((item_definition[3] == '\0') || (crafting_term = 1, *item_definition != '\x01')) {
        dialog_notice_show(0x83c6c254, 200, 0);
        crafting_term = 0;
    }
    return crafting_term;
}

/**
 * 检查所需材料的种类和数量是否足够。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t crafting_materials_available(uint32_t actor_address, uint16_t water_count,
                                             uint16_t wind_count, uint16_t fire_count,
                                             uint8_t earth_count, uint8_t auxiliary_count)
{
    uint16_t *item_value;
    uint32_t item_value_next;
    uint32_t crafting_result;

    item_value = inventory_container_records(actor_address, '\x01');
    if ((water_count & 0xff) != 0) {
        item_value_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x01', '\0');
        if (item_value_next == 0xffff) {
            return 0;
        }
        if (item_value[item_value_next * 2] < (water_count & 0xff)) {
            return 0;
        }
    }
    if ((wind_count & 0xff) != 0) {
        item_value_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x02', '\0');
        if (item_value_next == 0xffff) {
            return 0;
        }
        if (item_value[item_value_next * 2] < (wind_count & 0xff)) {
            return 0;
        }
    }
    if ((fire_count & 0xff) != 0) {
        item_value_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x03', '\0');
        if (item_value_next == 0xffff) {
            return 0;
        }
        if (item_value[item_value_next * 2] < (fire_count & 0xff)) {
            return 0;
        }
    }
    if (earth_count != 0) {
        item_value_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x04', '\0');
        if (item_value_next == 0xffff) {
            return 0;
        }
        if (item_value[item_value_next * 2] < (uint16_t)earth_count) {
            return 0;
        }
    }
    if (auxiliary_count == 0) {
        crafting_result = 1;
    } else {
        item_value_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x05', '\0');
        crafting_result = 0;
        if ((item_value_next != 0xffff) &&
            ((uint16_t)auxiliary_count <= item_value[item_value_next * 2])) {
            crafting_result = 1;
        }
    }
    return crafting_result;
}

/**
 * 按材料清单扣除容器中的物品。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t crafting_consume_materials(uint32_t actor_address, char water_count,
                                           char wind_count, char fire_count, char earth_count,
                                           char auxiliary_count)
{
    uint16_t *item_records;
    uint32_t capacity;
    uint32_t slot_index;
    uint32_t slot_index_next;

    item_records = inventory_container_records(actor_address, '\x01');
    capacity = inventory_container_capacity(actor_address, 1);
    if (water_count != '\0') {
        slot_index_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x01', '\0');
        if (slot_index_next == 0xffff) {
            return 0;
        }
        inventory_remove_record_quantity((int)item_records, capacity, slot_index_next,
                                         item_records[slot_index_next * 2 + 1],
                                         (uint16_t)(uint8_t)water_count);
    }
    if (wind_count != '\0') {
        slot_index_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x02', '\0');
        if (slot_index_next == 0xffff) {
            return 0;
        }
        inventory_remove_record_quantity((int)item_records, capacity, slot_index_next,
                                         item_records[slot_index_next * 2 + 1],
                                         (uint16_t)(uint8_t)wind_count);
    }
    if (fire_count != '\0') {
        slot_index_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x03', '\0');
        if (slot_index_next == 0xffff) {
            return 0;
        }
        inventory_remove_record_quantity((int)item_records, capacity, slot_index_next,
                                         item_records[slot_index_next * 2 + 1],
                                         (uint16_t)(uint8_t)fire_count);
    }
    if (earth_count != '\0') {
        slot_index_next = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x04', '\0');
        if (slot_index_next == 0xffff) {
            return 0;
        }
        inventory_remove_record_quantity((int)item_records, capacity, slot_index_next,
                                         item_records[slot_index_next * 2 + 1],
                                         (uint16_t)(uint8_t)earth_count);
    }
    slot_index_next = 1;
    if (auxiliary_count != '\0') {
        slot_index = inventory_find_matching_item(actor_address, '\x01', '\x05', '\x05', '\0');
        slot_index_next = 0;
        if (slot_index != 0xffff) {
            inventory_remove_record_quantity((int)item_records, capacity, slot_index,
                                             item_records[slot_index * 2 + 1],
                                             (uint16_t)(uint8_t)auxiliary_count);
            slot_index_next = 1;
        }
    }
    return slot_index_next;
}

/**
 * 按物品当前状态分派特殊属性合成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesize_affix(uint32_t actor_address, uint8_t container_kind,
                                      uint32_t item_definition, uint16_t item_id,
                                      uint8_t affix_kind)
{
    uint32_t crafting_term;
    uint32_t crafting_result;

    crafting_term = item_can_synthesize_affix((short *)item_definition, affix_kind);
    crafting_result = 0;
    if (crafting_term != 0) {
        crafting_result = 1;
        switch (affix_kind) {
        case '\x01':
            item_synthesize_first_affix(actor_address, container_kind, item_definition, item_id);
        case '\0':
            crafting_result = 1;
            break;
        case '\x02':
            item_synthesize_second_affix(actor_address, container_kind, item_definition, item_id);
            crafting_result = 1;
            break;
        case '\x03':
            item_synthesize_third_affix(actor_address, container_kind, item_definition, item_id);
            crafting_result = 1;
            break;
        case '\x04':
            item_synthesize_fourth_affix(actor_address, container_kind, item_definition, item_id);
            crafting_result = 1;
            break;
        case '\x05':
            item_synthesize_fifth_affix(actor_address, container_kind, item_definition, item_id);
            crafting_result = 1;
        }
    }
    return crafting_result;
}

/**
 * 检查第一组特殊属性所需材料并提交合成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesize_first_affix(uint32_t actor_address, uint8_t container_kind,
                                            uint32_t item_definition, uint16_t item_id)
{
    uint32_t remainder;
    uint32_t item_value;
    uint32_t random_value;
    int remainder_next;

    remainder = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (remainder == 0xffff) {
        remainder = 0;
    } else {
        remainder = runtime_random();
        remainder = integer_absolute((int)remainder % 0x19);
        remainder = remainder & 0xffff;
    }
    item_value = crafting_materials_available(actor_address, 2, 2, 2, '\x01', '\0');
    if (item_value != 0) {
        random_value = runtime_random();
        remainder_next = integer_absolute((int)random_value % 100);
        item_synthesis_confirm('\x01', (uint32_t)(remainder_next < (int)(remainder + 0x46)),
                               actor_address, container_kind, item_definition, item_id, '\x02',
                               '\x02', '\x02', '\x01', '\0');
    } else {
        dialog_notice_show(0x83c6c27c, 0, 0);
    }
    return (uint32_t)(item_value != 0);
}

/**
 * 检查第二组特殊属性所需材料并提交合成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesize_second_affix(uint32_t actor_address, uint8_t container_kind,
                                             uint32_t item_definition, uint16_t item_id)
{
    uint32_t remainder;
    uint32_t item_value;
    uint32_t random_value;
    int remainder_next;

    remainder = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (remainder == 0xffff) {
        remainder = 0;
    } else {
        remainder = runtime_random();
        remainder = integer_absolute((int)remainder % 0x19);
        remainder = remainder & 0xffff;
    }
    item_value = crafting_materials_available(actor_address, 3, 3, 3, '\x02', '\x01');
    if (item_value != 0) {
        random_value = runtime_random();
        remainder_next = integer_absolute((int)random_value % 100);
        item_synthesis_confirm('\x02', (uint32_t)(remainder_next < (int)(remainder + 0x32)),
                               actor_address, container_kind, item_definition, item_id, '\x03',
                               '\x03', '\x03', '\x02', '\x01');
    } else {
        dialog_notice_show(0x83c6c298, 0, 0);
    }
    return (uint32_t)(item_value != 0);
}

/**
 * 检查第三组特殊属性所需材料并提交合成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesize_third_affix(uint32_t actor_address, uint8_t container_kind,
                                            uint32_t item_definition, uint16_t item_id)
{
    uint32_t remainder;
    uint32_t item_value;
    uint32_t random_value;
    int remainder_next;

    remainder = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (remainder == 0xffff) {
        remainder = 0;
    } else {
        remainder = runtime_random();
        remainder = integer_absolute((int)remainder % 0x19);
        remainder = remainder & 0xffff;
    }
    item_value = crafting_materials_available(actor_address, 4, 4, 4, '\0', '\0');
    if (item_value != 0) {
        random_value = runtime_random();
        remainder_next = integer_absolute((int)random_value % 100);
        item_synthesis_confirm('\x03', (uint32_t)(remainder_next < (int)(remainder + 0x32)),
                               actor_address, container_kind, item_definition, item_id, '\x04',
                               '\x04', '\x04', '\0', '\0');
    } else {
        dialog_notice_show(0x83c6c2b8, 0, 0);
    }
    return (uint32_t)(item_value != 0);
}

/**
 * 检查第四组特殊属性所需材料并提交合成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesize_fourth_affix(uint32_t actor_address, uint8_t container_kind,
                                             uint32_t item_definition, uint16_t item_id)
{
    uint32_t remainder;
    uint32_t item_value;
    uint32_t random_value;
    int remainder_next;

    remainder = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (remainder == 0xffff) {
        remainder = 0;
    } else {
        remainder = runtime_random();
        remainder = integer_absolute((int)remainder % 0x19);
        remainder = remainder & 0xffff;
    }
    item_value = crafting_materials_available(actor_address, 4, 4, 4, '\x04', '\0');
    if (item_value != 0) {
        random_value = runtime_random();
        remainder_next = integer_absolute((int)random_value % 100);
        item_synthesis_confirm('\x04', (uint32_t)(remainder_next < (int)(remainder + 0x1e)),
                               actor_address, container_kind, item_definition, item_id, '\x04',
                               '\x04', '\x04', '\x04', '\0');
    } else {
        dialog_notice_show(0x83c6c2cc, 0, 0);
    }
    return (uint32_t)(item_value != 0);
}

/**
 * 检查第五组特殊属性所需材料并提交合成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesize_fifth_affix(uint32_t actor_address, uint8_t container_kind,
                                            uint32_t item_definition, uint16_t item_id)
{
    uint32_t remainder;
    uint32_t item_value;
    uint32_t random_value;
    int remainder_next;

    remainder = inventory_find_matching_item(actor_address, container_kind, '\x05', '\x06', '\0');
    if (remainder == 0xffff) {
        remainder = 0;
    } else {
        remainder = runtime_random();
        remainder = integer_absolute((int)remainder % 0x19);
        remainder = remainder & 0xffff;
    }
    item_value = crafting_materials_available(actor_address, 4, 4, 4, '\0', '\x04');
    if (item_value != 0) {
        random_value = runtime_random();
        remainder_next = integer_absolute((int)random_value % 100);
        item_synthesis_confirm('\x05', (uint32_t)(remainder_next < (int)(remainder + 10)),
                               actor_address, container_kind, item_definition, item_id, '\x04',
                               '\x04', '\x04', '\0', '\x04');
    } else {
        dialog_notice_show(0x83c6c2e4, 0, 0);
    }
    return (uint32_t)(item_value != 0);
}

/**
 * 构建合成说明并确认材料和空槽条件。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t item_synthesis_confirm(uint8_t affix_kind, int record_kind, int actor_address,
                                       uint8_t container_kind, int item_definition,
                                       uint16_t item_id, uint8_t water_count, uint8_t wind_count,
                                       uint8_t fire_count, uint8_t earth_count,
                                       uint8_t auxiliary_count)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[112];
        struct __attribute__((packed)) {
            uint8_t padding_before_item_index[44];
            uint32_t item_index;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_auxiliary_count[32];
            uint32_t auxiliary_count;
        };
        struct __attribute__((packed)) {
            uint8_t record_buffer[24];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[24];
            uint8_t record_buffer_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_records[36];
            uint16_t *item_records;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_capacity[40];
            uint32_t capacity;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_pointer[48];
            int *saved_pointer;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), item_index) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), auxiliary_count) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_records) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), capacity) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_pointer) == 48, "local record offset");
    uint32_t item_index;
    uint8_t *message;
    uint8_t *message_next;

    locals.item_index = (uint32_t)item_id;
    locals.auxiliary_count = (uint32_t)auxiliary_count;
    if (*(int *)(actor_address + 4) <
        (int)((uint32_t)*(uint16_t *)(item_definition + 0x1c) * 0x32)) {
        bytes_fill(locals.record_buffer, '\0', 0x14);
        bytes_fill(locals.record_buffer_next, '\0', 6);
        string_copy((char *)locals.record_buffer, &k_items_crafting_data_25);
        (*h1_gui->integer_format)((uint32_t)*(uint16_t *)(item_definition + 0x1c) * 0x32,
                                  (uint32_t)locals.record_buffer_next, 10);
        string_append((char *)locals.record_buffer, (char *)locals.record_buffer_next);
        message_next = locals.record_buffer;
    continue_crafting:
        dialog_notice_show((uint32_t)message_next, 100, 0);
        item_index = 0;
    } else {
        if (record_kind == 1) {
            if ((item_id & 0xc000) == 0) {
                locals.item_records = inventory_container_records(actor_address, container_kind);
                locals.capacity =
                    inventory_container_capacity(actor_address, (uint32_t)container_kind);
                item_index = inventory_find_empty_record((int)locals.item_records, locals.capacity);
                message_next = &k_items_crafting_data_21;
                if (item_index != 0xffff) {
                    item_index = item_id_find_free(-0x7c33f040, 100);
                    if (item_index != 0) {
                        locals.saved_pointer = &g_item_extra_records + item_index;
                        message_next = (uint8_t *)item_extra_record_allocate();
                        *locals.saved_pointer = (int)message_next;
                        if (message_next == (uint8_t *)0x0) {
                            return 0;
                        }
                        bytes_copy_forward(message_next, (uint8_t *)item_definition, 0x14);
                        bytes_copy_forward((uint8_t *)(*locals.saved_pointer + 0x14),
                                           (uint8_t *)(item_definition + 0x14), 0x2c);
                        item_roll_synthesis_result(actor_address, -0x7c33a6e0, item_index,
                                                   affix_kind);
                        item_id_mark_used(-0x7c33f040, item_index);
                        inventory_add_item_to_records((int)locals.item_records,
                                                      (uint16_t)locals.capacity,
                                                      item_index & 0xffff | 0x8000);
                        item_id = (uint16_t)locals.item_index;
                        goto continue_crafting_next;
                    }
                    message_next = &k_items_crafting_data_22;
                }
                goto continue_crafting;
            }
            item_roll_synthesis_result(actor_address, -0x7c33a6e0, locals.item_index & 0x3fff,
                                       affix_kind);
        } else {
        continue_crafting_next:
            inventory_remove_item_by_id(actor_address, item_id, (uint32_t)container_kind, 1);
        }
        crafting_consume_materials(actor_address, water_count, wind_count, fire_count, earth_count,
                                   (char)locals.auxiliary_count);
        *(uint32_t *)(actor_address + 4) =
            *(int *)(actor_address + 4) + (uint32_t)*(uint16_t *)(item_definition + 0x1c) * -0x32;
        message = &k_items_crafting_data_26;
        if (record_kind != 1) {
            message = &k_items_crafting_data_27;
        }
        dialog_notice_show((uint32_t)message, 100, 0);
        item_index = 1;
    }
    return item_index;
}

/**
 * 按合成类别生成附加属性并写回记录。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t item_roll_synthesis_result(int actor_address, int extra_records,
                                           uint32_t item_index, uint8_t affix_kind)
{
    uint32_t *crafting_term;
    uint8_t *crafting_term_next;
    int item_address;
    uint32_t masked_value;
    int actor_address_next;

    masked_value = item_index & 0xffff;
    actor_address_next = masked_value << 2;
    switch (affix_kind) {
    case '\0':
        actor_address_next = masked_value << 2;
        break;
    case '\x01':
        actor_address_next = masked_value * 4;
        item_roll_primary_affixes(*(int *)(actor_address_next + extra_records));
        break;
    case '\x02':
        item_roll_secondary_affixes(*(int *)(masked_value * 4 + extra_records));
        crafting_term = (uint32_t *)(masked_value * 4 + extra_records);
        goto continue_crafting_next;
    case '\x03':
        actor_address_next = *(int *)(masked_value * 4 + extra_records);
        item_address = 3;
        goto continue_crafting;
    case '\x04':
        actor_address_next = *(int *)(masked_value * 4 + extra_records);
        item_address = 4;
        goto continue_crafting;
    case '\x05':
        actor_address_next = *(int *)(masked_value * 4 + extra_records);
        item_address = 5;
    continue_crafting:
        item_roll_special_affixes(actor_address_next, item_address);
        crafting_term = (uint32_t *)(masked_value * 4 + extra_records);
        goto continue_crafting_next;
    }
    crafting_term = (uint32_t *)(actor_address_next + extra_records);
continue_crafting_next:
    crafting_term_next = (uint8_t *)*crafting_term;
    if (crafting_term_next[0x40] == '\0') {
        crafting_term_next =
            bytes_copy_forward(crafting_term_next + 0x40, (uint8_t *)(actor_address + 0x28), 0xc);
    }
    return (uint32_t)crafting_term_next;
}

/**
 * 随机生成第一组物品附加属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_roll_primary_affixes(int item_address)
{
    uint32_t random_value;
    int remainder;

    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 3);
    *(short *)(item_address + 0x2a) = (short)remainder + 1;
    random_value = runtime_random();
    if ((uint16_t)(&g_items_crafting_state_4)[(uint32_t)*(uint8_t *)(item_address + 1) * 5] + 1 ==
        0) {
        trap(7);
    }
    remainder = integer_absolute(
        (int)random_value %
        (int)((uint16_t)(&g_items_crafting_state_4)[(uint32_t)*(uint8_t *)(item_address + 1) * 5] +
              1));
    *(short *)(item_address + 0x2c) = (short)remainder + 1;
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_5 +
                          (uint32_t)*(uint8_t *)(item_address + 1) * 10) +
                1 ==
            0) {
            trap(7);
        }
        remainder = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_5 +
                                                    (uint32_t)*(uint8_t *)(item_address + 1) * 10) +
                                      1));
        *(short *)(item_address + 0x2e) = (short)remainder + 1;
    }
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_6 +
                          (uint32_t)*(uint8_t *)(item_address + 1) * 10) +
                1 ==
            0) {
            trap(7);
        }
        remainder = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_6 +
                                                    (uint32_t)*(uint8_t *)(item_address + 1) * 10) +
                                      1));
        *(short *)(item_address + 0x30) = (short)remainder + 1;
    }
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < 0x32) {
        random_value = runtime_random();
        remainder = *(uint16_t *)((int)&g_core_lifecycle_state_5 +
                                  (uint32_t)*(uint8_t *)(item_address + 1) * 10) +
                    1;
        if (remainder == 0) {
            trap(7);
        }
        remainder = integer_absolute((int)random_value % remainder);
        *(short *)(item_address + 0x32) = (short)remainder + 1;
    }
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    random_value = 0;
    if (remainder < 0x32) {
        random_value = runtime_random();
        remainder = *(uint16_t *)((int)&g_core_lifecycle_state_5 +
                                  (uint32_t)*(uint8_t *)(item_address + 1) * 10 + 2) +
                    1;
        if (remainder == 0) {
            trap(7);
        }
        remainder = integer_absolute((int)random_value % remainder);
        random_value = remainder + 1;
        *(short *)(item_address + 0x34) = (short)random_value;
    }
    return random_value;
}

/**
 * 随机生成第二组物品附加属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_roll_secondary_affixes(int item_address)
{
    uint32_t random_value;
    int remainder;

    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 3);
    *(short *)(item_address + 0x36) = (short)remainder + 1;
    random_value = runtime_random();
    if (*(uint16_t *)(&g_items_crafting_state_7 + (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
            1 ==
        0) {
        trap(7);
    }
    remainder = integer_absolute((int)random_value %
                                 (int)(*(uint16_t *)(&g_items_crafting_state_7 +
                                                     (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                                       1));
    *(short *)(item_address + 0x38) = (short)remainder + 1;
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_8 +
                          (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                1 ==
            0) {
            trap(7);
        }
        remainder = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_8 +
                                                    (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                                      1));
        *(short *)(item_address + 0x3a) = (short)remainder + 1;
    }
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_9 +
                          (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                1 ==
            0) {
            trap(7);
        }
        remainder = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_9 +
                                                    (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                                      1));
        *(short *)(item_address + 0x3c) = (short)remainder + 1;
    }
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    random_value = 0;
    if (remainder < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_10 +
                          (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                1 ==
            0) {
            trap(7);
        }
        remainder = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_10 +
                                                    (uint32_t)*(uint8_t *)(item_address + 1) * 8) +
                                      1));
        random_value = remainder + 1;
        *(short *)(item_address + 0x3e) = (short)random_value;
    }
    return random_value;
}

/**
 * 随机生成特殊属性和其对应数值。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_roll_special_affixes(int actor_address, int item_address)
{
    uint32_t random_value;
    int remainder;
    int remainder_next;
    uint32_t masked_value;

    random_value = runtime_random();
    masked_value = item_address - 3U & 0xff;
    remainder = integer_absolute((int)random_value % 6);
    *(short *)(actor_address + 0x20) = (short)remainder + 1;
    random_value = runtime_random();
    remainder = masked_value * 0x1a;
    if ((uint16_t)(&g_core_lifecycle_state_saved)[masked_value * 0xd] + 1 == 0) {
        trap(7);
    }
    remainder_next =
        integer_absolute((int)random_value %
                         (int)((uint16_t)(&g_core_lifecycle_state_saved)[masked_value * 0xd] + 1));
    actor_record(actor_address)->spirit_points = (short)remainder_next + 1;
    random_value = runtime_random();
    if (*(uint16_t *)(&g_items_crafting_state + remainder) + 1 == 0) {
        trap(7);
    }
    remainder_next = integer_absolute(
        (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state + remainder) + 1));
    actor_record(actor_address)->skill_points = (short)remainder_next + 1;
    random_value = runtime_random();
    if (*(uint16_t *)(&g_items_crafting_state_next + remainder) + 1 == 0) {
        trap(7);
    }
    remainder_next = integer_absolute(
        (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_next + remainder) + 1));
    *(short *)(actor_address + 0x26) = (short)remainder_next + 1;
    random_value = runtime_random();
    if (*(uint16_t *)(&g_items_crafting_state_previous + remainder) + 1 == 0) {
        trap(7);
    }
    remainder_next = integer_absolute(
        (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_previous + remainder) + 1));
    *(short *)(actor_address + 0x28) = (short)remainder_next + 1;
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 3);
    *(short *)(actor_address + 0x2a) = (short)remainder_next + 1;
    random_value = runtime_random();
    if (*(uint16_t *)(&g_items_crafting_state_candidate + remainder) + 1 == 0) {
        trap(7);
    }
    remainder_next =
        integer_absolute((int)random_value %
                         (int)(*(uint16_t *)(&g_items_crafting_state_candidate + remainder) + 1));
    *(short *)(actor_address + 0x2c) = (short)remainder_next + 1;
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_limit + remainder) + 1 == 0) {
            trap(7);
        }
        remainder_next =
            integer_absolute((int)random_value %
                             (int)(*(uint16_t *)(&g_items_crafting_state_limit + remainder) + 1));
        *(short *)(actor_address + 0x2e) = (short)remainder_next + 1;
    }
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_part + remainder) + 1 == 0) {
            trap(7);
        }
        remainder_next = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_part + remainder) + 1));
        *(short *)(actor_address + 0x30) = (short)remainder_next + 1;
    }
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_saved + remainder) + 1 == 0) {
            trap(7);
        }
        remainder_next =
            integer_absolute((int)random_value %
                             (int)(*(uint16_t *)(&g_items_crafting_state_saved + remainder) + 1));
        *(short *)(actor_address + 0x32) = (short)remainder_next + 1;
    }
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_scaled + remainder) + 1 == 0) {
            trap(7);
        }
        remainder_next =
            integer_absolute((int)random_value %
                             (int)(*(uint16_t *)(&g_items_crafting_state_scaled + remainder) + 1));
        *(short *)(actor_address + 0x34) = (short)remainder_next + 1;
    }
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 3);
    *(short *)(actor_address + 0x36) = (short)remainder_next + 1;
    random_value = runtime_random();
    if (*(uint16_t *)(&g_items_crafting_state_converted + remainder) + 1 == 0) {
        trap(7);
    }
    remainder_next =
        integer_absolute((int)random_value %
                         (int)(*(uint16_t *)(&g_items_crafting_state_converted + remainder) + 1));
    actor_record(actor_address)->level = (short)remainder_next + 1;
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_remaining + remainder) + 1 == 0) {
            trap(7);
        }
        remainder_next = integer_absolute(
            (int)random_value %
            (int)(*(uint16_t *)(&g_items_crafting_state_remaining + remainder) + 1));
        *(short *)(actor_address + 0x3a) = (short)remainder_next + 1;
    }
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_2 + remainder) + 1 == 0) {
            trap(7);
        }
        remainder_next = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_2 + remainder) + 1));
        actor_record(actor_address)->experience = (short)remainder_next + 1;
    }
    random_value = runtime_random();
    remainder_next = integer_absolute((int)random_value % 100);
    random_value = 0;
    if (remainder_next < 0x32) {
        random_value = runtime_random();
        if (*(uint16_t *)(&g_items_crafting_state_3 + remainder) + 1 == 0) {
            trap(7);
        }
        remainder = integer_absolute(
            (int)random_value % (int)(*(uint16_t *)(&g_items_crafting_state_3 + remainder) + 1));
        random_value = remainder + 1;
        *(short *)(actor_address + 0x3e) = (short)random_value;
    }
    return random_value;
}

/**
 * 检查物品是否具有合成所需的普通属性。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t item_can_synthesize_affix(short *item_address, uint8_t affix_kind)
{
    short item_position;
    uint8_t *message;

    switch (affix_kind) {
    default:
        return 1;
    case '\x01':
        if ((char)*item_address == '\x01') {
            return 1;
        }
        break;
    case '\x02':
        if ((char)*item_address == '\x01') {
            item_position = item_address[0x15];
            message = (uint8_t *)0x83c6c340;
        continue_crafting:
            if (item_position != 0) {
                return 1;
            }
            goto continue_crafting_next;
        }
        break;
    case '\x03':
        if (((char)*item_address == '\x01') &&
            ((uint8_t)(*(char *)((int)item_address + 1) - 1U) < 4)) {
            item_position = item_address[0x15];
            message = &k_items_crafting_data_29;
            goto continue_crafting;
        }
        break;
    case '\x04':
        if ((*item_address == 0x601) && (item_address[0xf] != 0)) {
            return 1;
        }
        message = &k_items_crafting_data_30;
        goto continue_crafting_next;
    case '\x05':
        if ((*item_address == 0x601) && (1 < (uint16_t)item_address[0xf])) {
            return 1;
        }
        message = &k_items_crafting_data_31;
        goto continue_crafting_next;
    }
    message = &k_items_crafting_data_28;
continue_crafting_next:
    dialog_notice_show((uint32_t)message, 100, 0);
    return 0;
}

/**
 * 在当前界面容器中查找可放置物品的位置。
 * @param actor_address 角色记录的 32 位原生地址。
 */
int inventory_find_ui_slot(int actor_address, uint8_t container_kind, int default_slot)
{
    uint32_t crafting_result;
    uint16_t *item_records;

    switch (container_kind) {
    default:
        return default_slot;
    case '\x01':
        crafting_result = inventory_find_empty_record(actor_address + 0xb8, 0x33);
        if (crafting_result == 0xffff) {
            return 0x33;
        }
        return crafting_result;
    case '\x02':
        crafting_result = inventory_find_empty_record(actor_address + 0x184, 0x20);
        if (crafting_result != 0xffff) {
            return crafting_result;
        }
        return 0x20;
    case '\v':
        item_records = &g_shared_item_containers;
        break;
    case '\f':
        item_records = (uint16_t *)&g_items_inventory_state;
        break;
    case '\r':
        item_records = (uint16_t *)&g_items_inventory_state_next;
        break;
    case '\x0e':
        item_records = (uint16_t *)&g_items_inventory_state_previous;
        break;
    case '\x0f':
        crafting_result = inventory_find_empty_record(-0x7c33aa18, 0x1e);
        if (crafting_result != 0xffff) {
            return crafting_result;
        }
        return 0x1e;
    }
    crafting_result = inventory_find_empty_record((int)item_records, 0x1e);
    if (crafting_result == 0xffff) {
        crafting_result = 0x1e;
    }
    return crafting_result;
}
