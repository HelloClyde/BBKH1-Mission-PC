/** @file system_menu.c
 * ui/system_menu：按职责组织的原生 C 实现。
 */
#include "game/ui/system_menu.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"

/**
 * 绘制系统菜单并处理选项选择。
 */
uint32_t system_menu_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[144];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[80];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[84];
            uint32_t saved_value_next;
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
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_code[4];
            uint32_t event_code;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    bool system_menu_term;
    bool condition_met;
    uint32_t canvas;
    uint32_t masked_value;
    int system_menu_term_next;
    int shifted_value;
    int system_menu_term_previous;
    uint32_t system_menu_index;
    uint32_t resource_id;
    uint32_t resource_id_next;
    uint32_t resource_id_previous;
    uint32_t resource_id_candidate;

    locals.saved_value = 0;
    condition_met = true;
    canvas = (*h1_gui->canvas_create)();
    locals.saved_value_next = 0xff;
    system_menu_term = false;
    masked_value = 4;
    if (canvas != 0) {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->font_select)(0, canvas);
        audio_read_sample_descriptor(0x2713, locals.sample_descriptor);
        audio_read_sample_descriptor(0x2715, locals.sample_descriptor_next);
        audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
        (*h1_gui->canvas_copy)(canvas, 0);
        script_run_resource(99, '\x01', 0x14);
        resource_id_previous = (uint32_t)g_selected_resource;
        image_draw_blended(resource_id_previous, 0, 0, 0x1e0, 0x110, 0, 0, 0, 0, 0x28);
        script_run_resource(99, '\x01', 9);
        resource_id_candidate = (uint32_t)g_selected_resource;
        image_draw(resource_id_candidate, k_ui_system_menu_data_limit, k_ui_system_menu_data_part,
                   0x1a, 0x12, k_ui_system_menu_data_saved, k_ui_system_menu_data_scaled, 0, 1);
        script_run_resource(99, '\x01', 0x1b);
        resource_id_next = (uint32_t)g_selected_resource;
        image_draw(resource_id_next, k_ui_system_menu_data, k_ui_system_menu_data_next,
                   k_ui_system_menu_data_previous, k_ui_system_menu_data_candidate, 0, 0, 0, 1);
        script_run_resource(99, '\x01', 0x1c);
        resource_id = (uint32_t)g_selected_resource;
        image_draw(resource_id, k_ui_system_menu_data + 0x14, k_ui_system_menu_data_next + 8, 0x6b,
                   0x27, 0, 0, 0, 1);
        masked_value = 0;
        do {
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            if (locals.event == 2) {
                system_menu_term_next = (int)(short)locals.event_position;
                system_menu_term_previous = (int)FIELD2(locals.event_position, 2);
                system_menu_index = 0;
                do {
                    if ((((k_ui_system_menu_data + 0x14 < system_menu_term_next) &&
                          (system_menu_term_next < k_ui_system_menu_data + 0x7f)) &&
                         (shifted_value =
                              (int)(short)k_ui_system_menu_data_next + system_menu_index * 0x2a,
                          shifted_value + 8 < system_menu_term_previous)) &&
                        (system_menu_term_previous < shifted_value + 0x2f)) {
                        condition_met = false;
                        masked_value = system_menu_index;
                        break;
                    }
                    system_menu_index = system_menu_index + 1 & 0xff;
                } while (system_menu_index < 4);
                if (((system_menu_term_next - 1U < 0x1df) && (0xfe < system_menu_term_previous)) &&
                    (system_menu_index = 1, system_menu_term_previous < 0x110)) {
                    shifted_value = 4;
                    do {
                        if (((*(short *)(shifted_value + -0x7c39552c) < system_menu_term_next) &&
                             (system_menu_term_next <
                              *(short *)(shifted_value + -0x7c39552c) + 0x1a)) &&
                            ((*(short *)(shifted_value + -0x7c39552a) < system_menu_term_previous &&
                              (system_menu_term_previous <
                               *(short *)(shifted_value + -0x7c39552a) + 0x12))))
                            break;
                        system_menu_index = system_menu_index + 1 & 0xff;
                        shifted_value = system_menu_index << 2;
                    } while (system_menu_index < 8);
                    if (system_menu_index - 1 < 7) {
                        if ((system_menu_index != 6) || (locals.saved_value != 0)) {
                            locals.event = 0x10;
                            locals.event_code = 1;
                            locals.saved_value_next = system_menu_index;
                            (*h1_gui->event_post)(0x10, 1, locals.event_position);
                            goto continue_system_menu_limit;
                        }
                        locals.saved_value = 1;
                        goto continue_system_menu_part;
                    }
                }
            continue_system_menu:
                event_handle_common_shortcuts(&locals.event);
                if (system_menu_term) {
                    image_draw(resource_id_next, k_ui_system_menu_data, k_ui_system_menu_data_next,
                               k_ui_system_menu_data_previous, k_ui_system_menu_data_candidate, 0,
                               0, 0, 1);
                    system_menu_term = false;
                    image_draw(
                        resource_id, k_ui_system_menu_data + 0x14,
                        (short)(((uint32_t)k_ui_system_menu_data_next + masked_value * 0x2a + 8) *
                                    0x10000 >>
                                0x10),
                        0x6b, 0x27, 0, (short)masked_value * 0x28, 0, 1);
                }
            } else if (locals.event < 3) {
                if (locals.event == 1) {
                    system_menu_index = 0;
                    do {
                        if ((((k_ui_system_menu_data + 0x14 < (int)(short)locals.event_position) &&
                              ((int)(short)locals.event_position < k_ui_system_menu_data + 0x7f)) &&
                             (system_menu_term_next =
                                  (int)(short)k_ui_system_menu_data_next + system_menu_index * 0x2a,
                              system_menu_term_next + 8 < (int)FIELD2(locals.event_position, 2))) &&
                            ((int)FIELD2(locals.event_position, 2) <
                             system_menu_term_next + 0x2f)) {
                            system_menu_term = true;
                            masked_value = system_menu_index;
                            goto continue_system_menu_limit;
                        }
                        system_menu_index = system_menu_index + 1 & 0xff;
                    } while (system_menu_index < 4);
                    goto continue_system_menu;
                }
            } else if (locals.event == 0x10) {
                if (locals.event_code == 0x67) {
                continue_system_menu_next:
                    system_menu_term_next = masked_value + 3;
                continue_system_menu_previous:
                    masked_value = system_menu_term_next + (system_menu_term_next >> 2) * -4 & 0xff;
                    system_menu_term = true;
                } else if ((int)locals.event_code < 0x68) {
                    if (locals.event_code == 1) {
                        condition_met = false;
                        masked_value = 0xfe;
                    } else if (locals.event_code == 0x1c) {
                        condition_met = false;
                    }
                } else {
                    if (locals.event_code == 0x6a) {
                    continue_system_menu_candidate:
                        system_menu_term_next = masked_value + 1;
                        goto continue_system_menu_previous;
                    }
                    if ((int)locals.event_code < 0x6b) {
                        if (locals.event_code == 0x69)
                            goto continue_system_menu_next;
                    } else if (locals.event_code == 0x6c)
                        goto continue_system_menu_candidate;
                }
            continue_system_menu_limit:
                audio_play_sample(4, locals.sample_descriptor, 1, 1);
                goto continue_system_menu;
            }
        continue_system_menu_part:
        } while (condition_met);
        (*h1_gui->canvas_copy)(0, canvas);
        (*h1_gui->canvas_release)(canvas);
        if ((&g_image_is_decoded)[resource_id_previous] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_previous * 0xc));
            (&g_image_is_decoded)[resource_id_previous] = '\0';
        }
        if ((&g_image_is_decoded)[resource_id_next] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_next * 0xc));
            (&g_image_is_decoded)[resource_id_next] = '\0';
        }
        if ((&g_image_is_decoded)[resource_id] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
            (&g_image_is_decoded)[resource_id] = '\0';
        }
        if ((&g_image_is_decoded)[resource_id_candidate] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_candidate * 0xc));
            (&g_image_is_decoded)[resource_id_candidate] = '\0';
        }
        audio_play_sample(4, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
        resource_release(0x2713);
        audio_play_sample(5, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
        resource_release(0x2714);
        if (((locals.saved_value_next - 1 & 0xff) < 7) && (locals.saved_value_next != 6)) {
            system_menu_term = locals.saved_value_next < 8;
            locals.event = 0x10;
            switch (locals.saved_value_next) {
            case 1:
                locals.event_code = (uint32_t)g_core_session_state_converted;
                break;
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
            case 7:
                locals.event_code = (uint32_t)g_core_session_state_8;
            }
            (*h1_gui->event_post)(0x10, locals.event_code, locals.event_position);
            locals.event = 2;
            if (system_menu_term) {
                /* WARNING: Switch is manually overridden */
                switch (locals.saved_value_next) {
                case 1:
                    locals.event_position =
                        (k_ui_character_data_9 + 8) * 0x10000 + (int)k_ui_character_data_8 + 0x2a;
                    break;
                case 2:
                    locals.event_position =
                        (k_ui_character_data_9 + 8) * 0x10000 + (int)k_ui_character_data_8 + 0x46;
                    break;
                case 3:
                    locals.event_position =
                        (k_ui_character_data_9 + 8) * 0x10000 + (int)k_ui_character_data_8 + 100;
                    break;
                case 4:
                    locals.event_position =
                        (k_ui_character_data_9 + 8) * 0x10000 + (int)k_ui_character_data_8 + 0x17c;
                    break;
                case 5:
                    locals.event_position =
                        (k_ui_character_data_9 + 8) * 0x10000 + (int)k_ui_character_data_8 + 0x19a;
                    break;
                case 7:
                    locals.event_position =
                        (k_ui_character_data_9 + 8) * 0x10000 + (int)k_ui_character_data_8 + 0x1d1;
                }
            }
            (*h1_gui->event_post)(2, locals.event_code, locals.event_position);
        }
    }
    return masked_value;
}

/**
 * 显示是否离开游戏的确认窗口。
 */
uint32_t exit_confirmation_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            int event;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_event_position[8];
            uint32_t event_position;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    bool condition_met;
    uint16_t layout_position;
    uint32_t canvas;
    uint32_t canvas_next;
    int layout_position_next;
    uint32_t system_menu_term;
    int system_menu_term_next;
    short destination_y;
    uint32_t resource_id;
    uint32_t resource_id_next;
    uint16_t height;
    uint16_t source_y;

    dialog_wait_confirmation(0x50);
    script_run_resource(99, '\x01', 0x14);
    resource_id = (uint32_t)g_selected_resource;
    script_run_resource(99, '\x01', 0x38);
    resource_id_next = (uint32_t)g_selected_resource;
    canvas = (*h1_gui->canvas_create)();
    system_menu_term = 0;
    if (canvas != 0) {
        canvas_next = (*h1_gui->canvas_create)();
        system_menu_term = 0;
        if (canvas_next != 0) {
            condition_met = true;
            source_y = 0;
            (*h1_gui->canvas_copy)(canvas, 0);
            image_draw_blended(resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0, 0x28);
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 0x12) {
                    layout_position_next = 0x1c;
                    system_menu_term_next = locals.saved_value;
                    if (locals.saved_value != 1)
                        goto continue_system_menu_next;
                continue_system_menu:
                    condition_met = false;
                } else if (locals.event < 0x13) {
                    layout_position_next = 2;
                    system_menu_term_next = locals.event;
                continue_system_menu_next:
                    if (system_menu_term_next == layout_position_next)
                        goto continue_system_menu;
                } else {
                    layout_position = source_y + 1;
                    if (locals.event == 0x144) {
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        source_y = source_y - 199;
                        if (layout_position < 200) {
                            destination_y = 0xeb - layout_position;
                            source_y = 0;
                            height = layout_position;
                        continue_system_menu_previous:
                            image_draw(resource_id_next, 0x58, destination_y, 0x130, height, 0,
                                       source_y, canvas_next, 0);
                        } else {
                            if (source_y < 0xbb) {
                                height = 200;
                            continue_system_menu_candidate:
                                destination_y = 0x23;
                                goto continue_system_menu_previous;
                            }
                            if (0x182 < layout_position) {
                                height = 0x24b - layout_position;
                                goto continue_system_menu_candidate;
                            }
                        }
                        if (600 < layout_position) {
                            locals.event = 0x12;
                            locals.saved_value = 1;
                            (*h1_gui->event_post)(0x12, 1, locals.event_position);
                        }
                        (*h1_gui->canvas_copy)(0, canvas_next);
                        source_y = layout_position;
                    }
                }
                event_handle_common_shortcuts(&locals.event);
            } while (condition_met);
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            if ((&g_image_is_decoded)[resource_id] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                (&g_image_is_decoded)[resource_id] = '\0';
            }
            if ((&g_image_is_decoded)[resource_id_next] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_next * 0xc));
                (&g_image_is_decoded)[resource_id_next] = '\0';
            }
            image_draw_blended(resource_id, 0, 0, 0x1e0, 0x110, 0, 0, 0, 0, 0x28);
            system_menu_term = dialog_confirm_run(0x83c6bf40);
            if (system_menu_term == 0) {
                locals.event = 0x10;
                locals.saved_value = 1;
                system_menu_term = (*h1_gui->event_post)(0x10, 1, locals.event_position);
            }
        }
    }
    return system_menu_term;
}
