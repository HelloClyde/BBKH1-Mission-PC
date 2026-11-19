/** @file character_creation.c
 * ui/character_creation：按职责组织的原生 C 实现。
 */
#include "game/ui/character_creation.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/ui/hud.h"

static uint8_t character_name_exists(void);

/**
 * 选择新角色外观并输入姓名，校验角色名称和存档冲突。
 * @param actor_address 角色记录的 32 位原生地址。
 * 修改状态：g_script_error, g_persistence_savegame_state_4。
 */
uint32_t character_creation_run(int actor_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[184];
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[96];
            uint32_t resource_id;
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
            uint8_t padding_before_record_buffer[16];
            uint8_t record_buffer[12];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[28];
            uint8_t saved_value;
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
            uint8_t padding_before_saved_value_next[108];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[112];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[116];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[100];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[104];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[120];
            int saved_value_saved;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 64,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 108, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 112,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 116,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 100, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 104, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 120, "local record offset");
    bool condition_met;
    uint8_t character_creation_term;
    uint32_t canvas;
    uint32_t inherited_result;
    uint32_t character_creation_index;
    uint32_t character_creation_index_next;
    int text_length;
    int text_length_next;
    H1GuiApi_event_post_Fn *draw_value;
    int shifted_value;
    uint32_t character_creation_term_next;
    char *character_creation_term_previous;
    uint32_t character_creation_term_candidate;
    uint32_t resource_id;
    uint8_t *text;

    canvas = (*h1_gui->canvas_create)();
    character_creation_term_candidate = 0;
    if (canvas != 0) {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->font_select)(5, canvas);
        g_persistence_savegame_state_4 = character_name_exists();
        if (CONCAT31(inherited_result, g_persistence_savegame_state_4) == 0) {
            g_script_error = 9;
            dialog_notice_show(0x83c6a798, 100, 0);
            character_creation_term_candidate = 0;
        } else {
            script_run_resource(99, '\x01', 2);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 3);
            resource_id = (uint32_t)g_selected_resource;
            text = (uint8_t *)(actor_address + 0x28);
            audio_read_sample_descriptor(0x2713, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            string_copy((char *)text, k_text_eebbk_g_team);
            bytes_fill(locals.record_buffer, '\0', 0xd);
            bytes_copy_forward(locals.record_buffer, text, 0xc);
            locals.saved_value = 0;
            character_creation_index = string_length((char *)text);
            locals.event = 0x144;
            condition_met = true;
            character_creation_index = character_creation_index & 0xff;
            character_creation_term_candidate = 1;
            (*h1_gui->event_post)(0x144, locals.event_code, locals.event_position);
            locals.saved_value_next = 1;
            locals.saved_value_previous = 0;
            locals.saved_value_candidate = 0;
            locals.saved_value_limit = 0;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event == 0x10) {
                    character_creation_index_next = character_creation_term_candidate;
                    if (locals.event_code == 0x69) {
                        if (character_creation_term_candidate == 1) {
                        continue_character_creation:
                            *(uint8_t *)(actor_address + 0x34) =
                                *(char *)(actor_address + 0x34) + 1U & 1;
                        } else if (character_creation_term_candidate == 2) {
                            character_creation_term = *(char *)(actor_address + 0x36) + 3;
                        continue_character_creation_next:
                            *(uint8_t *)(actor_address + 0x36) = character_creation_term & 3;
                        }
                    continue_character_creation_previous:
                        locals.saved_value_next = 1;
                        audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                    } else {
                        if ((int)locals.event_code < 0x6a) {
                            if (locals.event_code == 0x1c) {
                                if (character_creation_term_candidate == 0) {
                                    if (*(char *)(actor_address + 0x28) != '\0') {
                                    continue_character_creation_candidate:
                                        locals.saved_value_part = 1;
                                        condition_met = false;
                                        locals.saved_value_next = 1;
                                        goto continue_character_creation_part;
                                    }
                                    dialog_notice_show(0x83c6a7b8, 100, 0);
                                } else {
                                    if (*(char *)(actor_address + 0x28) != '\0')
                                        goto continue_character_creation_candidate;
                                    dialog_notice_show(0x83c6a7b8, 100, 0);
                                    character_creation_term_candidate = 0;
                                }
                                (*h1_gui->input_method_enable)(0);
                                goto continue_character_creation_remaining;
                            }
                            if (locals.event_code != 0x67)
                                goto continue_character_creation_part;
                            character_creation_index_next = character_creation_term_candidate + 2;
                        continue_character_creation_limit:
                            character_creation_index_next = character_creation_index_next % 3;
                            goto continue_character_creation_previous;
                        }
                        if (locals.event_code == 0x6c) {
                            character_creation_index_next = character_creation_term_candidate + 1;
                            goto continue_character_creation_limit;
                        }
                        if ((int)locals.event_code < 0x6d) {
                            if (locals.event_code == 0x6a) {
                                if (character_creation_term_candidate == 1)
                                    goto continue_character_creation;
                                if (character_creation_term_candidate == 2) {
                                    character_creation_term = *(char *)(actor_address + 0x36) + 1;
                                    goto continue_character_creation_next;
                                }
                                goto continue_character_creation_previous;
                            }
                        } else if (locals.event_code == 0x6f) {
                            if ((character_creation_term_candidate != 0) ||
                                (*(char *)(actor_address + 0x28) == '\0'))
                                goto continue_character_creation_remaining;
                            character_creation_term_next = text_last_character_width((char *)text);
                            if (character_creation_term_next == 1) {
                                character_creation_term_next = character_creation_index - 1;
                                *(uint8_t *)(character_creation_index + actor_address + 0x27) = 0;
                            } else {
                                if (character_creation_term_next != 2)
                                    goto continue_character_creation_remaining;
                                character_creation_term_next = character_creation_index - 2;
                                *(uint8_t *)(character_creation_index + actor_address + 0x26) = 0;
                                *(uint8_t *)(character_creation_index + actor_address + 0x27) = 0;
                            }
                            character_creation_index = character_creation_term_next & 0xff;
                            locals.saved_value_next = 1;
                        }
                    }
                continue_character_creation_part:
                    if (character_creation_term_candidate == 0) {
                        character_creation_term_candidate = character_creation_index_next;
                        if (character_creation_index_next != 0) {
                            (*h1_gui->input_method_status)();
                        }
                    } else {
                        character_creation_term_candidate = character_creation_index_next;
                        if (character_creation_index_next == 0) {
                            (*h1_gui->input_method_enable)(0);
                        }
                    }
                continue_character_creation_saved:
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_next == 1) {
                        image_draw(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0);
                        bytes_copy_forward(locals.record_buffer, text, 0xc);
                        locals.saved_value = 0;
                        locals.saved_value_next = 0;
                        (*h1_gui->text_draw_mode)((int)(short)k_ui_character_creation_data,
                                                  (int)(short)k_ui_character_creation_data_next,
                                                  (uint32_t)locals.record_buffer, canvas, 1);
                        if ((character_creation_term_candidate == 0) &&
                            (locals.saved_value_limit == 0xf)) {
                            text_length = string_length((char *)locals.record_buffer);
                            character_creation_index_next = (uint32_t)k_ui_character_creation_data;
                            text_length_next = string_length((char *)locals.record_buffer);
                            (*h1_gui->canvas_clear_region)(
                                (int)((character_creation_index_next + text_length * 8) *
                                      0x10000) >>
                                    0x10,
                                (int)((k_ui_character_creation_data_next - 2) * 0x10000) >> 0x10,
                                (int)(((uint32_t)k_ui_character_creation_data +
                                       text_length_next * 8 + 1) *
                                      0x10000) >>
                                    0x10,
                                (int)((k_ui_character_creation_data_next + 0xe) * 0x10000) >> 0x10,
                                canvas);
                            character_creation_term = *(uint8_t *)(actor_address + 0x34);
                        } else {
                            character_creation_term = *(uint8_t *)(actor_address + 0x34);
                        }
                        character_creation_index_next = (uint32_t)character_creation_term;
                        image_draw(
                            resource_id,
                            (&k_ui_character_creation_data_previous)[character_creation_index_next *
                                                                     4],
                            (&k_ui_character_creation_data_candidate)
                                [character_creation_index_next * 4],
                            (&k_ui_character_creation_data_limit)[character_creation_index_next *
                                                                  4],
                            (&k_ui_character_creation_data_part)[character_creation_index_next * 4],
                            *(short *)(&k_ui_character_creation_data_14 +
                                       character_creation_index_next * 4),
                            *(short *)(&k_ui_character_creation_data_15 +
                                       character_creation_index_next * 4),
                            canvas, 0);
                        character_creation_index_next =
                            (uint32_t)*(uint8_t *)(actor_address + 0x36);
                        image_draw(
                            resource_id,
                            (&k_ui_character_creation_data_saved)[character_creation_index_next *
                                                                  4],
                            (&k_ui_character_creation_data_scaled)[character_creation_index_next *
                                                                   4],
                            (&k_ui_character_creation_data_converted)
                                [character_creation_index_next * 4],
                            (&k_ui_character_creation_data_remaining)
                                [character_creation_index_next * 4],
                            *(short *)(&k_ui_character_creation_data_16 +
                                       character_creation_index_next * 4),
                            *(short *)(&k_ui_character_creation_data_17 +
                                       character_creation_index_next * 4),
                            canvas, 0);
                        if (*(char *)(actor_address + 0x34) != '\0') {
                            image_draw(
                                resource_id, k_ui_character_creation_data_10,
                                k_ui_character_creation_data_11, k_ui_character_creation_data_12,
                                k_ui_character_creation_data_13, k_ui_character_creation_data_22,
                                k_ui_character_creation_data_23, canvas, 0);
                        }
                        if (locals.saved_value_previous != 0) {
                            image_draw(
                                resource_id, k_ui_character_creation_data_6,
                                k_ui_character_creation_data_7, k_ui_character_creation_data_8,
                                k_ui_character_creation_data_9, k_ui_character_creation_data_20,
                                k_ui_character_creation_data_21, canvas, 0);
                        }
                        if (locals.saved_value_candidate != 0) {
                            image_draw(
                                resource_id, k_ui_character_creation_data_2,
                                k_ui_character_creation_data_3, k_ui_character_creation_data_4,
                                k_ui_character_creation_data_5, k_ui_character_creation_data_18,
                                k_ui_character_creation_data_19, canvas, 0);
                        }
                        (*h1_gui->canvas_copy)(0, canvas);
                    }
                } else {
                    if (0x10 < locals.event) {
                        if (locals.event == 0x12) {
                            if (locals.event_code == 1) {
                                condition_met = false;
                                locals.saved_value_part = 0;
                            }
                        } else if (locals.event < 0x12) {
                            if (character_creation_term_candidate != 0)
                                goto continue_character_creation_remaining;
                            character_creation_index = string_length((char *)text);
                            character_creation_index = character_creation_index & 0xff;
                            if (character_creation_index < 0xc) {
                                if ((int)locals.event_code < 0x80) {
                                    if (((locals.event_code - 0x30 < 10) ||
                                         (locals.event_code - 0x41 < 0x1a)) ||
                                        (locals.event_code - 0x61 < 0x1a)) {
                                        text_length = character_creation_index + actor_address;
                                        character_creation_index =
                                            character_creation_index + 1 & 0xff;
                                        locals.saved_value_next = 1;
                                        locals.saved_value_saved = 0;
                                        *(uint8_t *)(text_length + 0x28) =
                                            (uint8_t)locals.event_code;
                                    }
                                } else {
                                    if ((locals.saved_value_saved == 0) &&
                                        (10 < character_creation_index))
                                        goto continue_character_creation_remaining;
                                    *(uint8_t *)(character_creation_index + actor_address + 0x28) =
                                        (uint8_t)locals.event_code;
                                    character_creation_index = character_creation_index + 1 & 0xff;
                                    locals.saved_value_next = 1;
                                    if (locals.saved_value_saved == 0) {
                                        locals.saved_value_saved = 1;
                                    } else if (locals.saved_value_saved == 1) {
                                        locals.saved_value_saved = 0;
                                    }
                                }
                            }
                        } else if (locals.event == 0x144) {
                            locals.saved_value_limit = locals.saved_value_limit + 1 & 0xff;
                            if (locals.saved_value_limit != 0xf) {
                                if (locals.saved_value_limit != 0x1e)
                                    goto continue_character_creation_saved;
                                locals.saved_value_limit = 0;
                            }
                        continue_character_creation_scaled:
                            locals.saved_value_next = 1;
                        }
                        goto continue_character_creation_saved;
                    }
                    if (locals.event == 1) {
                        text_length = (int)(short)locals.event_position;
                        text_length_next = (int)FIELD2(locals.event_position, 2);
                        if ((((short)k_ui_character_creation_data + -10 < text_length) &&
                             (text_length < (short)k_ui_character_creation_data + 0x87)) &&
                            (((short)k_ui_character_creation_data_next + -8 < text_length_next &&
                              (text_length_next <
                               (short)k_ui_character_creation_data_next + 0x14)))) {
                            character_creation_index_next = 0;
                            audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                            goto continue_character_creation_converted;
                        }
                        if ((((text_length - 0x34U & 0xffff) < 0x6c) &&
                             (0x7f < text_length_next)) &&
                            (text_length_next < 0x99)) {
                            character_creation_index_next = 0;
                            shifted_value = 0;
                            do {
                                if (((*(short *)((int)&k_ui_character_creation_data_previous +
                                                 shifted_value) < text_length) &&
                                     (text_length <
                                      (int)*(short *)((int)&k_ui_character_creation_data_previous +
                                                      shifted_value) +
                                          (int)*(short *)((int)&k_ui_character_creation_data_limit +
                                                          shifted_value))) &&
                                    ((*(short *)((int)&k_ui_character_creation_data_candidate +
                                                 shifted_value) < text_length_next &&
                                      (text_length_next <
                                       (int)*(
                                           short *)((int)&k_ui_character_creation_data_candidate +
                                                    shifted_value) +
                                           (int)*(short *)((int)&k_ui_character_creation_data_part +
                                                           shifted_value))))) {
                                    if (character_creation_index_next < 2) {
                                        audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                                        *(char *)(actor_address + 0x34) =
                                            (char)character_creation_index_next;
                                        character_creation_index_next = 1;
                                        goto continue_character_creation_converted;
                                    }
                                    break;
                                }
                                character_creation_index_next =
                                    character_creation_index_next + 1 & 0xffff;
                                shifted_value = character_creation_index_next << 3;
                            } while (character_creation_index_next < 2);
                        } else {
                            if (((0xe7 < (text_length - 0x34U & 0xffff)) ||
                                 (text_length_next < 0xb8)) ||
                                (0xd0 < text_length_next)) {
                                character_creation_index_next = character_creation_term_candidate;
                                if (((text_length - 0x143U < 0x5c) && (0xe8 < text_length_next)) &&
                                    (text_length_next < 0x102)) {
                                    audio_play_sample(4, locals.sample_descriptor, 1, 1);
                                    locals.saved_value_previous = 1;
                                } else {
                                    if (((0x5b < text_length - 0x41U) ||
                                         (text_length_next < 0xe9)) ||
                                        (0x101 < text_length_next))
                                        goto continue_character_creation_remaining;
                                    audio_play_sample(4, locals.sample_descriptor, 1, 1);
                                    locals.saved_value_candidate = 1;
                                }
                            continue_character_creation_converted:
                                if (character_creation_term_candidate == 0) {
                                    character_creation_term_candidate =
                                        character_creation_index_next;
                                    if (character_creation_index_next != 0) {
                                        (*h1_gui->input_method_status)();
                                    }
                                } else {
                                    character_creation_term_candidate =
                                        character_creation_index_next;
                                    if (character_creation_index_next == 0) {
                                        (*h1_gui->input_method_enable)(0);
                                    }
                                }
                                goto continue_character_creation_scaled;
                            }
                            character_creation_index_next = 0;
                            shifted_value = 0;
                            do {
                                if ((((*(short *)((int)&k_ui_character_creation_data_saved +
                                                  shifted_value) < text_length) &&
                                      (text_length <
                                       (int)*(short *)((int)&k_ui_character_creation_data_saved +
                                                       shifted_value) +
                                           (int)*(
                                               short
                                                   *)((int)&k_ui_character_creation_data_converted +
                                                      shifted_value))) &&
                                     (*(short *)((int)&k_ui_character_creation_data_scaled +
                                                 shifted_value) < text_length_next)) &&
                                    (text_length_next <
                                     (int)*(short *)((int)&k_ui_character_creation_data_scaled +
                                                     shifted_value) +
                                         (int)*(
                                             short *)((int)&k_ui_character_creation_data_remaining +
                                                      shifted_value))) {
                                    if (character_creation_index_next < 4) {
                                        audio_play_sample(5, locals.sample_descriptor_next, 1, 1);
                                        *(char *)(actor_address + 0x36) =
                                            (char)character_creation_index_next;
                                        character_creation_index_next = 2;
                                        goto continue_character_creation_converted;
                                    }
                                    break;
                                }
                                character_creation_index_next =
                                    character_creation_index_next + 1 & 0xffff;
                                shifted_value = character_creation_index_next << 3;
                            } while (character_creation_index_next < 4);
                        }
                    } else {
                        if (locals.event != 2)
                            goto continue_character_creation_saved;
                        text_length = (int)locals.event_position >> 0x10;
                        if ((((int)(short)locals.event_position - 0x143U < 0x5c) &&
                             (0xe8 < text_length)) &&
                            (text_length < 0x102)) {
                            locals.event_code = 0x1c;
                            draw_value = h1_gui->event_post;
                            character_creation_index_next = 0x10;
                            character_creation_term_next = 0x1c;
                            locals.event = 0x10;
                        } else {
                            if (((0x5b < (int)(short)locals.event_position - 0x41U) ||
                                 (text_length < 0xe9)) ||
                                (0x101 < text_length)) {
                                locals.saved_value_previous = 0;
                                locals.saved_value_candidate = 0;
                                goto continue_character_creation_scaled;
                            }
                            character_creation_index_next = 0x12;
                            draw_value = h1_gui->event_post;
                            locals.event = 0x12;
                            locals.event_code = 1;
                            character_creation_term_next = 1;
                        }
                        (*draw_value)(character_creation_index_next, character_creation_term_next,
                                      locals.event_position);
                    }
                }
            continue_character_creation_remaining:
            } while (condition_met);
            character_creation_term_previous = &g_image_is_decoded + locals.resource_id;
            (*h1_gui->input_method_status)();
            (*h1_gui->font_select)(0, canvas);
            (*h1_gui->canvas_release)(canvas);
            if (*character_creation_term_previous != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *character_creation_term_previous = '\0';
            }
            if ((&g_image_is_decoded)[resource_id] != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
                (&g_image_is_decoded)[resource_id] = '\0';
            }
            audio_play_sample(4, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
            resource_release(0x2713);
            audio_play_sample(5, (int *)0x0, 0, 0);
            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
            resource_release(0x2714);
            character_creation_term_candidate = locals.saved_value_part;
        }
    }
    return character_creation_term_candidate;
}

/**
 * 检查指定角色名对应的存档是否已经存在。
 */
static uint8_t character_name_exists(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[280];
        struct __attribute__((packed)) {
            uint8_t path_buffer[256];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 0, "local record offset");
    uint32_t file_handle;
    uint32_t slot_index;

    slot_index = 1;
    do {
        save_slot_format_path(slot_index, (uint32_t)locals.path_buffer);
        file_handle = (*h1_gui->file_open)((uint32_t)locals.path_buffer, 0x83c6a72c);
        if (file_handle == 0) {
            return (uint8_t)slot_index;
        }
        (*h1_gui->file_close)(file_handle);
        slot_index = slot_index + 1 & 0xff;
    } while (slot_index < 0xd);
    return '\0';
}
