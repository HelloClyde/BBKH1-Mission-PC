/** @file save_slots.c
 * ui/save_slots：按职责组织的原生 C 实现。
 */
#include "game/ui/save_slots.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/persistence/savegame.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"

static uint32_t save_slot_draw_summary(uint32_t slot_index);
static uint32_t save_slot_exists(uint8_t slot_index);
static uint32_t save_slot_read_actor(char *save_path, uint32_t actor_buffer);
static uint32_t save_slot_delete(uint8_t slot_index);
static uint32_t save_slot_read_summary(uint8_t slot_index, uint16_t *level_out,
                                       uint8_t *appearance_out, uint8_t *actor_kind_out);

/**
 * 绘制存档槽列表，选择读取或删除的存档。
 */
uint32_t save_slot_dialog_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[184];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[120];
            uint32_t saved_value;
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
            uint8_t padding_before_saved_value_next[112];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[116];
            int saved_value_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 120, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_next) == 48,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor_previous) == 80,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 112, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 116,
                   "local record offset");
    char save_slot_flag;
    uint32_t canvas;
    uint32_t save_slot_index;
    int shifted_value;
    int *sample_descriptor;
    uint32_t save_slot_index_next;
    int shifted_value_next;
    int save_slot_term;
    uint32_t resource_id;
    uint32_t resource_id_next;
    uint32_t channel;

    canvas = (*h1_gui->canvas_create)();
    save_slot_index = 0;
    if (canvas != 0) {
        (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
        save_slot_index = 0;
        channel = 0xff;
        (*h1_gui->text_background_set)(0, canvas);
        locals.saved_value = 0x2aaa0000;
        (*h1_gui->font_select)(0, canvas);
        script_run_resource(99, '\x01', 4);
        resource_id = (uint32_t)g_selected_resource;
        script_run_resource(99, '\x01', 0x1e);
        resource_id_next = (uint32_t)g_selected_resource;
        audio_read_sample_descriptor(0x2713, locals.sample_descriptor);
        audio_read_sample_descriptor(0x2714, locals.sample_descriptor_next);
        audio_read_sample_descriptor(0x2716, locals.sample_descriptor_previous);
        locals.event = 0x144;
        (*h1_gui->event_post)(0x144, locals.event_code, locals.event_position);
        locals.saved_value_next = 1;
        locals.saved_value = locals.saved_value | 0xaaab;
        locals.saved_value_previous = 1;
        do {
            (*h1_gui->event_poll)((uint32_t)&locals.event);
            save_slot_flag = (char)save_slot_index;
            if (locals.event == 2) {
                channel = 0xff;
                locals.saved_value_previous = 1;
                save_slot_index_next = 0;
                shifted_value_next = 0;
                do {
                    if (((((int)*(short *)((int)&k_ui_save_slots_data_remaining +
                                           shifted_value_next) <
                           (int)(short)locals.event_position) &&
                          ((int)(short)locals.event_position <
                           (int)*(short *)((int)&k_ui_save_slots_data_remaining +
                                           shifted_value_next) +
                               (int)*(short *)((int)&k_ui_save_slots_data_3 +
                                               shifted_value_next))) &&
                         ((int)*(short *)((int)&k_ui_save_slots_data_2 + shifted_value_next) <
                          (int)FIELD2(locals.event_position, 2))) &&
                        ((int)FIELD2(locals.event_position, 2) <
                         (int)*(short *)((int)&k_ui_save_slots_data_2 + shifted_value_next) +
                             (int)*(short *)((int)&k_ui_save_slots_data_4 + shifted_value_next)))
                        break;
                    save_slot_index_next = save_slot_index_next + 1 & 0xff;
                    shifted_value_next = save_slot_index_next << 3;
                } while (save_slot_index_next < 3);
                if (save_slot_index_next == 1) {
                    save_slot_index = 0;
                    break;
                }
                if (save_slot_index_next < 2) {
                    if (((save_slot_index_next == 0) && (save_slot_index != 0xff)) &&
                        (save_slot_index_next = save_slot_exists(save_slot_flag + '\x01'),
                         save_slot_index_next != 0)) {
                        save_slot_delete(save_slot_flag + '\x01');
                    }
                } else if (((save_slot_index_next == 2) && (save_slot_index != 0xff)) &&
                           (save_slot_index_next = save_slot_exists(save_slot_flag + '\x01'),
                            save_slot_index_next != 0)) {
                continue_save_slots:
                    save_slot_index = save_slot_index + 1 & 0xff;
                    break;
                }
            } else if (locals.event < 3) {
                shifted_value_next = (int)(short)locals.event_position;
                if (locals.event == 1) {
                    save_slot_term = (int)FIELD2(locals.event_position, 2);
                    save_slot_index_next = 0;
                    do {
                        shifted_value = (save_slot_index_next & 1) * 0xa6;
                        if ((((shifted_value + 0x2a < shifted_value_next) &&
                              (shifted_value_next < shifted_value + 0xc4)) &&
                             (shifted_value = (save_slot_index_next >> 1) * 0x15,
                              shifted_value + 0x41 < save_slot_term)) &&
                            (save_slot_term < shifted_value + 0x56)) {
                            audio_play_sample(6, locals.sample_descriptor_previous, 1, 1);
                            locals.saved_value_previous = 1;
                            save_slot_index = save_slot_index_next;
                            break;
                        }
                        save_slot_index_next = save_slot_index_next + 1 & 0xff;
                    } while (save_slot_index_next < 0xc);
                    save_slot_index_next = 0;
                    shifted_value = 0;
                    do {
                        if (((*(short *)((int)&k_ui_save_slots_data_remaining + shifted_value) <
                              shifted_value_next) &&
                             (shifted_value_next <
                              (int)*(short *)((int)&k_ui_save_slots_data_remaining +
                                              shifted_value) +
                                  (int)*(short *)((int)&k_ui_save_slots_data_3 + shifted_value))) &&
                            ((*(short *)((int)&k_ui_save_slots_data_2 + shifted_value) <
                                  save_slot_term &&
                              (save_slot_term <
                               (int)*(short *)((int)&k_ui_save_slots_data_2 + shifted_value) +
                                   (int)*(short *)((int)&k_ui_save_slots_data_4 +
                                                   shifted_value))))) {
                            if (save_slot_index_next == 0) {
                                channel = 5;
                                sample_descriptor = locals.sample_descriptor_next;
                            } else {
                                channel = 4;
                                sample_descriptor = locals.sample_descriptor;
                            }
                            audio_play_sample(channel, sample_descriptor, 1, 1);
                            locals.saved_value_previous = 1;
                            channel = save_slot_index_next;
                            break;
                        }
                        save_slot_index_next = save_slot_index_next + 1 & 0xff;
                        shifted_value = save_slot_index_next << 3;
                    } while (save_slot_index_next < 3);
                    if (locals.saved_value_previous != 1) {
                        save_slot_index = 0xff;
                        channel = 0xff;
                    }
                }
            } else if (locals.event == 0x10) {
                if (locals.event_code == 0x69) {
                    shifted_value_next = save_slot_index + 0xb;
                continue_save_slots_next:
                    locals.saved_value_previous = 1;
                    save_slot_index =
                        shifted_value_next +
                            (int)((int64_t)shifted_value_next * (int64_t)(int)locals.saved_value >>
                                  0x21) *
                                -0xc &
                        0xff;
                } else {
                    if (0x69 < (int)locals.event_code) {
                        if (locals.event_code == 0x6a) {
                            shifted_value_next = save_slot_index + 1;
                        } else {
                            if (locals.event_code != 0x6c)
                                goto continue_save_slots_previous;
                            shifted_value_next = save_slot_index + 2;
                        }
                        goto continue_save_slots_next;
                    }
                    if (locals.event_code == 0x1c) {
                        if ((save_slot_index != 0xff) &&
                            (save_slot_index_next = save_slot_exists(save_slot_flag + '\x01'),
                             save_slot_index_next != 0))
                            goto continue_save_slots;
                    } else if (locals.event_code == 0x67) {
                        shifted_value_next = save_slot_index + 10;
                        goto continue_save_slots_next;
                    }
                }
            continue_save_slots_previous:
                audio_play_sample(4, locals.sample_descriptor, 1, 1);
            } else if ((locals.event == 0x12) && (locals.event_code == 1)) {
                save_slot_index = 0;
                locals.saved_value_next = 0;
            }
            event_handle_common_shortcuts(&locals.event);
            if (locals.saved_value_previous == 1) {
                image_draw(resource_id, 0, 0, 0x1e0, 0x110, 0, 0, canvas, 0);
                save_slot_draw_summary(canvas);
                locals.saved_value_previous = 0;
                if (save_slot_index != 0xff) {
                    shifted_value_next = (save_slot_index & 1) * 0xa6;
                    save_slot_term = (save_slot_index >> 1) * 0x15;
                    (*h1_gui->rectangle_outline)(shifted_value_next + 0x2a, save_slot_term + 0x41,
                                                 shifted_value_next + 0xc4, save_slot_term + 0x56,
                                                 0xffffff, 0, canvas);
                }
                if (channel != 0xff) {
                    image_draw(resource_id_next, (&k_ui_save_slots_data_remaining)[channel * 4],
                               (&k_ui_save_slots_data_2)[channel * 4],
                               (&k_ui_save_slots_data_3)[channel * 4],
                               (&k_ui_save_slots_data_4)[channel * 4],
                               *(short *)(channel * 8 + -0x7c395304),
                               *(short *)(channel * 8 + -0x7c395302), canvas, 0);
                }
                (*h1_gui->canvas_copy)(0, canvas);
            }
        } while (locals.saved_value_next != 0);
        (*h1_gui->canvas_release)(canvas);
        if ((&g_image_is_decoded)[resource_id] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id * 0xc));
            (&g_image_is_decoded)[resource_id] = '\0';
        }
        if ((&g_image_is_decoded)[resource_id_next] != '\0') {
            (*h1_gui->image_release)((uint32_t)(&g_decoded_images + resource_id_next * 0xc));
            (&g_image_is_decoded)[resource_id_next] = '\0';
        }
        audio_play_sample(4, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
        resource_release(0x2713);
        audio_play_sample(5, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_next);
        resource_release(0x2714);
        audio_play_sample(6, (int *)0x0, 0, 0);
        (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor_previous);
        resource_release(0x2716);
    }
    return save_slot_index;
}

/**
 * 读取并绘制存档槽中的角色摘要。
 */
static uint32_t save_slot_draw_summary(uint32_t slot_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[160];
        struct __attribute__((packed)) {
            uint8_t padding_before_path_buffer[32];
            uint8_t path_buffer[56];
        };
        struct __attribute__((packed)) {
            uint8_t actor_buffer[12];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_level[96];
            uint16_t level;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_appearance[98];
            uint8_t appearance;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_actor_kind[99];
            uint8_t actor_kind[5];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[88];
            uint8_t record_buffer[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[12];
            char record_buffer_next[20];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), actor_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), level) == 96, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), appearance) == 98, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), actor_kind) == 99, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 88, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 12, "local record offset");
    uint32_t save_slot_term;
    int text_length;
    H1GuiApi_text_draw_mode_Fn *draw_value;
    uint8_t *save_slot_term_next;
    uint32_t slot_index_next;
    int layout_position;

    slot_index_next = 1;
    do {
        save_slot_format_path(slot_index_next, (uint32_t)locals.path_buffer);
        layout_position = 0x2a;
        if ((slot_index_next & 1) == 0) {
            layout_position = 0xd0;
        }
        save_slot_term =
            save_slot_read_actor((char *)locals.path_buffer, (uint32_t)locals.actor_buffer);
        if (save_slot_term == 0) {
            text_length = string_length(&k_ui_save_slots_data);
            draw_value = h1_gui->text_draw_mode;
            save_slot_term_next = &k_ui_save_slots_data;
        } else {
            save_slot_read_summary((uint8_t)slot_index_next, &locals.level, &locals.appearance,
                                   locals.actor_kind);
            bytes_fill(locals.path_buffer, '\0', 0x32);
            bytes_fill(locals.record_buffer, '\0', 5);
            string_copy((char *)locals.path_buffer, locals.record_buffer_next);
            string_append((char *)locals.path_buffer, &k_ui_save_slots_data_next);
            (*h1_gui->integer_format)((uint32_t)locals.level, (uint32_t)locals.record_buffer, 10);
            string_append((char *)locals.path_buffer, (char *)locals.record_buffer);
            string_append((char *)locals.path_buffer, &k_ui_save_slots_data_previous);
            string_append((char *)locals.path_buffer, &k_ui_save_slots_data_candidate);
            text_length = string_length((char *)locals.path_buffer);
            draw_value = h1_gui->text_draw_mode;
            save_slot_term_next = locals.path_buffer;
        }
        (*draw_value)((int)((layout_position + (text_length * -6 + 0x9bU >> 1)) * 0x10000) >> 0x10,
                      ((int)(slot_index_next - 1) >> 1) * 0x15 + 0x46,
                      (uint32_t)save_slot_term_next, slot_index, 1);
        save_slot_term = slot_index_next + 1;
        slot_index_next = save_slot_term & 0xff;
    } while (slot_index_next < 0xd);
    return save_slot_term;
}

/**
 * 检查指定编号的存档文件是否存在。
 */
static uint32_t save_slot_exists(uint8_t slot_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t path_buffer[56];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 0, "local record offset");
    uint32_t save_file;

    save_slot_format_path((uint32_t)slot_index, (uint32_t)locals.path_buffer);
    save_file = (*h1_gui->file_open)((uint32_t)locals.path_buffer, 0x83c6a72c);
    if (save_file != 0) {
        (*h1_gui->file_close)(save_file);
    }
    return (uint32_t)(save_file != 0);
}

/**
 * 读取存档头部中的角色数据用于预览。
 */
static uint32_t save_slot_read_actor(char *save_path, uint32_t actor_buffer)
{
    uint32_t save_file;
    uint32_t header_offset_or_status;

    save_file = (*h1_gui->file_open)((uint32_t)save_path, 0x83c6a72c);
    header_offset_or_status = 0;
    if (save_file != 0) {
        bytes_fill((uint8_t *)save_path, '\0', 0x10);
        (*h1_gui->file_read)((uint32_t)save_path, 0x10, 1, save_file);
        if ((*save_path != 'V') ||
            ((((header_offset_or_status = 0x1c, save_path[1] == 'E' && (save_path[2] == 'R')) &&
               (save_path[3] == 'S')) &&
              (((save_path[4] == 'I' && (save_path[5] == 'O')) &&
                (header_offset_or_status = 0x2c, save_path[6] != 'N')))))) {
            header_offset_or_status = 0x1c;
        }
        (*h1_gui->file_seek)(save_file, header_offset_or_status, 0);
        (*h1_gui->file_read)(actor_buffer, 0x1c, 1, save_file);
        savegame_decode_bytes(actor_buffer, 0x1c);
        (*h1_gui->file_close)(save_file);
        header_offset_or_status = 1;
    }
    return header_offset_or_status;
}

/**
 * 确认后删除指定存档槽文件。
 * 修改状态：g_script_error。
 */
static uint32_t save_slot_delete(uint8_t slot_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint8_t padding_before_message[56];
            uint32_t message;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[60];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[64];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[68];
            uint16_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[70];
            uint8_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t path_buffer[56];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), message) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 68, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 70,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 0, "local record offset");
    int save_slot_term;

    locals.message = k_ui_save_slots_data_limit;
    locals.saved_value = k_ui_save_slots_data_part;
    locals.saved_value_next = k_ui_save_slots_data_saved;
    locals.saved_value_previous = k_ui_save_slots_data_scaled;
    locals.saved_value_candidate = k_ui_save_slots_data_converted;
    save_slot_term = dialog_confirm_run((uint32_t)&locals.message);
    if (save_slot_term != 0) {
        save_slot_format_path((uint32_t)slot_index, (uint32_t)locals.path_buffer);
        (*h1_gui->file_remove)((uint32_t)locals.path_buffer);
        g_script_error = 0;
    }
    return (uint32_t)(save_slot_term != 0);
}

/**
 * 读取并解码存档中用于列表显示的摘要。
 */
static uint32_t save_slot_read_summary(uint8_t slot_index, uint16_t *level_out,
                                       uint8_t *appearance_out, uint8_t *actor_kind_out)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[208];
        struct __attribute__((packed)) {
            uint8_t path_buffer;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[1];
            char saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_next[2];
            char saved_byte_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_previous[3];
            char saved_byte_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_candidate[4];
            char saved_byte_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_limit[5];
            char saved_byte_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_part[6];
            char saved_byte_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[56];
            uint8_t record_buffer[25];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_saved[83];
            uint8_t saved_byte_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte_scaled[81];
            uint8_t saved_byte_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[88];
            uint16_t record_buffer_next[40];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 1, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_next) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_previous) == 3, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_candidate) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_limit) == 5, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_part) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_saved) == 83, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_scaled) == 81, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 88, "local record offset");
    uint32_t file_handle;
    uint32_t offset;
    H1GuiApi_file_close_Fn *draw_value;

    save_slot_format_path((uint32_t)slot_index, (uint32_t)&locals.path_buffer);
    file_handle = (*h1_gui->file_open)((uint32_t)&locals.path_buffer, 0x83c6a72c);
    offset = 0;
    if (file_handle != 0) {
        bytes_fill(&locals.path_buffer, '\0', 0x10);
        (*h1_gui->file_read)((uint32_t)&locals.path_buffer, 0x10, 1, file_handle);
        if ((locals.path_buffer != 'V') ||
            ((((offset = 0x1c, locals.saved_byte == 'E' && (locals.saved_byte_next == 'R')) &&
               (locals.saved_byte_previous == 'S')) &&
              (((locals.saved_byte_candidate == 'I' && (locals.saved_byte_limit == 'O')) &&
                (offset = 0x2c, locals.saved_byte_part != 'N')))))) {
            offset = 0x1c;
        }
        (*h1_gui->file_seek)(file_handle, offset, 0);
        (*h1_gui->file_read)((uint32_t)locals.record_buffer, 0x1c, 1, file_handle);
        savegame_decode_bytes((int)locals.record_buffer, 0x1c);
        *appearance_out = locals.saved_byte_saved;
        *actor_kind_out = locals.saved_byte_scaled;
        (*h1_gui->file_read)((uint32_t)locals.record_buffer_next, 0x50, 1, file_handle);
        savegame_decode_bytes((int)locals.record_buffer_next, 0x50);
        draw_value = h1_gui->file_close;
        *level_out = locals.record_buffer_next[0];
        (*draw_value)(file_handle);
        offset = 1;
    }
    return offset;
}
