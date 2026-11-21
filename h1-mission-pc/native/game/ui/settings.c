/** @file settings.c
 * ui/settings：按职责组织的原生 C 实现。
 */
#include "game/ui/settings.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/configuration.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/map_view_control.h"
#include "game/ui/settings_layout.h"
#include "game/ui/dialogs.h"
#include "platform/map_view.h"

/** 上移原显示页内容；原图空白背景以连续色调补齐，不拉伸字和按钮。 */
static void display_settings_relayout(uint32_t canvas, uint32_t page_resource)
{
    (*h1_gui->canvas_copy_region)(117, 47, 330, 160 - DISPLAY_SETTINGS_RISE,
                                 117, 47 + DISPLAY_SETTINGS_RISE, canvas, canvas);
    /* Match the replacement strip's boundary colour, then fade that correction
     * across the margin. Preserve its two-dimensional grain instead of
     * stretching one pixel row into visible vertical streaks. */
    SdlGameRuntime *runtime = &g_sdl_runtime;
    int width = display_width(runtime), height = display_height(runtime);
    int left = 117 * width / 480, right = 447 * width / 480;
    int top = (207 - DISPLAY_SETTINGS_RISE) * height / 272, bottom = 207 * height / 272;
    uint32_t *pixels = runtime->canvas_pixels[canvas];
    int colour_delta[3] = {0};
    for (int column = left; column < right; ++column)
        for (int channel = 0; channel < 3; ++channel)
            colour_delta[channel] += (pixels[(top - 1) * width + column] >> (channel * 8)) & 255;
    image_draw(page_resource, 117, 207 - DISPLAY_SETTINGS_RISE, 330,
               DISPLAY_SETTINGS_RISE, 117, 150, canvas, 0);
    for (int column = left; column < right; ++column)
        for (int channel = 0; channel < 3; ++channel)
            colour_delta[channel] -= (pixels[top * width + column] >> (channel * 8)) & 255;
    for (int row = top; row < bottom; ++row) {
        for (int column = left; column < right; ++column) {
            uint32_t colour = pixels[row * width + column], corrected = 0;
            for (int channel = 0; channel < 3; ++channel) {
                int value = ((colour >> (channel * 8)) & 255) +
                    colour_delta[channel] * (bottom - row) / ((right - left) * (bottom - top));
                if (value < 0) value = 0;
                if (value > 255) value = 255;
                corrected |= (uint32_t)value << (channel * 8);
            }
            pixels[row * width + column] = corrected;
        }
    }
}

/**
 * 处理声音、显示及控制设置页面，并保存用户配置。
 * 修改状态：g_audio_enabled, g_audio_volume, g_ui_settings_state_previous。
 */
uint32_t settings_dialog_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[328];
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[72];
            int sample_descriptor[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_next[104];
            int sample_descriptor_next[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_previous[136];
            int sample_descriptor_previous[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_candidate[168];
            int sample_descriptor_candidate[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor_limit[200];
            int sample_descriptor_limit[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor[16];
            uint16_t image_descriptor[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[232];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_image_descriptor_next[236];
            uint32_t image_descriptor_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[240];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[244];
            uint32_t destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[260];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[268];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[264];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_key_bindings[32];
            uint16_t key_bindings[20];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[252];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_top[256];
            uint32_t top;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[248];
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
            uint8_t padding_before_key_code[4];
            int key_code;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[24];
            uint8_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[25];
            uint8_t saved_value_scaled;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 104,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 136,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_candidate) == 168,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_limit) == 200,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 232, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), image_descriptor_next) == 236,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 240, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 244, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 260, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 268, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 264,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), key_bindings) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 252,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), top) == 256, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 248, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), key_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 25, "local record offset");
    bool condition_met;
    uint32_t canvas;
    uint32_t canvas_next;
    int shifted_value;
    H1GuiApi_event_post_Fn *draw_value;
    uint32_t channel;
    short source_x;
    int *sample_descriptor;
    short source_y;
    short destination_y;
    short destination_x;
    short width;
    short height;
    char *setting_term;
    uint32_t file_handle;
    int setting_term_next;
    int shifted_value_next;
    uint32_t setting_term_previous;
    uint32_t resource_id;

    int map_view_percent = g_sdl_runtime.display.map_view_percent;
    int map_view_pressed = 0;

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
            condition_met = true;
            (*h1_gui->text_foreground_set)(0x15f9fc, canvas_next);
            setting_term_previous = 0;
            (*h1_gui->text_background_set)(0, canvas_next);
            (*h1_gui->font_select)(0, canvas_next);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2713, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_previous);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_candidate);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_limit);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x30);
            locals.image_descriptor[0] = g_selected_resource;
            script_run_resource(99, '\x01', 0x31);
            locals.image_descriptor[1] = g_selected_resource;
            script_run_resource(99, '\x01', 0x2f);
            locals.image_descriptor[2] = g_selected_resource;
            script_run_resource(99, '\x01', 0x32);
            resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xf);
            locals.image_descriptor_next = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x35);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0, 0x28);
            locals.destination_x = 0xff;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            locals.saved_value = g_audio_enabled;
            locals.saved_value_next = (uint32_t)g_audio_volume;
            locals.saved_value_previous = g_ui_settings_state_previous;
            bytes_copy_forward((uint8_t *)locals.key_bindings, &g_core_session_state_saved, 0x22);
            locals.saved_value_candidate = 0;
            locals.top = 0xff;
            locals.saved_value_limit = 1;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (map_view_control_tab_event((const uint32_t *)&locals.event, &setting_term_previous)) {
                    locals.destination_x = locals.top = 0xff;
                    map_view_pressed = 0;
                    locals.saved_value_limit = 1;
                    goto continue_settings_part;
                }
                if (setting_term_previous == 1 &&
                    map_view_control_event((const uint32_t *)&locals.event, &map_view_percent, &map_view_pressed)) {
                    locals.saved_value_limit = 1;
                    goto continue_settings_part;
                }
                if (locals.event == 2) {
                    locals.saved_value_limit = 1;
                    setting_term_next = (int)(short)locals.saved_value_part;
                    shifted_value = (int)FIELD2(locals.saved_value_part, 2);
                    if (setting_term_previous == 1)
                        shifted_value = settings_display_pointer_y(setting_term_next, shifted_value);
                    locals.destination_x = 0xff;
                    if (setting_term_previous == 1) {
                        file_handle = 0;
                        shifted_value_next = 0;
                        do {
                            if ((((*(short *)((int)&k_ui_settings_data_4 + shifted_value_next) <
                                   setting_term_next) &&
                                  (setting_term_next <
                                   (int)*(short *)((int)&k_ui_settings_data_4 +
                                                   shifted_value_next) +
                                       (int)*(short *)((int)&k_ui_settings_data_6 +
                                                       shifted_value_next))) &&
                                 (*(short *)((int)&k_ui_settings_data_5 + shifted_value_next) <
                                  shifted_value)) &&
                                (shifted_value <
                                 (int)*(short *)((int)&k_ui_settings_data_5 + shifted_value_next) +
                                     (int)*(short *)((int)&k_ui_settings_data_7 +
                                                     shifted_value_next)))
                                break;
                            file_handle = file_handle + 1 & 0xff;
                            shifted_value_next = file_handle << 3;
                        } while (file_handle < 2);
                        if (file_handle == 1) {
                            locals.saved_value_previous = k_ui_settings_data_34;
                        }
                    continue_settings:
                        file_handle = 3;
                        shifted_value_next = 0x18;
                    } else {
                        if (1 < setting_term_previous) {
                            file_handle = 0;
                            if (setting_term_previous == 2) {
                                shifted_value_next = 0;
                                do {
                                    if (((*(short *)((int)&k_ui_settings_data_12 +
                                                     shifted_value_next) < setting_term_next) &&
                                         (setting_term_next <
                                          (int)*(short *)((int)&k_ui_settings_data_12 +
                                                          shifted_value_next) +
                                              (int)*(short *)((int)&k_ui_settings_data_14 +
                                                              shifted_value_next))) &&
                                        ((*(short *)((int)&k_ui_settings_data_13 +
                                                     shifted_value_next) < shifted_value &&
                                          (shifted_value <
                                           (int)*(short *)((int)&k_ui_settings_data_13 +
                                                           shifted_value_next) +
                                               (int)k_ui_settings_data_19))))
                                        break;
                                    file_handle = file_handle + 1 & 0xff;
                                    shifted_value_next = file_handle << 3;
                                } while (file_handle < 3);
                                if (file_handle == 1) {
                                    if (locals.saved_value_candidate < 0xb) {
                                        file_handle = locals.saved_value_candidate + 1;
                                    continue_settings_next:
                                        locals.saved_value_candidate = file_handle & 0xff;
                                    }
                                } else if (file_handle < 2) {
                                    if ((file_handle == 0) &&
                                        (file_handle = locals.saved_value_candidate - 1,
                                         locals.saved_value_candidate != 0))
                                        goto continue_settings_next;
                                } else if (file_handle == 2) {
                                    bytes_copy_forward((uint8_t *)locals.key_bindings,
                                                       &k_ui_settings_data_35, 0x22);
                                }
                            }
                            goto continue_settings;
                        }
                        file_handle = 0;
                        if (setting_term_previous != 0)
                            goto continue_settings;
                        shifted_value_next = 0;
                        do {
                            if ((((*(short *)((int)&k_ui_settings_data_limit + shifted_value_next) <
                                   setting_term_next) &&
                                  (setting_term_next <
                                   (int)*(short *)((int)&k_ui_settings_data_limit +
                                                   shifted_value_next) +
                                       (int)*(short *)((int)&k_ui_settings_data_saved +
                                                       shifted_value_next))) &&
                                 (*(short *)((int)&k_ui_settings_data_part + shifted_value_next) <
                                  shifted_value)) &&
                                (shifted_value <
                                 (int)*(short *)((int)&k_ui_settings_data_part +
                                                 shifted_value_next) +
                                     (int)*(short *)((int)&k_ui_settings_data_scaled +
                                                     shifted_value_next)))
                                break;
                            file_handle = file_handle + 1 & 0xff;
                            shifted_value_next = file_handle << 3;
                        } while (file_handle < 7);
                        if (file_handle != 6)
                            goto continue_settings;
                        locals.saved_value_next = (uint32_t)k_ui_settings_data_33;
                        locals.saved_value = k_ui_settings_data_32;
                        channel = 0;
                        if (k_ui_settings_data_32 != 0) {
                            channel = locals.saved_value_next;
                        }
                        file_handle = 3;
                        audio_apply_volume(channel);
                        shifted_value_next = 0x18;
                    }
                    do {
                        if (((*(short *)((int)&k_ui_settings_data + shifted_value_next) <
                              setting_term_next) &&
                             (setting_term_next <
                              (int)*(short *)((int)&k_ui_settings_data + shifted_value_next) +
                                  (int)*(short *)((int)&k_ui_settings_data_previous +
                                                  shifted_value_next))) &&
                            ((*(short *)((int)&k_ui_settings_data_next + shifted_value_next) <
                                  shifted_value &&
                              (shifted_value <
                               (int)*(short *)((int)&k_ui_settings_data_next + shifted_value_next) +
                                   (int)*(short *)((int)&k_ui_settings_data_candidate +
                                                   shifted_value_next)))))
                            break;
                        file_handle = file_handle + 1 & 0xff;
                        shifted_value_next = file_handle << 3;
                    } while (file_handle < 5);
                    if (file_handle == 3) {
                        channel = 0x12;
                        draw_value = h1_gui->event_post;
                        file_handle = 1;
                        locals.event = 0x12;
                        locals.key_code = 1;
                    } else {
                        channel = 0x10;
                        if (file_handle != 4)
                            goto continue_settings_part;
                        draw_value = h1_gui->event_post;
                        locals.event = 0x10;
                        locals.key_code = 0x1c;
                        file_handle = 0x1c;
                    }
                    (*draw_value)(channel, file_handle, locals.saved_value_part);
                } else {
                    if (locals.event < 3) {
                        setting_term_next = (int)(short)locals.saved_value_part;
                        if (locals.event == 1) {
                            shifted_value_next = (int)FIELD2(locals.saved_value_part, 2);
                            if (setting_term_previous == 1)
                                shifted_value_next = settings_display_pointer_y(setting_term_next, shifted_value_next);
                            file_handle = 0;
                            shifted_value = 0;
                            do {
                                if ((((*(short *)((int)&k_ui_settings_data + shifted_value) <
                                       setting_term_next) &&
                                      (setting_term_next <
                                       (int)*(short *)((int)&k_ui_settings_data + shifted_value) +
                                           (int)*(short *)((int)&k_ui_settings_data_previous +
                                                           shifted_value))) &&
                                     (*(short *)((int)&k_ui_settings_data_next + shifted_value) <
                                      shifted_value_next)) &&
                                    (shifted_value_next <
                                     (int)*(short *)((int)&k_ui_settings_data_next +
                                                     shifted_value) +
                                         (int)*(short *)((int)&k_ui_settings_data_candidate +
                                                         shifted_value))) {
                                    locals.saved_value_limit = 1;
                                    locals.destination_x = 0xff;
                                    audio_play_sample(4, locals.sample_descriptor, 1, 1);
                                    break;
                                }
                                file_handle = file_handle + 1 & 0xff;
                                shifted_value = file_handle << 3;
                            } while (file_handle < 3);
                            if (file_handle == 1) {
                                setting_term_previous = 1;
                            } else if (file_handle < 2) {
                                if (file_handle == 0) {
                                    setting_term_previous = 0;
                                }
                            } else if (file_handle == 2) {
                                setting_term_previous = 2;
                            }
                            if (setting_term_previous == 1) {
                                file_handle = 0;
                                shifted_value = 0;
                                do {
                                    if (((*(short *)((int)&k_ui_settings_data_4 + shifted_value) <
                                          setting_term_next) &&
                                         (setting_term_next <
                                          (int)*(short *)((int)&k_ui_settings_data_4 +
                                                          shifted_value) +
                                              (int)*(short *)((int)&k_ui_settings_data_6 +
                                                              shifted_value))) &&
                                        ((*(short *)((int)&k_ui_settings_data_5 + shifted_value) <
                                              shifted_value_next &&
                                          (shifted_value_next <
                                           (int)*(short *)((int)&k_ui_settings_data_5 +
                                                           shifted_value) +
                                               (int)*(short *)((int)&k_ui_settings_data_7 +
                                                               shifted_value))))) {
                                        locals.saved_value_limit = 1;
                                        audio_play_sample(5, locals.sample_descriptor_previous, 1,
                                                          1);
                                        break;
                                    }
                                    file_handle = file_handle + 1 & 0xff;
                                    shifted_value = file_handle << 3;
                                } while (file_handle < 2);
                                if (file_handle == 0) {
                                    locals.saved_value_previous =
                                        (uint32_t)(locals.saved_value_previous == 0);
                                } else if (file_handle == 1) {
                                    locals.destination_x = 5;
                                }
                            } else if (setting_term_previous < 2) {
                                file_handle = 0;
                                if (setting_term_previous == 0) {
                                    shifted_value = 0;
                                    do {
                                        if (((*(short *)((int)&k_ui_settings_data_limit +
                                                         shifted_value) +
                                                  -4 <
                                              setting_term_next) &&
                                             (setting_term_next <
                                              (int)*(short *)((int)&k_ui_settings_data_limit +
                                                              shifted_value) +
                                                  (int)*(short *)((int)&k_ui_settings_data_saved +
                                                                  shifted_value) +
                                                  4)) &&
                                            ((*(short *)((int)&k_ui_settings_data_part +
                                                         shifted_value) +
                                                      -4 <
                                                  shifted_value_next &&
                                              (shifted_value_next <
                                               (int)*(short *)((int)&k_ui_settings_data_part +
                                                               shifted_value) +
                                                   (int)*(short *)((int)&k_ui_settings_data_scaled +
                                                                   shifted_value) +
                                                   4)))) {
                                            locals.saved_value_limit = 1;
                                            locals.destination_x = 0xff;
                                            if ((file_handle == 0) || (file_handle == 6)) {
                                                channel = 5;
                                                sample_descriptor =
                                                    locals.sample_descriptor_previous;
                                            } else {
                                                channel = 6;
                                                sample_descriptor =
                                                    locals.sample_descriptor_candidate;
                                            }
                                            audio_play_sample(channel, sample_descriptor, 1, 1);
                                            switch (file_handle) {
                                            case 0:
                                                locals.saved_value =
                                                    (uint32_t)(locals.saved_value == 0);
                                                file_handle = 0;
                                                if (locals.saved_value != 0) {
                                                    file_handle = locals.saved_value_next;
                                                }
                                                break;
                                            case 1:
                                                if (locals.saved_value == 0)
                                                    goto continue_settings_previous;
                                                locals.saved_value_next = 0x14;
                                                file_handle = 0x14;
                                                break;
                                            case 2:
                                                if (locals.saved_value == 0)
                                                    goto continue_settings_previous;
                                                locals.saved_value_next = 0x28;
                                                file_handle = 0x28;
                                                break;
                                            case 3:
                                                if (locals.saved_value == 0)
                                                    goto continue_settings_previous;
                                                locals.saved_value_next = 0x3c;
                                                file_handle = 0x3c;
                                                break;
                                            case 4:
                                                if (locals.saved_value == 0)
                                                    goto continue_settings_previous;
                                                locals.saved_value_next = 0x50;
                                                file_handle = 0x50;
                                                break;
                                            case 5:
                                                if (locals.saved_value == 0)
                                                    goto continue_settings_previous;
                                                locals.saved_value_next = 99;
                                                file_handle = 99;
                                                break;
                                            case 6:
                                                locals.destination_x = 5;
                                            default:
                                                goto continue_settings_previous;
                                            }
                                            channel = 3;
                                            audio_apply_volume(file_handle);
                                            shifted_value = 0x18;
                                            goto continue_settings_candidate;
                                        }
                                        file_handle = file_handle + 1 & 0xff;
                                        shifted_value = file_handle << 3;
                                    } while (file_handle < 7);
                                }
                            } else if (setting_term_previous == 2) {
                                locals.top = 0xff;
                                file_handle = 0;
                                do {
                                    if ((((0x76 < setting_term_next) &&
                                          (setting_term_next < 0x1ab)) &&
                                         ((int)(file_handle * 0x15 + 0x31) < shifted_value_next)) &&
                                        (shifted_value_next < (int)(file_handle * 0x15 + 0x46))) {
                                        locals.saved_value_limit = 1;
                                        locals.top = file_handle;
                                        audio_play_sample(7, locals.sample_descriptor_limit, 1, 1);
                                        break;
                                    }
                                    file_handle = file_handle + 1 & 0xff;
                                } while (file_handle < 6);
                                file_handle = 0;
                                do {
                                    if ((((&k_ui_settings_data_12)[file_handle * 4] <
                                          setting_term_next) &&
                                         (setting_term_next <
                                          (int)(&k_ui_settings_data_12)[file_handle * 4] +
                                              (int)(&k_ui_settings_data_14)[file_handle * 4])) &&
                                        (((&k_ui_settings_data_13)[file_handle * 4] <
                                              shifted_value_next &&
                                          (shifted_value_next <
                                           (int)(&k_ui_settings_data_13)[file_handle * 4] +
                                               (int)(&k_ui_settings_data_15)[file_handle * 4])))) {
                                        locals.saved_value_limit = 1;
                                        if (file_handle < 2) {
                                            channel = 6;
                                            sample_descriptor = locals.sample_descriptor_candidate;
                                        } else {
                                            channel = 5;
                                            sample_descriptor = locals.sample_descriptor_previous;
                                        }
                                        audio_play_sample(channel, sample_descriptor, 1, 1);
                                        break;
                                    }
                                    file_handle = file_handle + 1 & 0xff;
                                } while (file_handle < 3);
                                if (file_handle == 1) {
                                    locals.destination_x = 7;
                                } else if (file_handle < 2) {
                                    if (file_handle == 0) {
                                        locals.destination_x = 6;
                                    }
                                } else if (file_handle == 2) {
                                    locals.destination_x = 8;
                                }
                            }
                        continue_settings_previous:
                            channel = 3;
                            shifted_value = 0x18;
                        continue_settings_candidate:
                            do {
                                if (((*(short *)((int)&k_ui_settings_data + shifted_value) <
                                      setting_term_next) &&
                                     (setting_term_next <
                                      (int)*(short *)((int)&k_ui_settings_data + shifted_value) +
                                          (int)*(short *)((int)&k_ui_settings_data_previous +
                                                          shifted_value))) &&
                                    ((*(short *)((int)&k_ui_settings_data_next + shifted_value) <
                                          shifted_value_next &&
                                      (shifted_value_next <
                                       (int)*(short *)((int)&k_ui_settings_data_next +
                                                       shifted_value) +
                                           (int)*(short *)((int)&k_ui_settings_data_candidate +
                                                           shifted_value))))) {
                                    locals.saved_value_limit = 1;
                                    locals.destination_x = channel;
                                    goto continue_settings_limit;
                                }
                                channel = channel + 1 & 0xff;
                                shifted_value = channel << 3;
                            } while (channel < 5);
                            if (locals.saved_value_limit == 0) {
                                locals.destination_x = 0xff;
                            }
                        }
                    } else if (locals.event == 0x10) {
                        if (locals.key_code - 0x10U < 0x23) {
                            /* WARNING: Switch is manually overridden */
                            switch (locals.key_code - 0x10U) {
                            default:
                                if (((setting_term_previous == 2) && (locals.top != 0xff)) &&
                                    (file_handle = settings_key_is_unassigned(
                                         (int)locals.key_bindings, (short)locals.key_code),
                                     file_handle != 0)) {
                                    locals.saved_value_limit = 1;
                                    locals.key_bindings[locals.saved_value_candidate + locals.top] =
                                        (uint16_t)(uint8_t)locals.key_code;
                                }
                                break;
                            case 10:
                            case 0xb:
                                break;
                            case 0xc:
                                if (map_view_percent != g_sdl_runtime.display.map_view_percent) {
                                    if (!map_view_save(&g_sdl_runtime, map_view_percent)) {
                                        dialog_notice_show((uint32_t)"Cannot save map view setting", 100, 0);
                                        goto continue_settings_part;
                                    }
                                    g_map_redraw_required = 1;
                                }
                                g_audio_enabled = locals.saved_value;
                                g_ui_settings_state_previous = locals.saved_value_previous;
                                g_audio_volume = (uint8_t)locals.saved_value_next;
                                bytes_copy_forward(&g_core_session_state_saved,
                                                   (uint8_t *)locals.key_bindings, 0x22);
                                file_handle = (*h1_gui->file_open)(0x83c6a948, 0x83c6a730);
                                if (file_handle != 0) {
                                    (*h1_gui->file_write)(0x83c793e4, 4, 1, file_handle);
                                    (*h1_gui->file_write)(0x83c79428, 1, 1, file_handle);
                                    (*h1_gui->file_write)(0x83c6a734, 1, 1, file_handle);
                                    (*h1_gui->file_write)(0x83c79498, 4, 1, file_handle);
                                    (*h1_gui->file_write)(0x83c6a734, 1, 1, file_handle);
                                    (*h1_gui->file_write)(0x83cc1030, 2, 0x11, file_handle);
                                    (*h1_gui->file_write)(0x83c6a734, 1, 1, file_handle);
                                }
                                condition_met = false;
                                (*h1_gui->file_close)(file_handle);
                            }
                        }
                    } else if (locals.event == 0x12) {
                        if (locals.key_code == 1) {
                            file_handle = 0;
                            if (g_audio_enabled != 0) {
                                file_handle = (uint32_t)g_audio_volume;
                            }
                            condition_met = false;
                            audio_apply_volume(file_handle);
                        }
                    continue_settings_limit:
                        audio_play_sample(4, locals.sample_descriptor_next, 1, 1);
                    }
                continue_settings_part:
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_limit == 1) {
                        locals.saved_value_limit = 0;
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        image_draw((uint32_t)locals.image_descriptor[setting_term_previous], 0, 0,
                                   0x1e0, 0x110, 0, 0, canvas_next, 0);
                        file_handle = resource_id;
                        if (setting_term_previous == 1) {
                            destination_x = k_ui_settings_data_4;
                            destination_y = k_ui_settings_data_5;
                            width = k_ui_settings_data_6;
                            source_x = k_ui_settings_data_28;
                            source_y = k_ui_settings_data_29;
                            height = k_ui_settings_data_7;
                            if (locals.saved_value_previous == 0) {
                            continue_settings_saved:
                                image_draw(file_handle, destination_x, destination_y, width, height,
                                           source_x, source_y, canvas_next, 0);
                            }
                        } else if (setting_term_previous < 2) {
                            if (setting_term_previous == 0) {
                                if (locals.saved_value == 0) {
                                    image_draw(resource_id, k_ui_settings_data_limit,
                                               k_ui_settings_data_part, k_ui_settings_data_saved,
                                               k_ui_settings_data_scaled, k_ui_settings_data_24,
                                               k_ui_settings_data_25, canvas_next, 0);
                                }
                                setting_term_next = (int)(locals.saved_value_next + 1) / 0x14;
                                if (setting_term_next - 1U < 5) {
                                    destination_x =
                                        (&k_ui_settings_data_limit)[setting_term_next * 4];
                                    destination_y =
                                        (&k_ui_settings_data_part)[setting_term_next * 4];
                                    width = (&k_ui_settings_data_saved)[setting_term_next * 4];
                                    source_x = k_ui_settings_data_26;
                                    source_y = k_ui_settings_data_27;
                                    height = (&k_ui_settings_data_scaled)[setting_term_next * 4];
                                    goto continue_settings_saved;
                                }
                            }
                        } else {
                            file_handle = 0;
                            if (setting_term_previous == 2) {
                                do {
                                    setting_term_next = locals.saved_value_candidate + file_handle;
                                    if (setting_term_next < 0x11) {
                                        image_draw(locals.resource_id_next, 0x76,
                                                   (short)(file_handle * 0x15) + 0x31, 0x9c, 0x15,
                                                   0, (short)setting_term_next * 0x15, canvas_next,
                                                   0);
                                        channel = 0;
                                        do {
                                            if ((uint16_t)(uint8_t)(&k_ui_settings_data_36)
                                                    [channel] ==
                                                locals.key_bindings[setting_term_next]) {
                                                if (channel < 0x1a) {
                                                    locals.saved_value_saved =
                                                        *(uint8_t *)(channel + 0x83c6b80a);
                                                }
                                                break;
                                            }
                                            channel = channel + 1 & 0xff;
                                        } while (channel < 0x1a);
                                        locals.saved_value_scaled = 0;
                                        (*h1_gui->text_draw_mode)(
                                            0x15a, file_handle * 0x15 + 0x36,
                                            (uint32_t)&locals.saved_value_saved, canvas_next, 1);
                                    }
                                    file_handle = file_handle + 1 & 0xff;
                                } while (file_handle < 6);
                                if (locals.top != 0xff) {
                                    (*h1_gui->canvas_clear_region)(
                                        0x158, (int)((locals.top * 0x15 + 0x34) * 0x10000) >> 0x10,
                                        0x162, (int)((locals.top * 0x15 + 0x44) * 0x10000) >> 0x10,
                                        canvas_next);
                                }
                                file_handle = locals.image_descriptor_next;
                                destination_x = 0x1ae;
                                destination_y =
                                    (short)((uint32_t)(((int)(locals.saved_value_candidate * 0x55) /
                                                            0xb +
                                                        0x42) *
                                                       0x10000) >>
                                            0x10);
                                width = 0xf;
                                source_x = k_ui_inventory_data_42;
                                source_y = k_ui_inventory_data_43;
                                height = 8;
                                goto continue_settings_saved;
                            }
                        }
                        if (locals.destination_x == 0xff)
                            goto continue_settings_converted;
                        if ((locals.destination_x - 3 & 0xff) < 2) {
                            image_draw(resource_id, (&k_ui_settings_data)[locals.destination_x * 4],
                                       (&k_ui_settings_data_next)[locals.destination_x * 4],
                                       (&k_ui_settings_data_previous)[locals.destination_x * 4],
                                       (&k_ui_settings_data_candidate)[locals.destination_x * 4],
                                       (&k_ui_settings_data_26)[locals.destination_x * 2],
                                       (&k_ui_settings_data_27)[locals.destination_x * 2],
                                       canvas_next, 0);
                        }
                        source_x = k_ui_settings_data_8;
                        source_y = k_ui_settings_data_9;
                        destination_x = k_ui_settings_data_10;
                        destination_y = k_ui_settings_data_11;
                        if (setting_term_previous == 1) {
                        joined_r0x83c1b628:
                            file_handle = resource_id;
                            width = k_ui_settings_data_30;
                            height = k_ui_settings_data_31;
                            if (locals.destination_x == 5) {
                            continue_settings_scaled:
                                image_draw(file_handle, source_x, source_y, destination_x,
                                           destination_y, width, height, canvas_next, 0);
                            }
                        } else if (setting_term_previous < 2) {
                            source_x = k_ui_settings_data_converted;
                            source_y = k_ui_settings_data_remaining;
                            destination_x = k_ui_settings_data_2;
                            destination_y = k_ui_settings_data_3;
                            if (setting_term_previous == 0)
                                goto joined_r0x83c1b628;
                        } else if (setting_term_previous == 2) {
                            file_handle = locals.image_descriptor_next;
                            source_x = k_ui_settings_data_16;
                            source_y = k_ui_settings_data_17;
                            destination_x = k_ui_settings_data_18;
                            destination_y = k_ui_settings_data_19;
                            width = k_ui_inventory_data_38;
                            height = k_ui_inventory_data_39;
                            if (locals.destination_x == 7)
                                goto continue_settings_scaled;
                            if ((int)locals.destination_x < 8) {
                                source_x = k_ui_settings_data_12;
                                source_y = k_ui_settings_data_13;
                                destination_x = k_ui_settings_data_14;
                                destination_y = k_ui_settings_data_15;
                                width = k_ui_inventory_data_34;
                                height = k_ui_inventory_data_35;
                                if (locals.destination_x == 6)
                                    goto continue_settings_scaled;
                            } else {
                                file_handle = resource_id;
                                source_x = k_ui_settings_data_20;
                                source_y = k_ui_settings_data_21;
                                destination_x = k_ui_settings_data_22;
                                destination_y = k_ui_settings_data_23;
                                width = k_ui_settings_data_30;
                                height = k_ui_settings_data_31;
                                if (locals.destination_x == 8)
                                    goto continue_settings_scaled;
                            }
                        }
                    continue_settings_converted:
                        if (setting_term_previous == 1) {
                            display_settings_relayout(canvas_next, locals.image_descriptor[1]);
                            map_view_control_draw(canvas_next, map_view_percent, map_view_pressed);
                        }
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                }
            } while (condition_met);
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if ((&g_image_is_decoded)[locals.image_descriptor[0]] != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + (uint32_t)locals.image_descriptor[0] * 0xc));
                (&g_image_is_decoded)[locals.image_descriptor[0]] = 0;
            }
            if ((&g_image_is_decoded)[locals.image_descriptor[1]] != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + (uint32_t)locals.image_descriptor[1] * 0xc));
                (&g_image_is_decoded)[locals.image_descriptor[1]] = 0;
            }
            if ((&g_image_is_decoded)[locals.image_descriptor[2]] != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + (uint32_t)locals.image_descriptor[2] * 0xc));
                (&g_image_is_decoded)[locals.image_descriptor[2]] = 0;
            }
            if ((&g_image_is_decoded)[resource_id] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                (&g_image_is_decoded)[resource_id] = '\0';
            }
            setting_term = &g_image_is_decoded + locals.resource_id;
            if (*setting_term != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *setting_term = '\0';
            }
            setting_term = &g_image_is_decoded + locals.image_descriptor_next;
            if (*setting_term != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.image_descriptor_next * 0xc));
                *setting_term = '\0';
            }
            setting_term = &g_image_is_decoded + locals.resource_id_next;
            if (*setting_term != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *setting_term = '\0';
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2715);
            resource_release(0x2713);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_previous);
            resource_release(0x2714);
            audio_play_sample(6, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_candidate);
            resource_release(0x2717);
            audio_play_sample(7, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_limit);
            canvas = resource_release(0x2716);
        }
    }
    return canvas;
}
