/** @file learning.c
 * skills/learning：按职责组织的原生 C 实现。
 */
#include "game/skills/learning.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/ui/hud.h"

static int skill_learn_from_selection(int actor_address, short previous_skill_id,
                                      short new_skill_id, char show_message);

/** 旧版脚本解析可能丢失首项。只认原版飞镖的后三级和未学习状态，不重建整张技能表。 */
void skills_restore_missing_dart(void)
{
    uint16_t *dart = &g_skills_learning_state;
    if (dart[0] == 0 && dart[1] == 5702 && dart[2] == 5703 && dart[3] == 5704 && dart[4] == 0)
        dart[0] = 5701;
}

/**
 * 显示技能列表、学习条件及当前等级，处理学习与选择。
 * @param actor_address 角色记录的 32 位原生地址。
 * 修改状态：g_core_session_state_17。
 */
uint32_t skills_dialog_run(int actor_address)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[280];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[204];
            int saved_value;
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
            uint8_t padding_before_sample_descriptor_candidate[120];
            int sample_descriptor_candidate[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[208];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[192];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[152];
            uint32_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[172];
            uint32_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[180];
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
            uint8_t padding_before_resource_id_part[164];
            uint32_t resource_id_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_digit_resource[168];
            uint32_t digit_resource;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_saved[176];
            uint32_t resource_id_saved;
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
            uint8_t padding_before_saved_value_candidate[184];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_destination_x[188];
            int destination_x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[196];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[200];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[212];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[216];
            int y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[16];
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 204, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 56,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 88,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_candidate) == 120,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 208, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 192,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 152, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 172, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 180,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_candidate) == 156,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_limit) == 160, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_part) == 164, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), digit_resource) == 168, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_saved) == 176, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 184,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), destination_x) == 188, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 196, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 200, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 212, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 216, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 16, "local record offset");
    uint16_t learning_term;
    bool learning_term_next;
    uint32_t canvas;
    uint32_t canvas_next;
    int shifted_value;
    int text_length;
    uint32_t learning_term_previous;
    int learning_term_candidate;
    H1GuiApi_event_post_Fn *effect_value;
    H1GuiApi_text_draw_mode_Fn *effect_value_next;
    short *learning_term_limit;
    uint8_t *message;
    short destination_x;
    int *sample_descriptor;
    short destination_y;
    uint8_t *learning_term_part;
    int learning_term_saved;
    char *learning_term_scaled;
    char *learning_term_converted;
    uint32_t channel;
    uint16_t *learning_term_remaining;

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
            locals.saved_value = 1;
            (*h1_gui->font_select)(0, canvas_next);
            audio_read_sample_descriptor(0x2715, locals.sample_descriptor);
            audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
            audio_read_sample_descriptor(0x2717, locals.sample_descriptor_previous);
            audio_read_sample_descriptor(0x2716, locals.sample_descriptor_candidate);
            audio_play_sample(4, locals.sample_descriptor, 1, 1);
            locals.saved_value_next = 1;
            locals.saved_value_previous = 0;
            (*h1_gui->canvas_copy)(canvas_next, 0);
            script_run_resource(99, '\x01', 0x14);
            locals.resource_id = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 9);
            locals.resource_id_next = (uint32_t)g_selected_resource;
            locals.resource_id_previous = 0;
            (*h1_gui->canvas_copy)(canvas, canvas_next);
            script_run_resource(99, '\x01', 0x3a);
            locals.resource_id_candidate = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x3b);
            locals.resource_id_limit = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x3c);
            locals.resource_id_part = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0x10);
            locals.digit_resource = (uint32_t)g_selected_resource;
            script_run_resource(99, '\x01', 0xe);
            locals.resource_id_saved = (uint32_t)g_selected_resource;
            locals.event = 0x144;
            (*h1_gui->event_post)(0x144, locals.event_code, locals.event_position);
            locals.saved_value_candidate = 0xff;
            locals.destination_x = 0xff;
            locals.saved_value_limit = 0;
            locals.saved_value_part = 0xff;
            do {
                (*h1_gui->event_poll)((uint32_t)&locals.event);
                if (locals.event != 2) {
                    if (locals.event < 3) {
                        learning_term_saved = (int)(short)locals.event_position;
                        if (locals.event == 1) {
                            shifted_value = (int)FIELD2(locals.event_position, 2);
                            if ((short)k_skills_learning_data_limit + 0x12 < learning_term_saved) {
                                text_length = (uint32_t)k_skills_learning_data_limit << 0x10;
                                if (learning_term_saved <
                                    (short)k_skills_learning_data_limit + 0xe1) {
                                    if (shifted_value <= (short)k_skills_learning_data_part + 0x2f)
                                        goto continue_learning;
                                    text_length = (uint32_t)k_skills_learning_data_limit << 0x10;
                                    if (shifted_value < (short)k_skills_learning_data_part + 0x70) {
                                        channel = 0;
                                        locals.saved_value_previous = 0;
                                        text_length = 0;
                                        do {
                                            learning_term_candidate =
                                                (int)(short)k_skills_learning_data_limit +
                                                (int)*(
                                                    short
                                                        *)((int)&k_skills_learning_data_converted +
                                                           text_length);
                                            if ((((learning_term_candidate < learning_term_saved) &&
                                                  (learning_term_saved <
                                                   learning_term_candidate + 0x18)) &&
                                                 (learning_term_candidate =
                                                      (int)(short)k_skills_learning_data_part +
                                                      (int)*(
                                                          short
                                                              *)((int)&k_skills_learning_data_remaining +
                                                                 text_length),
                                                  learning_term_candidate < shifted_value)) &&
                                                ((shifted_value < learning_term_candidate + 0x18 &&
                                                  (locals.saved_value_candidate = 0xff,
                                                   (&g_skills_learning_state)[text_length +
                                                                              channel] != 0)))) {
                                                locals.saved_value_candidate = 1;
                                                locals.saved_value_previous = 1;
                                                locals.saved_value_next = 1;
                                                locals.resource_id_previous = channel;
                                                audio_play_sample(
                                                    7, locals.sample_descriptor_candidate, 1, 1);
                                            }
                                            channel = channel + 1 & 0xff;
                                            text_length = channel << 2;
                                        } while (channel < 0xc);
                                        goto continue_learning_saved;
                                    }
                                }
                            } else {
                            continue_learning:
                                text_length = (uint32_t)k_skills_learning_data_limit << 0x10;
                            }
                            if (((learning_term_saved <= (text_length >> 0x10) + 0x12) ||
                                 ((text_length >> 0x10) + 0xbd <= learning_term_saved)) ||
                                ((shifted_value <= (short)k_skills_learning_data_part + 0xb5 ||
                                  (channel = 0,
                                   (short)k_skills_learning_data_part + 0xd0 <= shifted_value)))) {
                                if (((((int)(short)k_skills_learning_data_limit +
                                           (int)k_skills_learning_data_2 <
                                       learning_term_saved) &&
                                      (learning_term_saved <
                                       (int)(short)k_skills_learning_data_limit +
                                           (int)k_skills_learning_data_2 +
                                           (int)k_skills_learning_data_4)) &&
                                     ((int)(short)k_skills_learning_data_part +
                                          (int)k_skills_learning_data_3 <
                                      shifted_value)) &&
                                    (channel = 5,
                                     shifted_value < (int)(short)k_skills_learning_data_part +
                                                         (int)k_skills_learning_data_3 +
                                                         (int)k_skills_learning_data_5)) {
                                    sample_descriptor = locals.sample_descriptor_next;
                                    locals.destination_x = 0;
                                } else if ((((int)(short)k_skills_learning_data_limit +
                                                 (int)k_skills_learning_data_6 <
                                             learning_term_saved) &&
                                            (learning_term_saved <
                                             (int)(short)k_skills_learning_data_limit +
                                                 (int)k_skills_learning_data_6 +
                                                 (int)k_skills_learning_data_8)) &&
                                           (((int)(short)k_skills_learning_data_part +
                                                     (int)k_skills_learning_data_7 <
                                                 shifted_value &&
                                             (shifted_value <
                                              (int)(short)k_skills_learning_data_part +
                                                  (int)k_skills_learning_data_7 +
                                                  (int)k_skills_learning_data_9)))) {
                                    channel = 5;
                                    sample_descriptor = locals.sample_descriptor_next;
                                    locals.destination_x = 1;
                                } else if (((((int)(short)k_skills_learning_data_limit +
                                                  (int)k_skills_learning_data_10 <
                                              learning_term_saved) &&
                                             (learning_term_saved <
                                              (int)(short)k_skills_learning_data_limit +
                                                  (int)k_skills_learning_data_10 +
                                                  (int)k_skills_learning_data_12)) &&
                                            ((int)(short)k_skills_learning_data_part +
                                                 (int)k_skills_learning_data_11 <
                                             shifted_value)) &&
                                           (channel = 5,
                                            shifted_value <
                                                (int)(short)k_skills_learning_data_part +
                                                    (int)k_skills_learning_data_11 +
                                                    (int)k_skills_learning_data_13)) {
                                    sample_descriptor = locals.sample_descriptor_next;
                                    locals.destination_x = 2;
                                } else if (((((int)(short)k_skills_learning_data_limit +
                                                  (int)k_skills_learning_data_14 <
                                              learning_term_saved) &&
                                             (learning_term_saved <
                                              (int)(short)k_skills_learning_data_limit +
                                                  (int)k_skills_learning_data_14 +
                                                  (int)k_skills_learning_data_16)) &&
                                            ((int)(short)k_skills_learning_data_part +
                                                 (int)k_skills_learning_data_15 <
                                             shifted_value)) &&
                                           (shifted_value <
                                            (int)(short)k_skills_learning_data_part +
                                                (int)k_skills_learning_data_15 +
                                                (int)k_skills_learning_data_17)) {
                                    channel = 6;
                                    sample_descriptor = locals.sample_descriptor_previous;
                                    locals.destination_x = 3;
                                } else {
                                    if (((learning_term_saved <=
                                          (int)(short)k_skills_learning_data_limit +
                                              (int)k_skills_learning_data_18) ||
                                         ((int)(short)k_skills_learning_data_limit +
                                              (int)k_skills_learning_data_18 +
                                              (int)k_skills_learning_data_20 <=
                                          learning_term_saved)) ||
                                        ((shifted_value <= (int)(short)k_skills_learning_data_part +
                                                               (int)k_skills_learning_data_19 ||
                                          (sample_descriptor = locals.sample_descriptor_previous,
                                           (int)(short)k_skills_learning_data_part +
                                                   (int)k_skills_learning_data_19 +
                                                   (int)k_skills_learning_data_21 <=
                                               shifted_value)))) {
                                        locals.saved_value_candidate = 0xff;
                                        locals.destination_x = 0xff;
                                        goto continue_learning_saved;
                                    }
                                    channel = 6;
                                    locals.destination_x = 4;
                                }
                                locals.saved_value_next = 1;
                                goto continue_learning_next;
                            }
                            text_length = 0;
                            do {
                                text_length = (int)(short)k_skills_learning_data_limit +
                                              (text_length + channel) * 4;
                                if (((text_length + 0x12 < learning_term_saved) &&
                                     (learning_term_saved < text_length + 0x2e)) &&
                                    (((short)k_skills_learning_data_part + 0xb5 < shifted_value &&
                                      ((shifted_value < (short)k_skills_learning_data_part + 0xd0 &&
                                        (locals.saved_value_candidate = 0xff,
                                         (&g_skills_learning_state_limit)[channel] != 0)))))) {
                                    locals.saved_value_candidate = 2;
                                    locals.saved_value_next = 1;
                                    locals.resource_id_previous = channel;
                                    audio_play_sample(7, locals.sample_descriptor_candidate, 1, 1);
                                }
                                channel = channel + 1 & 0xff;
                                text_length = channel << 3;
                            } while (channel < 5);
                        }
                    } else if (locals.event == 0x10) {
                        if (g_core_session_state_saved == locals.event_code) {
                            effect_value = h1_gui->event_post;
                            goto continue_learning_previous;
                        }
                        sample_descriptor = locals.sample_descriptor;
                        if (locals.event_code == 1) {
                            locals.saved_value = 0;
                        }
                        channel = 4;
                    continue_learning_next:
                        audio_play_sample(channel, sample_descriptor, 1, 1);
                    }
                    goto continue_learning_saved;
                }
                learning_term_saved = (int)(short)locals.event_position;
                locals.saved_value_next = 1;
                locals.destination_x = 0xff;
                locals.saved_value_previous = 0;
                shifted_value = (int)locals.event_position >> 0x10;
                if (((((short)k_skills_learning_data_limit + 0x12e < learning_term_saved) &&
                      (learning_term_saved < (short)k_skills_learning_data_limit + 0x14e)) &&
                     ((short)k_skills_learning_data_part + 3 < shifted_value)) &&
                    (shifted_value < (short)k_skills_learning_data_part + 0x18)) {
                    locals.event = 0x10;
                    effect_value = h1_gui->event_post;
                continue_learning_previous:
                    locals.event_code = 1;
                    (*effect_value)(0x10, 1, locals.event_position);
                    goto continue_learning_remaining;
                }
                if ((((int)(short)k_skills_learning_data_limit + (int)k_skills_learning_data_2 <
                      learning_term_saved) &&
                     (learning_term_saved < (int)(short)k_skills_learning_data_limit +
                                                (int)k_skills_learning_data_2 +
                                                (int)k_skills_learning_data_4)) &&
                    (((int)(short)k_skills_learning_data_part + (int)k_skills_learning_data_3 <
                          shifted_value &&
                      (shifted_value < (int)(short)k_skills_learning_data_part +
                                           (int)k_skills_learning_data_3 +
                                           (int)k_skills_learning_data_5)))) {
                    if (locals.saved_value_candidate != 1)
                        goto continue_learning_saved;
                    learning_term_saved = locals.resource_id_previous * 4;
                    if (*(char *)(&g_skills_learning_state_previous +
                                  locals.resource_id_previous * 5) == 0) {
                        channel = 0xffffffff;
                    } else {
                        channel = (*(char *)(&g_skills_learning_state_previous +
                                             locals.resource_id_previous * 5) +
                                   -1) *
                                      0x1000000 >>
                                  0x18;
                    }
                    message = &k_skills_learning_data_27;
                    if (channel != 0xffffffff) {
                        message = &k_skills_learning_data_28;
                    }
                    shifted_value = dialog_confirm_run((uint32_t)message);
                    if (shifted_value != 0) {
                        message = &k_skills_learning_data_29;
                        if ((short)actor_record(actor_address)->learning_points != 0) {
                            if (channel == 0xffffffff) {
                                learning_term_saved =
                                    learning_term_saved + locals.resource_id_previous;
                                shifted_value = skill_learn_from_selection(
                                    actor_address, 0,
                                    (&g_skills_learning_state)[learning_term_saved], '\x01');
                                if (shifted_value != 1)
                                    goto continue_learning_remaining;
                                actor_record(actor_address)->learning_points =
                                    (short)actor_record(actor_address)->learning_points + -1;
                                (&g_skills_learning_state_previous)[learning_term_saved] = 1;
                            } else if ((channel & 0xff) < 3) {
                                learning_term_saved =
                                    learning_term_saved + locals.resource_id_previous;
                                shifted_value = learning_term_saved + channel;
                                shifted_value = skill_learn_from_selection(
                                    actor_address, (&g_skills_learning_state)[shifted_value],
                                    (&g_skills_learning_state_next)[shifted_value], '\x02');
                                if (shifted_value != 1)
                                    goto continue_learning_remaining;
                                actor_record(actor_address)->learning_points =
                                    (short)actor_record(actor_address)->learning_points + -1;
                                (&g_skills_learning_state_previous)[learning_term_saved] =
                                    (short)channel + 2;
                            } else if (2 < (int)channel) {
                                message = &k_skills_learning_data_30;
                                goto continue_learning_candidate;
                            }
                            goto continue_learning_saved;
                        }
                    continue_learning_candidate:
                        dialog_notice_show((uint32_t)message, 100, 0);
                    }
                } else {
                    if ((((int)(short)k_skills_learning_data_limit + (int)k_skills_learning_data_6 <
                          learning_term_saved) &&
                         (learning_term_saved < (int)(short)k_skills_learning_data_limit +
                                                    (int)k_skills_learning_data_6 +
                                                    (int)k_skills_learning_data_8)) &&
                        (((int)(short)k_skills_learning_data_part + (int)k_skills_learning_data_7 <
                              shifted_value &&
                          (shifted_value < (int)(short)k_skills_learning_data_part +
                                               (int)k_skills_learning_data_7 +
                                               (int)k_skills_learning_data_9)))) {
                        if (locals.saved_value_candidate == 1) {
                            if (*(char *)(&g_skills_learning_state_previous +
                                          locals.resource_id_previous * 5) == 0) {
                                learning_term_saved = -1;
                            } else {
                                learning_term_saved = (*(char *)(&g_skills_learning_state_previous +
                                                                 locals.resource_id_previous * 5) +
                                                       -1) *
                                                          0x1000000 >>
                                                      0x18;
                            }
                            if (learning_term_saved == -1)
                                goto continue_learning_remaining;
                            channel = 0;
                            shifted_value = 0;
                            do {
                                if (*(short *)((int)&g_skills_learning_state_limit +
                                               shifted_value) == 0) {
                                    locals.saved_value_saved = 0;
                                    goto continue_learning_limit;
                                }
                                if ((&g_skills_learning_state)[locals.resource_id_previous * 5 +
                                                               learning_term_saved] ==
                                    *(short *)((int)&g_skills_learning_state_limit +
                                               shifted_value)) {
                                    locals.saved_value_saved = 1;
                                    goto continue_learning_saved;
                                }
                                channel = channel + 1 & 0xff;
                                shifted_value = channel << 1;
                            } while (channel < 5);
                            if (locals.saved_value_saved == 0) {
                            continue_learning_limit:
                                if (channel < 5) {
                                    (&g_skills_learning_state_limit)[channel] =
                                        (&g_skills_learning_state)[locals.resource_id_previous * 5 +
                                                                   learning_term_saved];
                                }
                            }
                        }
                    } else if (((((int)(short)k_skills_learning_data_limit +
                                      (int)k_skills_learning_data_10 <
                                  learning_term_saved) &&
                                 (learning_term_saved < (int)(short)k_skills_learning_data_limit +
                                                            (int)k_skills_learning_data_10 +
                                                            (int)k_skills_learning_data_12)) &&
                                ((int)(short)k_skills_learning_data_part +
                                     (int)k_skills_learning_data_11 <
                                 shifted_value)) &&
                               (shifted_value < (int)(short)k_skills_learning_data_part +
                                                    (int)k_skills_learning_data_11 +
                                                    (int)k_skills_learning_data_13)) {
                        if (locals.saved_value_candidate == 2) {
                            channel = locals.resource_id_previous;
                            if (locals.resource_id_previous != 4) {
                                for (; channel < 4; channel = channel + 1 & 0xff) {
                                    (&g_skills_learning_state_limit)[channel] =
                                        (&g_core_session_state_14)[channel];
                                }
                            }
                            g_core_session_state_17 = 0;
                            channel = skill_find_slot(g_skills_learning_state_limit,
                                                      actor_address + 0x204, 0x14);
                            if (channel == 0xffff) {
                                actor_record(actor_address)->selected_equipment_slot = 0;
                            } else {
                                actor_record(actor_address)->selected_equipment_slot =
                                    (char)channel;
                            }
                        }
                    } else if ((((int)(short)k_skills_learning_data_limit +
                                     (int)k_skills_learning_data_14 <
                                 learning_term_saved) &&
                                (learning_term_saved < (int)(short)k_skills_learning_data_limit +
                                                           (int)k_skills_learning_data_14 +
                                                           (int)k_skills_learning_data_16)) &&
                               (((int)(short)k_skills_learning_data_part +
                                         (int)k_skills_learning_data_15 <
                                     shifted_value &&
                                 (shifted_value < (int)(short)k_skills_learning_data_part +
                                                      (int)k_skills_learning_data_15 +
                                                      (int)k_skills_learning_data_17)))) {
                        if (locals.saved_value_candidate == 2) {
                            if (locals.resource_id_previous != 4) {
                                learning_term_limit =
                                    &g_skills_learning_state_limit + locals.resource_id_previous;
                                if ((*learning_term_limit != 0) &&
                                    (destination_x =
                                         (&g_core_session_state_14)[locals.resource_id_previous],
                                     destination_x != 0)) {
                                    (&g_core_session_state_14)[locals.resource_id_previous] =
                                        *learning_term_limit;
                                    locals.resource_id_previous = locals.resource_id_previous + 1;
                                continue_learning_part:
                                    locals.resource_id_previous =
                                        locals.resource_id_previous & 0xff;
                                    *learning_term_limit = destination_x;
                                    goto continue_learning_saved;
                                }
                            }
                            goto continue_learning_remaining;
                        }
                    } else if ((((int)(short)k_skills_learning_data_limit +
                                     (int)k_skills_learning_data_18 <
                                 learning_term_saved) &&
                                (learning_term_saved < (int)(short)k_skills_learning_data_limit +
                                                           (int)k_skills_learning_data_18 +
                                                           (int)k_skills_learning_data_20)) &&
                               (((int)(short)k_skills_learning_data_part +
                                         (int)k_skills_learning_data_19 <
                                     shifted_value &&
                                 (shifted_value < (int)(short)k_skills_learning_data_part +
                                                      (int)k_skills_learning_data_19 +
                                                      (int)k_skills_learning_data_21)))) {
                        if (locals.saved_value_candidate == 2) {
                            if (locals.resource_id_previous != 0) {
                                learning_term_limit =
                                    &g_skills_learning_state_limit + locals.resource_id_previous;
                                if ((*learning_term_limit != 0) &&
                                    (destination_x = *(short *)(&g_skills_learning_state_candidate +
                                                                locals.resource_id_previous * 2),
                                     destination_x != 0)) {
                                    *(short *)(&g_skills_learning_state_candidate +
                                               locals.resource_id_previous * 2) =
                                        *learning_term_limit;
                                    locals.resource_id_previous = locals.resource_id_previous - 1;
                                    goto continue_learning_part;
                                }
                            }
                            goto continue_learning_remaining;
                        }
                    } else if (((learning_term_saved - 1U < 0x1df) && (0xfe < shifted_value)) &&
                               (channel = 1, shifted_value < 0x110)) {
                        text_length = 4;
                        do {
                            if (((*(short *)(text_length + -0x7c39552c) < learning_term_saved) &&
                                 (learning_term_saved <
                                  *(short *)(text_length + -0x7c39552c) + 0x1a)) &&
                                ((*(short *)(text_length + -0x7c39552a) < shifted_value &&
                                  (shifted_value < *(short *)(text_length + -0x7c39552a) + 0x12))))
                                break;
                            channel = channel + 1 & 0xff;
                            text_length = channel << 2;
                        } while (channel < 8);
                        if ((channel - 1 & 0xff) < 7) {
                            if ((channel == 2) && (locals.saved_value_limit == 0)) {
                                locals.saved_value_limit = 1;
                                goto continue_learning_remaining;
                            }
                            locals.event = 0x10;
                            locals.event_code = 1;
                            locals.saved_value_part = channel;
                            (*h1_gui->event_post)(0x10, 1, locals.event_position);
                        }
                    }
                continue_learning_saved:
                    event_handle_common_shortcuts(&locals.event);
                    if (locals.saved_value_next == 1) {
                        locals.saved_value_next = 0;
                        locals.y = locals.resource_id_previous * 4;
                        if (*(char *)(&g_skills_learning_state_previous +
                                      locals.resource_id_previous * 5) == 0) {
                            learning_term_saved = -1;
                        } else {
                            learning_term_saved = (*(char *)(&g_skills_learning_state_previous +
                                                             locals.resource_id_previous * 5) +
                                                   -1) *
                                                      0x1000000 >>
                                                  0x18;
                        }
                        channel = 0;
                        (*h1_gui->canvas_copy)(canvas_next, canvas);
                        image_draw_blended(locals.resource_id, 0, 0, 0x1e0, 0x110, 0, 0,
                                           canvas_next, 0, 0x28);
                        image_draw(locals.resource_id_next, k_skills_learning_data,
                                   k_skills_learning_data_next, 0x1a, 0x12,
                                   k_skills_learning_data_previous,
                                   k_skills_learning_data_candidate, canvas_next, 1);
                        image_draw(locals.resource_id_candidate, k_skills_learning_data_limit,
                                   k_skills_learning_data_part, k_skills_learning_data_saved,
                                   k_skills_learning_data_scaled, 0, 0, canvas_next, 1);
                        do {
                            shifted_value = 0;
                            if (*(char *)(&g_skills_learning_state_previous + channel * 5) != 0) {
                                shifted_value =
                                    (*(char *)(&g_skills_learning_state_previous + channel * 5) +
                                     -1) *
                                        0x1000000 >>
                                    0x18;
                            }
                            if (((uint16_t)(&g_skills_learning_state)[channel * 5 +
                                                                      shifted_value] != 0) &&
                                (learning_term_previous = resource_data_get(
                                     (uint32_t)(uint16_t)(&g_skills_learning_state)[channel * 5 +
                                                                                    shifted_value]),
                                 learning_term_previous != 0)) {
                                image_draw((uint32_t)*(uint16_t *)(learning_term_previous + 0x10),
                                           k_skills_learning_data_limit +
                                               (&k_skills_learning_data_converted)[channel * 2],
                                           k_skills_learning_data_part +
                                               (&k_skills_learning_data_remaining)[channel * 2],
                                           0x18, 0x18, 0, 0, canvas_next, 1);
                                if ((&g_skills_learning_state_previous)[channel * 5] == 0) {
                                    image_draw_blended(
                                        locals.resource_id,
                                        k_skills_learning_data_limit +
                                            (&k_skills_learning_data_converted)[channel * 2],
                                        k_skills_learning_data_part +
                                            (&k_skills_learning_data_remaining)[channel * 2],
                                        0x18, 0x18, 0, 0, canvas_next, 0, 0x41);
                                }
                            }
                            channel = channel + 1 & 0xff;
                        } while (channel < 0xc);
                        channel = 0;
                        shifted_value = 0;
                        do {
                            if ((*(uint16_t *)((int)&g_skills_learning_state_limit +
                                               shifted_value) != 0) &&
                                (learning_term_previous = resource_data_get(
                                     (uint32_t)*(uint16_t *)((int)&g_skills_learning_state_limit +
                                                             shifted_value)),
                                 learning_term_previous != 0)) {
                                image_draw((uint32_t)*(uint16_t *)(learning_term_previous + 0x10),
                                           (short)(((uint32_t)k_skills_learning_data_limit +
                                                    channel * 0x24 + 0x14) *
                                                       0x10000 >>
                                                   0x10),
                                           k_skills_learning_data_part + 0xb7, 0x18, 0x18, 0, 0,
                                           canvas_next, 1);
                            }
                            channel = channel + 1 & 0xff;
                            shifted_value = channel << 1;
                        } while (channel < 5);
                        channel = 0;
                        shifted_value = 0;
                        do {
                            if ((&g_skills_learning_state_previous)[shifted_value + channel] != 0) {
                                bytes_fill(locals.record_buffer, '\0', 5);
                                (*h1_gui->integer_format)(
                                    (uint32_t)(uint16_t)(&g_skills_learning_state_previous)
                                        [shifted_value + channel],
                                    (uint32_t)locals.record_buffer, 10);
                                (*h1_gui->text_draw_mode)(
                                    (int)(((uint32_t)k_skills_learning_data_limit +
                                           (uint32_t)*(
                                               uint16_t *)((int)&k_skills_learning_data_converted +
                                                           shifted_value) +
                                           0x12) *
                                          0x10000) >>
                                        0x10,
                                    (int)(((uint32_t)k_skills_learning_data_part +
                                           (uint32_t)*(
                                               uint16_t *)((int)&k_skills_learning_data_remaining +
                                                           shifted_value) +
                                           0xc) *
                                          0x10000) >>
                                        0x10,
                                    (uint32_t)locals.record_buffer, canvas_next, 1);
                            }
                            channel = channel + 1 & 0xff;
                            shifted_value = channel << 2;
                        } while (channel < 0xc);
                        hud_draw_number(k_skills_learning_data_limit + k_skills_learning_data_22,
                                        k_skills_learning_data_part + k_skills_learning_data_23,
                                        (uint32_t)actor_record(actor_address)->learning_points,
                                        (uint16_t)locals.digit_resource, k_ui_character_data_20,
                                        (uint32_t)k_ui_character_data_21, '\x02', '\0', '\x01',
                                        canvas_next);
                        if (locals.saved_value_candidate == 1) {
                            destination_x =
                                k_skills_learning_data_limit +
                                *(short *)((int)&k_skills_learning_data_converted + locals.y) + -3;
                            destination_y =
                                k_skills_learning_data_part +
                                *(short *)((int)&k_skills_learning_data_remaining + locals.y) + -3;
                        continue_learning_scaled:
                            image_draw(locals.resource_id_part, destination_x, destination_y, 0x1e,
                                       0x1e, 0, 0, canvas_next, 1);
                        } else if ((locals.saved_value_candidate == 2) &&
                                   ((&g_skills_learning_state_limit)[locals.resource_id_previous] !=
                                    0)) {
                            destination_x = k_skills_learning_data_limit +
                                            (short)locals.resource_id_previous * 0x24 + 0x11;
                            destination_y = k_skills_learning_data_part + 0xb4;
                            goto continue_learning_scaled;
                        }
                        if (locals.destination_x != 0xff) {
                            image_draw(locals.resource_id_limit,
                                       k_skills_learning_data_limit +
                                           (&k_skills_learning_data_2)[locals.destination_x * 4],
                                       k_skills_learning_data_part +
                                           (&k_skills_learning_data_3)[locals.destination_x * 4],
                                       (&k_skills_learning_data_4)[locals.destination_x * 4],
                                       (&k_skills_learning_data_5)[locals.destination_x * 4],
                                       *(short *)(locals.destination_x * 4 + -0x7c3950a0),
                                       *(short *)(locals.destination_x * 4 + -0x7c39509e),
                                       canvas_next, 0);
                        }
                        if (locals.saved_value_previous != 0) {
                            if (learning_term_saved == -1) {
                                shifted_value = locals.y + locals.resource_id_previous;
                            } else {
                                shifted_value =
                                    locals.y + locals.resource_id_previous + learning_term_saved;
                            }
                            if (((uint16_t)(&g_skills_learning_state)[shifted_value] != 0) &&
                                (learning_term_scaled = (char *)resource_data_get(
                                     (uint32_t)(uint16_t)(&g_skills_learning_state)[shifted_value]),
                                 shifted_value = locals.y, learning_term_scaled != (char *)0x0)) {
                                learning_term_remaining =
                                    (uint16_t *)(&k_skills_learning_data_24 + locals.y);
                                image_draw_blended(
                                    locals.resource_id_saved,
                                    k_skills_learning_data_limit + *learning_term_remaining,
                                    k_skills_learning_data_part +
                                        *(short *)(&k_skills_learning_data_25 + locals.y),
                                    0x82, 0xbe, 0, 0, canvas_next, 0, 0x50);
                                learning_term = *learning_term_remaining;
                                channel = (uint32_t)k_skills_learning_data_limit;
                                text_length = string_length(learning_term_scaled + 0x3c);
                                (*h1_gui->text_draw_mode)(
                                    (int)((channel + learning_term +
                                           (text_length * -6 + 0x82U >> 1)) *
                                          0x10000) >>
                                        0x10,
                                    (int)(((uint32_t)k_skills_learning_data_part +
                                           (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                   shifted_value) +
                                           0x10) *
                                          0x10000) >>
                                        0x10,
                                    (uint32_t)(learning_term_scaled + 0x3c), canvas_next, 1);
                                (*h1_gui->text_draw_mode)(
                                    (int)(((uint32_t)k_skills_learning_data_limit +
                                           (uint32_t)*learning_term_remaining + 0x10) *
                                          0x10000) >>
                                        0x10,
                                    (int)(((uint32_t)k_skills_learning_data_part +
                                           (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                   shifted_value) +
                                           0x28) *
                                          0x10000) >>
                                        0x10,
                                    0x83c6b9d0, canvas_next, 1);
                                text_length = locals.y + locals.resource_id_previous;
                                learning_term_part = locals.record_buffer;
                                if ((&g_skills_learning_state_previous)[text_length] == 0) {
                                    text_length = (uint32_t)k_skills_learning_data_limit +
                                                  (uint32_t)*learning_term_remaining;
                                    shifted_value =
                                        (uint32_t)k_skills_learning_data_part +
                                        (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                shifted_value);
                                    effect_value_next = h1_gui->text_draw_mode;
                                    learning_term_part = (uint8_t *)0x83c6ba3c;
                                } else {
                                    bytes_fill(learning_term_part, '\0', 5);
                                    (*h1_gui->integer_format)(
                                        (uint32_t)(uint16_t)(&g_skills_learning_state_previous)
                                            [text_length],
                                        (uint32_t)learning_term_part, 10);
                                    string_append((char *)learning_term_part,
                                                  &k_skills_learning_data_26);
                                    text_length = (uint32_t)k_skills_learning_data_limit +
                                                  (uint32_t)*learning_term_remaining;
                                    shifted_value =
                                        (uint32_t)k_skills_learning_data_part +
                                        (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                shifted_value);
                                    effect_value_next = h1_gui->text_draw_mode;
                                }
                                (*effect_value_next)((text_length + 0x50) * 0x10000 >> 0x10,
                                                     (shifted_value + 0x28) * 0x10000 >> 0x10,
                                                     (uint32_t)learning_term_part, canvas_next, 1);
                                shifted_value = locals.y;
                                if ((&g_skills_learning_state_previous)
                                        [locals.y + locals.resource_id_previous] == 0) {
                                    learning_term_remaining =
                                        (uint16_t *)(&k_skills_learning_data_24 + locals.y);
                                    (*h1_gui->text_draw_mode)(
                                        (int)(((uint32_t)k_skills_learning_data_limit +
                                               (uint32_t)*learning_term_remaining + 0x10) *
                                              0x10000) >>
                                            0x10,
                                        (int)(((uint32_t)k_skills_learning_data_part +
                                               (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                       locals.y) +
                                               0x38) *
                                              0x10000) >>
                                            0x10,
                                        0x83c6ba14, canvas_next, 1);
                                    bytes_fill(locals.record_buffer, '\0', 5);
                                    (*h1_gui->integer_format)(
                                        (uint32_t)*(uint16_t *)(learning_term_scaled + 6),
                                        (uint32_t)locals.record_buffer, 10);
                                    (*h1_gui->text_draw_mode)(
                                        (int)(((uint32_t)k_skills_learning_data_limit +
                                               (uint32_t)*learning_term_remaining + 0x58) *
                                              0x10000) >>
                                            0x10,
                                        (int)(((uint32_t)k_skills_learning_data_part +
                                               (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                       shifted_value) +
                                               0x38) *
                                              0x10000) >>
                                            0x10,
                                        (uint32_t)locals.record_buffer, canvas_next, 1);
                                    if (*learning_term_scaled == '\x01') {
                                        learning_term_saved =
                                            (uint32_t)k_skills_learning_data_limit +
                                            (uint32_t)*learning_term_remaining;
                                        shifted_value =
                                            (uint32_t)k_skills_learning_data_part +
                                            (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                    shifted_value);
                                        effect_value_next = h1_gui->text_draw_mode;
                                        channel = 0x83c6ba30;
                                    } else {
                                        learning_term_saved =
                                            (uint32_t)k_skills_learning_data_limit +
                                            (uint32_t)*learning_term_remaining;
                                        shifted_value =
                                            (uint32_t)k_skills_learning_data_part +
                                            (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                    shifted_value);
                                        effect_value_next = h1_gui->text_draw_mode;
                                        channel = 0x83c6ba24;
                                    }
                                    (*effect_value_next)((learning_term_saved + 0x10) * 0x10000 >>
                                                             0x10,
                                                         (shifted_value + 0x48) * 0x10000 >> 0x10,
                                                         channel, canvas_next, 1);
                                    bytes_fill(locals.record_buffer, '\0', 5);
                                    (*h1_gui->integer_format)(
                                        (uint32_t)*(uint16_t *)(learning_term_scaled + 6),
                                        (uint32_t)locals.record_buffer, 10);
                                    shifted_value =
                                        (uint32_t)k_skills_learning_data_part +
                                        (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                locals.y);
                                    learning_term_saved =
                                        (uint32_t)k_skills_learning_data_limit +
                                        (uint32_t)*(uint16_t *)(&k_skills_learning_data_24 +
                                                                locals.y) +
                                        0x4c;
                                    effect_value_next = h1_gui->text_draw_mode;
                                continue_learning_converted:
                                    (*effect_value_next)(learning_term_saved * 0x10000 >> 0x10,
                                                         (shifted_value + 0x48) * 0x10000 >> 0x10,
                                                         (uint32_t)locals.record_buffer,
                                                         canvas_next, 1);
                                } else if ((uint16_t)(&g_skills_learning_state_previous)
                                               [locals.y + locals.resource_id_previous] < 4) {
                                    learning_term_converted = (char *)0x0;
                                    if (((uint16_t)(&g_skills_learning_state_next)
                                             [locals.y + locals.resource_id_previous +
                                              learning_term_saved] != 0) &&
                                        (learning_term_converted = (char *)resource_data_get(
                                             (uint32_t)(uint16_t)(&g_skills_learning_state_next)
                                                 [locals.y + locals.resource_id_previous +
                                                  learning_term_saved]),
                                         learning_term_converted == (char *)0x0))
                                        goto continue_learning_remaining;
                                    learning_term_saved = locals.y;
                                    learning_term_remaining =
                                        (uint16_t *)(&k_skills_learning_data_24 + locals.y);
                                    (*h1_gui->text_draw_mode)(
                                        (int)(((uint32_t)k_skills_learning_data_limit +
                                               (uint32_t)*learning_term_remaining + 0x10) *
                                              0x10000) >>
                                            0x10,
                                        (int)(((uint32_t)k_skills_learning_data_part +
                                               (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                       locals.y) +
                                               0x38) *
                                              0x10000) >>
                                            0x10,
                                        0x83c6b9e0, canvas_next, 1);
                                    bytes_fill(locals.record_buffer, '\0', 5);
                                    (*h1_gui->integer_format)(
                                        (uint32_t)*(uint16_t *)(learning_term_converted + 6),
                                        (uint32_t)locals.record_buffer, 10);
                                    (*h1_gui->text_draw_mode)(
                                        (int)(((uint32_t)k_skills_learning_data_limit +
                                               (uint32_t)*learning_term_remaining + 0x70) *
                                              0x10000) >>
                                            0x10,
                                        (int)(((uint32_t)k_skills_learning_data_part +
                                               (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                       learning_term_saved) +
                                               0x38) *
                                              0x10000) >>
                                            0x10,
                                        (uint32_t)locals.record_buffer, canvas_next, 1);
                                    if (*learning_term_converted == '\x01') {
                                        shifted_value = (uint32_t)k_skills_learning_data_limit +
                                                        (uint32_t)*learning_term_remaining;
                                        learning_term_saved =
                                            (uint32_t)k_skills_learning_data_part +
                                            (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                    learning_term_saved);
                                        effect_value_next = h1_gui->text_draw_mode;
                                        channel = 0x83c6ba04;
                                    } else {
                                        shifted_value = (uint32_t)k_skills_learning_data_limit +
                                                        (uint32_t)*learning_term_remaining;
                                        learning_term_saved =
                                            (uint32_t)k_skills_learning_data_part +
                                            (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                    learning_term_saved);
                                        effect_value_next = h1_gui->text_draw_mode;
                                        channel = 0x83c6b9f4;
                                    }
                                    (*effect_value_next)((shifted_value + 0x10) * 0x10000 >> 0x10,
                                                         (learning_term_saved + 0x48) * 0x10000 >>
                                                             0x10,
                                                         channel, canvas_next, 1);
                                    bytes_fill(locals.record_buffer, '\0', 5);
                                    (*h1_gui->integer_format)(
                                        (uint32_t)*(uint16_t *)(learning_term_converted + 6),
                                        (uint32_t)locals.record_buffer, 10);
                                    shifted_value =
                                        (uint32_t)k_skills_learning_data_part +
                                        (uint32_t)*(uint16_t *)(&k_skills_learning_data_25 +
                                                                locals.y);
                                    learning_term_saved =
                                        (uint32_t)k_skills_learning_data_limit +
                                        (uint32_t)*(uint16_t *)(&k_skills_learning_data_24 +
                                                                locals.y) +
                                        100;
                                    effect_value_next = h1_gui->text_draw_mode;
                                    goto continue_learning_converted;
                                }
                                text_draw_wrapped(
                                    k_skills_learning_data_limit +
                                        *(short *)(&k_skills_learning_data_24 + locals.y) + 4,
                                    k_skills_learning_data_part +
                                        *(short *)(&k_skills_learning_data_25 + locals.y) + 0x58,
                                    k_skills_learning_data_limit +
                                        *(short *)(&k_skills_learning_data_24 + locals.y) + 0x7e,
                                    k_skills_learning_data_part +
                                        *(short *)(&k_skills_learning_data_25 + locals.y) + 0xaf,
                                    (int)(learning_term_scaled + 0x4a), '\0', canvas_next, '\0', 1);
                            }
                        }
                        (*h1_gui->canvas_copy)(0, canvas_next);
                    }
                }
            continue_learning_remaining:
            } while (locals.saved_value != 0);
            channel = 0;
            (*h1_gui->canvas_copy)(0, canvas);
            (*h1_gui->canvas_release)(canvas);
            (*h1_gui->canvas_release)(canvas_next);
            do {
                canvas = 0;
                do {
                    canvas_next =
                        (uint32_t)(uint16_t)(&g_skills_learning_state)[channel * 5 + canvas];
                    if ((canvas_next != 0) &&
                        (canvas_next = resource_data_get(canvas_next), canvas_next != 0)) {
                        if ((&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x10)] != '\0') {
                            (*h1_gui->image_release)(
                                (uint32_t)(&g_decoded_images +
                                           (uint32_t)*(uint16_t *)(canvas_next + 0x10) * 0xc));
                            (&g_image_is_decoded)[*(uint16_t *)(canvas_next + 0x10)] = 0;
                        }
                        resource_release(
                            (uint32_t)(uint16_t)(&g_skills_learning_state)[channel * 5 + canvas]);
                    }
                    canvas = canvas + 1 & 0xff;
                } while (canvas < 4);
                channel = channel + 1 & 0xff;
            } while (channel < 0xc);
            learning_term_scaled = &g_image_is_decoded + locals.resource_id;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)((uint32_t)(&g_decoded_images + locals.resource_id * 0xc));
                *learning_term_scaled = '\0';
            }
            learning_term_scaled = &g_image_is_decoded + locals.resource_id_candidate;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_candidate * 0xc));
                *learning_term_scaled = '\0';
            }
            learning_term_scaled = &g_image_is_decoded + locals.resource_id_limit;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_limit * 0xc));
                *learning_term_scaled = '\0';
            }
            learning_term_scaled = &g_image_is_decoded + locals.resource_id_part;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_part * 0xc));
                *learning_term_scaled = '\0';
            }
            learning_term_scaled = &g_image_is_decoded + locals.digit_resource;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.digit_resource * 0xc));
                *learning_term_scaled = '\0';
            }
            learning_term_scaled = &g_image_is_decoded + locals.resource_id_next;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_next * 0xc));
                *learning_term_scaled = '\0';
            }
            learning_term_scaled = &g_image_is_decoded + locals.resource_id_saved;
            if (*learning_term_scaled != '\0') {
                (*h1_gui->image_release)(
                    (uint32_t)(&g_decoded_images + locals.resource_id_saved * 0xc));
                *learning_term_scaled = '\0';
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
            if (((locals.saved_value_part - 1 & 0xff) < 7) &&
                (canvas = 0x10, locals.saved_value_part != 2)) {
                learning_term_next = locals.saved_value_part < 8;
                locals.event = 0x10;
                switch (locals.saved_value_part) {
                case 1:
                    locals.event_code = (uint32_t)g_core_session_state_converted;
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
                (*h1_gui->event_post)(0x10, locals.event_code, locals.event_position);
                locals.event = 2;
                if (learning_term_next) {
                    /* WARNING: Switch is manually overridden */
                    switch (locals.saved_value_part) {
                    case 1:
                        locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                (int)k_ui_character_data_8 + 0x2a;
                        break;
                    case 3:
                        locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                (int)k_ui_character_data_8 + 100;
                        break;
                    case 4:
                        locals.event_position = (k_ui_character_data_9 + 8) * 0x10000 +
                                                (int)k_ui_character_data_8 + 0x17c;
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
                canvas = (*h1_gui->event_post)(2, locals.event_code, locals.event_position);
            }
        }
    }
    return canvas;
}

/**
 * 从选择的技能记录加载定义并提交学习。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static int skill_learn_from_selection(int actor_address, short previous_skill_id,
                                      short new_skill_id, char show_message)
{
    uint32_t resource_id;
    uint8_t *allocation;
    uint16_t *effect_value;
    uint32_t learning_index;
    uint32_t learning_result;
    uint8_t *learning_term;

    resource_id = (uint32_t)(uint16_t)previous_skill_id;
    learning_result = 0;
    if (show_message == '\x01') {
        learning_result = skill_learn(actor_address, new_skill_id, '\x01');
    } else {
        learning_index = 0;
        if (show_message == '\x02') {
            do {
                if (*(uint16_t *)(learning_index * 0x48 + actor_address + 0x204) == resource_id) {
                    if (0x13 < learning_index) {
                        return 0;
                    }
                    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x48);
                    if (allocation == (uint8_t *)0x0) {
                        return 0;
                    }
                    bytes_fill(allocation, '\0', 0x48);
                    learning_term = (uint8_t *)(actor_address + learning_index * 0x48 + 0x204);
                    bytes_copy_forward(allocation, learning_term, 0x48);
                    resource_release(resource_id);
                    bytes_fill(learning_term, '\0', 0x48);
                    learning_result = skill_learn(actor_address, new_skill_id, '\x01');
                    learning_index = 0;
                    if (learning_result == 0) {
                        bytes_copy_forward(learning_term, allocation, 0x48);
                    } else {
                        do {
                            effect_value = &g_skills_learning_state_limit + learning_index;
                            learning_index = learning_index + 1 & 0xff;
                            if (*effect_value == resource_id) {
                                *effect_value = new_skill_id;
                            }
                        } while (learning_index < 5);
                        *(char *)(actor_address + 0x82) = *(char *)(actor_address + 0x82) + -1;
                    }
                    (*h1_gui->heap_release)((uint32_t)allocation);
                    return learning_result;
                }
                learning_index = learning_index + 1 & 0xff;
            } while (learning_index < 0x14);
        }
    }
    return learning_result;
}

/**
 * 校验技能点和学习条件，更新角色技能记录。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t skill_learn(int actor_address, uint16_t skill_id, char show_message)
{
    uint16_t learning_term;
    uint16_t learning_term_next;
    uint8_t *learning_term_previous;
    uint8_t *message;
    uint32_t learning_index;
    int learning_term_candidate;

    learning_term_previous = (uint8_t *)resource_data_get((uint32_t)skill_id);
    if (learning_term_previous == (uint8_t *)0x0) {
        return 0;
    }
    if (show_message != '\0') {
        message = &k_skills_learning_data_31;
        if (actor_record(actor_address)->level < *(uint16_t *)(learning_term_previous + 6))
            goto continue_learning_next;
        if (*learning_term_previous == '\x01') {
            learning_term = *(uint16_t *)(learning_term_previous + 8);
            message = (uint8_t *)0x83c6bb10;
            learning_term_next = actor_record(actor_address)->spirit_points;
        } else {
            if (*learning_term_previous != '\x02')
                goto continue_learning;
            learning_term = *(uint16_t *)(learning_term_previous + 8);
            learning_term_next = actor_record(actor_address)->skill_points;
            message = &k_skills_learning_data_33;
        }
        if (learning_term_next < learning_term)
            goto continue_learning_next;
    }
continue_learning:
    learning_index = 0;
    do {
        if (*(short *)(learning_index * 0x48 + actor_address + 0x204) == 0) {
            if (learning_index < 0x14) {
                learning_term_candidate = actor_address + learning_index * 0x48;
                bytes_copy_forward((uint8_t *)(learning_term_candidate + 0x210),
                                   learning_term_previous, 0x3c);
                *(uint8_t *)(learning_term_candidate + 0x20b) = 0;
                *(uint16_t *)(learning_term_candidate + 0x20e) = 0;
                *(uint16_t *)(learning_term_candidate + 0x204) = skill_id;
                *(uint16_t *)(learning_term_candidate + 0x206) = 0;
                *(uint8_t *)(learning_term_candidate + 0x208) = 0;
                *(uint8_t *)(learning_term_candidate + 0x209) = 0;
                *(uint8_t *)(learning_term_candidate + 0x20a) = 0;
                *(uint16_t *)(learning_term_candidate + 0x20c) = 0;
                *(char *)(actor_address + 0x82) = *(char *)(actor_address + 0x82) + '\x01';
                resource_release((uint32_t)skill_id);
                if (show_message == '\0') {
                    return 1;
                }
                dialog_notice_show(0x83c6baf0, 100, 0);
                return 1;
            }
            break;
        }
        learning_index = learning_index + 1 & 0xff;
    } while (learning_index < 0x14);
    message = &k_skills_learning_data_32;
continue_learning_next:
    dialog_notice_show((uint32_t)message, 100, 0);
    return 0;
}

/**
 * 按技能编号搜索角色技能记录数组。
 */
uint32_t skill_find_slot(short skill_id, int skill_records, uint32_t record_count)
{
    uint32_t learning_result;
    uint32_t masked_value;

    learning_result = 0;
    if ((record_count & 0xffff) != 0) {
        do {
            masked_value = learning_result + 1 & 0xffff;
            if (*(short *)(learning_result * 0x48 + skill_records) == skill_id) {
                return learning_result;
            }
            learning_result = masked_value;
        } while (masked_value < (record_count & 0xffff));
    }
    return 0xffff;
}
