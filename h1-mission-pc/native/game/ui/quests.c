/** @file quests.c
 * ui/quests：按职责组织的原生 C 实现。
 */
#include "game/ui/quests.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"

static uint32_t quest_draw_description(void);

/**
 * 读取任务资源并写入当前角色的任务记录。
 * 修改状态：g_ui_quests_state。
 */
uint32_t quest_add(short quest_id)
{
    char quest_term;
    uint32_t resource_id;
    int quest_term_next;
    uint32_t quest_index;
    int quest_term_previous;
    uint32_t quest_result;
    int shifted_value;

    resource_id = (uint32_t)(uint16_t)quest_id;
    quest_index = resource_data_get(resource_id);
    quest_result = 0;
    if (quest_index != 0) {
        quest_term = *(char *)(quest_index + 0xc);
        quest_index = 0;
        if (quest_term == '\x01') {
            quest_result = 1;
            if (g_ui_quests_state_candidate != resource_id) {
            continue_quests:
                shifted_value = quest_index * 0x10;
                (&g_ui_quests_state_candidate)[quest_index * 8] = quest_id;
                (&g_ui_quests_state_part)[shifted_value] = quest_term;
                (&g_ui_quests_state_limit)[shifted_value] = 0;
                if (quest_term == '\x03') {
                    quest_index = 0;
                    do {
                        quest_term_previous = quest_index * 4;
                        quest_term_next = quest_index * 2;
                        quest_index = quest_index + 1 & 0xff;
                    } while (resource_id != (uint16_t)(&g_ui_quests_state_next)[quest_term_next]);
                    (&g_ui_quests_state_limit)[shifted_value] =
                        (&g_ui_quests_state_previous)[quest_term_previous];
                }
                g_ui_quests_state = 1;
                resource_release(resource_id);
                quest_result = 1;
            }
        } else {
            shifted_value = 0;
            do {
                quest_index = quest_index + 1 & 0xff;
                if (*(uint16_t *)((int)&g_ui_quests_state_candidate + shifted_value) ==
                    resource_id) {
                    return 1;
                }
                shifted_value = quest_index << 4;
            } while (quest_index < 0x28);
            quest_index = 0;
            shifted_value = 0;
            do {
                if (*(short *)((int)&g_ui_quests_state_candidate + shifted_value) == 0) {
                    if (0x27 < quest_index) {
                        return 0;
                    }
                    goto continue_quests;
                }
                quest_index = quest_index + 1 & 0xff;
                shifted_value = quest_index << 4;
            } while (quest_index < 0x28);
            quest_result = 0;
        }
    }
    return quest_result;
}

/**
 * 从当前角色的任务记录移除指定任务。
 * 修改状态：g_ui_quests_state_candidate, g_ui_quests_state_limit, g_ui_quests_state_part,
 * g_ui_quests_state_saved。
 */
uint32_t quest_remove(short quest_id)
{
    uint32_t resource_id;
    uint32_t draw_value;
    uint32_t quest_index;
    int shifted_value;

    resource_id = (uint32_t)(uint16_t)quest_id;
    draw_value = resource_data_get(resource_id);
    if (draw_value != 0) {
        quest_index = 0;
        if (*(char *)(draw_value + 0xc) == '\x01') {
            if (g_ui_quests_state_candidate == resource_id) {
                g_ui_quests_state_candidate = 0;
                g_ui_quests_state_limit = 0;
                g_ui_quests_state_part = 0;
                g_ui_quests_state_saved = 0;
                g_ui_quests_state_scaled = 0;
                return 1;
            }
        } else {
            shifted_value = 0;
            do {
                quest_index = quest_index + 1 & 0xff;
                if (*(uint16_t *)((int)&g_ui_quests_state_candidate + shifted_value) ==
                    resource_id) {
                    *(uint32_t *)((int)&g_ui_quests_state_saved + shifted_value) = 0;
                    *(uint32_t *)((int)&g_ui_quests_state_scaled + shifted_value) = 0;
                    *(uint16_t *)((int)&g_ui_quests_state_candidate + shifted_value) = 0;
                    (&g_ui_quests_state_limit)[shifted_value] = 0;
                    (&g_ui_quests_state_part)[shifted_value] = 0;
                    return 1;
                }
                shifted_value = quest_index << 4;
            } while (quest_index < 0x28);
        }
        resource_release(resource_id);
    }
    return 0;
}

/**
 * 显示任务列表与任务说明，处理选择和删除。
 * 修改状态：g_ui_quests_state。
 */
uint32_t quest_dialog_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[200];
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
            uint8_t padding_before_resource_id[116];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[112];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[120];
            uint32_t resource_id_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[128];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[140];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[132];
            uint32_t destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[136];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[124];
            uint32_t saved_value_candidate;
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
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 80,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 116, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 112, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 120,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 128, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 140, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 132, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 136,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 124,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    bool quest_term;
    uint32_t canvas;
    uint32_t canvas_next;
    int shifted_value;
    int quest_term_next;
    uint32_t color;
    int *sample_descriptor;
    uint8_t *text;
    int text_length;
    char *quest_term_previous;
    uint32_t quest_index;
    int quest_term_candidate;
    uint32_t channel;
    uint32_t quest_index_next;
    uint32_t resource_id;

    canvas = (*h1_gui->canvas_create)();
    if (canvas == 0) {
        canvas = 0;
    } else {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        (*h1_gui->text_background_set)(0, canvas);
        (*h1_gui->font_select)(0, canvas);
        canvas_next = (*h1_gui->canvas_create)();
        if (canvas_next != 0) {
            (*h1_gui->text_foreground_set)(0x15f9fc, canvas_next);
            quest_index_next = 0;
            (*h1_gui->text_background_set)(0, canvas_next);
            (*h1_gui->font_select)(0, canvas_next);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_previous);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x15);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xf);
            resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 9);
            locals.resource_id_previous = (uint32_t)g_selected_resource;
            locals.saved_value = 0;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            quest_draw_description();
            g_ui_quests_state = 0;
            locals.saved_value_next = 1;
            locals.destination_x = 0xff;
            locals.saved_value_previous = 0;
            locals.saved_value_candidate = 0xff;
        continue_quests:
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            if (locals.event == 2) {
                text_length = (int)(short)locals.event_position;
                locals.destination_x = 0xff;
                locals.saved_value_next = 1;
                quest_term_candidate = (int)locals.event_position >> 0x10;
                if (((((short)k_ui_quests_data_scaled + 0x131 < text_length) &&
                      (text_length < (short)k_ui_quests_data_scaled + 0x14b)) &&
                     ((short)k_ui_quests_data_converted + 3 < quest_term_candidate)) &&
                    (quest_term_candidate < (short)k_ui_quests_data_converted + 0x13)) {
                    locals.event = 0x10;
                    locals.event_code = 1;
                    (*h1_gui->event_post)(0x10, 1, locals.event_position);
                    audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    goto continue_quests;
                }
                if (((text_length - 1U < 0x1df) && (0xfe < quest_term_candidate)) &&
                    (quest_index = 1, quest_term_candidate < 0x110)) {
                    shifted_value = 4;
                    do {
                        if (((*(short *)(shifted_value + -0x7c39552c) < text_length) &&
                             (text_length < *(short *)(shifted_value + -0x7c39552c) + 0x1a)) &&
                            ((*(short *)(shifted_value + -0x7c39552a) < quest_term_candidate &&
                              (quest_term_candidate <
                               *(short *)(shifted_value + -0x7c39552a) + 0x12))))
                            break;
                        quest_index = quest_index + 1 & 0xff;
                        shifted_value = quest_index << 2;
                    } while (quest_index < 8);
                    if (quest_index - 1 < 7) {
                        if ((quest_index == 4) && (locals.saved_value_previous == 0)) {
                            locals.saved_value_previous = 1;
                            goto continue_quests;
                        }
                        locals.event = 0x10;
                        locals.event_code = 1;
                        locals.saved_value_candidate = quest_index;
                        (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        audio_play_sample(4, locals.sample_descriptor, 1, 1);
                    }
                }
                quest_index = 0;
                shifted_value = 0;
                do {
                    quest_term_next = (int)(short)k_ui_quests_data_scaled +
                                      (int)*(short *)((int)&k_ui_quests_data_3 + shifted_value);
                    if ((((quest_term_next < text_length) &&
                          (text_length < quest_term_next + *(short *)((int)&k_ui_quests_data_5 +
                                                                      shifted_value))) &&
                         (quest_term_next =
                              (int)(short)k_ui_quests_data_converted +
                              (int)*(short *)((int)&k_ui_quests_data_4 + shifted_value),
                          quest_term_next < quest_term_candidate)) &&
                        (quest_term_candidate <
                         quest_term_next + *(short *)((int)&k_ui_quests_data_6 + shifted_value)))
                        break;
                    quest_index = quest_index + 1 & 0xff;
                    shifted_value = quest_index << 3;
                } while (quest_index < 2);
                if (quest_index == 0) {
                    quest_index = quest_index_next - 1;
                    if (quest_index_next != 0)
                        goto continue_quests_next;
                } else if ((quest_index == 1) && (quest_index_next < 0x20)) {
                    quest_index = quest_index_next + 1;
                continue_quests_next:
                    quest_index_next = quest_index & 0xff;
                }
            } else if (locals.event < 3) {
                text_length = (int)(short)locals.event_position;
                if (locals.event == 1) {
                    quest_term_candidate = (int)FIELD2(locals.event_position, 2);
                    quest_index = 0;
                    do {
                        if ((((short)k_ui_quests_data_scaled + 0xd < text_length) &&
                             (text_length < (short)k_ui_quests_data_scaled + 0x94)) &&
                            ((shifted_value =
                                  quest_index * 0x15 + (short)k_ui_quests_data_converted + 0x2c,
                              shifted_value < quest_term_candidate &&
                                  (quest_term_candidate < shifted_value + 0x15)))) {
                            if (quest_index < 8) {
                                audio_play_sample(6, locals.sample_descriptor_previous, 1, 1);
                                locals.saved_value_next = 1;
                                locals.saved_value = quest_index;
                            }
                            break;
                        }
                        quest_index = quest_index + 1 & 0xff;
                    } while (quest_index < 8);
                    locals.destination_x = 0xff;
                    quest_index = 0;
                    shifted_value = 0;
                    do {
                        quest_term_next = (int)(short)k_ui_quests_data_scaled +
                                          (int)*(short *)((int)&k_ui_quests_data_3 + shifted_value);
                        if ((((quest_term_next < text_length) &&
                              (text_length < quest_term_next + *(short *)((int)&k_ui_quests_data_5 +
                                                                          shifted_value))) &&
                             (quest_term_next =
                                  (int)(short)k_ui_quests_data_converted +
                                  (int)*(short *)((int)&k_ui_quests_data_4 + shifted_value),
                              quest_term_next < quest_term_candidate)) &&
                            (quest_term_candidate <
                             quest_term_next +
                                 *(short *)((int)&k_ui_quests_data_6 + shifted_value))) {
                            channel = 5;
                            sample_descriptor = locals.sample_descriptor_next;
                            locals.saved_value_next = 1;
                            locals.destination_x = quest_index;
                            goto continue_quests_candidate;
                        }
                        quest_index = quest_index + 1 & 0xff;
                        shifted_value = quest_index << 3;
                    } while (quest_index < 2);
                }
            } else if (locals.event == 0x10) {
                if (g_core_session_state_4 != locals.event_code) {
                    if (locals.event_code == 0x69) {
                    continue_quests_previous:
                        if (locals.saved_value == 0) {
                            if (quest_index_next == 0)
                                goto continue_quests;
                            quest_index_next = quest_index_next - 1 & 0xff;
                        } else {
                            locals.saved_value = locals.saved_value - 1 & 0xff;
                        }
                        locals.saved_value_next = 1;
                    } else if ((int)locals.event_code < 0x6a) {
                        if (locals.event_code == 1) {
                            audio_play_sample(4, locals.sample_descriptor, 1, 1);
                            quest_index_next = 0;
                            (*h1_gui->canvas_copy)(0, canvas);
                            (*h1_gui->canvas_release)(canvas);
                            (*h1_gui->canvas_release)(canvas_next);
                            text_length = 0;
                            do {
                                resource_release((uint32_t)*(
                                    uint16_t *)((int)&g_ui_quests_state_candidate + text_length));
                                quest_index_next = quest_index_next + 1 & 0xff;
                                text_length = quest_index_next << 4;
                            } while (quest_index_next < 0x28);
                            quest_term_previous = &g_image_is_decoded + locals.resource_id_next;
                            if (*quest_term_previous != '\0') {
                                (*h1_gui->image_release)(
                                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                                *quest_term_previous = '\0';
                            }
                            quest_term_previous = &g_image_is_decoded + locals.resource_id;
                            if (*quest_term_previous != '\0') {
                                (*h1_gui->image_release)(
                                    (uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                                *quest_term_previous = '\0';
                            }
                            if ((&g_image_is_decoded)[resource_id] != '\0') {
                                (*h1_gui->image_release)(
                                    (uint32_t)(&g_decoded_images + resource_id * 0xc));
                                (&g_image_is_decoded)[resource_id] = '\0';
                            }
                            quest_term_previous = &g_image_is_decoded + locals.resource_id_previous;
                            if (*quest_term_previous != '\0') {
                                (*h1_gui->image_release)(
                                    (uint32_t)(&g_decoded_images +
                                               locals.resource_id_previous * 0xc));
                                *quest_term_previous = '\0';
                            }
                            audio_play_sample(4, (int *)0x0, 0, 0);
                            (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
                            resource_release(0x2715);
                            audio_play_sample(5, (int *)0x0, 0, 0);
                            (*h1_system->audio_sample_release)(
                                (uint32_t)locals.sample_descriptor_next);
                            resource_release(0x2717);
                            audio_play_sample(6, (int *)0x0, 0, 0);
                            (*h1_system->audio_sample_release)(
                                (uint32_t)locals.sample_descriptor_previous);
                            resource_release(0x2716);
                            if (6 < (locals.saved_value_candidate - 1 & 0xff)) {
                                return locals.saved_value_candidate;
                            }
                            if (locals.saved_value_candidate == 4) {
                                return 4;
                            }
                            quest_term = locals.saved_value_candidate < 8;
                            locals.event = 0x10;
                            switch (locals.saved_value_candidate) {
                            case 1:
                                locals.event_code = (uint32_t)g_core_session_state_converted;
                                break;
                            case 2:
                                locals.event_code = (uint32_t)g_core_session_state_saved;
                                break;
                            case 3:
                                locals.event_code = (uint32_t)g_core_session_state_scaled;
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
                            if (quest_term) {
                                /* WARNING: Switch is manually overridden */
                                switch (locals.saved_value_candidate) {
                                case 1:
                                    locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                            (int)k_ui_character_data_8 + 0x2a;
                                    break;
                                case 2:
                                    locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                            (int)k_ui_character_data_8 + 0x46;
                                    break;
                                case 3:
                                    locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                            (int)k_ui_character_data_8 + 100;
                                    break;
                                case 5:
                                    locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                            (int)k_ui_character_data_8 + 0x19a;
                                    break;
                                case 6:
                                    locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                            (int)k_ui_character_data_8 + 0x1b6;
                                    break;
                                case 7:
                                    locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                            (int)k_ui_character_data_8 + 0x1d1;
                                }
                            }
                            canvas =
                                (*h1_gui->event_post)(2, locals.event_code, locals.event_position);
                            return canvas;
                        }
                        if (locals.event_code == 0x67)
                            goto continue_quests_previous;
                    } else if ((locals.event_code == 0x6a) || (locals.event_code == 0x6c)) {
                        if (locals.saved_value < 7) {
                            locals.saved_value = locals.saved_value + 1 & 0xff;
                        } else {
                            if (0x1f < quest_index_next)
                                goto continue_quests;
                            quest_index_next = quest_index_next + 1 & 0xff;
                        }
                        locals.saved_value_next = 1;
                    }
                    channel = 6;
                    sample_descriptor = locals.sample_descriptor_previous;
                continue_quests_candidate:
                    audio_play_sample(channel, sample_descriptor, 1, 1);
                    goto continue_quests_limit;
                }
                locals.event_code = 1;
                (*h1_gui->event_post)(0x10, 1, locals.event_position);
                goto continue_quests;
            }
        continue_quests_limit:
            if ((locals.event == 0x10) &&
                ((uint32_t)g_ui_dialogs_state_next == (locals.event_code & 0xffff))) {
                screenshot_capture();
            }
            if (locals.saved_value_next == 1) {
                locals.saved_value_next = 0;
                (*h1_gui->canvas_copy)(canvas_next, canvas);
                image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas_next, 0,
                                   0x28);
                image_draw(locals.resource_id_previous, k_ui_quests_data_candidate,
                           k_ui_quests_data_limit, 0x1a, 0x12, k_ui_quests_data_part,
                           k_ui_quests_data_saved, canvas_next, 1);
                image_draw(locals.resource_id_next, k_ui_quests_data_scaled,
                           k_ui_quests_data_converted, k_ui_quests_data_remaining,
                           k_ui_quests_data_2, 0, 0, canvas_next, 1);
                image_draw(
                    resource_id, k_ui_quests_data_scaled + 0x95,
                    (short)(((uint32_t)k_ui_quests_data_converted + quest_index_next * 4 + 0x37) *
                                0x10000 >>
                            0x10),
                    k_ui_inventory_data_44, k_ui_inventory_data_45, k_ui_inventory_data_42,
                    k_ui_inventory_data_43, canvas_next, 0);
                if (locals.destination_x != 0xff) {
                    image_draw(resource_id,
                               k_ui_quests_data_scaled +
                                   (&k_ui_quests_data_3)[locals.destination_x * 4],
                               k_ui_quests_data_converted +
                                   (&k_ui_quests_data_4)[locals.destination_x * 4],
                               (&k_ui_quests_data_5)[locals.destination_x * 4],
                               (&k_ui_quests_data_6)[locals.destination_x * 4],
                               (&k_ui_inventory_data_34)[locals.destination_x * 8],
                               (&k_ui_inventory_data_35)[locals.destination_x * 8], canvas_next, 0);
                }
                channel = 0;
                quest_index = quest_index_next;
                do {
                    if ((&g_ui_quests_state_candidate)[quest_index * 8] == 0) {
                        (*h1_gui->text_foreground_set)(0xffffff, canvas_next);
                        quest_index = (uint32_t)k_ui_quests_data_scaled;
                        text_length = string_length(&k_ui_quests_data_previous);
                        text_length = quest_index + 0xd + (text_length * -6 + 0x87U >> 1);
                        text = &k_ui_quests_data_previous;
                    } else {
                        color = 0xff00;
                        if ((&g_ui_quests_state_limit)[quest_index * 0x10] != '\x01') {
                            color = 0xff;
                        }
                        (*h1_gui->text_foreground_set)(color, canvas_next);
                        color = (uint32_t)k_ui_quests_data_scaled;
                        text_length =
                            string_length((char *)(&g_ui_quests_state_saved)[quest_index * 4]);
                        text_length = color + 0xd + (text_length * -6 + 0x87U >> 1);
                        text = (uint8_t *)(&g_ui_quests_state_saved)[quest_index * 4];
                    }
                    (*h1_gui->text_draw_mode)(
                        text_length * 0x10000 >> 0x10,
                        (int)((channel * 0x15 + k_ui_quests_data_converted + 0x2c) * 0x10000) >>
                            0x10,
                        (uint32_t)text, canvas_next, 1);
                    channel = channel + 1 & 0xff;
                    quest_index = quest_index_next + channel;
                } while (channel < 8);
                text_length = locals.saved_value * 0x15 + k_ui_quests_data_converted + 0x2c;
                (*h1_gui->rectangle_outline)(
                    (int)((k_ui_quests_data_scaled + 0xd) * 0x10000) >> 0x10,
                    (text_length + -5) * 0x10000 >> 0x10,
                    (int)((k_ui_quests_data_scaled + 0x93) * 0x10000) >> 0x10,
                    (text_length + 0x10) * 0x10000 >> 0x10, 0xffffff, 0, canvas_next);
                text_length = quest_index_next + locals.saved_value;
                if ((&g_ui_quests_state_limit)[text_length * 0x10] == '\x01') {
                    if ((&g_ui_quests_state_part)[text_length * 0x10] == '\x03') {
                        (*h1_gui->text_foreground_set)(0, canvas_next);
                        text_draw_wrapped(
                            k_ui_quests_data_scaled + 0xb0, k_ui_quests_data_converted + 0x3a,
                            k_ui_quests_data_scaled + 0x147, k_ui_quests_data_converted + 0xd3,
                            -0x7c3959d0, '\0', canvas_next, '\0', 1);
                        (*h1_gui->text_foreground_set)(0x808080, canvas_next);
                        text = &k_ui_quests_data_next;
                    } else {
                        (*h1_gui->text_foreground_set)(0, canvas_next);
                        text_draw_wrapped(
                            k_ui_quests_data_scaled + 0xb0, k_ui_quests_data_converted + 0x3a,
                            k_ui_quests_data_scaled + 0x147, k_ui_quests_data_converted + 0xd3,
                            -0x7c3959e0, '\0', canvas_next, '\0', 1);
                        (*h1_gui->text_foreground_set)(0x808080, canvas_next);
                        text = &k_ui_quests_data;
                    }
                } else {
                    (*h1_gui->text_foreground_set)(0, canvas_next);
                    text_draw_wrapped(
                        k_ui_quests_data_scaled + 0xb0, k_ui_quests_data_converted + 0x3a,
                        k_ui_quests_data_scaled + 0x147, k_ui_quests_data_converted + 0xd3,
                        (&g_ui_quests_state_scaled)[text_length * 4], '\0', canvas_next, '\0', 1);
                    (*h1_gui->text_foreground_set)(0x87a0be, canvas_next);
                    text = (uint8_t *)(&g_ui_quests_state_scaled)[text_length * 4];
                }
                text_draw_wrapped(k_ui_quests_data_scaled + 0xae, k_ui_quests_data_converted + 0x38,
                                  k_ui_quests_data_scaled + 0x145,
                                  k_ui_quests_data_converted + 0xd1, (int)text, '\0', canvas_next,
                                  '\0', 1);
                (*h1_gui->text_foreground_set)(0xffffff, canvas_next);
                (*h1_gui->canvas_copy)(0, canvas_next);
            }
            goto continue_quests;
        }
        canvas = (*h1_gui->canvas_release)(canvas);
    }
    return canvas;
}

/**
 * 读取任务内容并计算或绘制说明文本。
 */
static uint32_t quest_draw_description(void)
{
    uint32_t quest_term;
    int text_length;
    uint32_t masked_value;
    int shifted_value;

    masked_value = 0;
    shifted_value = 0;
    do {
        if (*(uint16_t *)((int)&g_ui_quests_state_candidate + shifted_value) != 0) {
            quest_term = resource_data_get(
                (uint32_t)*(uint16_t *)((int)&g_ui_quests_state_candidate + shifted_value));
            if (quest_term == 0) {
                return 0xd;
            }
            *(char **)((int)&g_ui_quests_state_saved + shifted_value) = (char *)(quest_term + 0xd);
            text_length = string_length((char *)(quest_term + 0xd));
            *(uint32_t *)((int)&g_ui_quests_state_scaled + shifted_value) =
                quest_term + (text_length + 0xeU & 0xffff);
        }
        quest_term = masked_value + 1;
        masked_value = quest_term & 0xff;
        shifted_value = masked_value << 4;
    } while (masked_value < 0x28);
    return quest_term;
}
