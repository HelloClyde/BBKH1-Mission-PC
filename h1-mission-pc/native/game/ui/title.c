/** @file title.c
 * ui/title：按职责组织的原生 C 实现。
 */
#include "game/ui/title.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/core/lifecycle.h"
#include "game/persistence/savegame.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "game/script/execution.h"
#include "game/ui/save_slots.h"
#include "game/ui/settings.h"

static uint32_t title_menu_select(void);
static uint32_t title_start_new_game(void);
static uint32_t title_load_saved_game(void);

/**
 * 绘制标题菜单并返回用户选择的菜单项。
 */
static uint32_t title_menu_select(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint8_t padding_before_sample_descriptor[16];
            int sample_descriptor[8];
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
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_code) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), event_position) == 8, "local record offset");
    bool condition_met;
    bool condition_met_next;
    int shifted_value;
    uint32_t title_index;
    uint32_t resource_id;
    uint32_t resource_id_next;
    uint32_t title_result;

    script_run_resource(99, '\x01', 0);
    resource_id_next = (uint32_t)g_selected_resource;
    image_draw(resource_id_next, 0, 0, 0x1e0, 0x110, 0, 0, 0, 0);
    script_run_resource(99, '\x01', 1);
    resource_id = (uint32_t)g_selected_resource;
    image_draw(resource_id, k_ui_title_data, k_ui_title_data_next, 0x6f, 0x2b, 0, 0, 0, 0);
    audio_read_sample_descriptor(0x2713, locals.sample_descriptor);
    title_result = 0;
    condition_met = true;
    condition_met_next = true;
    (*h1_gui->event_clear_queue)();
    locals.event = 0x144;
    (*h1_gui->event_post)(0x144, locals.event_code, locals.event_position);
    do {
        (*h1_gui->event_poll)((uint32_t)&locals.event);
        if (locals.event == 2) {
            title_index = 0;
            shifted_value = 0;
            do {
                if (((((int)*(short *)((int)&k_ui_title_data + shifted_value) <
                       (int)(short)locals.event_position) &&
                      ((int)(short)locals.event_position <
                       *(short *)((int)&k_ui_title_data + shifted_value) + 0x6f)) &&
                     ((int)*(short *)((int)&k_ui_title_data_next + shifted_value) <
                      (int)FIELD2(locals.event_position, 2))) &&
                    ((int)FIELD2(locals.event_position, 2) <
                     *(short *)((int)&k_ui_title_data_next + shifted_value) + 0x2b)) {
                    condition_met = false;
                    title_result = title_index;
                    break;
                }
                title_index = title_index + 1 & 0xff;
                shifted_value = title_index << 2;
            } while (title_index < 4);
        continue_title:
            event_handle_common_shortcuts(&locals.event);
            if (condition_met_next) {
                image_draw(resource_id_next, 0, 0, 0x1e0, 0x110, 0, 0, 0, 0);
                condition_met_next = false;
                image_draw(resource_id, (&k_ui_title_data)[title_result * 2],
                           (&k_ui_title_data_next)[title_result * 2], 0x6f, 0x2b, 0,
                           (short)title_result * 0x2c, 0, 0);
            }
        } else {
            if (2 < locals.event) {
                if (locals.event == 0x10) {
                    if (locals.event_code == 0x69) {
                    continue_title_next:
                        shifted_value = title_result + 3;
                    continue_title_previous:
                        title_index = shifted_value + (shifted_value >> 2) * -4 & 0xff;
                    } else {
                        title_index = title_result;
                        if ((int)locals.event_code < 0x6a) {
                            if (locals.event_code == 0x1c) {
                                condition_met = false;
                            } else if (locals.event_code == 0x67)
                                goto continue_title_next;
                        } else if ((locals.event_code == 0x6a) || (locals.event_code == 0x6c)) {
                            shifted_value = title_result + 1;
                            goto continue_title_previous;
                        }
                    }
                continue_title_candidate:
                    condition_met_next = true;
                    title_result = title_index;
                } else {
                    if (locals.event != 0x12)
                        goto continue_title_limit;
                    if (locals.event_code == 1) {
                        title_result = 0xfe;
                        goto continue_title_part;
                    }
                }
                audio_play_sample(4, locals.sample_descriptor, 1, 1);
                goto continue_title;
            }
            if (locals.event == 1) {
                title_index = 0;
                shifted_value = 0;
                do {
                    if ((((int)*(short *)((int)&k_ui_title_data + shifted_value) <
                          (int)(short)locals.event_position) &&
                         ((int)(short)locals.event_position <
                          *(short *)((int)&k_ui_title_data + shifted_value) + 0x6f)) &&
                        (((int)*(short *)((int)&k_ui_title_data_next + shifted_value) <
                              (int)FIELD2(locals.event_position, 2) &&
                          ((int)FIELD2(locals.event_position, 2) <
                           *(short *)((int)&k_ui_title_data_next + shifted_value) + 0x2b))))
                        goto continue_title_candidate;
                    title_index = title_index + 1 & 0xff;
                    shifted_value = title_index << 2;
                } while (title_index < 4);
                goto continue_title;
            }
        }
    continue_title_limit:
        if (!condition_met) {
        continue_title_part:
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
            resource_release(0x2713);
            return title_result;
        }
    } while (true);
}

/**
 * 加载新游戏入口脚本并执行角色创建流程。
 */
static uint32_t title_start_new_game(void)
{
    uint32_t draw_value;
    uint32_t title_result;

    draw_value = script_start_scenario(g_scenario_script_id);
    title_result = 1;
    if ((draw_value == 0) || (g_script_error != '\0')) {
        title_result = 0;
    }
    return title_result;
}

/**
 * 选择存档槽并恢复选中存档。
 * 修改状态：g_persistence_savegame_state_4。
 */
static uint32_t title_load_saved_game(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t path_buffer[56];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 0, "local record offset");
    uint32_t slot_index;
    uint32_t title_term;

    do {
        slot_index = save_slot_dialog_run();
        if (slot_index == 0) {
            return 0;
        }
        save_slot_format_path(slot_index, (uint32_t)locals.path_buffer);
        title_term = savegame_load((uint32_t)locals.path_buffer);
    } while (title_term != 1);
    g_persistence_savegame_state_4 = (char)slot_index;
    return 1;
}

/**
 * 播放标题音乐，处理新游戏、读档、设置和退出选项。
 * 修改状态：g_script_error。
 */
uint32_t title_menu_run(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            int sample_descriptor[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_descriptor) == 0, "local record offset");
    bool condition_met;
    uint32_t draw_value;
    uint32_t title_result;

    audio_read_sample_descriptor(0x2711, locals.sample_descriptor);
    audio_play_sample(3, locals.sample_descriptor, 0, 1);
    title_result = 0xfe;
    condition_met = true;
    do {
        g_script_error = 0;
        draw_value = title_menu_select();
        if (draw_value == 2) {
            settings_dialog_run();
        } else if ((int)draw_value < 3) {
            if (draw_value == 0) {
                draw_value = title_start_new_game();
            } else {
                if (draw_value != 1)
                    goto continue_title;
                draw_value = title_load_saved_game();
            }
            title_result = 0;
            if (draw_value == 1)
                break;
            title_result = 1;
        } else if ((draw_value == 3) || (draw_value == 0xfe)) {
            title_result = 0xfe;
            game_request_exit();
            condition_met = false;
        }
    continue_title:
    } while (condition_met);
    audio_play_sample(3, (int *)0x0, 0, 0);
    (*h1_system->audio_sample_release)((uint32_t)locals.sample_descriptor);
    resource_release(0x2711);
    return title_result;
}
