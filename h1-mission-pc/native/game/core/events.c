/** @file events.c
 * core/events：按职责组织的原生 C 实现。
 */
#include "game/core/events.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/ui/dialogs.h"

/**
 * 抓取当前画布并按原文件格式写出截图。
 * 修改状态：g_persistence_savegame_state。
 */
uint32_t screenshot_capture(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_pixel_pointer[16];
            uint8_t pixel_pointer[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[20];
            uint16_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[22];
            short saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[18];
            uint16_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            char record_buffer[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), pixel_pointer) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 22, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 18, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    uint8_t *event_value;
    uint8_t *allocation;
    uint32_t file_handle;
    uint8_t *allocation_next;
    uint8_t *event_term;
    int event_term_next;
    int event_term_previous;
    int event_term_candidate;
    int event_value_next;

    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x5fa36);
    if (allocation == (uint8_t *)0x0) {
        file_handle = dialog_notice_show(0x83c6a6bc, 0x32, 0);
    } else {
        file_handle = (*h1_gui->canvas_read_pixels)((uint32_t)locals.pixel_pointer, 0);
        if (file_handle != 0) {
            bytes_copy_forward(allocation, &k_core_events_data_part, 0x36);
            event_term_previous = (int)((locals.saved_value - 1) * 0x10000) >> 0x10;
            event_term_candidate = ((short)locals.saved_value + -1) * (int)locals.saved_value_next;
            event_value_next = 0;
            if (-1 < event_term_previous) {
                do {
                    event_term_next = 0;
                    if (0 < (int)((uint32_t)locals.saved_value_previous << 0x10)) {
                        event_term = (uint8_t *)(event_term_candidate + file_handle);
                        allocation_next = allocation + event_value_next + 0x36;
                        do {
                            *allocation_next = *event_term;
                            event_term_next = (event_term_next + 1) * 0x10000 >> 0x10;
                            allocation_next[1] = event_term[1];
                            event_value = event_term + 2;
                            event_term = event_term + 4;
                            allocation_next[2] = *event_value;
                            allocation_next = allocation_next + 3;
                        } while (event_term_next < (short)locals.saved_value_previous);
                    }
                    event_term_previous = (event_term_previous + -1) * 0x10000 >> 0x10;
                    event_term_candidate = event_term_candidate - locals.saved_value_next;
                    event_value_next = event_value_next + 0x5a0;
                } while (-1 < event_term_previous);
            }
            allocation_next = (uint8_t *)(*h1_gui->heap_allocate)(0xff);
            if (allocation_next != (uint8_t *)0x0) {
                string_copy((char *)allocation_next, &k_core_events_data);
                (*h1_gui->integer_format)((uint32_t)g_persistence_savegame_state,
                                          (uint32_t)locals.record_buffer, 10);
                string_append((char *)allocation_next, locals.record_buffer);
                string_append((char *)allocation_next, &k_core_events_data_next);
                g_persistence_savegame_state = g_persistence_savegame_state + 1;
                if (g_persistence_savegame_state == -1) {
                    g_persistence_savegame_state = 0;
                }
                file_handle = (*h1_gui->file_open)((uint32_t)allocation_next, 0x83c6a6b8);
                if (file_handle == 0) {
                    (*h1_gui->heap_release)((uint32_t)allocation);
                    allocation = allocation_next;
                } else {
                    (*h1_gui->file_write)((uint32_t)allocation, 0x5fa36, 1, file_handle);
                    (*h1_gui->file_close)(file_handle);
                    (*h1_gui->heap_release)((uint32_t)allocation_next);
                }
            }
        }
        file_handle = (*h1_gui->heap_release)((uint32_t)allocation);
    }
    return file_handle;
}

/**
 * 停止声音并释放当前游戏会话中的临时资源。
 */
uint32_t game_abort_to_title(void)
{
    uint32_t event_result;

    audio_play_sample(0, (int *)0x0, 0, 0);
    audio_play_sample(1, (int *)0x0, 0, 0);
    audio_play_sample(2, (int *)0x0, 0, 0);
    audio_play_sample(3, (int *)0x0, 0, 0);
    audio_play_sample(4, (int *)0x0, 0, 0);
    audio_play_sample(5, (int *)0x0, 0, 0);
    audio_play_sample(6, (int *)0x0, 0, 0);
    audio_play_sample(7, (int *)0x0, 0, 0);
    (*h1_system->audio_device_pause)();
    resource_release_all();
    image_release_decoded_frames();
    event_result = audio_release_sample_buffers();
    return event_result;
}

/**
 * 清空原游戏事件记录。
 * 修改状态：g_scene_script_flag, g_script_opcodes_world_state, g_map_resource_id,
 * g_scenario_script_id。
 */
uint32_t event_clear(void)
{
    uint8_t *event_term;

    g_script_opcodes_world_state = 0;
    g_persistence_savegame_state_remaining = 0;
    g_scenario_script_id = 0;
    g_map_resource_id = 0;
    g_scene_script_flag = 0;
    g_script_mode = 0;
    bytes_fill(&g_persistence_savegame_state_9, '\0', 0x2a);
    bytes_fill((uint8_t *)&g_combat_player_state, '\0', 200);
    event_term = bytes_fill((uint8_t *)&g_combat_enemies_state, '\0', 0x28);
    return (uint32_t)event_term;
}

/**
 * 处理通用事件中的截图等快捷操作。
 */
uint32_t event_handle_common_shortcuts(int *event)
{
    uint32_t event_term;

    event_term = 0x10;
    if ((*event == 0x10) &&
        (event_term = (uint32_t)g_ui_dialogs_state_next, event_term == *(uint16_t *)(event + 1))) {
        event_term = screenshot_capture();
    }
    return event_term;
}

/**
 * 根据槽位编号构造存档文件路径。
 */
uint32_t save_slot_format_path(uint32_t slot_index, uint32_t path_buffer)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    char *path_end;

    bytes_fill(locals.record_buffer, '\0', 3);
    (*h1_gui->integer_format)(slot_index & 0xff, (uint32_t)locals.record_buffer, 10);
    string_copy((char *)path_buffer, &k_core_events_data_candidate);
    string_append((char *)path_buffer, &k_core_events_data_limit);
    string_append((char *)path_buffer, (char *)locals.record_buffer);
    string_append((char *)path_buffer, k_text_lysav);
    path_end = string_append((char *)path_buffer, &k_core_events_data_previous);
    return (uint32_t)path_end;
}

/**
 * 按小端顺序读取未对齐的四字节整数。
 */
int script_read_u32_unaligned(uint8_t *source)
{
    return ((uint32_t)source[3] * 0x100 + (uint32_t)source[2]) * 0x10000 +
           (uint32_t)source[1] * 0x100 + (uint32_t)*source;
}
