/** @file execution.c
 * script/execution：按职责组织的原生 C 实现。
 */
#include "game/script/execution.h"
#include "compat/data_layout.h"
#include "game/core/events.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"
#include "game/script/opcodes_flow.h"
#include "game/script/opcodes_world.h"

/**
 * 调整角色金钱并限制上界。
 * 修改状态：g_actors_money。
 */
uint32_t actor_adjust_money(int amount)
{
    uint32_t execution_result;

    execution_result = 999999999;
    if ((int)(g_actors_money + amount) < 1000000000) {
        execution_result = g_actors_money + amount;
    }
    g_actors_money = execution_result;
    return execution_result;
}

/**
 * 按角色编号设置动作状态并标记场景需要刷新。
 * 修改状态：g_map_redraw_required。
 */
uint32_t actor_set_world_action(short actor_id, uint8_t action)
{
    uint32_t execution_index;

    execution_index = 0;
    do {
        if ((&g_actors_id)[execution_index * 0x3ec] == actor_id) {
            if (4 < execution_index) {
                return execution_index * 0x40;
            }
            (&g_actors_animation_frame)[execution_index * 0x7d8] = action;
            g_map_redraw_required = 1;
            return execution_index * 0x7d8;
        }
        execution_index = execution_index + 1 & 0xff;
    } while (execution_index < 5);
    return 0;
}

/**
 * 保留原脚本接口中的空钩子；调用方不依赖返回值。
 */
uint32_t script_reserved_hook(void)
{
    uint32_t inherited_result;

    return inherited_result;
}

/**
 * 校验 SCRIPT 资源头，定位入口并执行游戏脚本。
 * @param resource_id 资源索引中的编号。
 * 修改状态：g_common_script_data, g_script_error, g_common_script_running, g_common_script_cursor。
 */
uint32_t script_run_resource(uint16_t resource_id, uint8_t entry_kind, uint32_t entry_index)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t left[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    int shifted_value;
    uint32_t masked_value;

    masked_value = entry_index & 0xffff;
    g_common_script_data = (uint8_t *)resource_data_get((uint32_t)resource_id);
    if (g_common_script_data == (uint8_t *)0x0) {
        g_script_error = 3;
        return 0;
    }
    bytes_copy_forward(locals.left, g_common_script_data, 10);
    shifted_value = bytes_compare(locals.left, (uint8_t *)k_script_signature, 6);
    if (shifted_value != 0) {
        g_script_error = 3;
        return 0;
    }
    g_common_script_cursor = 1;
    g_common_script_data = g_common_script_data + 10;
    if (entry_kind == '\x02') {
        shifted_value = masked_value * 0xc;
    } else if (entry_kind < 3) {
        shifted_value = masked_value << 2;
        if (entry_kind != '\x01')
            goto continue_execution;
    } else {
        if (entry_kind == '\x03') {
            g_common_script_cursor = masked_value * 0xc + 7;
            goto continue_execution;
        }
        if (entry_kind != '\x05')
            goto continue_execution;
        shifted_value = masked_value * 9;
    }
    g_common_script_cursor = shifted_value + 1;
continue_execution:
    g_common_script_running = 1;
    masked_value = script_execute(&g_common_script_running, (int)g_common_script_data,
                                  &g_common_script_cursor);
    return (uint32_t)(masked_value != 0);
}

/**
 * 按游戏脚本操作码执行剧情命令，直到停止或出现错误。
 * @param running 脚本运行标志，停止命令会清零。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_script_error。
 */
uint32_t script_execute(int *running, int script_data, int *cursor)
{
    char visibility;

    do {
        if (*running == 0) {
            return 1;
        }
        switch (*(uint8_t *)(script_data + *cursor)) {
        default:
            g_script_error = '\x04';
            break;
        case 1:
            script_op_switch_scenario(script_data, cursor);
            break;
        case 2:
            script_op_enter_map(script_data, cursor);
            break;
        case 3:
            script_op_stop((uint32_t *)running, script_data, cursor);
            break;
        case 4:
            script_op_branch_if_flag_set((uint8_t *)script_data, cursor);
            break;
        case 5:
            script_op_set_flag(script_data, cursor);
            break;
        case 6:
            script_op_clear_flag(script_data, cursor);
            break;
        case 7:
            script_op_define_item_container(script_data, cursor);
            break;
        case 8:
            script_op_select_resource(script_data, cursor);
            break;
        case 10:
            script_op_spawn_npc(script_data, cursor);
            break;
        case 0xb:
            script_op_show_actor_dialog(script_data, cursor);
            break;
        case 0xc:
            script_op_adjust_money(script_data, cursor);
            break;
        case 0xd:
            script_op_move_actor(script_data, cursor);
            break;
        case 0xe:
            script_op_turn_actor(script_data, cursor);
            break;
        case 0xf:
            script_op_wait(script_data, cursor);
            break;
        case 0x10:
            script_op_create_player(script_data, cursor);
            break;
        case 0x11:
            script_op_move_player(script_data, cursor);
            break;
        case 0x12:
            script_op_set_actor_action(script_data, cursor);
            break;
        case 0x13:
            script_op_give_generated_item(script_data, cursor);
            break;
        case 0x14:
            script_op_jump((uint8_t *)script_data, cursor);
            break;
        case 0x15:
            script_op_confirm_branch((uint8_t *)script_data, cursor);
            break;
        case 0x16:
            script_op_define_small_table(script_data, cursor);
            break;
        case 0x17:
            script_op_define_large_table(script_data, cursor);
            break;
        case 0x18:
            script_op_spawn_enemy(script_data, cursor);
            break;
        case 0x19:
            script_op_set_enemy_route(script_data, cursor);
            break;
        case 0x1a:
            script_op_enable_scene_flag(cursor);
            break;
        case 0x1b:
            script_op_disable_scene_flag(cursor);
            break;
        case 0x1c:
            script_op_reserved_noop(script_data, cursor);
            break;
        case 0x1d:
            script_op_remove_enemy(script_data, cursor);
            break;
        case 0x1e:
            script_op_clear_enemies(cursor);
            break;
        case 0x1f:
            visibility = '\x01';
            goto continue_execution;
        case 0x20:
            script_op_clear_npcs(cursor);
            break;
        case 0x21:
            visibility = '\x02';
        continue_execution:
            script_op_set_npc_visibility(script_data, cursor, visibility);
            break;
        case 0x22:
            script_op_reserved_advance(cursor);
            break;
        case 0x23:
            script_op_add_quest(script_data, cursor);
            break;
        case 0x24:
            script_op_remove_quest(script_data, cursor);
            break;
        case 0x25:
            script_op_learn_skill(script_data, cursor);
            break;
        case 0x26:
            script_op_set_mode(script_data, cursor);
            break;
        case 0x27:
            script_op_set_experience_target(script_data, cursor);
            break;
        case 0x28:
            script_op_skip_dword(script_data, cursor);
            break;
        case 0x29:
            script_op_apply_death_penalty(script_data, cursor);
            break;
        case 0x2a:
            script_op_branch_if_flag_clear((uint8_t *)script_data, cursor);
            break;
        case 0x2b:
            script_op_play_audio(script_data, cursor);
            break;
        case 0x2c:
            script_op_open_shop(script_data, cursor);
            break;
        case 0x2d:
            script_op_set_scene_control(script_data, cursor);
            break;
        case 0x2e:
            script_op_show_input_dialog(script_data, cursor);
            break;
        case 0x2f:
            script_op_open_upgrade_dialog(script_data, cursor);
            break;
        case 0x30:
            script_op_open_upgrade_variant(script_data, cursor);
            break;
        case 0x31:
            script_op_set_dialog_state(script_data, cursor);
            break;
        case 0x32:
            script_op_open_dialog_choices(script_data, cursor);
            break;
        case 0x33:
            script_op_update_enemy_state(script_data, cursor);
            break;
        case 0x34:
            script_op_reserved_callback(script_data, cursor);
            break;
        case 0x35:
            script_op_remove_item(script_data, cursor);
            break;
        case 0x36:
            script_op_refresh_equipment_stats(script_data, cursor);
            break;
        case 0x37:
            script_op_set_actor_values(script_data, cursor);
            break;
        case 0x38:
            script_op_adjust_actor_values(script_data, cursor);
            break;
        case 0x39:
            script_op_copy_actor_values(script_data, cursor);
            break;
        case 0x3a:
            script_op_open_storage(script_data, cursor);
            break;
        case 0x3b:
            script_op_show_text_panel(script_data, cursor);
            break;
        case 0x3c:
            script_op_take_container_item((uint8_t *)script_data, cursor);
            break;
        case 0x3d:
            script_op_format_text_state(script_data, cursor);
            break;
        case 0x3e:
            script_op_load_image(script_data, cursor);
            break;
        case 0x3f:
            script_op_call_nested_script((uint32_t *)running, script_data, cursor);
            break;
        case 0x40:
            script_op_expand_text(script_data, cursor);
            break;
        case 0x41:
            script_op_update_progress(script_data, cursor);
            break;
        case 0x42:
            script_op_randomized_branch(script_data, cursor);
            break;
        case 0x43:
            script_op_confirm_exit(script_data, cursor);
        }
        if (g_script_error != '\0') {
            return 0;
        }
    } while (true);
}

/**
 * 为剧情标志位集合分配空间。
 * 修改状态：g_story_flag_bits, g_script_error。
 */
uint32_t script_flags_allocate(void)
{
    g_story_flag_bits = (*h1_gui->heap_allocate)(400);
    if (g_story_flag_bits == 0) {
        g_script_error = 2;
    }
    return (uint32_t)(g_story_flag_bits != 0);
}

/**
 * 释放剧情标志位集合。
 */
uint32_t script_flags_release(void)
{
    if (g_story_flag_bits != 0) {
        (*h1_gui->heap_release)(g_story_flag_bits);
    }
    return 1;
}

/**
 * 读取场景脚本，校验头部并执行默认入口。
 * @param resource_id 资源索引中的编号。
 * 修改状态：g_scenario_script_cursor, g_script_error, g_scenario_script_running,
 * g_scenario_script_data。
 */
uint32_t script_start_scenario(uint16_t resource_id)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint8_t left[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    int execution_term;
    uint32_t operand_value;
    uint8_t *script_data;

    g_scenario_script_data = (uint8_t *)0x0;
    g_scenario_script_cursor = 0;
    g_scenario_script_data = (uint8_t *)resource_data_get((uint32_t)resource_id);
    if (g_scenario_script_data != (uint8_t *)0x0) {
        bytes_copy_forward(locals.left, g_scenario_script_data, 10);
        execution_term = bytes_compare(locals.left, (uint8_t *)k_script_signature, 6);
        if (execution_term == 0) {
            script_data = g_scenario_script_data + 10;
            g_scenario_script_running = 1;
            g_scenario_script_cursor = (uint32_t)g_scenario_script_data[10] * 4 + 1;
            g_scenario_script_data = script_data;
            operand_value = script_execute(&g_scenario_script_running, (int)script_data,
                                           &g_scenario_script_cursor);
            return (uint32_t)(operand_value != 0);
        }
    }
    g_script_error = 3;
    return 0;
}

/**
 * 重新绑定存档对应的场景脚本，不立即执行。
 * @param resource_id 资源索引中的编号。
 * 修改状态：g_scenario_script_cursor, g_script_error, g_scenario_script_data。
 */
uint32_t script_restore_scenario(uint16_t resource_id)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint8_t left[16];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    int execution_term;

    g_scenario_script_data = (uint8_t *)resource_data_get((uint32_t)resource_id);
    if (g_scenario_script_data != (uint8_t *)0x0) {
        bytes_copy_forward(locals.left, g_scenario_script_data, 10);
        execution_term = bytes_compare(locals.left, (uint8_t *)k_script_signature, 6);
        if (execution_term == 0) {
            g_scenario_script_cursor = (uint32_t)g_scenario_script_data[10] * 4 + 1;
            g_scenario_script_data = g_scenario_script_data + 10;
            return 1;
        }
    }
    g_script_error = 3;
    return 0;
}

/** 检查入口表中的非零正文偏移，不改变当前脚本游标和错误状态。 */
int script_scenario_entry_is_defined(uint32_t entry_index)
{
    unsigned index = entry_index & 0xff;
    return g_scenario_script_data && index && index <= *g_scenario_script_data &&
           script_read_u32_unaligned(g_scenario_script_data + index * 4 - 3) != 0;
}

/**
 * 从场景脚本入口表定位并执行指定入口；空表项不执行默认入口。
 * 修改状态：g_scenario_script_cursor, g_script_error, g_scenario_script_running。
 */
uint32_t script_run_scenario_entry(uint32_t entry_index)
{
    int execution_term;
    uint32_t masked_value;
    uint32_t execution_result;

    masked_value = entry_index & 0xff;
    execution_result = 0;
    if (!g_scenario_script_data || (*g_scenario_script_data < masked_value) || (masked_value == 0)) {
        g_script_error = 5;
    } else {
        execution_term = script_read_u32_unaligned(g_scenario_script_data + masked_value * 4 + -3);
        if (execution_term == 0)
            return 0;
        g_scenario_script_cursor = (uint32_t)*g_scenario_script_data * 4 + 1 + execution_term;
        g_scenario_script_running = 1;
        masked_value = script_execute(&g_scenario_script_running, (int)g_scenario_script_data,
                                      &g_scenario_script_cursor);
        execution_result = (uint32_t)(masked_value != 0);
    }
    return execution_result;
}
