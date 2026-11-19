/** @file trade.c
 * network/trade：按职责组织的原生 C 实现。
 */
#include "game/network/trade.h"
#include "compat/data_layout.h"
#include "game/core/events.h"
#include "game/items/equipment.h"
#include "game/items/generation.h"
#include "game/items/inventory.h"
#include "game/resources/images.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/ui/hud.h"
#include "game/ui/inventory.h"

static int trade_offer_send_dialog(uint32_t reserved, uint32_t item_id, uint32_t offer_price,
                                   int *trade_record);
static uint32_t trade_offer_review_dialog(uint32_t item_id, uint32_t quantity, uint32_t price,
                                          uint32_t canvas, uint16_t offer_id, int trade_record,
                                          uint32_t button_state, uint32_t dialog_mode);
static uint32_t trade_receive(uint16_t item_id, uint32_t quantity, uint32_t trade_flags);
static uint32_t trade_receive_dialog(short *item_id_out, uint16_t *quantity_out,
                                     uint32_t trade_flags, uint16_t *price_out, int trade_record,
                                     uint16_t offer_id, uint32_t *response_out);

/**
 * 显示卖方等待界面并提交无线交易报价。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param item_id 原物品或动态物品编号。
 * 修改状态：g_network_trade_state。
 */
static int trade_offer_send_dialog(uint32_t reserved, uint32_t item_id, uint32_t offer_price,
                                   int *trade_record)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[104];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[36];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[44];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_offer_id[34];
            uint16_t offer_id;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[4];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_channel[32];
            uint16_t channel;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_channel_next[40];
            uint32_t channel_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_dialog_mode[16];
            uint8_t dialog_mode[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), offer_id) == 34, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), channel) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), channel_next) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), dialog_mode) == 16, "local record offset");
    bool condition_met;
    bool condition_met_next;
    bool condition_met_previous;
    uint8_t trade_flag;
    short *allocation;
    short *byte_count;
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t resource_id;
    int byte_count_next;
    uint32_t trade_term;
    uint8_t *message;
    int byte_count_previous;
    uint8_t trade_index;
    uint32_t resource_id_next;

    locals.saved_value = offer_price & 0xffff;
    allocation = (short *)(*h1_gui->heap_allocate)(100);
    if (allocation != (short *)0x0) {
        byte_count = (short *)(*h1_gui->heap_allocate)(100);
        if (byte_count != (short *)0x0) {
            canvas = (*h1_gui->canvas_create)();
            if (canvas != 0) {
                (*h1_gui->text_foreground_set)(0x16d0fe, canvas);
                (*h1_gui->text_background_set)(0, canvas);
                (*h1_gui->font_select)(0, canvas);
                canvas_next = (*h1_gui->canvas_create)();
                if (canvas_next == 0) {
                    (*h1_gui->heap_release)((uint32_t)allocation);
                    (*h1_gui->heap_release)((uint32_t)byte_count);
                    (*h1_gui->canvas_release)(canvas);
                    return 3;
                }
                locals.saved_value_next = 3;
                (*h1_gui->text_foreground_set)(0x16d0fe, canvas_next);
                condition_met_next = true;
                condition_met_previous = true;
                (*h1_gui->text_background_set)(0, canvas_next);
                trade_index = 0;
                (*h1_gui->font_select)(0, canvas_next);
                (*h1_gui->canvas_copy)(canvas, 0);
                locals.offer_id = 0;
                (*h1_gui->wireless_initialize)(100);
                (*h1_gui->wireless_rx_configure)(0xc);
                (*h1_gui->wireless_tx_configure)(0xc);
                resource_id = (*h1_gui->wireless_ready)();
                g_network_trade_state = (uint16_t)resource_id;
                bytes_copy_forward(&g_network_trade_state_next, &g_actors_record_field_28, 0xc);
                (*h1_gui->canvas_copy)(canvas, 0);
                (*h1_gui->canvas_copy)(canvas_next, canvas);
                script_run_resource(99, '\x01', 0x14);
                resource_id_next = (uint32_t)g_selected_resource;
                image_draw_blended(resource_id_next, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0,
                                   0x28);
                script_run_resource(99, '\x01', 0x2a);
                resource_id = (uint32_t)g_selected_resource;
                image_draw(resource_id, k_network_trade_data, k_network_trade_data_next,
                           k_network_trade_data_previous, k_network_trade_data_candidate, 0, 0,
                           canvas_next, 0);
                (*h1_gui->text_draw_mode)((int)((k_network_trade_data + 0x1e) * 0x10000) >> 0x10,
                                          (int)((k_network_trade_data_next + 10) * 0x10000) >> 0x10,
                                          0x83c6b860, canvas_next, 1);
                (*h1_gui->canvas_copy)(0, canvas_next);
                byte_count_next = string_length(k_text_iamonline);
                bytes_copy_forward((uint8_t *)byte_count, (uint8_t *)k_text_iamonline,
                                   byte_count_next);
                byte_count_next = string_length(k_text_iamonline);
                bytes_copy_forward((uint8_t *)((int)byte_count + byte_count_next),
                                   &g_network_trade_state_next, 0xc);
                do {
                    (*h1_gui->event_poll)((uint32_t)&locals.event);
                    if (locals.event == 0x10) {
                        if (locals.saved_value_previous == 1) {
                            condition_met_next = false;
                            condition_met_previous = false;
                            locals.saved_value_next = 1;
                        }
                    continue_trade:
                        event_handle_common_shortcuts(&locals.event);
                    } else {
                        if (locals.event != 0x144) {
                            if (locals.event == 0x1a0) {
                                bytes_fill((uint8_t *)allocation, '\0', 100);
                                (*h1_gui->wireless_send)((uint32_t)&locals.channel,
                                                         (uint32_t)allocation, 100);
                                if (*allocation == -1) {
                                    *byte_count = -2;
                                    locals.channel_next = (uint32_t)locals.channel;
                                    (*h1_gui->wireless_receive)((uint32_t)locals.channel, 0xc,
                                                                (uint32_t)byte_count, 100);
                                    condition_met_next = false;
                                }
                            }
                            goto continue_trade;
                        }
                        condition_met = 0x20 < trade_index;
                        trade_index = trade_index + 1;
                        if (condition_met) {
                            trade_index = 0;
                            (*h1_gui->wireless_receive)(0xffff, 0xc, (uint32_t)byte_count, 100);
                            goto continue_trade;
                        }
                    }
                } while (condition_met_next);
                trade_index = 0;
                condition_met_next = false;
                if (condition_met_previous) {
                    do {
                        (*h1_gui->event_poll)((uint32_t)&locals.event);
                        trade_flag = trade_index;
                        if (locals.event == 0x1a0) {
                            bytes_fill((uint8_t *)allocation, '\0', 100);
                            (*h1_gui->wireless_send)((uint32_t)&locals.channel,
                                                     (uint32_t)allocation, 100);
                            if (locals.channel == locals.channel_next) {
                                byte_count_next = string_compare((uint8_t *)allocation,
                                                                 (uint8_t *)k_text_gtsellercancle);
                                if (byte_count_next == 0) {
                                    dialog_notice_show(0x83c6b930, 100, 0);
                                    condition_met_previous = false;
                                    locals.saved_value_next = 2;
                                }
                                bytes_fill((uint8_t *)byte_count, '\0', 100);
                                byte_count_next = string_length(k_text_goodstradrequmsg);
                                bytes_copy_forward((uint8_t *)byte_count, (uint8_t *)allocation,
                                                   byte_count_next);
                                byte_count_next = string_compare(
                                    (uint8_t *)byte_count, (uint8_t *)k_text_goodstradrequmsg);
                                if (byte_count_next == 0) {
                                    bytes_fill(locals.dialog_mode, '\0', 0xd);
                                    byte_count_next = string_length(k_text_goodstradrequmsg);
                                    bytes_copy_forward(
                                        locals.dialog_mode,
                                        (uint8_t *)((int)allocation + byte_count_next), 0xc);
                                    byte_count_next = string_length(k_text_goodstradrequmsg);
                                    bytes_copy_forward(
                                        (uint8_t *)&locals.offer_id,
                                        (uint8_t *)((int)allocation + byte_count_next + 0xc), 2);
                                    byte_count_next = string_length(k_text_goodstradrequmsg);
                                    bytes_copy_forward(
                                        (uint8_t *)trade_record,
                                        (uint8_t *)((int)allocation + byte_count_next + 0xe), 4);
                                    bytes_fill((uint8_t *)byte_count, '\0', 100);
                                    string_copy((char *)byte_count, k_text_goodstradrequmsgget);
                                    (*h1_gui->wireless_receive)(locals.channel_next, 0xc,
                                                                (uint32_t)byte_count, 100);
                                }
                                bytes_fill((uint8_t *)byte_count, '\0', 100);
                                byte_count_next = string_length(k_text_gtrmd);
                                bytes_copy_forward((uint8_t *)byte_count, (uint8_t *)allocation,
                                                   byte_count_next);
                                byte_count_next =
                                    string_compare((uint8_t *)byte_count, (uint8_t *)k_text_gtrmd);
                                if (byte_count_next == 0) {
                                    if (locals.offer_id < 15000) {
                                        byte_count_next = string_length(k_text_gtrmd);
                                        byte_count_previous = 0x58;
                                    } else {
                                        locals.offer_id =
                                            (uint16_t)locals.saved_value | locals.offer_id & 0xc000;
                                        byte_count_next = string_length(k_text_gtrmd);
                                        byte_count_previous = 0x4c;
                                    }
                                    bytes_copy_forward(
                                        (uint8_t *)item_id,
                                        (uint8_t *)((int)allocation + byte_count_next),
                                        byte_count_previous);
                                    trade_term = trade_offer_review_dialog(
                                        canvas, canvas_next, locals.channel_next,
                                        (uint32_t)allocation, locals.offer_id, item_id,
                                        *trade_record, (uint32_t)locals.dialog_mode);
                                    if (trade_term == 0) {
                                        bytes_fill((uint8_t *)byte_count, '\0', 100);
                                        string_copy((char *)byte_count,
                                                    k_text_goodstradrequafrmmsgno);
                                        (*h1_gui->wireless_receive)(locals.channel_next, 0xc,
                                                                    (uint32_t)byte_count, 100);
                                        condition_met_previous = false;
                                        locals.saved_value_next = 1;
                                    } else if (g_actors_money < *trade_record) {
                                        bytes_fill((uint8_t *)byte_count, '\0', 100);
                                        string_copy((char *)byte_count, &k_network_trade_data_69);
                                        (*h1_gui->wireless_receive)(locals.channel_next, 0xc,
                                                                    (uint32_t)byte_count, 100);
                                        condition_met_previous = false;
                                        dialog_notice_show(0x83c6b8ec, 100, 0);
                                    } else {
                                        bytes_fill((uint8_t *)byte_count, '\0', 100);
                                        string_copy((char *)byte_count,
                                                    k_text_goodstradrequafrmmsgok);
                                        (*h1_gui->wireless_receive)(locals.channel_next, 0xc,
                                                                    (uint32_t)byte_count, 100);
                                        condition_met_next = true;
                                    }
                                }
                                byte_count_next =
                                    string_compare((uint8_t *)allocation, (uint8_t *)k_text_gtend);
                                if (byte_count_next == 0) {
                                    message = &k_network_trade_data_68;
                                    locals.saved_value_next = 0;
                                    goto continue_trade_next;
                                }
                                goto continue_trade_previous;
                            }
                        } else {
                            if (locals.event == 0x10) {
                                if (locals.saved_value_previous == 1) {
                                    condition_met_previous = false;
                                    locals.saved_value_next = 1;
                                }
                            } else if (((locals.event == 0x144) && (condition_met_next)) &&
                                       (trade_flag = trade_index + 1, 99 < trade_index)) {
                                message = &k_network_trade_data_67;
                                locals.saved_value_next = 2;
                            continue_trade_next:
                                condition_met_previous = false;
                                dialog_notice_show((uint32_t)message, 100, 0);
                                trade_flag = trade_index;
                            }
                        continue_trade_previous:
                            event_handle_common_shortcuts(&locals.event);
                            trade_index = trade_flag;
                        }
                    } while (condition_met_previous);
                }
                (*h1_gui->canvas_release)(canvas);
                (*h1_gui->canvas_release)(canvas_next);
                (*h1_gui->heap_release)((uint32_t)allocation);
                (*h1_gui->heap_release)((uint32_t)byte_count);
                if ((&g_image_is_decoded)[resource_id] != '\0') {
                    (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                    (&g_image_is_decoded)[resource_id] = '\0';
                }
                if ((&g_image_is_decoded)[resource_id_next] != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + resource_id_next * 0xc));
                    (&g_image_is_decoded)[resource_id_next] = '\0';
                }
                return locals.saved_value_next * 0x10000 + (uint32_t)locals.offer_id;
            }
            (*h1_gui->heap_release)((uint32_t)allocation);
            allocation = byte_count;
        }
        (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return 3;
}

/**
 * 显示买方可见的物品、品质、价格和金钱。
 * @param item_id 原物品或动态物品编号。
 * @param canvas 目标画布编号。
 */
static uint32_t trade_offer_review_dialog(uint32_t item_id, uint32_t quantity, uint32_t price,
                                          uint32_t canvas, uint16_t offer_id, int trade_record,
                                          uint32_t button_state, uint32_t dialog_mode)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[128];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[36];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id[40];
            uint32_t item_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[60];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[64];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[68];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[48];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[56];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[44];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[52];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[8];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[4];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[16];
            uint8_t record_buffer[16];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[32];
            uint16_t record_buffer_next[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 68, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 44,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 32, "local record offset");
    int height;
    uint32_t page;
    H1GuiApi_event_post_Fn *trade_value;
    short destination_x;
    int destination_y;
    char *text;
    uint32_t resource_id;

    locals.saved_value = price & 0xffff;
    locals.item_id = (uint32_t)offer_id;
    script_run_resource(99, '\x01', 0x14);
    resource_id = (uint32_t)g_selected_resource;
    script_run_resource(99, '\x01', 0x3e);
    locals.resource_id = (uint32_t)g_selected_resource;
    script_run_resource(99, '\x01', 0x3f);
    locals.resource_id_next = (uint32_t)g_selected_resource;
    script_run_resource(99, '\x01', 0xe);
    locals.resource_id_previous = (uint32_t)g_selected_resource;
    locals.saved_value_next = 0;
    locals.saved_value_previous = 0;
    locals.saved_value_candidate = 1;
    locals.saved_value_limit = 1;
    text = (char *)(trade_record + 4);
    do {
        (*h1_gui->event_poll)((uint32_t)&locals.event);
        if (locals.event == 2) {
            height = (int)(short)locals.saved_value_part;
            locals.saved_value_previous = 0;
            locals.saved_value_limit = 1;
            destination_y = (int)locals.saved_value_part >> 0x10;
            if (((((int)(short)k_ui_dialogs_data_16 + (int)k_network_trade_data_60 < height) &&
                  (height < (int)(short)k_ui_dialogs_data_16 + (int)k_network_trade_data_60 +
                                (int)k_network_trade_data_62)) &&
                 ((int)(short)k_ui_dialogs_data_17 + (int)k_network_trade_data_61 <
                  destination_y)) &&
                (destination_y < (int)(short)k_ui_dialogs_data_17 + (int)k_network_trade_data_61 +
                                     (int)k_network_trade_data_63)) {
                page = 0x1c;
                trade_value = h1_gui->event_post;
                locals.saved_value_saved = 0x1c;
            } else {
                if (((height <= (int)(short)k_ui_dialogs_data_16 + (int)k_network_trade_data_56) ||
                     ((int)(short)k_ui_dialogs_data_16 + (int)k_network_trade_data_56 +
                          (int)k_network_trade_data_58 <=
                      height)) ||
                    ((destination_y <=
                          (int)(short)k_ui_dialogs_data_17 + (int)k_network_trade_data_57 ||
                      ((int)(short)k_ui_dialogs_data_17 + (int)k_network_trade_data_57 +
                           (int)k_network_trade_data_59 <=
                       destination_y))))
                    goto continue_trade;
                trade_value = h1_gui->event_post;
                locals.saved_value_saved = 1;
                page = 1;
            }
            locals.event = 0x10;
            (*trade_value)(0x10, page, locals.saved_value_part);
        continue_trade:
            event_handle_common_shortcuts(&locals.event);
            if (locals.saved_value_limit != 0) {
                locals.saved_value_limit = 0;
                (*h1_gui->canvas_copy)(quantity, item_id);
                image_draw_blended(resource_id, 0, 0, 0x1e0, 0x110, 0, 0, quantity, 0, 0x28);
                image_draw(locals.resource_id, k_ui_dialogs_data_16, k_ui_dialogs_data_17,
                           k_ui_dialogs_data_18, k_ui_dialogs_data_19, 0, 0, quantity, 0);
                image_draw(locals.resource_id_next, k_ui_dialogs_data_16 + k_network_trade_data_60,
                           k_ui_dialogs_data_17 + k_network_trade_data_61, k_network_trade_data_62,
                           k_network_trade_data_63, k_network_trade_data_converted,
                           k_network_trade_data_remaining, quantity, 1);
                image_draw(locals.resource_id_next, k_ui_dialogs_data_16 + k_network_trade_data_56,
                           k_ui_dialogs_data_17 + k_network_trade_data_57, k_network_trade_data_58,
                           k_network_trade_data_59, k_network_trade_data_limit,
                           k_network_trade_data_part, quantity, 1);
                image_draw(resource_id, k_ui_dialogs_data_16 + k_network_trade_data_43,
                           k_ui_dialogs_data_17 + k_network_trade_data_44, 0x20, 0x20, 0, 0,
                           quantity, 0);
                image_draw((uint32_t)*(uint16_t *)(trade_record + 0x12),
                           k_ui_dialogs_data_16 + k_network_trade_data_43,
                           k_ui_dialogs_data_17 + k_network_trade_data_44, 0x20, 0x20, 0, 0,
                           quantity, 1);
                destination_y = (int)k_network_trade_data_55;
                height = string_length((char *)dialog_mode);
                height = (int)(((uint32_t)k_network_trade_data_53 +
                                ((destination_y + height * -6) - 0x24U >> 1)) *
                               0x10000) >>
                         0x10;
                (*h1_gui->text_foreground_set)(0, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 1) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_54 + 1) *
                          0x10000) >>
                        0x10,
                    0x83c6b940, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x25) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_54 + 1) *
                          0x10000) >>
                        0x10,
                    dialog_mode, quantity, 1);
                (*h1_gui->text_foreground_set)(0x16d0fe, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_54) *
                          0x10000) >>
                        0x10,
                    0x83c6b940, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x24) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_54) *
                          0x10000) >>
                        0x10,
                    dialog_mode, quantity, 1);
                destination_y = (int)k_network_trade_data_49;
                height = string_length(text);
                height = (int)(((uint32_t)k_network_trade_data_47 +
                                ((destination_y + height * -6) - 0x24U >> 1)) *
                               0x10000) >>
                         0x10;
                (*h1_gui->text_foreground_set)(0, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 1) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_48 + 1) *
                          0x10000) >>
                        0x10,
                    0x83c6b948, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x25) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_48 + 1) *
                          0x10000) >>
                        0x10,
                    (uint32_t)text, quantity, 1);
                (*h1_gui->text_foreground_set)(0x16d0fe, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_48) *
                          0x10000) >>
                        0x10,
                    0x83c6b948, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x24) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_48) *
                          0x10000) >>
                        0x10,
                    (uint32_t)text, quantity, 1);
                bytes_fill(locals.record_buffer, '\0', 10);
                (*h1_gui->integer_format)(button_state, (uint32_t)locals.record_buffer, 10);
                destination_y = (int)k_network_trade_data_52;
                height = string_length((char *)locals.record_buffer);
                height = (int)(((uint32_t)k_network_trade_data_50 +
                                ((destination_y + height * -6) - 0x24U >> 1)) *
                               0x10000) >>
                         0x10;
                (*h1_gui->text_foreground_set)(0, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 1) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_51 + 1) *
                          0x10000) >>
                        0x10,
                    0x83c6b950, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x25) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_51 + 1) *
                          0x10000) >>
                        0x10,
                    (uint32_t)locals.record_buffer, quantity, 1);
                (*h1_gui->text_foreground_set)(0x16d0fe, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_51) *
                          0x10000) >>
                        0x10,
                    0x83c6b950, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x24) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_51) *
                          0x10000) >>
                        0x10,
                    (uint32_t)locals.record_buffer, quantity, 1);
                bytes_fill(locals.record_buffer, '\0', 10);
                (*h1_gui->integer_format)(g_actors_money, (uint32_t)locals.record_buffer, 10);
                destination_y = (int)k_network_trade_data_66;
                height = string_length((char *)locals.record_buffer);
                height = (int)(((uint32_t)k_network_trade_data_64 +
                                ((destination_y + height * -6) - 0x3cU >> 1)) *
                               0x10000) >>
                         0x10;
                (*h1_gui->text_foreground_set)(0, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 1) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_65 + 1) *
                          0x10000) >>
                        0x10,
                    0x83c6b958, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x3d) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_65 + 1) *
                          0x10000) >>
                        0x10,
                    (uint32_t)locals.record_buffer, quantity, 1);
                (*h1_gui->text_foreground_set)(0x16d0fe, quantity);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_65) *
                          0x10000) >>
                        0x10,
                    0x83c6b958, quantity, 1);
                (*h1_gui->text_draw_mode)(
                    (int)((height + (uint32_t)k_ui_dialogs_data_16 + 0x3c) * 0x10000) >> 0x10,
                    (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_65) *
                          0x10000) >>
                        0x10,
                    (uint32_t)locals.record_buffer, quantity, 1);
                if (locals.saved_value_previous != 0) {
                    page = item_details_draw('\0', (uint16_t)locals.item_id, 0, 0, 0, 0, 0, '\0',
                                             '\0', '\0');
                    height = ((uint32_t)k_ui_dialogs_data_16 + (uint32_t)k_network_trade_data_43 +
                              0x20) *
                             0x10000;
                    destination_x = (short)((uint32_t)height >> 0x10);
                    if (0x1e0 < (int)(short)k_ui_dialogs_data_16 +
                                    (int)(short)k_network_trade_data_43 + 0x11a) {
                        destination_x =
                            (short)((((height >> 0x10) - ((uint32_t)k_ui_dialogs_data_16 +
                                                          (uint32_t)k_network_trade_data_43)) +
                                     0xc6) *
                                        0x10000 >>
                                    0x10);
                    }
                    height = (int)((page * 0xd + 0x14) * 0x10000) >> 0x10;
                    if (height < 0x78) {
                        height = 0x78;
                    }
                    destination_y =
                        (int)(((uint32_t)k_ui_dialogs_data_17 + (uint32_t)k_network_trade_data_44) *
                              0x10000) >>
                        0x10;
                    if (0x110 < destination_y + height) {
                        destination_y =
                            ((destination_y - (destination_y + height)) + 0x110) * 0x10000 >> 0x10;
                    }
                    image_draw_blended(locals.resource_id_previous, destination_x,
                                       (short)destination_y, 0xfa, (short)height, 0, 0, quantity, 0,
                                       0x50);
                    inventory_draw_item_entry(destination_x, (short)destination_y, 0xfa,
                                              (short)height, (short)locals.item_id, quantity,
                                              '\x02', (uint8_t)page, 0, '\0');
                }
                (*h1_gui->canvas_copy)(0, quantity);
            }
        } else {
            if (locals.event < 3) {
                if (locals.event == 1) {
                    if ((((int)(short)k_ui_dialogs_data_16 + (int)(short)k_network_trade_data_43 <
                          (int)(short)locals.saved_value_part) &&
                         ((int)(short)locals.saved_value_part <
                          (int)(short)k_ui_dialogs_data_16 + (int)(short)k_network_trade_data_43 +
                              (int)k_network_trade_data_45)) &&
                        (((int)(short)k_ui_dialogs_data_17 + (int)(short)k_network_trade_data_44 <
                              (int)FIELD2(locals.saved_value_part, 2) &&
                          ((int)FIELD2(locals.saved_value_part, 2) <
                           (int)(short)k_ui_dialogs_data_17 + (int)(short)k_network_trade_data_44 +
                               (int)k_network_trade_data_46)))) {
                        locals.saved_value_previous = 1;
                        locals.saved_value_limit = 1;
                    }
                }
                goto continue_trade;
            }
            if (locals.event == 0x10) {
                if (locals.saved_value_saved == 1) {
                continue_trade_next:
                    locals.saved_value_candidate = 0;
                    locals.saved_value_next = 0;
                } else if (locals.saved_value_saved == 0x1c) {
                    locals.saved_value_candidate = 0;
                    locals.saved_value_next = 1;
                }
                goto continue_trade;
            }
            if (locals.event != 0x1a0)
                goto continue_trade;
            bytes_fill((uint8_t *)canvas, '\0', 100);
            (*h1_gui->wireless_send)((uint32_t)locals.record_buffer_next, canvas, 100);
            if (locals.record_buffer_next[0] == locals.saved_value) {
                height = string_compare((uint8_t *)canvas, (uint8_t *)k_text_gtsellercancle);
                if (height == 0) {
                    dialog_notice_show(0x83c6b930, 100, 0);
                    goto continue_trade_next;
                }
                goto continue_trade;
            }
        }
        if (locals.saved_value_candidate == 0) {
            text = &g_image_is_decoded + locals.resource_id;
            if (*text != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *text = '\0';
            }
            if ((&g_image_is_decoded)[resource_id] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                (&g_image_is_decoded)[resource_id] = '\0';
            }
            text = &g_image_is_decoded + locals.resource_id_next;
            if (*text != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *text = '\0';
            }
            text = &g_image_is_decoded + locals.resource_id_previous;
            if (*text != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                *text = '\0';
            }
            return locals.saved_value_next;
        }
    } while (true);
}

/**
 * 接收对方报价并显示交易结果。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t trade_receive(uint16_t item_id, uint32_t quantity, uint32_t trade_flags)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint8_t padding_before_price[32];
            uint16_t price[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_trade_flags[16];
            uint8_t trade_flags[16];
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), price) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), trade_flags) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    short *allocation;
    uint32_t trade_result;
    uint16_t *allocation_next;
    uint32_t trade_term;
    int trade_term_next;
    uint32_t channel;

    allocation = (short *)(*h1_gui->heap_allocate)(100);
    trade_result = 3;
    if (allocation != (short *)0x0) {
        allocation_next = (uint16_t *)(*h1_gui->heap_allocate)(100);
        if (allocation_next == (uint16_t *)0x0) {
            (*h1_gui->heap_release)((uint32_t)allocation);
            trade_result = 3;
        } else {
            trade_result = 3;
            condition_met = true;
            (*h1_gui->wireless_initialize)(100);
            (*h1_gui->wireless_rx_configure)(0xc);
            locals.price[0] = 0;
            trade_term =
                trade_receive_dialog(allocation, allocation_next, (uint32_t)locals.trade_flags,
                                     locals.price, quantity, item_id, (uint32_t *)trade_flags);
            channel = (uint32_t)locals.price[0];
            if (trade_term == 0xfe) {
                trade_result = 1;
            } else if (trade_term != 0xff) {
                do {
                    (*h1_gui->event_poll)((uint32_t)&locals.event);
                    if (locals.event == 0x1a0) {
                        bytes_fill((uint8_t *)allocation, '\0', 100);
                        (*h1_gui->wireless_send)((uint32_t)locals.price, (uint32_t)allocation, 100);
                        if (locals.price[0] == channel) {
                            trade_term_next = string_compare(
                                (uint8_t *)allocation, (uint8_t *)k_text_goodstradrequafrmmsgok);
                            if (trade_term_next == 0) {
                                bytes_fill((uint8_t *)allocation_next, '\0', 100);
                                string_copy((char *)allocation_next, k_text_gtend);
                                (*h1_gui->wireless_receive)(channel, 0xc, (uint32_t)allocation_next,
                                                            100);
                                condition_met = false;
                                trade_result = 0;
                                dialog_notice_show(0x83c6b8d8, 100, 0);
                            }
                            trade_term_next = string_compare(
                                (uint8_t *)allocation, (uint8_t *)k_text_goodstradrequafrmmsgno);
                            if (trade_term_next == 0) {
                                condition_met = false;
                                trade_result = 2;
                                dialog_notice_show(0x83c6b970, 100, 0);
                            }
                            trade_term_next =
                                string_compare((uint8_t *)allocation, &k_network_trade_data_69);
                            if (trade_term_next == 0) {
                                condition_met = false;
                                dialog_notice_show(0x83c6b964, 100, 0);
                            }
                            goto continue_trade;
                        }
                    } else {
                        if ((locals.event == 0x10) && (locals.saved_value == 1)) {
                            bytes_fill((uint8_t *)allocation_next, '\0', 100);
                            string_copy((char *)allocation_next, k_text_gtsellercancle);
                            (*h1_gui->wireless_receive)(channel, 0xc, (uint32_t)allocation_next,
                                                        100);
                            condition_met = false;
                            trade_result = 1;
                        }
                    continue_trade:
                        event_handle_common_shortcuts(&locals.event);
                    }
                } while (condition_met);
            }
            (*h1_gui->heap_release)((uint32_t)allocation);
            (*h1_gui->heap_release)((uint32_t)allocation_next);
        }
    }
    return trade_result;
}

/**
 * 等待报价数据，显示物品列表并处理接受或拒绝。
 */
static uint32_t trade_receive_dialog(short *item_id_out, uint16_t *quantity_out,
                                     uint32_t trade_flags, uint16_t *price_out, int trade_record,
                                     uint16_t offer_id, uint32_t *response_out)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[184];
        struct __attribute__((packed)) {
            uint16_t item_id[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[92];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[68];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[64];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[72];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[76];
            uint32_t image_descriptor;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_candidate[80];
            uint32_t resource_id_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_digit_resource[84];
            uint32_t digit_resource;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[47];
            uint8_t record_buffer[17];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[100];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[104];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[108];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[112];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[96];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_y[120];
            uint32_t destination_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[116];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[124];
            int saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[88];
            int saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event[8];
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[12];
            int saved_value_remaining;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_2[16];
            uint32_t saved_value_2;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[24];
            uint16_t record_buffer_next[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_previous[32];
            uint8_t record_buffer_previous[12];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_3[44];
            uint8_t saved_value_3;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), item_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 92, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 68, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 76, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 80,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), digit_resource) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 47, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 100, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 104,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 108,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 112, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_y) == 120, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 116, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 124, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 88,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 12,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_2) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_previous) == 32,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_3) == 44, "local record offset");
    uint32_t allocation;
    uint32_t canvas;
    uint32_t canvas_next;
    H1GuiApi_event_post_Fn *trade_value;
    uint8_t *allocation_next;
    uint16_t *trade_term;
    int height;
    int trade_term_next;
    short destination_x;
    short destination_y;
    short width;
    short source_y;
    int byte_count;
    int *trade_term_previous;
    uint32_t resource_id;
    uint32_t draw_flags;
    uint32_t trade_index;
    char *text;
    short height_next;
    short source_x;

    locals.item_id[0] = offer_id;
    allocation = (*h1_gui->heap_allocate)(400);
    locals.saved_value = 0xff;
    if (allocation != 0) {
        canvas = (*h1_gui->canvas_create)();
        if (canvas == 0) {
            (*h1_gui->heap_release)(allocation);
            locals.saved_value = 0xff;
        } else {
            (*h1_gui->text_foreground_set)(0x16d0fe, canvas);
            (*h1_gui->text_background_set)(0, canvas);
            (*h1_gui->font_select)(0, canvas);
            canvas_next = (*h1_gui->canvas_create)();
            if (canvas_next == 0) {
                (*h1_gui->heap_release)(allocation);
                (*h1_gui->canvas_release)(canvas);
                locals.saved_value = 0xff;
            } else {
                trade_index = 0;
                (*h1_gui->text_foreground_set)(0x16d0fe, canvas_next);
                (*h1_gui->text_background_set)(0, canvas_next);
                (*h1_gui->font_select)(0, canvas_next);
                (*h1_gui->canvas_copy)(canvas, 0);
                script_run_resource(99, '\x01', 0x14);
                locals.resource_id = (uint32_t)g_selected_resource;
                script_run_resource(99, '\x01', 0x3d);
                locals.resource_id_next = (uint32_t)g_selected_resource;
                script_run_resource(99, '\x01', 0xf);
                locals.resource_id_previous = (uint32_t)g_selected_resource;
                script_run_resource(99, '\x01', 0x3f);
                locals.image_descriptor = (uint32_t)g_selected_resource;
                script_run_resource(99, '\x01', 0xe);
                locals.resource_id_candidate = (uint32_t)g_selected_resource;
                script_run_resource(99, '\x01', 0x10);
                locals.digit_resource = (uint32_t)g_selected_resource;
                do {
                    height = trade_index * 4;
                    trade_index = trade_index + 1 & 0xff;
                    *(uint32_t *)(height + allocation) = 0;
                } while (trade_index < 100);
                bytes_fill(locals.record_buffer + 1, '\0', 10);
                trade_index = 0;
                locals.saved_value_next = 0;
                locals.saved_value_previous = 1;
                *response_out = (uint32_t)*(uint16_t *)(trade_record + 0x1c) * 0x32;
                locals.saved_value_candidate = 0;
                locals.saved_value_limit = 0;
                locals.saved_value = 0;
                locals.saved_value_part = 0;
                locals.destination_y = 0;
                locals.saved_value_saved = 0;
                locals.saved_value_scaled = 0xff;
                locals.saved_value_converted = 1;
                text = (char *)(trade_record + 4);
                do {
                    (*h1_gui->event_poll)((uint32_t)&locals.event);
                    if (locals.event == 0x10) {
                        if (locals.saved_value_remaining == 0x69) {
                        continue_trade:
                            if (locals.saved_value_saved == 0) {
                                resource_id = locals.destination_y - 1;
                                if (locals.destination_y == 0)
                                    goto continue_trade_5;
                            continue_trade_next:
                                locals.destination_y = resource_id & 0xff;
                                goto continue_trade_candidate;
                            }
                            locals.saved_value_saved = locals.saved_value_saved - 1;
                        } else {
                            if (locals.saved_value_remaining < 0x6a) {
                                if (locals.saved_value_remaining == 0x1c) {
                                    trade_term = *(uint16_t **)((locals.destination_y +
                                                                 locals.saved_value_saved) *
                                                                    4 +
                                                                allocation);
                                    if (trade_term == (uint16_t *)0x0)
                                        goto continue_trade_5;
                                    *price_out = *trade_term;
                                    *quantity_out = 0xffff;
                                    (*h1_gui->wireless_receive)((uint32_t)*price_out, 0xc,
                                                                (uint32_t)quantity_out, 100);
                                } else if (locals.saved_value_remaining < 0x1d) {
                                    if (locals.saved_value_remaining == 1) {
                                        locals.saved_value_converted = 0;
                                        locals.saved_value = 0xfe;
                                    }
                                } else if (locals.saved_value_remaining == 0x67)
                                    goto continue_trade;
                                goto continue_trade_remaining;
                            }
                            if (locals.saved_value_remaining != 0x6c) {
                                if (locals.saved_value_remaining < 0x6d) {
                                    if (locals.saved_value_remaining == 0x6a)
                                        goto continue_trade_previous;
                                } else if (locals.saved_value_remaining == 0x6f) {
                                    if (locals.saved_value_limit != 0) {
                                        bytes_fill(locals.record_buffer + 1, '\0', 10);
                                        (*h1_gui->integer_format)(
                                            *response_out, (uint32_t)(locals.record_buffer + 1),
                                            10);
                                        resource_id =
                                            string_length((char *)(locals.record_buffer + 1));
                                        if ((resource_id & 0xff) != 0) {
                                            locals.record_buffer[resource_id & 0xff] = '\0';
                                            resource_id = string_to_decimal(
                                                (uint32_t)(locals.record_buffer + 1));
                                            locals.saved_value_previous = 1;
                                            *response_out = resource_id;
                                            goto continue_trade_remaining;
                                        }
                                    }
                                    goto continue_trade_5;
                                }
                                goto continue_trade_remaining;
                            }
                        continue_trade_previous:
                            if (3 < locals.saved_value_saved) {
                                resource_id = locals.destination_y + 1;
                                if ((int)trade_index <= (int)(locals.destination_y + 5))
                                    goto continue_trade_5;
                                goto continue_trade_next;
                            }
                            locals.saved_value_saved = locals.saved_value_saved + 1;
                        }
                        locals.saved_value_saved = locals.saved_value_saved & 0xff;
                    continue_trade_candidate:
                        locals.saved_value_previous = 1;
                        goto continue_trade_remaining;
                    }
                    if (locals.event < 0x11) {
                        if (locals.event == 1) {
                            height = (int)(short)locals.saved_value_2;
                            byte_count = (int)FIELD2(locals.saved_value_2, 2);
                            if (((((int)(short)k_network_trade_data_4 +
                                       (int)(short)k_network_trade_data_8 <
                                   height) &&
                                  (height < (int)(short)k_network_trade_data_4 +
                                                (int)(short)k_network_trade_data_8 +
                                                (int)k_network_trade_data_10)) &&
                                 ((int)(short)k_network_trade_data_5 +
                                      (int)(short)k_network_trade_data_9 <
                                  byte_count)) &&
                                (byte_count < (int)(short)k_network_trade_data_5 +
                                                  (int)(short)k_network_trade_data_9 +
                                                  (int)k_network_trade_data_11)) {
                                locals.saved_value_candidate = 1;
                                locals.saved_value_scaled = 1;
                                locals.saved_value_limit = 0;
                            } else {
                                if ((((int)(short)k_network_trade_data_4 +
                                          (int)(short)k_network_trade_data_15 <
                                      height) &&
                                     (height < (int)(short)k_network_trade_data_4 +
                                                   (int)(short)k_network_trade_data_15 +
                                                   (int)(short)k_network_trade_data_17)) &&
                                    (((int)(short)k_network_trade_data_5 +
                                              (int)(short)k_network_trade_data_16 <
                                          byte_count &&
                                      (byte_count < (int)(short)k_network_trade_data_5 +
                                                        (int)(short)k_network_trade_data_16 +
                                                        (int)k_network_trade_data_18)))) {
                                    locals.saved_value_limit = 1;
                                    locals.saved_value_scaled = 3;
                                    locals.saved_value_previous = 1;
                                    goto continue_trade_remaining;
                                }
                                if ((((int)(short)k_network_trade_data_4 +
                                          (int)(short)k_network_trade_data_19 <
                                      height) &&
                                     (height < (int)(short)k_network_trade_data_4 +
                                                   (int)(short)k_network_trade_data_19 +
                                                   (int)(short)k_network_trade_data_21)) &&
                                    ((trade_term_next = (int)(short)k_network_trade_data_5 +
                                                        (int)(short)k_network_trade_data_20,
                                      trade_term_next < byte_count &&
                                          (byte_count <
                                           trade_term_next + k_network_trade_data_22)))) {
                                    resource_id = 0;
                                    do {
                                        height = trade_term_next + resource_id * 0xf;
                                        if (((height < byte_count) &&
                                             (byte_count < height + 0xf)) &&
                                            (*(int *)((locals.destination_y + resource_id) * 4 +
                                                      allocation) != 0)) {
                                            locals.saved_value_scaled = 4;
                                            locals.saved_value_saved = resource_id;
                                            trade_term_next = locals.saved_value_scaled;
                                            goto continue_trade_limit;
                                        }
                                        resource_id = resource_id + 1 & 0xff;
                                    } while (resource_id < 5);
                                    goto continue_trade_candidate;
                                }
                                if (((height <= (int)(short)k_network_trade_data_4 +
                                                    (int)k_network_trade_data_23) ||
                                     ((int)(short)k_network_trade_data_4 +
                                          (int)k_network_trade_data_23 +
                                          (int)k_network_trade_data_25 <=
                                      height)) ||
                                    ((byte_count <= (int)(short)k_network_trade_data_5 +
                                                        (int)k_network_trade_data_24 ||
                                      (trade_term_next = 5, (int)(short)k_network_trade_data_5 +
                                                                    (int)k_network_trade_data_24 +
                                                                    (int)k_network_trade_data_26 <=
                                                                byte_count)))) {
                                    if (((height <= (int)(short)k_network_trade_data_4 +
                                                        (int)k_network_trade_data_27) ||
                                         ((int)(short)k_network_trade_data_4 +
                                              (int)k_network_trade_data_27 +
                                              (int)k_network_trade_data_29 <=
                                          height)) ||
                                        ((byte_count <= (int)(short)k_network_trade_data_5 +
                                                            (int)k_network_trade_data_28 ||
                                          (trade_term_next = 6,
                                           (int)(short)k_network_trade_data_5 +
                                                   (int)k_network_trade_data_28 +
                                                   (int)k_network_trade_data_30 <=
                                               byte_count)))) {
                                        if (((((int)(short)k_network_trade_data_4 +
                                                   (int)k_network_trade_data_31 <
                                               height) &&
                                              (height < (int)(short)k_network_trade_data_4 +
                                                            (int)k_network_trade_data_31 +
                                                            (int)k_network_trade_data_33)) &&
                                             ((int)(short)k_network_trade_data_5 +
                                                  (int)k_network_trade_data_32 <
                                              byte_count)) &&
                                            (trade_term_next = 7,
                                             byte_count < (int)(short)k_network_trade_data_5 +
                                                              (int)k_network_trade_data_32 +
                                                              (int)k_network_trade_data_34))
                                            goto continue_trade_part;
                                        if (((height <= (int)(short)k_network_trade_data_4 +
                                                            (int)k_network_trade_data_35) ||
                                             ((int)(short)k_network_trade_data_4 +
                                                  (int)k_network_trade_data_35 +
                                                  (int)k_network_trade_data_37 <=
                                              height)) ||
                                            ((byte_count <= (int)(short)k_network_trade_data_5 +
                                                                (int)k_network_trade_data_36 ||
                                              (trade_term_next = 8,
                                               (int)(short)k_network_trade_data_5 +
                                                       (int)k_network_trade_data_36 +
                                                       (int)k_network_trade_data_38 <=
                                                   byte_count))))
                                            goto continue_trade_remaining;
                                    }
                                continue_trade_limit:
                                    locals.saved_value_scaled = trade_term_next;
                                    locals.saved_value_limit = 0;
                                    goto continue_trade_candidate;
                                }
                            continue_trade_part:
                                locals.saved_value_limit = 0;
                                locals.saved_value_scaled = trade_term_next;
                            }
                        continue_trade_saved:
                            locals.saved_value_previous = 1;
                            goto continue_trade_remaining;
                        }
                        height = (int)(short)locals.saved_value_2;
                        if (locals.event != 2)
                            goto continue_trade_remaining;
                        locals.saved_value_scaled = 0xff;
                        locals.saved_value_candidate = 0;
                        locals.saved_value_previous = 1;
                        byte_count = (int)locals.saved_value_2 >> 0x10;
                        if ((((int)(short)k_network_trade_data_4 + (int)k_network_trade_data_23 <
                              height) &&
                             (height < (int)(short)k_network_trade_data_4 +
                                           (int)k_network_trade_data_23 +
                                           (int)k_network_trade_data_25)) &&
                            (((int)(short)k_network_trade_data_5 + (int)k_network_trade_data_24 <
                                  byte_count &&
                              (byte_count < (int)(short)k_network_trade_data_5 +
                                                (int)k_network_trade_data_24 +
                                                (int)k_network_trade_data_26)))) {
                            locals.saved_value_remaining = 0x67;
                            trade_value = h1_gui->event_post;
                            resource_id = 0x67;
                        } else if (((((int)(short)k_network_trade_data_4 +
                                          (int)k_network_trade_data_27 <
                                      height) &&
                                     (height < (int)(short)k_network_trade_data_4 +
                                                   (int)k_network_trade_data_27 +
                                                   (int)k_network_trade_data_29)) &&
                                    ((int)(short)k_network_trade_data_5 +
                                         (int)k_network_trade_data_28 <
                                     byte_count)) &&
                                   (byte_count < (int)(short)k_network_trade_data_5 +
                                                     (int)k_network_trade_data_28 +
                                                     (int)k_network_trade_data_30)) {
                            trade_value = h1_gui->event_post;
                            locals.saved_value_remaining = 0x6c;
                            resource_id = 0x6c;
                        } else {
                            if ((((height <= (int)(short)k_network_trade_data_4 +
                                                 (int)k_network_trade_data_31) ||
                                  ((int)(short)k_network_trade_data_4 +
                                       (int)k_network_trade_data_31 +
                                       (int)k_network_trade_data_33 <=
                                   height)) ||
                                 (byte_count <= (int)(short)k_network_trade_data_5 +
                                                    (int)k_network_trade_data_32)) ||
                                ((int)(short)k_network_trade_data_5 + (int)k_network_trade_data_32 +
                                     (int)k_network_trade_data_34 <=
                                 byte_count)) {
                                if ((((int)(short)k_network_trade_data_4 +
                                          (int)k_network_trade_data_35 <
                                      height) &&
                                     (height < (int)(short)k_network_trade_data_4 +
                                                   (int)k_network_trade_data_35 +
                                                   (int)k_network_trade_data_37)) &&
                                    (((int)(short)k_network_trade_data_5 +
                                              (int)k_network_trade_data_36 <
                                          byte_count &&
                                      (byte_count < (int)(short)k_network_trade_data_5 +
                                                        (int)k_network_trade_data_36 +
                                                        (int)k_network_trade_data_38)))) {
                                    trade_value = h1_gui->event_post;
                                    locals.saved_value_remaining = 0x1c;
                                    resource_id = 0x1c;
                                    goto continue_trade_scaled;
                                }
                                if ((((height <= (short)k_network_trade_data_4 + 0x89) ||
                                      ((short)k_network_trade_data_4 + 0xa3 <= height)) ||
                                     (byte_count <= (short)k_network_trade_data_5 + 2)) ||
                                    ((short)k_network_trade_data_5 + 0x14 <= byte_count))
                                    goto continue_trade_remaining;
                            }
                            trade_value = h1_gui->event_post;
                            locals.saved_value_remaining = 1;
                            resource_id = 1;
                        }
                    continue_trade_scaled:
                        locals.event = 0x10;
                        (*trade_value)(0x10, resource_id, locals.saved_value_2);
                        goto continue_trade_5;
                    }
                    if (locals.event == 0x144) {
                        locals.saved_value_part = locals.saved_value_part + 1 & 0xff;
                        if (locals.saved_value_part == 0xf)
                            goto continue_trade_saved;
                        if (locals.saved_value_part != 0x1e)
                            goto continue_trade_remaining;
                        locals.saved_value_part = 0;
                        goto continue_trade_candidate;
                    }
                    if (locals.event < 0x145) {
                        if (locals.event != 0x11)
                            goto continue_trade_remaining;
                        if (locals.saved_value_limit != 0) {
                            bytes_fill(locals.record_buffer + 1, '\0', 10);
                            (*h1_gui->integer_format)(*response_out,
                                                      (uint32_t)(locals.record_buffer + 1), 10);
                            resource_id = string_length((char *)(locals.record_buffer + 1));
                            if (((resource_id & 0xff) < 9) &&
                                (locals.saved_value_remaining - 0x30U < 10)) {
                                (locals.record_buffer + 1)[resource_id & 0xff] =
                                    (uint8_t)locals.saved_value_remaining;
                                resource_id =
                                    string_to_decimal((uint32_t)(locals.record_buffer + 1));
                                locals.saved_value_previous = 1;
                                *response_out = resource_id;
                                goto continue_trade_remaining;
                            }
                        }
                    } else {
                        if (locals.event == 0x1a0) {
                            bytes_fill((uint8_t *)item_id_out, '\0', 100);
                            (*h1_gui->wireless_send)((uint32_t)locals.record_buffer_next,
                                                     (uint32_t)item_id_out, 100);
                            bytes_fill((uint8_t *)trade_flags, '\0', 10);
                            height = string_length(k_text_iamonline);
                            bytes_copy_forward((uint8_t *)trade_flags, (uint8_t *)item_id_out,
                                               height);
                            height =
                                string_compare((uint8_t *)trade_flags, (uint8_t *)k_text_iamonline);
                            if (height == 0) {
                                resource_id = 0;
                                if (trade_index != 0) {
                                    height = 0;
                                    do {
                                        resource_id = resource_id + 1 & 0xff;
                                        if (locals.record_buffer_next[0] ==
                                            **(uint16_t **)(height + allocation)) {
                                            locals.saved_value_next = 1;
                                            break;
                                        }
                                        height = resource_id << 2;
                                    } while (resource_id < trade_index);
                                }
                                if (locals.saved_value_next == 1) {
                                    locals.saved_value_next = 0;
                                } else {
                                    trade_term_previous = (int *)(trade_index * 4 + allocation);
                                    allocation_next = (uint8_t *)(*h1_gui->heap_allocate)(0xe);
                                    *trade_term_previous = (int)allocation_next;
                                    if (allocation_next != (uint8_t *)0x0) {
                                        bytes_fill(allocation_next, '\0', 0xe);
                                        bytes_copy_forward((uint8_t *)*trade_term_previous,
                                                           (uint8_t *)locals.record_buffer_next, 2);
                                        height = string_length(k_text_iamonline);
                                        bytes_copy_forward((uint8_t *)(*trade_term_previous + 2),
                                                           (uint8_t *)((int)item_id_out + height),
                                                           0xc);
                                        trade_index = trade_index + 1 & 0xff;
                                        if (99 < trade_index) {
                                            trade_index = 99;
                                        }
                                        locals.saved_value_previous = 1;
                                        goto continue_trade_converted;
                                    }
                                }
                                goto continue_trade_5;
                            }
                        continue_trade_converted:
                            if (*price_out == locals.record_buffer_next[0]) {
                                if (*item_id_out == -2) {
                                    bytes_fill((uint8_t *)quantity_out, '\0', 100);
                                    string_copy((char *)quantity_out, k_text_goodstradrequmsg);
                                    height = string_length(k_text_goodstradrequmsg);
                                    bytes_copy_forward((uint8_t *)((int)quantity_out + height),
                                                       &g_actors_record_field_28, 0xc);
                                    height = string_length(k_text_goodstradrequmsg);
                                    bytes_copy_forward(
                                        (uint8_t *)((int)quantity_out + height + 0xc),
                                        (uint8_t *)locals.item_id, 2);
                                    height = string_length(k_text_goodstradrequmsg);
                                    bytes_copy_forward(
                                        (uint8_t *)((int)quantity_out + height + 0xe),
                                        (uint8_t *)response_out, 4);
                                    (*h1_gui->wireless_receive)((uint32_t)*price_out, 0xc,
                                                                (uint32_t)quantity_out, 100);
                                }
                                height = string_compare((uint8_t *)item_id_out,
                                                        (uint8_t *)k_text_goodstradrequmsgget);
                                if (height == 0) {
                                    bytes_fill((uint8_t *)quantity_out, '\0', 100);
                                    string_copy((char *)quantity_out, k_text_gtrmd);
                                    if (locals.item_id[0] < 15000) {
                                        height = string_length(k_text_gtrmd);
                                        byte_count = 0x58;
                                    } else {
                                        height = string_length(k_text_gtrmd);
                                        byte_count = 0x4c;
                                    }
                                    bytes_copy_forward((uint8_t *)((int)quantity_out + height),
                                                       (uint8_t *)trade_record, byte_count);
                                    (*h1_gui->wireless_receive)((uint32_t)*price_out, 0xc,
                                                                (uint32_t)quantity_out, 100);
                                    locals.saved_value_converted = 0;
                                }
                            }
                        }
                    continue_trade_remaining:
                        event_handle_common_shortcuts(&locals.event);
                        resource_id = locals.destination_y;
                        if (locals.saved_value_previous == 1) {
                            locals.saved_value_previous = 0;
                            (*h1_gui->canvas_copy)(canvas_next, canvas);
                            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0,
                                               canvas_next, 0, 0x28);
                            image_draw(locals.resource_id_next, k_network_trade_data_4,
                                       k_network_trade_data_5, k_network_trade_data_6,
                                       k_network_trade_data_7, 0, 0, canvas_next, 1);
                            image_draw((uint32_t)*(uint16_t *)(trade_record + 0x12),
                                       k_network_trade_data_4 + k_network_trade_data_8,
                                       k_network_trade_data_5 + k_network_trade_data_9, 0x20, 0x20,
                                       0, 0, canvas_next, 1);
                            draw_flags = 0;
                            (*h1_gui->text_foreground_set)(0, canvas_next);
                            byte_count = (int)k_network_trade_data_14;
                            height = string_length(text);
                            height = (int)(((uint32_t)k_network_trade_data_12 +
                                            ((uint32_t)(byte_count + height * -6) >> 1)) *
                                           0x10000) >>
                                     0x10;
                            (*h1_gui->text_draw_mode)(
                                (int)((height + (uint32_t)k_network_trade_data_4 + 1) * 0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_network_trade_data_5 +
                                       (uint32_t)k_network_trade_data_13 + 1) *
                                      0x10000) >>
                                    0x10,
                                (uint32_t)text, canvas_next, 1);
                            (*h1_gui->text_foreground_set)(0x16d0fe, canvas_next);
                            (*h1_gui->text_draw_mode)(
                                (int)((height + (uint32_t)k_network_trade_data_4) * 0x10000) >>
                                    0x10,
                                (int)(((uint32_t)k_network_trade_data_5 +
                                       (uint32_t)k_network_trade_data_13) *
                                      0x10000) >>
                                    0x10,
                                (uint32_t)text, canvas_next, 1);
                            if (resource_id < trade_index) {
                                do {
                                    height = *(int *)(resource_id * 4 + allocation);
                                    if (height != 0) {
                                        bytes_copy_forward(locals.record_buffer_previous,
                                                           (uint8_t *)(height + 2), 0xc);
                                        byte_count = (int)(short)k_network_trade_data_21;
                                        locals.saved_value_3 = 0;
                                        height =
                                            string_length((char *)locals.record_buffer_previous);
                                        (*h1_gui->text_draw_mode)(
                                            (int)((((int)(((uint32_t)k_network_trade_data_19 +
                                                           ((uint32_t)(byte_count + height * -6) >>
                                                            1)) *
                                                          0x10000) >>
                                                    0x10) +
                                                   (uint32_t)k_network_trade_data_4) *
                                                  0x10000) >>
                                                0x10,
                                            (int)(((uint32_t)k_network_trade_data_5 +
                                                   (uint32_t)k_network_trade_data_20 +
                                                   draw_flags * 0xf + 2) *
                                                  0x10000) >>
                                                0x10,
                                            (uint32_t)locals.record_buffer_previous, canvas_next,
                                            1);
                                    }
                                    resource_id = resource_id + 1 & 0xff;
                                    draw_flags = draw_flags + 1 & 0xff;
                                } while ((resource_id < trade_index) && (draw_flags < 5));
                            }
                            if (*(int *)((locals.destination_y + locals.saved_value_saved) * 4 +
                                         allocation) != 0) {
                                height = (uint32_t)k_network_trade_data_5 +
                                         (uint32_t)k_network_trade_data_20 +
                                         locals.saved_value_saved * 0xf;
                                (*h1_gui->rectangle_outline)(
                                    (int)(((uint32_t)k_network_trade_data_4 +
                                           (uint32_t)k_network_trade_data_19) *
                                          0x10000) >>
                                        0x10,
                                    height * 0x10000 >> 0x10,
                                    (int)(((uint32_t)k_network_trade_data_21 +
                                           (uint32_t)k_network_trade_data_4 +
                                           (uint32_t)k_network_trade_data_19) *
                                          0x10000) >>
                                        0x10,
                                    (height + 0xf) * 0x10000 >> 0x10, 0xffffff, 0, canvas_next);
                            }
                            if (5 < trade_index) {
                                if (trade_index - 5 == 0) {
                                    trap(7);
                                }
                                image_draw(locals.resource_id_previous,
                                           k_network_trade_data_4 + k_network_trade_data_39,
                                           (short)(((uint32_t)k_network_trade_data_5 +
                                                    (uint32_t)k_network_trade_data_40 +
                                                    (int)(locals.destination_y * 0x24) /
                                                        (int)(trade_index - 5)) *
                                                       0x10000 >>
                                                   0x10),
                                           k_network_trade_data_41, k_network_trade_data_42,
                                           k_ui_inventory_data_42, k_ui_inventory_data_43,
                                           canvas_next, 0);
                            }
                            height_next = k_network_trade_data_30;
                            source_x = k_ui_inventory_data_38;
                            width = k_network_trade_data_29;
                            source_y = k_ui_inventory_data_39;
                            destination_y = k_network_trade_data_28;
                            destination_x = k_network_trade_data_27;
                            if (locals.saved_value_scaled == 6) {
                            continue_trade_2:
                                destination_x = k_network_trade_data_4 + destination_x;
                                destination_y = k_network_trade_data_5 + destination_y;
                                draw_flags = 0;
                                resource_id = locals.resource_id_previous;
                            continue_trade_3:
                                image_draw(resource_id, destination_x, destination_y, width,
                                           height_next, source_x, source_y, canvas_next,
                                           draw_flags);
                            } else {
                                if (6 < locals.saved_value_scaled) {
                                    resource_id = locals.image_descriptor;
                                    if (locals.saved_value_scaled == 7) {
                                        destination_x =
                                            k_network_trade_data_4 + k_network_trade_data_31;
                                        destination_y =
                                            k_network_trade_data_5 + k_network_trade_data_32;
                                        draw_flags = 1;
                                        width = k_network_trade_data_33;
                                        source_x = k_network_trade_data_saved;
                                        source_y = k_network_trade_data_scaled;
                                        height_next = k_network_trade_data_34;
                                    } else {
                                        if (locals.saved_value_scaled != 8)
                                            goto continue_trade_4;
                                        destination_x =
                                            k_network_trade_data_4 + k_network_trade_data_35;
                                        destination_y =
                                            k_network_trade_data_5 + k_network_trade_data_36;
                                        draw_flags = 1;
                                        width = k_network_trade_data_37;
                                        source_x = k_network_trade_data_2;
                                        source_y = k_network_trade_data_3;
                                        height_next = k_network_trade_data_38;
                                    }
                                    goto continue_trade_3;
                                }
                                height_next = k_network_trade_data_26;
                                source_x = k_ui_inventory_data_34;
                                width = k_network_trade_data_25;
                                source_y = k_ui_inventory_data_35;
                                destination_y = k_network_trade_data_24;
                                destination_x = k_network_trade_data_23;
                                if (locals.saved_value_scaled == 5)
                                    goto continue_trade_2;
                            }
                        continue_trade_4:
                            hud_draw_number(k_network_trade_data_4 + k_network_trade_data_15 + 4,
                                            k_network_trade_data_5 + k_network_trade_data_16 + -1,
                                            *response_out, (uint16_t)locals.digit_resource,
                                            k_ui_inventory_data_6, (uint32_t)k_ui_inventory_data_7,
                                            '\t', '\x01', '\0', canvas_next);
                            if ((locals.saved_value_limit != 0) &&
                                (locals.saved_value_part == 0xf)) {
                                height = (uint32_t)k_network_trade_data_17 +
                                         (uint32_t)k_network_trade_data_4 +
                                         (uint32_t)k_network_trade_data_15;
                                (*h1_gui->canvas_clear_region)(
                                    (height + -4) * 0x10000 >> 0x10,
                                    (int)(((uint32_t)k_network_trade_data_5 +
                                           (uint32_t)k_network_trade_data_16 + 1) *
                                          0x10000) >>
                                        0x10,
                                    (height + -3) * 0x10000 >> 0x10,
                                    (int)(((uint32_t)k_network_trade_data_5 +
                                           (uint32_t)k_network_trade_data_16 + 10) *
                                          0x10000) >>
                                        0x10,
                                    canvas_next);
                            }
                            if (locals.saved_value_candidate != 0) {
                                resource_id = item_details_draw('\0', locals.item_id[0], 0, 0, 0, 0,
                                                                0, '\0', '\0', '\0');
                                height = ((uint32_t)k_network_trade_data_4 +
                                          (uint32_t)k_network_trade_data_8 + 0x20) *
                                         0x10000;
                                source_y = (short)((uint32_t)height >> 0x10);
                                if (0x1e0 < (int)(short)k_network_trade_data_4 +
                                                (int)(short)k_network_trade_data_8 + 0x11a) {
                                    source_y = (short)((((height >> 0x10) -
                                                         ((uint32_t)k_network_trade_data_4 +
                                                          (uint32_t)k_network_trade_data_8)) +
                                                        0xc6) *
                                                           0x10000 >>
                                                       0x10);
                                }
                                height = (int)((resource_id * 0xd + 0x14) * 0x10000) >> 0x10;
                                if (height < 0x78) {
                                    height = 0x78;
                                }
                                byte_count = (int)(((uint32_t)k_network_trade_data_5 +
                                                    (uint32_t)k_network_trade_data_9) *
                                                   0x10000) >>
                                             0x10;
                                if (0x110 < byte_count + height) {
                                    byte_count =
                                        ((byte_count - (byte_count + height)) + 0x110) * 0x10000 >>
                                        0x10;
                                }
                                image_draw_blended(locals.resource_id_candidate, source_y,
                                                   (short)byte_count, 0xfa, (short)height, 0, 0,
                                                   canvas_next, 0, 0x50);
                                inventory_draw_item_entry(source_y, (short)byte_count, 0xfa,
                                                          (short)height, locals.item_id[0],
                                                          canvas_next, '\x02', (uint8_t)resource_id,
                                                          0, '\0');
                            }
                            (*h1_gui->canvas_copy)(0, canvas_next);
                        }
                    }
                continue_trade_5:
                    resource_id = 0;
                } while (locals.saved_value_converted != 0);
                height = 0;
                do {
                    if (*(uint32_t *)(height + allocation) != 0) {
                        (*h1_gui->heap_release)(*(uint32_t *)(height + allocation));
                    }
                    resource_id = resource_id + 1 & 0xff;
                    height = resource_id << 2;
                } while (resource_id < 100);
                text = &g_image_is_decoded + locals.resource_id;
                (*h1_gui->heap_release)(allocation);
                image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0,
                                   0x28);
                script_run_resource(99, '\x01', 0x2a);
                image_draw((uint32_t)g_selected_resource, k_network_trade_data,
                           k_network_trade_data_next, k_network_trade_data_previous,
                           k_network_trade_data_candidate, 0, 0, canvas_next, 0);
                (*h1_gui->text_draw_mode)((int)((k_network_trade_data + 0x1e) * 0x10000) >> 0x10,
                                          (int)((k_network_trade_data_next + 10) * 0x10000) >> 0x10,
                                          0x83c6b980, canvas_next, 1);
                (*h1_gui->canvas_copy)(0, canvas_next);
                (*h1_gui->canvas_release)(canvas);
                (*h1_gui->canvas_release)(canvas_next);
                if (*text != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                    *text = '\0';
                }
                text = &g_image_is_decoded + locals.resource_id_next;
                if (*text != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                    *text = '\0';
                }
                text = &g_image_is_decoded + locals.resource_id_previous;
                if (*text != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + locals.resource_id_previous * 0xc));
                    *text = '\0';
                }
                text = &g_image_is_decoded + locals.image_descriptor;
                if (*text != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + locals.image_descriptor * 0xc));
                    *text = '\0';
                }
                text = &g_image_is_decoded + locals.resource_id_candidate;
                if (*text != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                    *text = '\0';
                }
                text = &g_image_is_decoded + locals.digit_resource;
                if (*text != '\0') {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images + locals.digit_resource * 0xc));
                    *text = '\0';
                }
            }
        }
    }
    return locals.saved_value;
}

/**
 * 分配交易记录并发起物品报价。
 */
uint32_t trade_begin_offer(int trade_record)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            int trade_record[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), trade_record) == 0, "local record offset");
    uint32_t item_id;
    uint32_t item_id_next;
    uint32_t trade_value;
    uint32_t *trade_value_next;

    item_id = item_id_find_free(-0x7c33f040, 100);
    trade_value_next = &g_item_extra_records + item_id;
    if (item_id == 0) {
        item_id_next = dialog_notice_show(0x83c6b990, 100, 0);
    } else {
        trade_value = item_extra_record_allocate();
        *trade_value_next = trade_value;
        item_id_next = 0;
        if (trade_value != 0) {
            item_id_mark_used(-0x7c33f040, item_id);
            item_id_next =
                trade_offer_send_dialog(0, *trade_value_next, item_id, locals.trade_record);
            if (item_id_next >> 0x10 == 0) {
                *(int *)(trade_record + 4) = *(int *)(trade_record + 4) - locals.trade_record[0];
                if ((item_id_next & 0xffff) < 15000) {
                    item_id_release(-0x7c33f040, item_id);
                    (*h1_gui->heap_release)(*trade_value_next);
                    *trade_value_next = 0;
                }
                item_id_next = equipment_equip_item(trade_record, (uint16_t)item_id_next, '\x01');
            } else {
                item_id_release(-0x7c33f040, item_id);
                item_id_next = (*h1_gui->heap_release)(*trade_value_next);
                *trade_value_next = 0;
            }
        }
    }
    return item_id_next;
}

/**
 * 处理接收后的物品转移及容器更新。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t trade_complete_purchase(int actor_address, uint16_t item_id, int trade_flags)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            int trade_flags[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), trade_flags) == 0, "local record offset");
    uint32_t trade_term;
    uint32_t trade_value;

    trade_term = 0;
    if ((trade_flags != 0) &&
        (trade_term = trade_receive(item_id, trade_flags, (uint32_t)locals.trade_flags),
         trade_term == 0)) {
        inventory_remove_item_by_id(actor_address, item_id, 1, 1);
        trade_term = *(int *)(actor_address + 4) + locals.trade_flags[0];
        trade_value = 999999999;
        if (trade_term < 1000000000) {
            trade_value = trade_term;
        }
        *(uint32_t *)(actor_address + 4) = trade_value;
    }
    return trade_term;
}
