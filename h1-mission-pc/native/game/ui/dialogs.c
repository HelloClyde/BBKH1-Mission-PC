/** @file dialogs.c
 * ui/dialogs：按职责组织的原生 C 实现。
 */
#include "game/ui/dialogs.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"

static uint32_t dialog_wait_message_event(int wait_mode);

/**
 * 绘制确认窗口并返回用户选择。
 */
int dialog_confirm_run(uint32_t message)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[160];
        struct __attribute__((packed)) {
            uint8_t padding_before_source_y[80];
            int source_y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[92];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[96];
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
            uint8_t padding_before_resource_id[84];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[88];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            int event;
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
            uint8_t padding_before_saved_value_limit[4];
            uint32_t saved_value_limit;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), source_y) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 92, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 88, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 10,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 4, "local record offset");
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t y;
    int dialog_term;
    int dialog_term_next;
    char *dialog_term_previous;
    uint32_t y_next;
    uint32_t x;
    uint32_t x_next;
    uint32_t x_previous;

    canvas = (*h1_gui->canvas_create)();
    locals.source_y = 0xff;
    if (canvas != 0) {
        canvas_next = (*h1_gui->canvas_create)();
        locals.source_y = 0xff;
        if (canvas_next != 0) {
            (*h1_gui->text_foreground_set)(0xffffff, canvas);
            locals.source_y = 0xff;
            (*h1_gui->text_background_set)(0, canvas);
            locals.saved_value = 1;
            locals.saved_value_next = 1;
            (*h1_gui->font_select)(0, canvas);
            (*h1_gui->text_foreground_set)(0xffffff, canvas_next);
            (*h1_gui->text_background_set)(0, canvas_next);
            (*h1_gui->font_select)(0, canvas_next);
            (*h1_gui->canvas_copy)(canvas, 0);
            (*h1_gui->canvas_copy)(canvas_next, canvas);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_next);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            y = string_length((char *)message);
            x_previous = (int)(((uint32_t)k_ui_dialogs_data_limit +
                                ((int)((y & 0xff) * -6 + 0xc4) >> 1) + 0xc) *
                               0x10000) >>
                         0x10;
            y = (int)((k_ui_dialogs_data_part + 0xf) * 0x10000) >> 0x10;
            script_run_resource(99, '\x01', 0x17);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x18);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 2) {
                    dialog_term = (int)locals.saved_value_previous;
                    dialog_term_next = (int)locals.saved_value_candidate;
                    locals.saved_value_next = 1;
                    if ((((((int)(short)k_ui_dialogs_data_limit + (int)k_ui_dialogs_data_converted <
                            dialog_term) &&
                           (dialog_term < (int)(short)k_ui_dialogs_data_limit +
                                              (int)k_ui_dialogs_data_converted +
                                              (int)k_ui_dialogs_data_2)) &&
                          ((int)(short)k_ui_dialogs_data_part + (int)k_ui_dialogs_data_remaining <
                           dialog_term_next)) &&
                         (locals.source_y = 0,
                          dialog_term_next < (int)(short)k_ui_dialogs_data_part +
                                                 (int)k_ui_dialogs_data_remaining +
                                                 (int)k_ui_dialogs_data_3)) ||
                        ((((int)(short)k_ui_dialogs_data_limit + (int)k_ui_dialogs_data_4 <
                               dialog_term &&
                           (dialog_term < (int)(short)k_ui_dialogs_data_limit +
                                              (int)k_ui_dialogs_data_4 +
                                              (int)k_ui_dialogs_data_6)) &&
                          (((int)(short)k_ui_dialogs_data_part + (int)k_ui_dialogs_data_5 <
                                dialog_term_next &&
                            (locals.source_y = 1,
                             dialog_term_next < (int)(short)k_ui_dialogs_data_part +
                                                    (int)k_ui_dialogs_data_5 +
                                                    (int)k_ui_dialogs_data_7))))))
                        break;
                    locals.source_y = 0xff;
                } else if (locals.event < 3) {
                    dialog_term = (int)locals.saved_value_previous;
                    if (locals.event == 1) {
                        dialog_term_next = (int)locals.saved_value_candidate;
                        if ((((int)(short)k_ui_dialogs_data_limit +
                                  (int)k_ui_dialogs_data_converted <
                              dialog_term) &&
                             (dialog_term < (int)(short)k_ui_dialogs_data_limit +
                                                (int)k_ui_dialogs_data_converted +
                                                (int)k_ui_dialogs_data_2)) &&
                            (((int)(short)k_ui_dialogs_data_part +
                                      (int)k_ui_dialogs_data_remaining <
                                  dialog_term_next &&
                              (dialog_term_next < (int)(short)k_ui_dialogs_data_part +
                                                      (int)k_ui_dialogs_data_remaining +
                                                      (int)k_ui_dialogs_data_3)))) {
                            audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                            locals.source_y = 0;
                            locals.saved_value_next = 1;
                        } else if (((((int)(short)k_ui_dialogs_data_limit +
                                          (int)k_ui_dialogs_data_4 <
                                      dialog_term) &&
                                     (dialog_term < (int)(short)k_ui_dialogs_data_limit +
                                                        (int)k_ui_dialogs_data_4 +
                                                        (int)k_ui_dialogs_data_6)) &&
                                    ((int)(short)k_ui_dialogs_data_part + (int)k_ui_dialogs_data_5 <
                                     dialog_term_next)) &&
                                   (dialog_term_next < (int)(short)k_ui_dialogs_data_part +
                                                           (int)k_ui_dialogs_data_5 +
                                                           (int)k_ui_dialogs_data_7)) {
                            audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                            locals.source_y = 1;
                            locals.saved_value_next = 1;
                        } else {
                            locals.source_y = 0xff;
                        }
                    }
                } else if (locals.event == 0x12) {
                    if (locals.saved_value_limit == 1) {
                        locals.source_y = 0;
                    continue_dialogs:
                        locals.saved_value = 0;
                    } else if (locals.saved_value_limit == 0x1c) {
                        locals.source_y = 1;
                        goto continue_dialogs;
                    }
                    audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                }
                if ((locals.event == 0x10) &&
                    ((uint32_t)g_ui_dialogs_state_next == (locals.saved_value_limit & 0xffff))) {
                    screenshot_capture();
                }
                if (locals.saved_value_next == 1) {
                    locals.saved_value_next = 0;
                    (*h1_gui->canvas_copy)(canvas_next, canvas);
                    image_draw(locals.resource_id, k_ui_dialogs_data_limit, k_ui_dialogs_data_part,
                               k_ui_dialogs_data_saved, k_ui_dialogs_data_scaled, 0, 0, canvas_next,
                               0);
                    (*h1_gui->text_foreground_set)(0, canvas_next);
                    y_next = (int)((y - 1) * 0x10000) >> 0x10;
                    x_next = (int)((x_previous - 1) * 0x10000) >> 0x10;
                    (*h1_gui->text_draw_mode)(x_next, y_next, message, canvas_next, 1);
                    (*h1_gui->text_draw_mode)(x_previous, y_next, message, canvas_next, 1);
                    x = (int)((x_previous + 1) * 0x10000) >> 0x10;
                    (*h1_gui->text_draw_mode)(x, y_next, message, canvas_next, 1);
                    (*h1_gui->text_draw_mode)(x_next, y, message, canvas_next, 1);
                    (*h1_gui->text_draw_mode)(x, y, message, canvas_next, 1);
                    y_next = (int)((y + 1) * 0x10000) >> 0x10;
                    (*h1_gui->text_draw_mode)(x_next, y_next, message, canvas_next, 1);
                    (*h1_gui->text_draw_mode)(x_previous, y_next, message, canvas_next, 1);
                    (*h1_gui->text_draw_mode)(x, y_next, message, canvas_next, 1);
                    (*h1_gui->text_foreground_set)(0x16d0fe, canvas_next);
                    (*h1_gui->text_draw_mode)(x_previous, y, message, canvas_next, 1);
                    if (locals.source_y != 0xff) {
                        image_draw(locals.resource_id_next,
                                   k_ui_dialogs_data_limit +
                                       (&k_ui_dialogs_data_converted)[locals.source_y * 4],
                                   k_ui_dialogs_data_part +
                                       (&k_ui_dialogs_data_remaining)[locals.source_y * 4],
                                   (&k_ui_dialogs_data_2)[locals.source_y * 4],
                                   (&k_ui_dialogs_data_3)[locals.source_y * 4], 0,
                                   (short)locals.source_y +
                                       (&k_ui_dialogs_data_3)[locals.source_y * 4] *
                                           (short)locals.source_y,
                                   canvas_next, 0);
                    }
                    (*h1_gui->canvas_copy)(0, canvas_next);
                }
            } while (locals.saved_value != 0);
            dialog_term_previous = &g_image_is_decoded + locals.resource_id;
            (*h1_gui->canvas_copy)(0, canvas);
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if (*dialog_term_previous != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *dialog_term_previous = '\0';
            }
            dialog_term_previous = &g_image_is_decoded + locals.resource_id_next;
            if (*dialog_term_previous != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *dialog_term_previous = '\0';
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2715);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2717);
        }
    }
    return locals.source_y;
}

/**
 * 绘制消息窗口并等待用户确认。
 */
uint32_t dialog_message_run(uint32_t message)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[160];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[80];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[92];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[96];
            int saved_value_previous;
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
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[8];
            short saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[10];
            short saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[4];
            uint32_t saved_value_part;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 92, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 88, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 4, "local record offset");
    uint32_t canvas;
    uint32_t canvas_next;
    uint32_t x;
    char *dialog_term;
    uint32_t y;
    uint32_t x_next;
    uint32_t x_previous;
    uint32_t y_next;

    canvas = (*h1_gui->canvas_create)();
    if ((canvas == 0) || (canvas_next = (*h1_gui->canvas_create)(), canvas_next == 0)) {
        canvas = 0;
    } else {
        (*h1_gui->text_foreground_set)(0xffffff, canvas);
        locals.saved_value = 0xff;
        (*h1_gui->text_background_set)(0, canvas);
        locals.saved_value_next = 1;
        locals.saved_value_previous = 1;
        (*h1_gui->font_select)(0, canvas);
        (*h1_gui->text_foreground_set)(0xffffff, canvas_next);
        (*h1_gui->text_background_set)(0, canvas_next);
        (*h1_gui->font_select)(0, canvas_next);
        (*h1_gui->canvas_copy)(canvas, 0);
        (*h1_gui->canvas_copy)(canvas_next, canvas);
        audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
        audio_read_sample_descriptor(0x2717, locals.sample_descriptor_next);
        audio_play_sample(4, locals.sample_descriptor, 1, 1);
        x = string_length((char *)message);
        x = (int)(((uint32_t)k_ui_dialogs_data_16 + ((int)((x & 0xff) * -6 + 200) >> 1) + 0xc) *
                  0x10000) >>
            0x10;
        y_next = (int)((k_ui_dialogs_data_17 + 0x14) * 0x10000) >> 0x10;
        script_run_resource(99, '\x01', 0x3e);
        locals.resource_id = (uint32_t)g_selected_resource;
        script_run_resource(99, '\x01', 0x3f);
        locals.resource_id_next = (uint32_t)g_selected_resource;
        do {
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            if (locals.event == 2) {
                locals.saved_value_previous = 1;
                if (((((short)k_ui_dialogs_data_16 + 0x55 < (int)locals.saved_value_candidate) &&
                      ((int)locals.saved_value_candidate < (short)k_ui_dialogs_data_16 + 0x86)) &&
                     ((short)k_ui_dialogs_data_17 + 0x2f < (int)locals.saved_value_limit)) &&
                    ((int)locals.saved_value_limit < (short)k_ui_dialogs_data_17 + 0x49))
                    break;
                locals.saved_value = 0xff;
            } else if (locals.event < 3) {
                if (locals.event == 1) {
                    if ((((short)k_ui_dialogs_data_16 + 0x55 < (int)locals.saved_value_candidate) &&
                         ((int)locals.saved_value_candidate <
                          (short)k_ui_dialogs_data_16 + 0x86)) &&
                        (((short)k_ui_dialogs_data_17 + 0x2f < (int)locals.saved_value_limit &&
                          ((int)locals.saved_value_limit < (short)k_ui_dialogs_data_17 + 0x49)))) {
                        audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                        locals.saved_value = 0;
                        locals.saved_value_previous = 1;
                    } else {
                        locals.saved_value = 0xff;
                    }
                }
            } else if (locals.event == 0x12) {
                if ((locals.saved_value_part == 1) || (locals.saved_value_part == 0x1c)) {
                    locals.saved_value_next = 0;
                }
                audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
            }
            if ((locals.event == 0x10) &&
                ((uint32_t)g_ui_dialogs_state_next == (locals.saved_value_part & 0xffff))) {
                screenshot_capture();
            }
            if (locals.saved_value_previous == 1) {
                locals.saved_value_previous = 0;
                (*h1_gui->canvas_copy)(canvas_next, canvas);
                image_draw(locals.resource_id, k_ui_dialogs_data_16, k_ui_dialogs_data_17,
                           k_ui_dialogs_data_18, k_ui_dialogs_data_19, 0, 0, canvas_next, 0);
                image_draw(locals.resource_id_next, k_ui_dialogs_data_16 + 0x55,
                           k_ui_dialogs_data_17 + 0x2f, 0x32, 0x1b, k_ui_dialogs_data_12,
                           k_ui_dialogs_data_13, canvas_next, 1);
                (*h1_gui->text_foreground_set)(0, canvas_next);
                y = (int)((y_next - 1) * 0x10000) >> 0x10;
                x_previous = (int)((x - 1) * 0x10000) >> 0x10;
                (*h1_gui->text_draw_mode)(x_previous, y, message, canvas_next, 1);
                (*h1_gui->text_draw_mode)(x, y, message, canvas_next, 1);
                x_next = (int)((x + 1) * 0x10000) >> 0x10;
                (*h1_gui->text_draw_mode)(x_next, y, message, canvas_next, 1);
                (*h1_gui->text_draw_mode)(x_previous, y_next, message, canvas_next, 1);
                (*h1_gui->text_draw_mode)(x_next, y_next, message, canvas_next, 1);
                y = (int)((y_next + 1) * 0x10000) >> 0x10;
                (*h1_gui->text_draw_mode)(x_previous, y, message, canvas_next, 1);
                (*h1_gui->text_draw_mode)(x, y, message, canvas_next, 1);
                (*h1_gui->text_draw_mode)(x_next, y, message, canvas_next, 1);
                (*h1_gui->text_foreground_set)(0x16d0fe, canvas_next);
                (*h1_gui->text_draw_mode)(x, y_next, message, canvas_next, 1);
                if (locals.saved_value != 0xff) {
                    image_draw(locals.resource_id_next, k_ui_dialogs_data_16 + 0x55,
                               k_ui_dialogs_data_17 + 0x2f, 0x32, 0x1b, k_ui_dialogs_data_14,
                               k_ui_dialogs_data_15, canvas_next, 1);
                }
                (*h1_gui->canvas_copy)(0, canvas_next);
            }
        } while (locals.saved_value_next != 0);
        dialog_term = &g_image_is_decoded + locals.resource_id;
        (*h1_gui->canvas_copy)(0, canvas);
        (*h1_gui->canvas_release)(canvas);
        (*h1_gui->canvas_release)(canvas_next);
        if (*dialog_term != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
            *dialog_term = '\0';
        }
        dialog_term = &g_image_is_decoded + locals.resource_id_next;
        if (*dialog_term != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
            *dialog_term = '\0';
        }
        audio_play_sample(4, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
        resource_release(0x2715);
        audio_play_sample(5, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
        canvas = resource_release(0x2717);
    }
    return canvas;
}

/**
 * 按窗口宽度计算换行后的文本尺寸。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
char text_measure_wrapped_lines(short left, uint32_t reserved, short right, uint32_t reserved_4,
                                int text, char font_kind)
{
    char dialog_result;
    uint32_t text_length;
    short layout_position;
    int layout_position_next;
    int layout_position_previous;
    uint32_t draw_value;
    uint32_t masked_value;
    char dialog_flag;
    int layout_position_candidate;
    int layout_position_limit;
    int layout_position_part;

    layout_position_candidate = (int)left;
    dialog_flag = '\0';
    masked_value = 0;
    dialog_result = '\0';
    if (text != 0) {
        layout_position_next = layout_position_candidate;
        if (font_kind == '\0') {
            layout_position_part = 0xc;
            layout_position_limit = 6;
        } else if (font_kind == '\x03') {
            layout_position_part = 0x10;
            layout_position_limit = 8;
        }
        while (true) {
            text_length = string_length((char *)text);
            layout_position_previous = layout_position_next + layout_position_part;
            layout_position_next = layout_position_next + layout_position_limit;
            draw_value = masked_value + 2;
            if (text_length < masked_value)
                break;
            if (*(char *)(text + masked_value) < '\0') {
                if (right < layout_position_previous) {
                    layout_position_previous = layout_position_candidate + layout_position_part;
                    dialog_flag = dialog_flag + '\x01';
                }
                layout_position = (short)layout_position_previous;
            } else {
                if (right < layout_position_next) {
                    layout_position_next = layout_position_candidate + layout_position_limit;
                    dialog_flag = dialog_flag + '\x01';
                }
                layout_position = (short)layout_position_next;
                draw_value = masked_value + 1;
            }
            masked_value = draw_value & 0xffff;
            layout_position_next = (int)layout_position;
        }
        dialog_result = dialog_flag + '\x01';
    }
    return dialog_result;
}

/**
 * 在指定矩形内分行绘制文本。
 * @param canvas 目标画布编号。
 */
uint32_t text_draw_wrapped(short left, short top, short right, short bottom, int text,
                           uint8_t align, uint32_t canvas, char transparent, uint32_t line_spacing)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_y[8];
            uint32_t y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[12];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[20];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[24];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[28];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[16];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), y) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 28,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    short layout_position;
    uint32_t text_length;
    uint8_t *dialog_term;
    int dialog_term_next;
    uint32_t dialog_index;
    uint32_t draw_value;
    uint32_t x;
    uint32_t dialog_term_previous;
    int dialog_term_candidate;
    uint32_t dialog_index_next;
    int layout_position_next;

    text_length = (uint32_t)align;
    draw_value = (uint32_t)left;
    locals.y = (uint32_t)top;
    locals.saved_value = (int)bottom;
    layout_position_next = (int)right;
    dialog_index_next = 0;
    dialog_index = 0;
    if (text != 0) {
        if (transparent == '\0') {
            locals.saved_value_next = 0xc;
            locals.saved_value_previous = 6;
            locals.saved_value_candidate = 0xd;
        } else if (transparent == '\x03') {
            locals.saved_value_next = 0x10;
            locals.saved_value_previous = 8;
            locals.saved_value_candidate = 0x10;
        }
        dialog_term_candidate = locals.y + locals.saved_value_candidate;
        x = draw_value;
        dialog_term_previous = draw_value;
        locals.saved_value_limit = text_length;
        while (true) {
            text_length = string_length((char *)text);
            text_length = (uint32_t)(text_length < dialog_index);
            if (text_length != 0)
                break;
            bytes_fill(locals.record_buffer, '\0', 3);
            dialog_term = (uint8_t *)(text + dialog_index);
            layout_position = (short)dialog_term_candidate;
            if ((char)*dialog_term < '\0') {
                if (dialog_index_next < locals.saved_value_limit) {
                    dialog_term_next = dialog_term_previous + locals.saved_value_next;
                    if (layout_position_next < dialog_term_next) {
                        dialog_index_next = dialog_index_next + 1 & 0xff;
                        dialog_index = dialog_index - 2 & 0xffff;
                        dialog_term_next =
                            ((int)((draw_value - locals.saved_value_next) * 0x10000) >> 0x10) +
                            locals.saved_value_next;
                    }
                    dialog_term_previous = (uint32_t)(short)dialog_term_next;
                } else {
                    dialog_term_next = x + locals.saved_value_next;
                    if (layout_position_next < dialog_term_next) {
                        dialog_term_candidate =
                            dialog_term_candidate + locals.saved_value_candidate;
                        locals.y = (uint32_t)layout_position;
                        if (locals.saved_value < dialog_term_candidate) {
                            return locals.y;
                        }
                        dialog_index_next = dialog_index_next + 1 & 0xff;
                        dialog_term_next = draw_value + locals.saved_value_next;
                        x = draw_value;
                    }
                    bytes_copy_forward(locals.record_buffer, dialog_term, 2);
                    (*h1_gui->text_draw_mode)(x, locals.y, (uint32_t)locals.record_buffer, canvas,
                                              line_spacing);
                    x = (uint32_t)(short)dialog_term_next;
                }
                dialog_index = dialog_index + 2;
            } else {
                if (dialog_index_next < locals.saved_value_limit) {
                    dialog_term_next = dialog_term_previous + locals.saved_value_previous;
                    if (layout_position_next < dialog_term_next) {
                        dialog_index_next = dialog_index_next + 1 & 0xff;
                        dialog_index = dialog_index - 1 & 0xffff;
                        dialog_term_next =
                            ((int)((draw_value - locals.saved_value_previous) * 0x10000) >> 0x10) +
                            locals.saved_value_previous;
                    }
                    dialog_term_previous = dialog_term_next * 0x10000 >> 0x10;
                } else {
                    dialog_term_next = x + locals.saved_value_previous;
                    if (layout_position_next < dialog_term_next) {
                        dialog_term_candidate =
                            dialog_term_candidate + locals.saved_value_candidate;
                        locals.y = (uint32_t)layout_position;
                        if (locals.saved_value < dialog_term_candidate) {
                            return locals.y;
                        }
                        dialog_index_next = dialog_index_next + 1 & 0xff;
                        dialog_term_next = draw_value + locals.saved_value_previous;
                        x = draw_value;
                    }
                    bytes_copy_forward(locals.record_buffer, dialog_term, 1);
                    (*h1_gui->text_draw_mode)(x, locals.y, (uint32_t)locals.record_buffer, canvas,
                                              line_spacing);
                    x = (uint32_t)(short)dialog_term_next;
                }
                dialog_index = dialog_index + 1;
            }
            dialog_index = dialog_index & 0xffff;
        }
    }
    return text_length;
}

/**
 * 显示带滚动文本的通用内容面板。
 */
uint32_t dialog_text_panel_run(uint32_t text)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint16_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    char dialog_flag;
    uint32_t canvas;
    uint32_t inherited_result;
    uint32_t resource_id;
    uint32_t dialog_index;
    uint16_t dialog_index_next;
    uint32_t align;

    canvas = (*h1_gui->canvas_create)();
    dialog_index = 0;
    if (canvas != 0) {
        align = 0;
        (*h1_gui->text_background_set)(0xffffff, canvas);
        dialog_index_next = 0;
        dialog_index = 1;
        (*h1_gui->text_foreground_set)(0, canvas);
        condition_met = true;
        (*h1_gui->font_select)(0, canvas);
        (*h1_gui->canvas_copy)(canvas, 0);
        script_run_resource(99, '\x01', 0x2b);
        resource_id = (uint32_t)g_selected_resource;
        image_draw(resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0);
        dialog_flag =
            text_measure_wrapped_lines(k_ui_dialogs_data_8, (int)k_ui_dialogs_data_9,
                                       k_ui_dialogs_data_10, (int)k_ui_dialogs_data_11, text, '\0');
        do {
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            if (locals.event == 0x10)
                break;
            if (locals.event < 0x11) {
                if (locals.event == 1) {
                    condition_met = false;
                }
            } else if (locals.event == 0x144) {
                if (dialog_index % 10 == 0) {
                    dialog_index_next = dialog_index_next + 1 & 0xff;
                    dialog_index = 1;
                    if (dialog_index_next == 0x10) {
                        align = align + 1 & 0xff;
                        dialog_index_next = 0;
                    }
                    image_draw(resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0);
                    text_draw_wrapped(k_ui_dialogs_data_8, k_ui_dialogs_data_9 - dialog_index_next,
                                      k_ui_dialogs_data_10, k_ui_dialogs_data_11, text,
                                      (uint8_t)align, canvas, '\x03', 1);
                    image_draw(resource_id, 0, 0, 0x1e0, k_ui_dialogs_data_9, 0, 0, canvas, 0);
                    image_draw(resource_id, 0, 0xf8, 0x1e0, 0x18, 0, 0xf8, canvas, 0);
                    (*h1_gui->canvas_copy)(0, canvas);
                    if (CONCAT31(inherited_result, dialog_flag) <= align)
                        break;
                } else {
                    dialog_index = dialog_index + 1 & 0xffff;
                }
            }
        } while (condition_met);
        if ((locals.event == 0x10) && (g_ui_dialogs_state_next == locals.saved_value)) {
            screenshot_capture();
        }
        dialog_index = (*h1_gui->canvas_release)(canvas);
        if ((&g_image_is_decoded)[resource_id] != '\0') {
            dialog_index =
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
            (&g_image_is_decoded)[resource_id] = '\0';
        }
    }
    return dialog_index;
}

/**
 * 替换脚本或对话文本中的格式占位内容。
 */
uint32_t text_replace_tokens(char *text, int substitutions)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    uint8_t dialog_term;
    bool condition_met;
    int dialog_term_next;
    uint8_t *dialog_term_previous;
    uint32_t dialog_term_candidate;
    uint32_t dialog_index;
    uint32_t masked_value;
    uint32_t dialog_index_next;

    dialog_index = 0;
    dialog_index_next = 0;
    condition_met = false;
    dialog_term = *text;
    dialog_term_candidate = 0;
    dialog_term_previous = (uint8_t *)text;
    while (dialog_term != '\0') {
        dialog_term = *dialog_term_previous;
        dialog_term_next = dialog_index_next * 4;
        if ((((dialog_term == ' ') || (dialog_term == '\t')) || (dialog_term == ',')) ||
            (masked_value = dialog_term_candidate + 1 & 0xffff, dialog_term == ';')) {
            masked_value = 0;
            if (condition_met) {
                dialog_term_candidate = string_to_decimal((uint32_t)locals.record_buffer);
                dialog_index_next = dialog_index_next + 1 & 0xff;
                *(uint32_t *)(dialog_term_next + substitutions) = dialog_term_candidate;
            }
            condition_met = false;
            bytes_fill(locals.record_buffer, '\0', 10);
        } else {
            condition_met = true;
            locals.record_buffer[dialog_term_candidate] = dialog_term;
        }
        dialog_index = dialog_index + 1 & 0xffff;
        dialog_term_previous = (uint8_t *)(text + dialog_index);
        dialog_term_candidate = masked_value;
        dialog_term = *dialog_term_previous;
    }
    dialog_index = 1;
    if (condition_met) {
        dialog_index = string_to_decimal((uint32_t)locals.record_buffer);
        *(uint32_t *)(dialog_index_next * 4 + substitutions) = dialog_index;
    }
    return dialog_index;
}

/**
 * 等待确认或取消输入，并处理截图快捷键。
 */
uint32_t dialog_wait_confirmation(int wait_mode)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint16_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    uint32_t inherited_result;
    int dialog_index;

    if (wait_mode != 0) {
        condition_met = true;
        dialog_index = 0;
        do {
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            if ((locals.event == 0x144) &&
                (dialog_index = dialog_index + 1, dialog_index == wait_mode)) {
                condition_met = false;
            }
            inherited_result = (uint32_t)locals.saved_value;
            if ((locals.event == 0x10) && (g_ui_dialogs_state_next == inherited_result)) {
                inherited_result = screenshot_capture();
            }
        } while (condition_met);
    }
    return inherited_result;
}

/**
 * 等待一个有效按键或触屏事件。
 */
uint32_t dialog_wait_key(int wait_ticks)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint16_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    uint32_t dialog_term;

    condition_met = true;
    do {
        (*h1_gui->event_poll)((uint32_t)&locals.event);
        if (locals.event == 0x10) {
        continue_dialogs:
            condition_met = false;
        continue_dialogs_next:
            dialog_term = (uint32_t)locals.saved_value;
            if ((locals.event == 0x10) && (g_ui_dialogs_state_next == dialog_term)) {
                dialog_term = screenshot_capture();
            }
        } else {
            if (locals.event < 0x11) {
                if (locals.event == 1)
                    goto continue_dialogs;
                goto continue_dialogs_next;
            }
            if (locals.event != 0x144)
                goto continue_dialogs_next;
            if (wait_ticks < 1)
                goto continue_dialogs;
            wait_ticks = wait_ticks + -1;
            dialog_term = 0;
        }
        if (!condition_met) {
            return dialog_term;
        }
    } while (true);
}

/**
 * 等待提示窗口的确认事件。
 */
static uint32_t dialog_wait_message_event(int wait_mode)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint16_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    uint32_t event_available;

    condition_met = true;
    do {
        event_available = (*h1_gui->event_poll)((uint32_t)&locals.event);
        if (wait_mode == 0) {
            if (locals.event == 1)
                goto continue_dialogs;
            if (locals.event == 0x10) {
                condition_met = false;
                goto continue_dialogs_next;
            }
        } else {
            if (locals.event == 0x10) {
            continue_dialogs:
                condition_met = false;
            } else if (locals.event < 0x11) {
                if (locals.event == 1)
                    goto continue_dialogs;
            } else {
                event_available = 0x144;
                if (locals.event == 0x144) {
                    wait_mode = wait_mode + -1;
                    if (wait_mode == 0) {
                        condition_met = false;
                    }
                    goto continue_dialogs_previous;
                }
            }
        continue_dialogs_next:
            event_available = (uint32_t)locals.saved_value;
            if ((locals.event == 0x10) && (g_ui_dialogs_state_next == event_available)) {
                event_available = screenshot_capture();
            }
        }
    continue_dialogs_previous:
        if (!condition_met) {
            return event_available;
        }
    } while (true);
}

/**
 * 绘制短消息提示并播放提示音。
 */
uint32_t dialog_notice_show(uint32_t message, uint32_t delay_ticks, uint32_t wait_mode)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            int sample_descriptor[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 0, "local record offset");
    uint32_t canvas;
    int text_length;
    int layout_position;

    canvas = (*h1_gui->canvas_create)();
    if (canvas == 0) {
        canvas = 0;
    } else {
        (*h1_gui->font_select)(0, canvas);
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->canvas_copy)(canvas, wait_mode);
        audio_read_sample_descriptor(0x2717, locals.sample_descriptor);
        audio_play_sample(1, locals.sample_descriptor, 1, 1);
        text_length = string_length((char *)message);
        text_length = text_length * 0x60000 + 0x100000 >> 0x10;
        layout_position = 0x1e0 - text_length >> 1;
        image_draw_blended((uint32_t)g_ui_dialogs_state,
                           (short)((uint32_t)((layout_position + -1) * 0x10000) >> 0x10), 0x4f,
                           (short)((uint32_t)((text_length + 2) * 0x10000) >> 0x10), 0x22, 0, 0,
                           wait_mode, 0, 0x28);
        (*h1_gui->rectangle_fill)((layout_position + 2) * 0x10000 >> 0x10, 0x52,
                                  (layout_position + text_length + -3) * 0x10000 >> 0x10, 0x6d, 0,
                                  wait_mode);
        (*h1_gui->text_draw)((layout_position + 8) * 0x10000 >> 0x10, 0x5a, message, wait_mode);
        if (wait_mode != 0) {
            (*h1_gui->canvas_copy)(0, wait_mode);
        }
        dialog_wait_message_event(delay_ticks);
        (*h1_gui->canvas_copy)(wait_mode, canvas);
        (*h1_gui->canvas_release)(canvas);
        audio_play_sample(1, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
        canvas = resource_release(0x2717);
    }
    return canvas;
}

/**
 * 绘制通用选项窗口，返回选中的条目。
 */
uint32_t dialog_choice_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[104];
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[16];
            int sample_descriptor[8];
        };
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint32_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    uint32_t canvas;
    uint32_t resource_id;
    uint32_t resource_id_next;

    canvas = (*h1_gui->canvas_create)();
    if (canvas == 0) {
        canvas = 0;
    } else {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        condition_met = true;
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->font_select)(0, canvas);
        (*h1_gui->canvas_copy)(canvas, 0);
        audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
        audio_play_sample(4, locals.sample_descriptor, 1, 1);
        script_run_resource(99, '\x01', 0x2e);
        resource_id_next = (uint32_t)g_selected_resource;
        image_draw_blended(resource_id_next, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 1, 0x3c);
        script_run_resource(99, '\x01', 9);
        resource_id = (uint32_t)g_selected_resource;
        image_draw(resource_id, k_ui_dialogs_data, k_ui_dialogs_data_next, 0x1a, 0x12,
                   k_ui_dialogs_data_previous, k_ui_dialogs_data_candidate, canvas, 1);
        (*h1_gui->canvas_copy)(0, canvas);
        do {
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            if (locals.event == 2) {
                if (((0x2f < (int)(short)locals.event_position - 0x1adU) ||
                     ((int)locals.event_position >> 0x10 < 3)) ||
                    (0x1b < (int)locals.event_position >> 0x10))
                    goto continue_dialogs;
                locals.event = 0x10;
                locals.saved_value = 1;
                (*h1_gui->event_post)(0x10, 1, locals.event_position);
            } else if (locals.event == 0x10) {
                if ((locals.saved_value == 1) || (locals.saved_value == 0x1c)) {
                    condition_met = false;
                }
            continue_dialogs:
                if ((locals.event == 0x10) &&
                    ((uint32_t)g_ui_dialogs_state_next == (locals.saved_value & 0xffff))) {
                    screenshot_capture();
                }
            }
        } while (condition_met);
        (*h1_gui->canvas_release)(canvas);
        if ((&g_image_is_decoded)[resource_id_next] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_next * 0xc));
            (&g_image_is_decoded)[resource_id_next] = '\0';
        }
        if ((&g_image_is_decoded)[resource_id] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
            (&g_image_is_decoded)[resource_id] = '\0';
        }
        audio_play_sample(4, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
        canvas = resource_release(0x2715);
    }
    return canvas;
}

/**
 * 等待关闭消息窗口的输入事件。
 */
uint32_t dialog_wait_dismissal(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint32_t event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint16_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    bool condition_met;
    uint32_t dialog_term;

    condition_met = true;
    do {
        (*h1_gui->event_poll)((uint32_t)&locals.event);
        dialog_term = locals.event;
        if ((locals.event == 0x10) || (locals.event == 1)) {
            condition_met = false;
            if ((locals.event == 0x10) && (dialog_term = (uint32_t)locals.saved_value,
                                           g_ui_dialogs_state_next == dialog_term)) {
                dialog_term = screenshot_capture();
            }
        }
    } while (condition_met);
    return dialog_term;
}
