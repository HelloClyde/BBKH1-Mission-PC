/** @file opcodes_flow.c
 * script/opcodes_flow：按职责组织的原生 C 实现。
 */
#include "game/script/opcodes_flow.h"
#include "compat/data_layout.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/dialogs.h"
#include "game/world/map_loading.h"

/**
 * 读取场景脚本编号，结束旧场景并执行新场景入口。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_scenario_script_cursor, g_scenario_script_id, g_script_error,
 * g_scenario_script_running。
 */
uint32_t script_op_switch_scenario(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t resource_id[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left[8];
            uint8_t left[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left) == 8, "local record offset");
    int opcodes_flow_term;
    uint32_t opcodes_flow_term_next;
    uint8_t *script_data_next;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)locals.resource_id,
                       (uint8_t *)(script_data + opcodes_flow_term + 1), 2);
    *cursor = *cursor + 2;
    game_abort_to_title();
    (*h1_gui->event_clear_queue)();
    event_clear();
    g_scenario_script_data = (uint8_t *)0x0;
    g_scenario_script_cursor = 0;
    g_scenario_script_id = locals.resource_id[0];
    g_scenario_script_data = (uint8_t *)resource_data_get((uint32_t)locals.resource_id[0]);
    if (g_scenario_script_data != (uint8_t *)0x0) {
        bytes_copy_forward(locals.left, g_scenario_script_data, 10);
        opcodes_flow_term = bytes_compare(locals.left, (uint8_t *)k_script_signature, 6);
        if (opcodes_flow_term == 0) {
            script_data_next = g_scenario_script_data + 10;
            g_scenario_script_running = 1;
            g_scenario_script_cursor = (uint32_t)g_scenario_script_data[10] * 4 + 1;
            g_scenario_script_data = script_data_next;
            script_execute(&g_scenario_script_running, (int)script_data_next,
                           &g_scenario_script_cursor);
            goto continue_opcodes_flow;
        }
    }
    g_script_error = 3;
continue_opcodes_flow:
    opcodes_flow_term_next = (*h1_system->audio_device_resume)();
    return opcodes_flow_term_next;
}

/**
 * 读取地图编号和初始坐标后切换地图。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_map_resource_id。
 */
uint32_t script_op_enter_map(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t map_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[2];
            short x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[4];
            short y[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), map_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 4, "local record offset");
    int opcodes_flow_term;
    uint32_t opcodes_flow_term_next;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)&locals.map_id, (uint8_t *)(script_data + opcodes_flow_term + 1),
                       2);
    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 2;
    bytes_copy_forward((uint8_t *)&locals.x, (uint8_t *)(script_data + opcodes_flow_term + 2), 2);
    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 2;
    bytes_copy_forward((uint8_t *)locals.y, (uint8_t *)(script_data + opcodes_flow_term + 2), 2);
    *cursor = *cursor + 2;
    g_map_resource_id = locals.map_id;
    opcodes_flow_term_next = map_enter(locals.map_id, locals.x, locals.y[0]);
    return opcodes_flow_term_next;
}

/**
 * 清除脚本运行标志并跨过停止命令。
 * @param running 脚本运行标志，停止命令会清零。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_stop(uint32_t *running, uint32_t reserved, int *cursor)
{
    int opcodes_flow_term;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1U;
    *running = 0;
    return opcodes_flow_term + 1U;
}

/**
 * 标志位置位时跳转到指定脚本偏移。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_branch_if_flag_set(uint8_t *script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t record_buffer[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    int opcodes_flow_term;
    uint8_t *opcodes_flow_term_next;
    int opcodes_flow_term_previous;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer, script_data + opcodes_flow_term + 1, 2);
    opcodes_flow_term_previous = *cursor;
    opcodes_flow_term = opcodes_flow_term_previous + 2;
    opcodes_flow_term_next =
        (uint8_t *)(g_story_flag_bits + (uint32_t)(locals.record_buffer[0] >> 3));
    *cursor = opcodes_flow_term;
    if (((int)(uint32_t)*opcodes_flow_term_next >> (locals.record_buffer[0] & 7) & 1U) == 0) {
        *cursor = opcodes_flow_term_previous + 6;
    } else {
        bytes_copy_forward((uint8_t *)&locals.saved_value, script_data + opcodes_flow_term, 4);
        *cursor = 1;
        opcodes_flow_term_next = (uint8_t *)((uint32_t)*script_data * 4 + 1 + locals.saved_value);
        *cursor = (int)opcodes_flow_term_next;
    }
    return (uint32_t)opcodes_flow_term_next;
}

/**
 * 将指定剧情标志位置位。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_flag(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    int opcodes_flow_term;
    uint32_t shifted_value;
    uint8_t *opcodes_flow_term_next;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_flow_term + 1), 2);
    shifted_value = 1;
    *cursor = *cursor + 2;
    if (locals.record_buffer[0] < 0xc80) {
        opcodes_flow_term_next =
            (uint8_t *)(g_story_flag_bits + (uint32_t)(locals.record_buffer[0] >> 3));
        shifted_value = (uint32_t)*opcodes_flow_term_next | 1 << (locals.record_buffer[0] & 7);
        *opcodes_flow_term_next = (uint8_t)shifted_value;
    }
    return shifted_value;
}

/**
 * 清除指定剧情标志位。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_clear_flag(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    int opcodes_flow_term;
    uint32_t shifted_value;
    uint8_t *opcodes_flow_term_next;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_flow_term + 1), 2);
    shifted_value = 1 << (locals.record_buffer[0] & 7);
    *cursor = *cursor + 2;
    if (locals.record_buffer[0] < 0xc80) {
        opcodes_flow_term_next =
            (uint8_t *)(g_story_flag_bits + (uint32_t)(locals.record_buffer[0] >> 3));
        shifted_value = (uint32_t)*opcodes_flow_term_next & ~shifted_value;
        *opcodes_flow_term_next = (uint8_t)shifted_value;
    }
    return shifted_value;
}

/**
 * 读取脚本相对入口区的目标偏移并跳转。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_jump(uint8_t *script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            int record_buffer[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    int opcodes_flow_term;
    uint32_t opcodes_flow_term_next;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer, script_data + opcodes_flow_term + 1, 4);
    *cursor = 1;
    opcodes_flow_term_next = (uint32_t)*script_data * 4 + 1 + locals.record_buffer[0];
    *cursor = opcodes_flow_term_next;
    return opcodes_flow_term_next;
}

/**
 * 显示确认窗口，按用户选择执行不同分支。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_confirm_branch(uint8_t *script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[4];
            int saved_value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 4, "local record offset");
    int opcodes_flow_term;
    int text_length;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    text_length = string_length((char *)(script_data + opcodes_flow_term + 1));
    text_length = *cursor + text_length + 1;
    *cursor = text_length;
    bytes_copy_forward((uint8_t *)&locals.saved_value, script_data + text_length, 4);
    bytes_copy_forward((uint8_t *)&locals.saved_value_next, script_data + *cursor + 4, 4);
    *cursor = 1;
    *cursor = (uint32_t)*script_data * 4 + 1;
    opcodes_flow_term = dialog_confirm_run((uint32_t)(script_data + opcodes_flow_term + 1));
    if (opcodes_flow_term == 0) {
        opcodes_flow_term = *cursor;
        locals.saved_value = locals.saved_value_next;
    } else {
        opcodes_flow_term = *cursor;
    }
    *cursor = opcodes_flow_term + locals.saved_value;
    return opcodes_flow_term + locals.saved_value;
}

/**
 * 启用脚本控制的场景标志。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_scene_script_flag。
 */
uint32_t script_op_enable_scene_flag(int *cursor)
{
    int opcodes_flow_term;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1U;
    g_scene_script_flag = 1;
    return opcodes_flow_term + 1U;
}

/**
 * 关闭脚本控制的场景标志。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_scene_script_flag。
 */
uint32_t script_op_disable_scene_flag(int *cursor)
{
    int opcodes_flow_term;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1U;
    g_scene_script_flag = 0;
    return opcodes_flow_term + 1U;
}

/**
 * 跨过原格式保留的单字节命令。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_reserved_noop(uint32_t reserved, int *cursor)
{
    int opcodes_flow_term;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1U;
    return opcodes_flow_term + 1U;
}

/**
 * 跨过未产生游戏状态变更的保留命令。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_reserved_advance(int *cursor)
{
    int opcodes_flow_term;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1U;
    return opcodes_flow_term + 1U;
}

/**
 * 读取并更新脚本模式字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_script_mode。
 */
uint32_t script_op_set_mode(int script_data, int *cursor)
{
    int opcodes_flow_term;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    g_script_mode = *(uint8_t *)(script_data + opcodes_flow_term + 1);
    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1U;
    return opcodes_flow_term + 1U;
}

/**
 * 消耗原格式保留的四字节参数。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_skip_dword(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            uint8_t record_buffer[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    int opcodes_flow_term;
    uint8_t *opcodes_flow_term_next;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    opcodes_flow_term_next = bytes_copy_forward(
        locals.record_buffer, (uint8_t *)(script_data + opcodes_flow_term + 1), 4);
    *cursor = *cursor + 4;
    return (uint32_t)opcodes_flow_term_next;
}

/**
 * 标志位未置位时跳转到指定脚本偏移。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_branch_if_flag_clear(uint8_t *script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t record_buffer[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    int opcodes_flow_term;
    uint8_t *opcodes_flow_term_next;
    int opcodes_flow_term_previous;

    opcodes_flow_term = *cursor;
    *cursor = opcodes_flow_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer, script_data + opcodes_flow_term + 1, 2);
    opcodes_flow_term_previous = *cursor;
    opcodes_flow_term = opcodes_flow_term_previous + 2;
    opcodes_flow_term_next =
        (uint8_t *)(g_story_flag_bits + (uint32_t)(locals.record_buffer[0] >> 3));
    *cursor = opcodes_flow_term;
    if (((int)(uint32_t)*opcodes_flow_term_next >> (locals.record_buffer[0] & 7) & 1U) == 0) {
        bytes_copy_forward((uint8_t *)&locals.saved_value, script_data + opcodes_flow_term, 4);
        *cursor = 1;
        opcodes_flow_term_next = (uint8_t *)((uint32_t)*script_data * 4 + 1 + locals.saved_value);
        *cursor = (int)opcodes_flow_term_next;
    } else {
        *cursor = opcodes_flow_term_previous + 6;
    }
    return (uint32_t)opcodes_flow_term_next;
}
