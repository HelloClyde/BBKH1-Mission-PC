/** @file savegame.c
 * persistence/savegame：按职责组织的原生 C 实现。
 */
#include "game/persistence/savegame.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/events.h"
#include "game/core/lifecycle.h"
#include "game/resources/archive.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/skills/learning.h"
#include "game/ui/dialogs.h"
#include "game/world/map_loading.h"
#include "game/world/movement.h"
#include "game/world/render_order.h"
#include "game/world/rendering.h"
#include "platform/runtime.h"

static uint32_t savegame_write(uint32_t file_handle);
static int savegame_read_header(uint32_t file_handle);
static uint32_t savegame_read_sections(uint32_t file_handle, uint32_t load_flags);
static uint32_t savegame_rebind_resources(void);
static uint32_t savegame_encode_bytes(int buffer, uint32_t length);

/**
 * 序列化角色、地图、物品和脚本状态到已经打开的文件。
 * @param file_handle 宿主文件接口返回的文件句柄。
 */
static uint32_t savegame_write(uint32_t file_handle)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t record_buffer[16];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer_next[16];
            short record_buffer_next[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer_next) == 16, "local record offset");
    uint8_t *allocation;
    int shifted_value;
    uint32_t masked_value;
    uint32_t savegame_value;
    short savegame_term;
    short *savegame_term_next;
    uint32_t savegame_index;

    bytes_fill(locals.record_buffer, '\0', 0x10);
    string_copy((char *)locals.record_buffer, k_text_version_2_0);
    (*h1_gui->file_write)((uint32_t)locals.record_buffer, 0x10, 1, file_handle);
    savegame_encode_bytes(-0x7c3399e0, 0x2738);
    (*h1_gui->file_write)(0x83cc6620, 0x7d8, 5, file_handle);
    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x96);
    savegame_index = 0;
    if (allocation != (uint8_t *)0x0) {
        bytes_fill(allocation, '\0', 0x96);
        bytes_copy_forward(allocation, (uint8_t *)&g_script_opcodes_world_state, 2);
        bytes_copy_forward(allocation + 2, &g_persistence_savegame_state_remaining, 1);
        bytes_copy_forward(allocation + 3, (uint8_t *)&g_scenario_script_id, 2);
        bytes_copy_forward(allocation + 5, (uint8_t *)&g_map_resource_id, 2);
        bytes_copy_forward(allocation + 7, &g_persistence_savegame_state_9, 0x2a);
        bytes_copy_forward(allocation + 0x31, (uint8_t *)&g_persistence_savegame_state_previous, 4);
        bytes_copy_forward(allocation + 0x35, &g_active_actor_slot, 1);
        bytes_copy_forward(allocation + 0x36, (uint8_t *)&g_camera_x, 2);
        bytes_copy_forward(allocation + 0x38, (uint8_t *)&g_camera_y, 2);
        bytes_copy_forward(allocation + 0x3a, (uint8_t *)&g_previous_camera_x, 2);
        bytes_copy_forward(allocation + 0x3c, (uint8_t *)&g_previous_camera_y, 2);
        bytes_copy_forward(allocation + 0x3e, (uint8_t *)&g_world_rendering_state, 2);
        bytes_copy_forward(allocation + 0x40, (uint8_t *)&g_world_rendering_state_next, 2);
        bytes_copy_forward(allocation + 0x42, &g_persistence_savegame_state_4, 1);
        bytes_copy_forward(allocation + 0x43, (uint8_t *)&g_quick_health_item, 6);
        bytes_copy_forward(allocation + 0x49, (uint8_t *)&g_scene_script_flag, 4);
        bytes_copy_forward(allocation + 0x4d, (uint8_t *)&g_persistence_savegame_state_3, 4);
        bytes_copy_forward(allocation + 0x51, (uint8_t *)&g_persistence_savegame_state_scaled, 4);
        bytes_copy_forward(allocation + 0x55, (uint8_t *)&g_ui_quests_state, 4);
        bytes_copy_forward(allocation + 0x59, (uint8_t *)&g_persistence_savegame_state_2, 4);
        bytes_copy_forward(allocation + 0x5d, (uint8_t *)&g_persistence_savegame_state_candidate,
                           4);
        bytes_copy_forward(allocation + 0x61, &g_script_mode, 1);
        bytes_copy_forward(allocation + 0x62, &g_persistence_savegame_state_part, 1);
        bytes_copy_forward(allocation + 99, &g_persistence_savegame_state_saved, 1);
        bytes_copy_forward(allocation + 100, (uint8_t *)&g_core_session_state_next, 4);
        bytes_copy_forward(allocation + 0x68, &g_loot_notification_page, 1);
        bytes_copy_forward(allocation + 0x69, &g_loot_notification_count, 1);
        bytes_copy_forward(allocation + 0x6a, (uint8_t *)&g_script_opcodes_world_state_next, 2);
        bytes_copy_forward(allocation + 0x6c, (uint8_t *)&g_skills_learning_state_limit, 10);
        bytes_copy_forward(allocation + 0x76, (uint8_t *)&g_persistence_savegame_state_converted,
                           2);
        bytes_copy_forward(allocation + 0x78, (uint8_t *)&g_persistence_savegame_state_next, 2);
        bytes_copy_forward(allocation + 0x7a, (uint8_t *)&g_persistence_savegame_state_5, 2);
        bytes_copy_forward(allocation + 0x7c, (uint8_t *)&g_persistence_savegame_state_14, 0xe);
        bytes_copy_forward(allocation + 0x8a, (uint8_t *)&g_persistence_savegame_state, 2);
        savegame_encode_bytes((int)allocation, 0x96);
        (*h1_gui->file_write)((uint32_t)allocation, 0x96, 1, file_handle);
        savegame_index = 1;
        (*h1_gui->heap_release)((uint32_t)allocation);
        savegame_encode_bytes(-0x7c355870, 0x50);
        (*h1_gui->file_write)(0x83caa790, 4, 0x14, file_handle);
        savegame_encode_bytes(-0x7c33a960, 0x280);
        (*h1_gui->file_write)(0x83cc56a0, 0x10, 0x28, file_handle);
        savegame_encode_bytes(-0x7c3864e0, 0x4b0);
        (*h1_gui->file_write)(0x83c79b20, 4, 300, file_handle);
        savegame_encode_bytes(-0x7c323a10, 800);
        (*h1_gui->file_write)(0x83cdc5f0, 0x14, 0x28, file_handle);
        savegame_encode_bytes(-0x7c355810, 0x78);
        (*h1_gui->file_write)(0x83caa7f0, 2, 0x3c, file_handle);
        savegame_encode_bytes(g_story_flag_bits, 400);
        (*h1_gui->file_write)(g_story_flag_bits, 1, 400, file_handle);
        savegame_encode_bytes(-0x7c386a60, 200);
        (*h1_gui->file_write)(0x83c795a0, 4, 0x32, file_handle);
        savegame_encode_bytes(-0x7c3817d0, 0x28);
        (*h1_gui->file_write)(0x83c7e830, 4, 10, file_handle);
        savegame_encode_bytes(-0x7c3236f0, 0x730);
        (*h1_gui->file_write)(0x83cdc910, 0x5c, 0x14, file_handle);
        savegame_encode_bytes(-0x7c33acf0, 0x38e);
        (*h1_gui->file_write)(0x83cc5310, 0xb6, 5, file_handle);
        savegame_encode_bytes(-0x7c339a50, 100);
        (*h1_gui->file_write)(0x83cc65b0, 2, 0x32, file_handle);
        savegame_encode_bytes(-0x7c320870, 0x50);
        (*h1_gui->file_write)(0x83cdf790, 2, 0x28, file_handle);
        savegame_encode_bytes(-0x7c381820, 0x4e);
        (*h1_gui->file_write)(0x83c7e7e0, 2, 0x27, file_handle);
        savegame_term = 0;
        do {
            masked_value = savegame_index >> 3;
            savegame_value = savegame_index & 7;
            savegame_index = savegame_index + 1 & 0xffff;
            locals.record_buffer_next[0] = savegame_term + 1;
            if (((int)(uint32_t)(uint8_t)(&g_persistence_savegame_state_17)[masked_value] >>
                     savegame_value &
                 1U) == 0) {
                locals.record_buffer_next[0] = savegame_term;
            }
            savegame_term = locals.record_buffer_next[0];
        } while (savegame_index < 800);
        savegame_encode_bytes((int)locals.record_buffer_next, 2);
        (*h1_gui->file_write)((uint32_t)locals.record_buffer_next, 2, 1, file_handle);
        savegame_encode_bytes(-0x7c33f040, 100);
        (*h1_gui->file_write)(0x83cc0fc0, 1, 100, file_handle);
        savegame_decode_bytes(-0x7c33f040, 100);
        savegame_index = 1;
        shifted_value = 4;
        do {
            if (((int)(uint32_t)(uint8_t)(&g_persistence_savegame_state_17)[savegame_index >> 3] >>
                     (savegame_index & 7) &
                 1U) != 0) {
                savegame_encode_bytes(*(uint32_t *)((int)&g_item_extra_records + shifted_value),
                                      0x4c);
                (*h1_gui->file_write)(*(uint32_t *)((int)&g_item_extra_records + shifted_value),
                                      0x4c, 1, file_handle);
            }
            savegame_index = savegame_index + 1 & 0xffff;
            shifted_value = savegame_index << 2;
        } while (savegame_index < 800);
        savegame_index = 0;
        savegame_term = 0;
        do {
            shifted_value = savegame_index * 0xd4;
            savegame_index = savegame_index + 1 & 0xffff;
            locals.record_buffer_next[0] = savegame_term + 1;
            if ((&g_enemies_id)[shifted_value] == 0) {
                locals.record_buffer_next[0] = savegame_term;
            }
            savegame_term = locals.record_buffer_next[0];
        } while (savegame_index < 0x32);
        savegame_encode_bytes((int)locals.record_buffer_next, 2);
        (*h1_gui->file_write)((uint32_t)locals.record_buffer_next, 2, 1, file_handle);
        masked_value = 0;
        do {
            savegame_term_next = &g_enemies_id + masked_value * 0xd4;
            if (*savegame_term_next != 0) {
                savegame_encode_bytes((int)savegame_term_next, 0x1a8);
                (*h1_gui->file_write)((uint32_t)savegame_term_next, 0x1a8, 1, file_handle);
            }
            savegame_index = masked_value + 1;
            masked_value = savegame_index & 0xffff;
        } while (masked_value < 0x32);
    }
    return savegame_index;
}

/**
 * 打开指定存档并恢复角色、场景及脚本状态。
 * 修改状态：g_persistence_savegame_state_previous, g_background_resource,
 * g_ui_character_state_part。
 */
uint32_t savegame_load(uint32_t save_path)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t column;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_row[2];
            uint16_t row[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), column) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), row) == 2, "local record offset");
    uint16_t resource_id;
    uint32_t file_handle;
    uint32_t load_flags;
    int shifted_value;
    uint8_t *savegame_term;
    int shifted_value_next;
    uint32_t resource_id_next;

    file_handle = (*h1_gui->file_open)(save_path, 0x83c6be8c);
    load_flags = 0;
    if (file_handle != 0) {
        load_flags = savegame_read_header(file_handle);
        if (load_flags == 0xffffffff) {
            (*h1_gui->file_close)(file_handle);
            load_flags = 0;
        } else {
            resource_id_next = 0;
            script_restore_scenario(g_scenario_script_id);
            map_world_to_tile(g_actors_world_x, g_actors_world_y, &locals.column, locals.row);
            map_enter(g_map_resource_id, locals.column, locals.row[0]);
            savegame_read_sections(file_handle, load_flags);
            (*h1_gui->file_close)(file_handle);
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 8 + resource_id_next * 7;
                shifted_value_next = shifted_value * 4;
                if ((&g_npcs_id)[shifted_value * 2] != 0) {
                    file_handle = entity_descriptor_get(
                        *(short *)(&g_npcs_record_field_1e + shifted_value_next));
                    if (file_handle != 0) {
                        map_world_to_tile(*(short *)(&g_npcs_world_x + shifted_value_next),
                                          *(short *)(&g_npcs_world_y + shifted_value_next),
                                          &locals.column, locals.row);
                        world_mark_entity_tile(locals.column, locals.row[0]);
                        shifted_value = render_order_add_object(
                            '\x05', locals.column, locals.row[0], file_handle,
                            (uint32_t)(&g_npcs_record_field_4 + shifted_value_next));
                        *(short *)(&g_npcs_record_field_18 + shifted_value_next) =
                            (short)shifted_value;
                    }
                }
                resource_id_next = resource_id_next + 1 & 0xffff;
                shifted_value = resource_id_next << 1;
            } while (resource_id_next < 0x14);
            file_handle = 0;
            shifted_value = 0;
            do {
                shifted_value = shifted_value * 0x10 + file_handle * 0x15;
                shifted_value_next = shifted_value * 8;
                if (((&g_enemies_id)[shifted_value * 4] != 0) &&
                    ((&g_enemies_health)[shifted_value * 4] != 0)) {
                    load_flags = entity_descriptor_get(
                        *(short *)(&g_enemies_record_field_44 + shifted_value_next));
                    if (load_flags != 0) {
                        map_world_to_tile((&g_enemies_world_x)[shifted_value * 4],
                                          (&g_enemies_world_y)[shifted_value * 4], &locals.column,
                                          locals.row);
                        world_mark_entity_tile(locals.column, locals.row[0]);
                        shifted_value = render_order_add_object(
                            '\x06', locals.column, locals.row[0], load_flags,
                            (uint32_t)(&g_enemies_record_field_2c + shifted_value_next));
                        *(short *)(&g_enemies_record_field_3e + shifted_value_next) =
                            (short)shifted_value;
                    }
                }
                file_handle = file_handle + 1 & 0xffff;
                shifted_value = file_handle << 1;
            } while (file_handle < 0x32);
            if (g_actors_record_field_34 == '\0') {
                file_handle = 5;
            } else {
                file_handle = 0x24;
            }
            load_flags = 0;
            script_run_resource(99, '\x01', file_handle);
            g_background_resource = g_selected_resource;
            shifted_value = 0;
            do {
                file_handle = 0;
                shifted_value_next = 0;
                do {
                    resource_id_next = (uint32_t)(uint16_t)(&g_enemies_record_field_50)
                        [(shifted_value_next + file_handle) * 4 + load_flags * 0x54 +
                         shifted_value * 0x40];
                    if (resource_id_next != 0) {
                        savegame_term = (uint8_t *)resource_data_get(resource_id_next);
                        if (savegame_term != (uint8_t *)0x0) {
                            bytes_copy_forward(&g_enemies_record_field_5c + shifted_value * 0x80 +
                                                   load_flags * 0xa8 +
                                                   (shifted_value_next + file_handle) * 8,
                                               savegame_term, 0x3c);
                            resource_release((uint32_t)(uint16_t)(&g_enemies_record_field_50)
                                                 [(shifted_value_next + file_handle) * 4 +
                                                  load_flags * 0x54 + shifted_value * 0x40]);
                        }
                    }
                    file_handle = file_handle + 1 & 0xffff;
                    shifted_value_next = file_handle << 3;
                } while (file_handle < 4);
                load_flags = load_flags + 1 & 0xffff;
                shifted_value = load_flags << 1;
            } while (load_flags < 0x32);
            file_handle = (uint32_t)g_actors_record_field_82;
            load_flags = 0;
            if (file_handle != 0) {
                shifted_value = 0;
                do {
                    shifted_value = shifted_value + load_flags;
                    shifted_value_next = shifted_value * 8;
                    resource_id = (&g_actors_record_field_204)[shifted_value * 4];
                    if (resource_id != 0) {
                        (&g_actors_record_field_209)[shifted_value_next] = 0;
                        (&g_actors_record_field_208)[shifted_value_next] = 0;
                        (&g_actors_record_field_206)[shifted_value * 4] = 0;
                        (&g_actors_record_field_20a)[shifted_value_next] = 0;
                        savegame_term = (uint8_t *)resource_data_get((uint32_t)resource_id);
                        if (savegame_term != (uint8_t *)0x0) {
                            bytes_copy_forward(&g_actors_skills + shifted_value_next, savegame_term,
                                               0x3c);
                            resource_release((
                                uint32_t)(uint16_t)(&g_actors_record_field_204)[shifted_value * 4]);
                        }
                        file_handle = (uint32_t)g_actors_record_field_82;
                    }
                    load_flags = load_flags + 1 & 0xffff;
                    shifted_value = load_flags << 3;
                } while (load_flags < file_handle);
            }
            savegame_rebind_resources();
            g_persistence_savegame_state_previous = 1;
            g_ui_character_state_part = 0;
            load_flags = 1;
        }
    }
    return load_flags;
}

/**
 * 校验存档版本和签名，读取头部状态。
 * @param file_handle 宿主文件接口返回的文件句柄。
 * 修改状态：g_persistence_savegame_state_limit。
 */
static int savegame_read_header(uint32_t file_handle)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t left;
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
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 1, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_next) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_previous) == 3, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_candidate) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_limit) == 5, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte_part) == 6, "local record offset");
    uint8_t *allocation;
    int savegame_result;
    int savegame_term;

    bytes_fill(&locals.left, '\0', 0x10);
    (*h1_gui->file_read)((uint32_t)&locals.left, 0x10, 1, file_handle);
    savegame_term = 0;
    if ((((locals.left == 'V') && (locals.saved_byte == 'E')) && (locals.saved_byte_next == 'R')) &&
        (((locals.saved_byte_previous == 'S' && (locals.saved_byte_candidate == 'I')) &&
          ((locals.saved_byte_limit == 'O' && (locals.saved_byte_part == 'N')))))) {
        savegame_term = string_compare(&locals.left, (uint8_t *)k_text_version_2_0);
        if (savegame_term == 0) {
            g_persistence_savegame_state_limit = 2;
        } else {
            savegame_term = string_compare(&locals.left, (uint8_t *)k_text_version_1_0);
            if (savegame_term != 0) {
                dialog_notice_show(0x83c6bec0, 100, 0);
                return -1;
            }
            g_persistence_savegame_state_limit = 1;
        }
        savegame_term = 0x10;
    } else {
        dialog_notice_show(0x83c6be90, 100, 0);
        (*h1_gui->file_seek)(file_handle, 0, 0);
    }
    (*h1_gui->file_read)(0x83cc6620, 0x7d8, 5, file_handle);
    savegame_decode_bytes(-0x7c3399e0, 0x2738);
    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x96);
    savegame_result = 0;
    if (allocation != (uint8_t *)0x0) {
        bytes_fill(allocation, '\0', 0x96);
        (*h1_gui->file_read)((uint32_t)allocation, 0x96, 1, file_handle);
        savegame_decode_bytes((int)allocation, 0x96);
        bytes_copy_forward((uint8_t *)&g_script_opcodes_world_state, allocation, 2);
        bytes_copy_forward(&g_persistence_savegame_state_remaining, allocation + 2, 1);
        bytes_copy_forward((uint8_t *)&g_scenario_script_id, allocation + 3, 2);
        bytes_copy_forward((uint8_t *)&g_map_resource_id, allocation + 5, 2);
        bytes_copy_forward(&g_persistence_savegame_state_9, allocation + 7, 0x2a);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_previous, allocation + 0x31, 4);
        bytes_copy_forward(&g_active_actor_slot, allocation + 0x35, 1);
        bytes_copy_forward((uint8_t *)&g_camera_x, allocation + 0x36, 2);
        bytes_copy_forward((uint8_t *)&g_camera_y, allocation + 0x38, 2);
        bytes_copy_forward((uint8_t *)&g_previous_camera_x, allocation + 0x3a, 2);
        bytes_copy_forward((uint8_t *)&g_previous_camera_y, allocation + 0x3c, 2);
        sdl_trace_save_restore(&g_sdl_runtime, g_camera_x, g_camera_y);
        bytes_copy_forward((uint8_t *)&g_world_rendering_state, allocation + 0x3e, 2);
        bytes_copy_forward((uint8_t *)&g_world_rendering_state_next, allocation + 0x40, 2);
        (*h1_gui->heap_release)((uint32_t)allocation);
        savegame_result = savegame_term + 0x277a;
    }
    return savegame_result;
}

/**
 * 按段读取并恢复存档中的变长数据。
 * @param file_handle 宿主文件接口返回的文件句柄。
 */
static uint32_t savegame_read_sections(uint32_t file_handle, uint32_t load_flags)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    char records_read;
    uint8_t *allocation;
    uint32_t savegame_index;
    uint32_t length;
    uint32_t *savegame_value;
    int shifted_value;
    uint32_t savegame_index_next;

    (*h1_gui->file_seek)(file_handle, load_flags, 0);
    allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x96);
    savegame_index = 0;
    if (allocation != (uint8_t *)0x0) {
        bytes_fill(allocation, '\0', 0x96);
        (*h1_gui->file_read)((uint32_t)allocation, 0x96, 1, file_handle);
        savegame_decode_bytes((int)allocation, 0x96);
        bytes_copy_forward(&g_persistence_savegame_state_4, allocation, 1);
        bytes_copy_forward((uint8_t *)&g_quick_health_item, allocation + 1, 6);
        bytes_copy_forward((uint8_t *)&g_scene_script_flag, allocation + 7, 4);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_3, allocation + 0xb, 4);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_scaled, allocation + 0xf, 4);
        bytes_copy_forward((uint8_t *)&g_ui_quests_state, allocation + 0x13, 4);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_2, allocation + 0x17, 4);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_candidate, allocation + 0x1b,
                           4);
        bytes_copy_forward(&g_script_mode, allocation + 0x1f, 1);
        bytes_copy_forward(&g_persistence_savegame_state_part, allocation + 0x20, 1);
        bytes_copy_forward(&g_persistence_savegame_state_saved, allocation + 0x21, 1);
        bytes_copy_forward((uint8_t *)&g_core_session_state_next, allocation + 0x22, 4);
        bytes_copy_forward(&g_loot_notification_page, allocation + 0x26, 1);
        bytes_copy_forward(&g_loot_notification_count, allocation + 0x27, 1);
        bytes_copy_forward((uint8_t *)&g_script_opcodes_world_state_next, allocation + 0x28, 2);
        bytes_copy_forward((uint8_t *)&g_skills_learning_state_limit, allocation + 0x2a, 10);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_converted, allocation + 0x34,
                           2);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_next, allocation + 0x36, 2);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_5, allocation + 0x38, 2);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state_14, allocation + 0x3a, 0xe);
        bytes_copy_forward((uint8_t *)&g_persistence_savegame_state, allocation + 0x48, 2);
        savegame_index_next = 1;
        (*h1_gui->heap_release)((uint32_t)allocation);
        (*h1_gui->file_seek)(file_handle, 0x27de, 0);
        (*h1_gui->file_read)(0x83caa790, 4, 0x14, file_handle);
        savegame_decode_bytes(-0x7c355870, 0x50);
        (*h1_gui->file_read)(0x83cc56a0, 0x10, 0x28, file_handle);
        savegame_decode_bytes(-0x7c33a960, 0x280);
        (*h1_gui->file_read)(0x83c79b20, 4, 300, file_handle);
        savegame_decode_bytes(-0x7c3864e0, 0x4b0);
        (*h1_gui->file_read)(0x83cdc5f0, 0x14, 0x28, file_handle);
        savegame_decode_bytes(-0x7c323a10, 800);
        uint32_t skill_fields = (*h1_gui->file_read)(0x83caa7f0, 2, 0x3c, file_handle);
        savegame_decode_bytes(-0x7c355810, 0x78);
        if (skill_fields == 0x3c)
            skills_restore_missing_dart();
        (*h1_gui->file_read)(g_story_flag_bits, 400, 1, file_handle);
        savegame_decode_bytes(g_story_flag_bits, 400);
        (*h1_gui->file_read)(0x83c795a0, 4, 0x32, file_handle);
        savegame_decode_bytes(-0x7c386a60, 200);
        (*h1_gui->file_read)(0x83c7e830, 4, 10, file_handle);
        savegame_decode_bytes(-0x7c3817d0, 0x28);
        (*h1_gui->file_read)(0x83cdc910, 0x5c, 0x14, file_handle);
        savegame_decode_bytes(-0x7c3236f0, 0x730);
        (*h1_gui->file_read)(0x83cc5310, 0xb6, 5, file_handle);
        savegame_decode_bytes(-0x7c33acf0, 0x38e);
        (*h1_gui->file_read)(0x83cc65b0, 2, 0x32, file_handle);
        savegame_decode_bytes(-0x7c339a50, 100);
        (*h1_gui->file_read)(0x83cdf790, 2, 0x28, file_handle);
        savegame_decode_bytes(-0x7c320870, 0x50);
        (*h1_gui->file_read)(0x83c7e7e0, 2, 0x27, file_handle);
        savegame_decode_bytes(-0x7c381820, 0x4e);
        (*h1_gui->file_read)((uint32_t)locals.record_buffer, 2, 1, file_handle);
        savegame_decode_bytes((int)locals.record_buffer, 2);
        (*h1_gui->file_read)(0x83cc0fc0, 1, 100, file_handle);
        savegame_decode_bytes(-0x7c33f040, 100);
        savegame_index = 0;
        do {
            savegame_value = &g_item_extra_records + savegame_index_next;
            if (((int)(uint32_t)(uint8_t)(&g_persistence_savegame_state_17)[savegame_index] >>
                     (savegame_index_next & 7) &
                 1U) != 0) {
                savegame_index = item_extra_record_allocate();
                records_read = g_persistence_savegame_state_limit;
                *savegame_value = savegame_index;
                if (records_read == '\x01') {
                    (*h1_gui->file_read)(savegame_index, 0x14, 1, file_handle);
                    savegame_decode_bytes(*savegame_value, 0x14);
                    (*h1_gui->file_read)(*savegame_value + 0x14, 0x2c, 1, file_handle);
                    length = 0x2c;
                    savegame_index = *savegame_value + 0x14;
                } else {
                    if (records_read != '\x02')
                        goto continue_savegame;
                    (*h1_gui->file_read)(savegame_index, 0x4c, 1, file_handle);
                    savegame_index = *savegame_value;
                    length = 0x4c;
                }
                savegame_decode_bytes(savegame_index, length);
            }
        continue_savegame:
            savegame_index_next = savegame_index_next + 1 & 0xffff;
            savegame_index = savegame_index_next >> 3;
        } while (savegame_index_next < 800);
        (*h1_gui->file_read)((uint32_t)locals.record_buffer, 2, 1, file_handle);
        savegame_decode_bytes((int)locals.record_buffer, 2);
        savegame_index = 0;
        if (locals.record_buffer[0] == 0) {
        continue_savegame_next:
            savegame_index = 1;
        } else {
            shifted_value = 0;
            do {
                (*h1_gui->file_read)(
                    (uint32_t)(&g_enemies_id + savegame_index * 0x54 + shifted_value * 0x40), 0x1a8,
                    1, file_handle);
                savegame_decode_bytes(
                    (int)(&g_enemies_id + savegame_index * 0x54 + shifted_value * 0x40), 0x1a8);
                savegame_index = savegame_index + 1 & 0xffff;
                if (locals.record_buffer[0] <= savegame_index)
                    goto continue_savegame_next;
                shifted_value = savegame_index << 1;
            } while (savegame_index < 0x32);
            savegame_index = 1;
        }
    }
    return savegame_index;
}

/**
 * 根据恢复后的游戏状态重新绑定图片和声音资源。
 * 修改状态：g_core_lifecycle_state_2, g_persistence_savegame_state_10,
 * g_persistence_savegame_state_11, g_core_session_state_limit。
 */
static uint32_t savegame_rebind_resources(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            int byte_count[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 0, "local record offset");
    uint32_t savegame_term;
    uint32_t savegame_index;
    int savegame_term_next;

    if (g_persistence_savegame_state_14 != 0) {
        g_core_lifecycle_state_2 =
            resource_load((uint32_t)g_persistence_savegame_state_14, locals.byte_count);
        if (g_core_lifecycle_state_2 != 0) {
            g_persistence_savegame_state_11 = 1;
            g_persistence_savegame_state_10 = locals.byte_count[0];
            g_core_session_state_limit = 0;
        }
    }
    if (g_persistence_savegame_state_15 != 0) {
        g_core_lifecycle_state_7 =
            resource_load((uint32_t)g_persistence_savegame_state_15, locals.byte_count);
        if (g_core_lifecycle_state_7 != 0) {
            g_persistence_savegame_state_19 = 1;
            g_persistence_savegame_state_18 = locals.byte_count[0];
            g_persistence_savegame_state_20 = 0;
        }
    }
    savegame_index = 0;
    do {
        savegame_term_next = savegame_index * 0x24;
        if ((uint16_t)(&g_persistence_savegame_state_16)[savegame_index] == 0) {
            (&g_core_session_state_part)[savegame_term_next] = 0xff;
            (&g_persistence_savegame_state_13)[savegame_term_next] = 0;
            (&g_core_lifecycle_state_3)[savegame_index * 9] = 0;
            (&g_persistence_savegame_state_12)[savegame_index * 9] = 0;
        } else {
            savegame_term = resource_load(
                (uint32_t)(uint16_t)(&g_persistence_savegame_state_16)[savegame_index],
                locals.byte_count);
            (&g_persistence_savegame_state_12)[savegame_index * 9] = locals.byte_count[0];
            (&g_core_session_state_part)[savegame_term_next] = 1;
            (&g_persistence_savegame_state_13)[savegame_term_next] = 0;
            (&g_core_lifecycle_state_3)[savegame_index * 9] = savegame_term;
        }
        savegame_index = savegame_index + 1 & 0xff;
    } while (savegame_index < 5);
    savegame_index = 0;
    do {
        savegame_term_next = (uint32_t)g_persistence_savegame_state_remaining * 9 + savegame_index;
        audio_read_sample_descriptor(
            *(uint16_t *)(&k_persistence_savegame_data + savegame_term_next * 2),
            (int *)(&g_persistence_savegame_state_6 + savegame_term_next * 0x20));
        savegame_index = savegame_index + 1 & 0xff;
    } while (savegame_index < 5);
    savegame_term_next = (uint32_t)(g_actors_record_field_34 != '\0') * 4;
    audio_read_sample_descriptor(
        *(uint16_t *)(&k_persistence_savegame_data_next +
                      (uint32_t)g_persistence_savegame_state_remaining * 0x12 + savegame_term_next),
        (int *)(&g_persistence_savegame_state_7 +
                (uint32_t)g_persistence_savegame_state_remaining * 0x120));
    audio_read_sample_descriptor(
        *(uint16_t *)(&k_persistence_savegame_data_previous +
                      (uint32_t)g_persistence_savegame_state_remaining * 0x12 + savegame_term_next),
        (int *)(&g_persistence_savegame_state_8 +
                (uint32_t)g_persistence_savegame_state_remaining * 0x120));
    return 1;
}

/**
 * 按原存档格式对字节流进行编码。
 */
static uint32_t savegame_encode_bytes(int buffer, uint32_t length)
{
    uint8_t savegame_term;
    uint8_t savegame_flag;
    uint32_t inherited_result;
    uint8_t *savegame_term_next;
    uint32_t savegame_index;

    savegame_index = 0;
    if (length != 0) {
        do {
            savegame_term_next = (uint8_t *)(buffer + savegame_index);
            savegame_term = *savegame_term_next;
            if (savegame_term != 0) {
                if ((uint8_t)(savegame_term - 1) < 0x16) {
                    savegame_flag = savegame_term + 0x84;
                } else {
                    savegame_flag = savegame_term - 0x30;
                    if (((((0x17 < (uint8_t)(savegame_term - 0x17)) &&
                           (savegame_flag = savegame_term + 0x76,
                            0x41 < (uint8_t)(savegame_term - 0x2f))) &&
                          (savegame_flag = savegame_term + 0x98,
                           0xc < (uint8_t)(savegame_term + 0x8f))) &&
                         ((savegame_flag = savegame_term + 0xaf,
                           0x57 < (uint8_t)(savegame_term + 0x82) &&
                               (savegame_flag = savegame_term + 0x2b,
                                7 < (uint8_t)(savegame_term + 0x2a))))) &&
                        (savegame_flag = savegame_term + 0x38,
                         0x16 < (uint8_t)(savegame_term + 0x22))) {
                        if ((0xf4 < savegame_term) && (savegame_term != 0xff)) {
                            *savegame_term_next = savegame_term + 0xa6;
                        }
                        goto continue_savegame;
                    }
                }
                *savegame_term_next = savegame_flag;
            }
        continue_savegame:
            savegame_index = savegame_index + 1;
            inherited_result = 0;
        } while (savegame_index < length);
    }
    return inherited_result;
}

/**
 * 按原存档格式还原字节流。
 */
uint32_t savegame_decode_bytes(int buffer, uint32_t length)
{
    uint8_t savegame_term;
    uint8_t savegame_flag;
    uint32_t inherited_result;
    uint8_t *savegame_term_next;
    uint32_t savegame_index;

    savegame_index = 0;
    if (length != 0) {
        do {
            savegame_term_next = (uint8_t *)(buffer + savegame_index);
            savegame_term = *savegame_term_next;
            if (savegame_term != 0) {
                if ((uint8_t)(savegame_term - 1) < 8) {
                    savegame_flag = savegame_term - 0x2b;
                } else {
                    savegame_flag = savegame_term + 0x68;
                    if (((((0xc < (uint8_t)(savegame_term - 9)) &&
                           (savegame_flag = savegame_term - 0x38,
                            0x16 < (uint8_t)(savegame_term - 0x16))) &&
                          (savegame_flag = savegame_term + 0x51,
                           0x57 < (uint8_t)(savegame_term - 0x2d))) &&
                         ((savegame_flag = savegame_term + 0x7c,
                           0x15 < (uint8_t)(savegame_term + 0x7b) &&
                               (savegame_flag = savegame_term + 0x5a,
                                9 < (uint8_t)(savegame_term + 0x65))))) &&
                        (savegame_flag = savegame_term + 0x8a,
                         0x41 < (uint8_t)(savegame_term + 0x5b))) {
                        if ((0xe6 < savegame_term) && (savegame_term != 0xff)) {
                            *savegame_term_next = savegame_term + 0x30;
                        }
                        goto continue_savegame;
                    }
                }
                *savegame_term_next = savegame_flag;
            }
        continue_savegame:
            savegame_index = savegame_index + 1;
            inherited_result = 0;
        } while (savegame_index < length);
    }
    return inherited_result;
}

/**
 * 检查磁盘空间并将当前游戏保存到选定存档槽。
 */
uint32_t savegame_save_current_slot(uint8_t slot_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t path_buffer[56];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), path_buffer) == 0, "local record offset");
    uint32_t savegame_result;
    uint32_t file_handle;

    savegame_result = game_has_save_space();
    if (savegame_result == 0) {
        dialog_notice_show(0x83c6bed8, 100, 0);
        savegame_result = 0;
    } else {
        save_slot_format_path((uint32_t)slot_index, (uint32_t)locals.path_buffer);
        file_handle = (*h1_gui->file_open)((uint32_t)locals.path_buffer, 0x83c6bef0);
        savegame_result = 0;
        if (file_handle != 0) {
            savegame_write(file_handle);
            (*h1_gui->file_close)(file_handle);
            savegame_result = 1;
        }
    }
    return savegame_result;
}
