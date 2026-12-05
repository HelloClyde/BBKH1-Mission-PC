/** @file opcodes_world.c
 * script/opcodes_world：按职责组织的原生 C 实现。
 */
#include "game/script/opcodes_world.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/character/equipment_bonuses.h"
#include "game/character/progression.h"
#include "game/character/stats.h"
#include "game/combat/enemies.h"
#include "game/items/crafting.h"
#include "game/items/generation.h"
#include "game/items/inventory.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/skills/learning.h"
#include "game/ui/dialogs.h"
#include "game/ui/hud.h"
#include "game/ui/inventory.h"
#include "game/ui/quests.h"
#include "game/ui/story.h"
#include "game/ui/system_menu.h"
#include "game/world/loot.h"
#include "game/world/npcs.h"

/**
 * 读取名称、坐标、外观与行为参数后创建场景角色。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_spawn_npc(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint16_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[6];
            short x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[8];
            short y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_appearance[2];
            uint16_t appearance;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_script_id[10];
            uint16_t script_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_interaction_id[12];
            uint16_t interaction_id[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_actor_id[4];
            uint16_t actor_id;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), appearance) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), script_id) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), interaction_id) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 4, "local record offset");
    uint8_t action;
    uint8_t direction;
    uint8_t flags;
    uint8_t range_x;
    uint8_t range_y;
    int text_length;
    uint32_t opcodes_world_term;
    int opcodes_world_term_next;
    char *text;

    text = (char *)(script_data + *cursor + 1);
    *cursor = *cursor + 1;
    text_length = string_length(text);
    text_length = *cursor + text_length + 1;
    *cursor = text_length;
    bytes_copy_forward((uint8_t *)&locals.resource_id, (uint8_t *)(script_data + text_length), 2);
    text_length = *cursor + 3;
    opcodes_world_term_next = *cursor + 2;
    *cursor = opcodes_world_term_next;
    action = *(uint8_t *)(script_data + opcodes_world_term_next);
    *cursor = text_length;
    bytes_copy_forward((uint8_t *)&locals.x, (uint8_t *)(script_data + text_length), 2);
    text_length = *cursor;
    *cursor = text_length + 2;
    bytes_copy_forward((uint8_t *)&locals.y, (uint8_t *)(script_data + text_length + 2), 2);
    text_length = *cursor;
    *cursor = text_length + 2;
    direction = *(uint8_t *)(script_data + text_length + 2);
    *cursor = text_length + 3;
    flags = *(uint8_t *)(script_data + text_length + 3);
    *cursor = text_length + 4;
    bytes_copy_forward((uint8_t *)&locals.appearance, (uint8_t *)(script_data + text_length + 4),
                       2);
    text_length = *cursor;
    *cursor = text_length + 2;
    bytes_copy_forward((uint8_t *)&locals.script_id, (uint8_t *)(script_data + text_length + 2), 2);
    text_length = *cursor;
    *cursor = text_length + 2;
    bytes_copy_forward((uint8_t *)locals.interaction_id, (uint8_t *)(script_data + text_length + 2),
                       2);
    text_length = *cursor;
    *cursor = text_length + 2;
    range_x = *(uint8_t *)(script_data + text_length + 2);
    *cursor = text_length + 3;
    range_y = *(uint8_t *)(script_data + text_length + 3);
    *cursor = text_length + 4;
    bytes_copy_forward((uint8_t *)&locals.actor_id, (uint8_t *)(script_data + text_length + 4), 2);
    *cursor = *cursor + 2;
    opcodes_world_term =
        npc_spawn((uint32_t)text, locals.resource_id, action, locals.x, locals.y, direction,
                  (uint32_t)flags, locals.appearance, (uint32_t)locals.script_id,
                  (uint32_t)locals.interaction_id[0], range_x, range_y, locals.actor_id);
    return opcodes_world_term;
}

/**
 * 将脚本文本中的物品记录写入指定容器。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_define_item_container(int script_data, int *cursor)
{
    uint8_t opcodes_world_term;
    int opcodes_world_term_next;
    int operand_offset;
    H1GuiApi *operand_value;
    uint32_t opcodes_world_index;
    uint8_t *allocation;
    int shifted_value;
    int *opcodes_world_term_previous;
    int opcodes_world_term_candidate;
    uint32_t opcodes_world_term_limit;
    char *text;

    shifted_value = *cursor;
    *cursor = shifted_value + 1;
    opcodes_world_term_limit = (uint32_t)*(uint8_t *)(script_data + shifted_value + 1);
    text = (char *)(script_data + shifted_value + 3);
    *cursor = shifted_value + 2;
    opcodes_world_term = *(uint8_t *)(script_data + shifted_value + 2);
    *cursor = shifted_value + 3;
    opcodes_world_index = string_length(text);
    *cursor = *cursor + opcodes_world_index + 1;
    if (opcodes_world_term_limit < 5) {
        allocation = (uint8_t *)(*h1_gui->heap_allocate)(0x1ea);
        opcodes_world_index = 0;
        if (allocation != (uint8_t *)0x0) {
            bytes_fill(allocation, '\0', 0x1ea);
            text_replace_tokens(text, (int)allocation);
            bytes_fill((uint8_t *)(&g_shared_item_containers + opcodes_world_term_limit * 0x5b),
                       '\0', 0xb6);
            opcodes_world_index = 0;
            shifted_value = 0;
            do {
                shifted_value = opcodes_world_term_limit * 0xb6 + shifted_value;
                opcodes_world_term_previous = (int *)(allocation + opcodes_world_index * 0x10);
                opcodes_world_term_candidate =
                    opcodes_world_term_limit * 0xb6 + opcodes_world_index;
                opcodes_world_index = opcodes_world_index + 1 & 0xff;
                if (*opcodes_world_term_previous == 0)
                    break;
                opcodes_world_term_next = *opcodes_world_term_previous;
                operand_offset = opcodes_world_term_previous[2];
                *(short *)((int)&g_shared_item_containers + shifted_value) =
                    (short)opcodes_world_term_previous[1];
                *(short *)((int)&g_script_opcodes_world_state_previous + shifted_value) =
                    (short)opcodes_world_term_next;
                (&g_script_opcodes_world_state_candidate)[opcodes_world_term_candidate] =
                    (uint8_t)operand_offset;
                (&g_script_opcodes_world_state_limit)[opcodes_world_term_candidate] =
                    (uint8_t)opcodes_world_term_previous[3];
                shifted_value = opcodes_world_index << 2;
            } while (opcodes_world_index < 0x1e);
            operand_value = h1_gui;
            (&g_script_opcodes_world_state_part)[opcodes_world_term_limit * 0xb6] =
                opcodes_world_term;
            opcodes_world_index = (*operand_value->heap_release)((uint32_t)allocation);
        }
    }
    return opcodes_world_index;
}

/**
 * 更新脚本选中的图片资源编号。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_select_resource(int script_data, int *cursor)
{
    int opcodes_world_term;
    uint8_t *opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    opcodes_world_term_next = bytes_copy_forward(
        (uint8_t *)&g_selected_resource, (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    *cursor = *cursor + 2;
    return (uint32_t)opcodes_world_term_next;
}

/**
 * 读取角色和文本参数后显示场景对话。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_show_actor_dialog(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            short actor_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 0, "local record offset");
    uint8_t actor_kind;
    int text_length;
    uint32_t opcodes_world_term;
    int opcodes_world_term_next;
    char *text;

    opcodes_world_term_next = *cursor + 2;
    text_length = *cursor + 1;
    *cursor = text_length;
    actor_kind = *(uint8_t *)(script_data + text_length);
    *cursor = opcodes_world_term_next;
    bytes_copy_forward((uint8_t *)locals.actor_id,
                       (uint8_t *)(script_data + opcodes_world_term_next), 2);
    text = (char *)(script_data + *cursor + 2);
    *cursor = *cursor + 2;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    opcodes_world_term = story_dialog_run(actor_kind, locals.actor_id[0], (uint32_t)text);
    return opcodes_world_term;
}

/**
 * 读取金钱变化值并应用到当前角色。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_adjust_money(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            int amount[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), amount) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.amount, (uint8_t *)(script_data + opcodes_world_term + 1),
                       4);
    *cursor = *cursor + 4;
    opcodes_world_term_next = actor_adjust_money(locals.amount[0]);
    return opcodes_world_term_next;
}

/**
 * 读取角色编号、动作与目标位置后执行移动。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_move_actor(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            short actor_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[2];
            short x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[4];
            short y[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_wait[8];
            uint32_t wait[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), wait) == 8, "local record offset");
    uint8_t action;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)&locals.actor_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term = *cursor + 3;
    opcodes_world_term_previous = *cursor + 2;
    *cursor = opcodes_world_term_previous;
    action = *(uint8_t *)(script_data + opcodes_world_term_previous);
    *cursor = opcodes_world_term;
    bytes_copy_forward((uint8_t *)&locals.x, (uint8_t *)(script_data + opcodes_world_term), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)locals.y, (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)locals.wait, (uint8_t *)(script_data + opcodes_world_term + 2),
                       4);
    *cursor = *cursor + 4;
    opcodes_world_term_next =
        story_move_npc(locals.actor_id, action, locals.x, locals.y[0], locals.wait[0]);
    return opcodes_world_term_next;
}

/**
 * 读取角色编号与朝向并更新场景显示。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_turn_actor(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            short actor_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 0, "local record offset");
    uint8_t direction;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.actor_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term_previous = *cursor;
    opcodes_world_term = opcodes_world_term_previous + 2;
    *cursor = opcodes_world_term;
    direction = *(uint8_t *)(script_data + opcodes_world_term);
    *cursor = opcodes_world_term_previous + 3;
    opcodes_world_term_next = story_turn_npc(locals.actor_id[0], direction);
    return opcodes_world_term_next;
}

/**
 * 读取等待参数并处理等待期间的宿主输入。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_wait(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            int wait_ticks[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), wait_ticks) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.wait_ticks,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 4);
    *cursor = *cursor + 4;
    opcodes_world_term_next = dialog_wait_key(locals.wait_ticks[0]);
    return opcodes_world_term_next;
}

/**
 * 读取角色槽、外观和生成参数后创建玩家。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_script_error。
 */
uint32_t script_op_create_player(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t spawn_resource;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_appearance_resource[2];
            uint16_t appearance_resource;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_spawn_state[4];
            uint16_t spawn_state;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[6];
            uint8_t record_buffer[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), spawn_resource) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), appearance_resource) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), spawn_state) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 6, "local record offset");
    uint8_t actor_slot;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;

    opcodes_world_term_previous = *cursor + 2;
    opcodes_world_term = *cursor + 1;
    *cursor = opcodes_world_term;
    actor_slot = *(uint8_t *)(script_data + opcodes_world_term);
    *cursor = opcodes_world_term_previous;
    bytes_copy_forward((uint8_t *)&locals.spawn_resource,
                       (uint8_t *)(script_data + opcodes_world_term_previous), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.appearance_resource,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.spawn_state,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward(locals.record_buffer, (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = actor_create_player((uint32_t)actor_slot, locals.spawn_resource,
                                                  locals.appearance_resource, locals.spawn_state);
    if (opcodes_world_term_next == 0) {
        opcodes_world_term_next = 0xfffffffe;
        g_script_error = 0xfe;
    }
    return opcodes_world_term_next;
}

/**
 * 读取玩家动作和目标坐标并执行移动。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_move_player(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            short actor_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[2];
            short x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[4];
            short y[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_wait[8];
            uint32_t wait[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), wait) == 8, "local record offset");
    uint8_t action;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)&locals.actor_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term = *cursor + 3;
    opcodes_world_term_previous = *cursor + 2;
    *cursor = opcodes_world_term_previous;
    action = *(uint8_t *)(script_data + opcodes_world_term_previous);
    *cursor = opcodes_world_term;
    bytes_copy_forward((uint8_t *)&locals.x, (uint8_t *)(script_data + opcodes_world_term), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)locals.y, (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)locals.wait, (uint8_t *)(script_data + opcodes_world_term + 2),
                       4);
    *cursor = *cursor + 4;
    opcodes_world_term_next =
        story_move_player(locals.actor_id, action, locals.x, locals.y[0], locals.wait[0]);
    return opcodes_world_term_next;
}

/**
 * 读取角色编号并设置其动作。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_actor_action(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            short actor_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 0, "local record offset");
    uint8_t action;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.actor_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term_previous = *cursor;
    opcodes_world_term = opcodes_world_term_previous + 2;
    *cursor = opcodes_world_term;
    action = *(uint8_t *)(script_data + opcodes_world_term);
    *cursor = opcodes_world_term_previous + 3;
    opcodes_world_term_next = actor_set_world_action(locals.actor_id[0], action);
    return opcodes_world_term_next;
}

/**
 * 生成指定物品记录并加入玩家物品容器。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_give_generated_item(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            uint16_t template_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), template_id) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.template_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = item_generate((uint32_t)locals.template_id[0]);
    locals.template_id[0] = (uint16_t)opcodes_world_term_next;
    opcodes_world_term_next = loot_queue_add_item(locals.template_id[0]);
    return opcodes_world_term_next;
}

/**
 * 解析脚本文本并写入十项剧情数据表。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_define_small_table(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[120];
        struct __attribute__((packed)) {
            int substitutions;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[4];
            uint8_t record_buffer[76];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 4, "local record offset");
    uint16_t opcodes_world_term;
    int text_length;
    int *shifted_value;
    int opcodes_world_term_next;
    uint32_t opcodes_world_index;
    uint32_t masked_value;
    char *text;
    uint32_t opcodes_world_term_previous;

    opcodes_world_term_next = *cursor + 2;
    text_length = *cursor + 1;
    text = (char *)(script_data + opcodes_world_term_next);
    *cursor = text_length;
    opcodes_world_term_previous = (uint32_t)*(uint8_t *)(script_data + text_length);
    *cursor = opcodes_world_term_next;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    bytes_fill((uint8_t *)&locals.substitutions, '\0', 0x50);
    text_replace_tokens(text, (int)&locals.substitutions);
    opcodes_world_index = 0;
    shifted_value = (int *)0x0;
    do {
        shifted_value = (int *)((int)shifted_value + (int)&locals.substitutions);
        if (*shifted_value == 0)
            break;
        opcodes_world_index = opcodes_world_index + 1 & 0xff;
        shifted_value = (int *)(opcodes_world_index << 3);
    } while (opcodes_world_index < 10);
    if (opcodes_world_term_previous == opcodes_world_index) {
        shifted_value = (int *)bytes_fill((uint8_t *)&g_combat_enemies_state, '\0', 0x28);
        if (opcodes_world_term_previous != 0) {
            shifted_value = (int *)0x0;
            opcodes_world_index = 0;
            do {
                opcodes_world_term = *(uint16_t *)((int)shifted_value + (int)&locals.substitutions);
                masked_value = opcodes_world_index + 1 & 0xff;
                (&g_combat_enemies_state_next)[opcodes_world_index * 2] =
                    *(uint16_t *)(locals.record_buffer + (int)shifted_value);
                (&g_combat_enemies_state)[opcodes_world_index * 2] = opcodes_world_term;
                shifted_value = (int *)(masked_value << 3);
                opcodes_world_index = masked_value;
            } while (masked_value < opcodes_world_term_previous);
        }
    }
    return (uint32_t)shifted_value;
}

/**
 * 解析脚本文本并写入五十项剧情数据表。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_define_large_table(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[440];
        struct __attribute__((packed)) {
            int substitutions;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[4];
            uint8_t record_buffer[396];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 4, "local record offset");
    uint16_t opcodes_world_term;
    int text_length;
    int *shifted_value;
    int opcodes_world_term_next;
    uint32_t opcodes_world_index;
    uint32_t masked_value;
    char *text;
    uint32_t opcodes_world_term_previous;

    opcodes_world_term_next = *cursor + 2;
    text_length = *cursor + 1;
    text = (char *)(script_data + opcodes_world_term_next);
    *cursor = text_length;
    opcodes_world_term_previous = (uint32_t)*(uint8_t *)(script_data + text_length);
    *cursor = opcodes_world_term_next;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    bytes_fill((uint8_t *)&locals.substitutions, '\0', 400);
    text_replace_tokens(text, (int)&locals.substitutions);
    opcodes_world_index = 1;
    shifted_value = (int *)0x8;
    do {
        shifted_value = (int *)((int)shifted_value + (int)&locals.substitutions);
        if (*shifted_value == 0)
            break;
        opcodes_world_index = opcodes_world_index + 1 & 0xff;
        shifted_value = (int *)(opcodes_world_index << 3);
    } while (opcodes_world_index < 0x32);
    if (opcodes_world_term_previous == opcodes_world_index) {
        shifted_value = (int *)bytes_fill((uint8_t *)&g_combat_player_state, '\0', 200);
        if (opcodes_world_term_previous != 0) {
            shifted_value = (int *)0x0;
            opcodes_world_index = 0;
            do {
                opcodes_world_term = *(uint16_t *)((int)shifted_value + (int)&locals.substitutions);
                masked_value = opcodes_world_index + 1 & 0xff;
                (&g_combat_player_state_next)[opcodes_world_index * 2] =
                    *(uint16_t *)(locals.record_buffer + (int)shifted_value);
                (&g_combat_player_state)[opcodes_world_index * 2] = opcodes_world_term;
                shifted_value = (int *)(masked_value << 3);
                opcodes_world_index = masked_value;
            } while (masked_value < opcodes_world_term_previous);
        }
    }
    return (uint32_t)shifted_value;
}

/**
 * 读取敌人资源、位置和巡逻范围后生成敌人。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_spawn_enemy(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint16_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_x[2];
            short x;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_y[4];
            short y;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_appearance[6];
            uint16_t appearance;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_script_id[8];
            uint16_t script_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_interaction_id[10];
            uint16_t interaction_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_level[12];
            uint16_t level[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), x) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), y) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), appearance) == 6, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), script_id) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), interaction_id) == 10, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), level) == 12, "local record offset");
    uint8_t direction;
    uint8_t action;
    uint8_t flags;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    uint8_t range_y;
    uint8_t range_x;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)&locals.resource_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.x, (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.y, (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    direction = *(uint8_t *)(script_data + opcodes_world_term + 2);
    *cursor = opcodes_world_term + 3;
    action = *(uint8_t *)(script_data + opcodes_world_term + 3);
    *cursor = opcodes_world_term + 4;
    flags = *(uint8_t *)(script_data + opcodes_world_term + 4);
    *cursor = opcodes_world_term + 5;
    bytes_copy_forward((uint8_t *)&locals.appearance,
                       (uint8_t *)(script_data + opcodes_world_term + 5), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.script_id,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.interaction_id,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)locals.level, (uint8_t *)(script_data + opcodes_world_term + 2),
                       2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    range_x = *(uint8_t *)(script_data + opcodes_world_term + 2);
    *cursor = opcodes_world_term + 3;
    range_y = *(uint8_t *)(script_data + opcodes_world_term + 3);
    *cursor = opcodes_world_term + 4;
    if (range_y < 0x14) {
        range_y = 10;
    }
    if (range_x < 0x14) {
        range_x = 10;
    }
    opcodes_world_term_next = enemy_spawn(locals.resource_id, locals.x, locals.y, direction, action,
                                          flags, locals.appearance, locals.script_id,
                                          locals.interaction_id, locals.level[0], range_x, range_y);
    return opcodes_world_term_next;
}

/**
 * 解析敌人标识和路线文本并设置行走路径。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
/* WARNING: Type propagation algorithm not settling */

uint32_t script_op_set_enemy_route(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[2];
            uint16_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[4];
            uint16_t resource_id[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_substitutions[8];
            int substitutions[4];
        };
        struct __attribute__((packed)) {
            uint16_t slot;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), slot) == 0, "local record offset");
    int *opcodes_world_term;
    short opcodes_world_term_next;
    int text_length;
    uint32_t shifted_value;
    uint16_t inherited_result;
    int opcodes_world_term_previous;
    uint32_t enemy_slot;
    uint32_t opcodes_world_index;
    uint32_t node_count;
    char *text;

    text_length = *cursor;
    *cursor = text_length + 1;
    bytes_copy_forward((uint8_t *)&locals.saved_value, (uint8_t *)(script_data + text_length + 1),
                       2);
    text_length = *cursor;
    *cursor = text_length + 2;
    bytes_copy_forward((uint8_t *)locals.resource_id, (uint8_t *)(script_data + text_length + 2),
                       2);
    text_length = *cursor + 3;
    opcodes_world_term_previous = *cursor + 2;
    text = (char *)(script_data + text_length);
    *cursor = opcodes_world_term_previous;
    node_count = (uint32_t)*(uint8_t *)(script_data + opcodes_world_term_previous);
    *cursor = text_length;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    bytes_fill((uint8_t *)locals.substitutions, '\0', 0xc);
    text_replace_tokens(text, (int)locals.substitutions);
    opcodes_world_index = 0;
    shifted_value = 0;
    do {
        opcodes_world_term = (int *)((int)locals.substitutions + shifted_value);
        shifted_value = shifted_value + (int)&locals.slot;
        if (*opcodes_world_term == 0)
            break;
        opcodes_world_index = opcodes_world_index + 1 & 0xff;
        shifted_value = opcodes_world_index << 2;
    } while (opcodes_world_index < 3);
    if (node_count == 0) {
        return shifted_value;
    }
    enemy_slot = (uint32_t)locals.saved_value;
    if (node_count != opcodes_world_index) {
        return shifted_value;
    }
    if (enemy_slot == 0) {
        if (locals.resource_id[0] == 0) {
            return 0;
        }
        opcodes_world_term_next = enemy_find_by_resource(locals.resource_id[0], &locals.slot);
        if (CONCAT22(inherited_result, opcodes_world_term_next) == 0) {
            return 0;
        }
        enemy_slot = (uint32_t)locals.slot;
        if (1 < CONCAT22(inherited_result, opcodes_world_term_next)) {
            return 0;
        }
    } else if (locals.resource_id[0] != 0) {
        return (uint32_t)locals.resource_id[0];
    }
    shifted_value = enemy_set_route(enemy_slot, node_count, (int)locals.substitutions);
    return shifted_value;
}

/**
 * 根据编号或资源匹配找到敌人并移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_remove_enemy(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[4];
            uint16_t resource_id[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_slot[2];
            uint16_t slot;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), slot) == 2, "local record offset");
    short opcodes_world_term;
    int opcodes_world_term_next;
    uint16_t inherited_result;
    uint32_t enemy_slot;

    opcodes_world_term_next = *cursor;
    *cursor = opcodes_world_term_next + 1;
    bytes_copy_forward((uint8_t *)&locals.saved_value,
                       (uint8_t *)(script_data + opcodes_world_term_next + 1), 2);
    opcodes_world_term_next = *cursor;
    *cursor = opcodes_world_term_next + 2;
    bytes_copy_forward((uint8_t *)locals.resource_id,
                       (uint8_t *)(script_data + opcodes_world_term_next + 2), 2);
    enemy_slot = (uint32_t)locals.saved_value;
    *cursor = *cursor + 2;
    if (enemy_slot == 0) {
        if (locals.resource_id[0] == 0) {
            return 0;
        }
        opcodes_world_term = enemy_find_by_resource(locals.resource_id[0], &locals.slot);
        enemy_slot = CONCAT22(inherited_result, opcodes_world_term);
        if (enemy_slot == 0) {
            return 0;
        }
        if (1 < enemy_slot) {
            return enemy_slot;
        }
        enemy_slot = (uint32_t)locals.slot;
    } else if (locals.resource_id[0] != 0) {
        return (uint32_t)locals.resource_id[0];
    }
    enemy_slot = enemy_remove(enemy_slot);
    return enemy_slot;
}

/**
 * 移除当前场景中的全部敌人。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_clear_enemies(int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = enemies_clear();
    return opcodes_world_result;
}

/**
 * 按角色标识显示或隐藏 NPC。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_npc_visibility(int script_data, int *cursor, char visibility)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint8_t padding_before_actor_id[2];
            short actor_id[3];
        };
        struct __attribute__((packed)) {
            uint8_t slot[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), slot) == 0, "local record offset");
    char opcodes_world_term;
    int opcodes_world_term_next;
    uint8_t *opcodes_world_term_previous;
    uint32_t inherited_result;
    int opcodes_world_term_candidate;
    uint32_t npc_slot;

    opcodes_world_term_candidate = *cursor + 2;
    opcodes_world_term_next = *cursor + 1;
    *cursor = opcodes_world_term_next;
    npc_slot = (uint32_t)*(uint8_t *)(script_data + opcodes_world_term_next);
    *cursor = opcodes_world_term_candidate;
    opcodes_world_term_previous = bytes_copy_forward(
        (uint8_t *)locals.actor_id, (uint8_t *)(script_data + opcodes_world_term_candidate), 2);
    *cursor = *cursor + 2;
    if (npc_slot == 0) {
        if (locals.actor_id[0] == 0) {
            return (uint32_t)opcodes_world_term_previous;
        }
        opcodes_world_term = npc_find_by_id(locals.actor_id[0], locals.slot);
        if (CONCAT31(inherited_result, opcodes_world_term) == 0) {
            return 0;
        }
        npc_slot = (uint32_t)locals.slot[0];
        if (1 < CONCAT31(inherited_result, opcodes_world_term)) {
            return 0;
        }
    } else if (locals.actor_id[0] != 0) {
        return 1;
    }
    if (visibility == '\x01') {
        npc_slot = npc_remove(npc_slot);
    } else {
        npc_slot = npc_hide(npc_slot);
    }
    return npc_slot;
}

/**
 * 清空当前场景的 NPC 状态。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_clear_npcs(int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = npcs_clear();
    return opcodes_world_result;
}

/**
 * 读取任务编号并添加到角色任务记录。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_add_quest(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            short quest_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), quest_id) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.quest_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = quest_add(locals.quest_id[0]);
    return opcodes_world_term_next;
}

/**
 * 读取任务编号并从角色任务记录移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_remove_quest(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            short quest_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), quest_id) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.quest_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = quest_remove(locals.quest_id[0]);
    return opcodes_world_term_next;
}

/**
 * 读取角色槽和技能编号并执行学习。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_learn_skill(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t skill_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), skill_id) == 0, "local record offset");
    uint8_t opcodes_world_term;
    int operand_offset;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;

    opcodes_world_term_previous = *cursor;
    operand_offset = opcodes_world_term_previous + 1;
    *cursor = operand_offset;
    opcodes_world_term = *(uint8_t *)(script_data + operand_offset);
    opcodes_world_term_previous = opcodes_world_term_previous + 2;
    *cursor = opcodes_world_term_previous;
    bytes_copy_forward((uint8_t *)locals.skill_id,
                       (uint8_t *)(script_data + opcodes_world_term_previous), 2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = skill_learn(
        (int)(&g_actors_id + (uint32_t)opcodes_world_term * 0x3ec), locals.skill_id[0], '\0');
    return opcodes_world_term_next;
}

/**
 * 更新当前角色的经验阈值和经验差值字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_experience_target(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            int record_buffer[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 4);
    *cursor = *cursor + 4;
    opcodes_world_term_next = (uint32_t)g_active_actor_slot * 0x7d8;
    opcodes_world_term = *(int *)(&g_actors_next_level_experience + opcodes_world_term_next);
    *(int *)(&g_actors_next_level_experience + opcodes_world_term_next) = locals.record_buffer[0];
    *(int *)(&g_actors_record_field_44 + opcodes_world_term_next) =
        locals.record_buffer[0] - opcodes_world_term;
    return opcodes_world_term_next;
}

/**
 * 对指定角色执行死亡经验扣除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_apply_death_penalty(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            short actor_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), actor_id) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.actor_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = hud_apply_player_death(locals.actor_id[0]);
    return opcodes_world_term_next;
}

/**
 * 解析声音资源与播放参数并提交音频描述。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_persistence_savegame_state_next, g_persistence_savegame_state_previous,
 * g_script_opcodes_world_state, g_persistence_savegame_state_converted。
 */
uint32_t script_op_play_audio(int script_data, int *cursor)
{
    uint8_t opcodes_world_term;
    int text_length;
    int opcodes_world_term_next;
    uint32_t opcodes_world_index;

    opcodes_world_term_next = *cursor;
    text_length = opcodes_world_term_next + 1;
    *cursor = text_length;
    opcodes_world_term = *(uint8_t *)(script_data + text_length);
    *cursor = opcodes_world_term_next + 3;
    g_script_opcodes_world_state = (uint16_t)opcodes_world_term;
    bytes_fill(&g_persistence_savegame_state_9, '\0', 0x2a);
    opcodes_world_index = 0;
    string_copy(&g_persistence_savegame_state_9, (char *)(script_data + *cursor));
    text_length = string_length((char *)(script_data + *cursor));
    *cursor = *cursor + text_length + 1;
    g_persistence_savegame_state_previous = 1;
    text_length = string_length(&g_persistence_savegame_state_9);
    g_persistence_savegame_state_next = 0x20;
    g_persistence_savegame_state_converted = (uint16_t)(text_length * -6 + 0x1d0U >> 1);
    text_length = string_length(&g_persistence_savegame_state_9);
    g_persistence_savegame_state_5 = (short)text_length * 6 + 0x10;
    g_ui_character_state_part = 0;
    g_persistence_savegame_state_remaining =
        (uint8_t)((int)(g_script_opcodes_world_state - 1) / 0x14);
    do {
        text_length = (uint32_t)g_persistence_savegame_state_remaining * 9 + opcodes_world_index;
        audio_read_sample_descriptor(*(uint16_t *)(&k_persistence_savegame_data + text_length * 2),
                                     (int *)(&g_persistence_savegame_state_6 + text_length * 0x20));
        opcodes_world_index = opcodes_world_index + 1 & 0xff;
    } while (opcodes_world_index < 5);
    text_length = (uint32_t)(g_actors_record_field_34 != '\0') * 4;
    audio_read_sample_descriptor(
        *(uint16_t *)(&k_persistence_savegame_data_next +
                      (uint32_t)g_persistence_savegame_state_remaining * 0x12 + text_length),
        (int *)(&g_persistence_savegame_state_7 +
                (uint32_t)g_persistence_savegame_state_remaining * 0x120));
    opcodes_world_index = audio_read_sample_descriptor(
        *(uint16_t *)(&k_persistence_savegame_data_previous +
                      (uint32_t)g_persistence_savegame_state_remaining * 0x12 + text_length),
        (int *)(&g_persistence_savegame_state_8 +
                (uint32_t)g_persistence_savegame_state_remaining * 0x120));
    return opcodes_world_index;
}

/**
 * 读取商店参数后进入交易界面。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_shop(int script_data, int *cursor)
{
    uint8_t opcodes_world_term;
    uint8_t *opcodes_world_term_next;
    int operand_offset;
    int opcodes_world_term_previous;

    opcodes_world_term_previous = *cursor;
    operand_offset = opcodes_world_term_previous + 1;
    *cursor = operand_offset;
    opcodes_world_term_next = (uint8_t *)(script_data + operand_offset);
    opcodes_world_term = *opcodes_world_term_next;
    *cursor = opcodes_world_term_previous + 2;
    if (opcodes_world_term < 5) {
        opcodes_world_term_next =
            (uint8_t *)shop_dialog_run(-0x7c3399e0, (uint32_t)(uint8_t)(opcodes_world_term + 0xb));
    }
    return (uint32_t)opcodes_world_term_next;
}

/**
 * 读取脚本参数并更新场景控制字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_core_lifecycle_state_previous。
 */
uint32_t script_op_set_scene_control(int script_data, int *cursor)
{
    bool opcodes_world_term;
    int opcodes_world_term_next;

    opcodes_world_term_next = *cursor;
    *cursor = opcodes_world_term_next + 1;
    opcodes_world_term = *(char *)(script_data + opcodes_world_term_next + 1) != '\0';
    if (opcodes_world_term) {
        opcodes_world_term_next = *cursor;
    } else {
        opcodes_world_term_next = *cursor;
    }
    g_core_lifecycle_state_previous = (uint32_t)opcodes_world_term;
    *cursor = opcodes_world_term_next + 1U;
    return opcodes_world_term_next + 1U;
}

/**
 * 解析输入窗口的文本、选项和分支并等待用户输入。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_show_input_dialog(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint8_t padding_before_allocation[8];
            uint32_t allocation[4];
        };
        struct __attribute__((packed)) {
            short dialog_id[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_substitutions[24];
            uint32_t substitutions[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_item_id[40];
            int item_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[44];
            uint32_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), allocation) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), dialog_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), item_id) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 44, "local record offset");
    uint32_t *opcodes_world_term;
    bool condition_met;
    char opcodes_world_flag;
    uint8_t *allocation;
    int text_length;
    uint32_t opcodes_world_term_next;
    int opcodes_world_term_previous;
    char *text;
    uint32_t item_id;
    char *text_next;
    char *text_previous;
    uint32_t layout_resource;

    item_id = 0;
    do {
        allocation = (uint8_t *)(*h1_gui->heap_allocate)(0xb);
        locals.allocation[item_id] = (uint32_t)allocation;
        bytes_fill(allocation, '\0', 0xb);
        item_id = item_id + 1 & 0xff;
    } while (item_id < 4);
    text_length = *cursor;
    *cursor = text_length + 1;
    bytes_copy_forward((uint8_t *)locals.dialog_id, (uint8_t *)(script_data + text_length + 1), 2);
    text_length = *cursor + 3;
    opcodes_world_term_previous = *cursor + 2;
    *cursor = opcodes_world_term_previous;
    text = (char *)(script_data + text_length);
    layout_resource = (uint32_t)*(uint8_t *)(script_data + opcodes_world_term_previous);
    *cursor = text_length;
    text_length = string_length(text);
    text_length = *cursor + text_length + 1;
    text_next = (char *)(script_data + text_length);
    *cursor = text_length;
    text_length = string_length(text_next);
    text_length = *cursor + text_length + 1;
    text_previous = (char *)(script_data + text_length);
    *cursor = text_length;
    text_length = string_length(text_previous);
    *cursor = *cursor + text_length + 1;
    item_id =
        story_input_dialog_run(locals.dialog_id[0], layout_resource, text, (int)locals.allocation);
    if (item_id != 0) {
        item_id = 0;
        do {
            (*h1_gui->heap_release)(locals.allocation[item_id]);
            layout_resource = item_id + 1;
            item_id = layout_resource & 0xff;
        } while (item_id < 4);
        return layout_resource;
    }
    bytes_fill((uint8_t *)locals.substitutions, '\0', 0x18);
    text_replace_tokens(text_next, (int)locals.substitutions);
    item_id = 0;
    if (layout_resource == 0) {
    continue_opcodes_world:
        condition_met = false;
    } else {
        do {
            opcodes_world_term_next = string_to_decimal(locals.allocation[item_id]);
            opcodes_world_term = locals.substitutions + item_id;
            item_id = item_id + 1 & 0xff;
            if (opcodes_world_term_next != *opcodes_world_term)
                goto continue_opcodes_world;
            condition_met = true;
        } while (item_id < layout_resource);
    }
    if (condition_met) {
        item_id = 0;
        text_length = 0;
        while (locals.dialog_id[0] != *(short *)((int)&g_ui_quests_state_candidate + text_length)) {
            item_id = item_id + 1 & 0xff;
            text_length = item_id << 4;
            if (0x27 < item_id) {
                layout_resource = 0;
            continue_opcodes_world_next:
                do {
                    (*h1_gui->heap_release)(locals.allocation[layout_resource]);
                    item_id = layout_resource + 1;
                    layout_resource = item_id & 0xff;
                } while (layout_resource < 4);
                return item_id;
            }
        }
        layout_resource = 0;
        if (0x27 < item_id)
            goto continue_opcodes_world_next;
        text_length = item_id * 0x10;
        opcodes_world_flag = -1;
        if ((&g_ui_quests_state_limit)[text_length] != -1) {
            opcodes_world_flag = (&g_ui_quests_state_limit)[text_length] + '\x01';
        }
        (&g_ui_quests_state_limit)[text_length] = opcodes_world_flag;
        bytes_fill((uint8_t *)locals.substitutions, '\0', 0x18);
        text_replace_tokens(text_previous, (int)locals.substitutions);
        if (500 < locals.substitutions[0]) {
            locals.substitutions[0] = 500;
        }
        item_id = (uint32_t)(uint8_t)(&g_ui_quests_state_limit)[text_length] * 2 - 1;
        if (item_id == 0) {
            trap(7);
        }
        actor_award_scaled_experience(-0x7c3399e0, locals.substitutions[0] / item_id & 0xffff);
        if (500 < locals.substitutions[1]) {
            locals.substitutions[1] = 500;
        }
        item_id = (uint32_t)(uint8_t)(&g_ui_quests_state_limit)[text_length] * 2 - 1;
        if (item_id == 0) {
            trap(7);
        }
        actor_adjust_money(locals.substitutions[1] / item_id);
        if ((locals.substitutions[2] != 0) && ((&g_ui_quests_state_limit)[text_length] == '\x01')) {
            item_id = item_generate(locals.substitutions[2] & 0xffff);
            loot_queue_add_item((uint16_t)item_id);
        }
        if ((locals.substitutions[3] != 0) && ((&g_ui_quests_state_limit)[text_length] == '\x01')) {
            item_id = item_generate(locals.substitutions[3] & 0xffff);
            loot_queue_add_item((uint16_t)item_id);
        }
        if (locals.item_id != 0) {
            layout_resource = 0;
            item_id = (uint32_t)(uint8_t)(&g_ui_quests_state_limit)[text_length] * 2 - 1;
            if (item_id == 0) {
                trap(7);
            }
            item_id = locals.saved_value / item_id & 0xff;
            if (item_id != 0) {
                do {
                    loot_queue_add_item((uint16_t)locals.item_id);
                    layout_resource = layout_resource + 1 & 0xff;
                } while (layout_resource < item_id);
                item_id = 0;
                goto continue_opcodes_world_previous;
            }
        }
    }
    item_id = 0;
continue_opcodes_world_previous:
    do {
        (*h1_gui->heap_release)(locals.allocation[item_id]);
        layout_resource = item_id + 1;
        item_id = layout_resource & 0xff;
    } while (item_id < 4);
    return layout_resource;
}

/**
 * 进入装备强化界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_upgrade_dialog(uint32_t reserved, int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = upgrade_dialog_run(-0x7c3399e0);
    return opcodes_world_result;
}

/**
 * 按另一种脚本入口打开装备强化界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_upgrade_variant(uint32_t reserved, int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = upgrade_dialog_run(-0x7c3399e0);
    return opcodes_world_result;
}

/**
 * 解析文本与数值并更新剧情对话状态。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_dialog_state(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t dialog_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_option_id[2];
            uint16_t option_id[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), dialog_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), option_id) == 2, "local record offset");
    char dialog_mode;
    int text_length;
    uint32_t opcodes_world_term;
    int opcodes_world_term_next;
    char *text;

    opcodes_world_term_next = *cursor + 2;
    text_length = *cursor + 1;
    *cursor = text_length;
    dialog_mode = *(char *)(script_data + text_length);
    *cursor = opcodes_world_term_next;
    bytes_copy_forward((uint8_t *)&locals.dialog_id,
                       (uint8_t *)(script_data + opcodes_world_term_next), 2);
    text_length = *cursor;
    *cursor = text_length + 2;
    bytes_copy_forward((uint8_t *)locals.option_id, (uint8_t *)(script_data + text_length + 2), 2);
    text = (char *)(script_data + *cursor + 2);
    *cursor = *cursor + 2;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    opcodes_world_term =
        story_dialog_set_state(dialog_mode, locals.dialog_id, locals.option_id[0], (uint32_t)text);
    return opcodes_world_term;
}

/**
 * 进入脚本定义的选择界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_dialog_choices(uint32_t reserved, int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = story_choices_run();
    return opcodes_world_result;
}

/**
 * 读取敌人参数并调整场景中的敌人状态。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_update_enemy_state(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[2];
            uint16_t record_buffer[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 2, "local record offset");
    int remainder;
    uint32_t absolute_delta;
    uint32_t random_value;
    uint32_t opcodes_world_index;

    remainder = *cursor;
    *cursor = remainder + 1;
    bytes_copy_forward((uint8_t *)&locals.saved_value, (uint8_t *)(script_data + remainder + 1), 2);
    remainder = *cursor;
    *cursor = remainder + 2;
    bytes_copy_forward((uint8_t *)locals.record_buffer, (uint8_t *)(script_data + remainder + 2),
                       2);
    random_value = (uint32_t)locals.record_buffer[0];
    absolute_delta = (uint32_t)locals.saved_value;
    *cursor = *cursor + 2;
    if (random_value != absolute_delta) {
        absolute_delta = integer_absolute(random_value - absolute_delta);
        random_value = runtime_random();
        remainder = (absolute_delta & 0xffff) + 1;
        if (remainder == 0) {
            trap(7);
        }
        remainder = integer_absolute((int)random_value % remainder);
        absolute_delta = remainder + (uint32_t)locals.saved_value;
        random_value = absolute_delta & 0xffff;
    }
    opcodes_world_index = 0;
    if (random_value != 0) {
        do {
            enemies_update_states();
            opcodes_world_index = opcodes_world_index + 1 & 0xffff;
        } while (opcodes_world_index < random_value);
        absolute_delta = 0;
    }
    return absolute_delta;
}

/**
 * 调用原脚本接口中的保留钩子。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_reserved_callback(uint32_t reserved, int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = script_reserved_hook();
    return opcodes_world_result;
}

/**
 * 移除一个剧情道具；缺少道具时返回未扣除，但游标仍推进以继续对话。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_remove_item(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            short item_id[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), item_id) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.item_id, (uint8_t *)(script_data + opcodes_world_term + 1),
                       2);
    *cursor = *cursor + 2;
    opcodes_world_term_next = inventory_remove_item_by_id(-0x7c3399e0, locals.item_id[0], 1, 1);
    return opcodes_world_term_next;
}

/**
 * 解析并写入脚本指定的角色字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_script_opcodes_world_state_next。
 */
uint32_t script_op_set_actor_values(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    bool condition_met;
    uint16_t operand_offset;
    uint32_t shifted_value;
    int opcodes_world_term;
    int opcodes_world_term_next;
    uint32_t opcodes_world_index;
    uint32_t opcodes_world_index_next;

    operand_offset = g_script_opcodes_world_state;
    opcodes_world_term_next = *cursor;
    condition_met = g_script_opcodes_world_state < g_script_opcodes_world_state_next;
    *cursor = opcodes_world_term_next + 1;
    if (condition_met) {
        shifted_value = opcodes_world_term_next + 0x65;
        *cursor = shifted_value;
    } else {
        g_script_opcodes_world_state_next = operand_offset;
        opcodes_world_index_next = 0;
        shifted_value = 0;
        do {
            opcodes_world_index = 0;
            do {
                bytes_copy_forward((uint8_t *)locals.record_buffer,
                                   (uint8_t *)(script_data + *cursor), 2);
                opcodes_world_term = *cursor;
                opcodes_world_term_next =
                    shifted_value + opcodes_world_index_next + opcodes_world_index;
                opcodes_world_index = opcodes_world_index + 1 & 0xff;
                (&g_core_lifecycle_state_6)[opcodes_world_term_next] = locals.record_buffer[0];
                *cursor = opcodes_world_term + 2;
            } while (opcodes_world_index < 5);
            opcodes_world_index_next = opcodes_world_index_next + 1 & 0xff;
            shifted_value = opcodes_world_index_next << 2;
        } while (opcodes_world_index_next < 10);
    }
    return shifted_value;
}

/**
 * 按脚本参数增减角色字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_script_opcodes_world_state_next。
 */
uint32_t script_op_adjust_actor_values(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    bool condition_met;
    uint16_t operand_offset;
    uint32_t opcodes_world_index;
    int opcodes_world_term;
    int opcodes_world_term_next;
    uint32_t masked_value;

    operand_offset = g_script_opcodes_world_state;
    opcodes_world_term_next = *cursor;
    condition_met = g_script_opcodes_world_state < g_script_opcodes_world_state_next;
    *cursor = opcodes_world_term_next + 1;
    if (condition_met) {
        opcodes_world_index = opcodes_world_term_next + 0x51;
        *cursor = opcodes_world_index;
    } else {
        g_script_opcodes_world_state_next = operand_offset;
        masked_value = 0;
        do {
            opcodes_world_index = 0;
            do {
                bytes_copy_forward((uint8_t *)locals.record_buffer,
                                   (uint8_t *)(script_data + *cursor), 2);
                opcodes_world_term = *cursor;
                opcodes_world_term_next = masked_value * 4 + opcodes_world_index;
                opcodes_world_index = opcodes_world_index + 1 & 0xff;
                (&g_core_lifecycle_state_8)[opcodes_world_term_next] = locals.record_buffer[0];
                *cursor = opcodes_world_term + 2;
            } while (opcodes_world_index < 4);
            opcodes_world_index = masked_value + 1;
            masked_value = opcodes_world_index & 0xff;
        } while (masked_value < 10);
    }
    return opcodes_world_index;
}

/**
 * 按脚本参数复制或比较角色字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_script_opcodes_world_state_next。
 */
uint32_t script_op_copy_actor_values(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    bool condition_met;
    uint16_t operand_offset;
    uint32_t shifted_value;
    int opcodes_world_term;
    uint32_t operand_value;
    uint32_t masked_value;
    uint32_t opcodes_world_index;

    operand_offset = g_script_opcodes_world_state;
    opcodes_world_term = *cursor;
    condition_met = g_script_opcodes_world_state < g_script_opcodes_world_state_next;
    *cursor = opcodes_world_term + 1;
    if (condition_met) {
        shifted_value = opcodes_world_term + 0x4f;
        *cursor = shifted_value;
    } else {
        g_script_opcodes_world_state_next = operand_offset;
        opcodes_world_index = 0;
        shifted_value = 0;
        do {
            operand_value = 0;
            do {
                bytes_copy_forward((uint8_t *)locals.record_buffer,
                                   (uint8_t *)(script_data + *cursor), 2);
                opcodes_world_term = *cursor;
                masked_value = operand_value + 1 & 0xff;
                (&g_core_lifecycle_state_saved)[operand_value + shifted_value * 4 +
                                                opcodes_world_index * 5] = locals.record_buffer[0];
                *cursor = opcodes_world_term + 2;
                operand_value = masked_value;
            } while (masked_value < 0xd);
            opcodes_world_index = opcodes_world_index + 1 & 0xff;
            shifted_value = opcodes_world_index << 1;
        } while (opcodes_world_index < 3);
    }
    return shifted_value;
}

/**
 * 进入物品存储界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_storage(uint32_t reserved, int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = storage_dialog_run(-0x7c3399e0);
    return opcodes_world_result;
}

/**
 * 读取文本后打开通用文本面板。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_show_text_panel(int script_data, int *cursor)
{
    int text_length;
    uint32_t opcodes_world_result;
    char *text;

    text = (char *)(script_data + *cursor + 1);
    *cursor = *cursor + 1;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    opcodes_world_result = dialog_text_panel_run((uint32_t)text);
    return opcodes_world_result;
}

/**
 * 读取容器和物品参数并执行移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_take_container_item(uint8_t *script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t item_id[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), item_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    uint8_t container_kind;
    uint8_t opcodes_world_flag;
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    uint32_t masked_value;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.item_id, script_data + opcodes_world_term + 1, 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    container_kind = script_data[opcodes_world_term + 2];
    *cursor = opcodes_world_term + 3;
    opcodes_world_flag = script_data[opcodes_world_term + 3];
    *cursor = opcodes_world_term + 4;
    bytes_copy_forward((uint8_t *)&locals.saved_value, script_data + opcodes_world_term + 4, 4);
    *cursor = *cursor + 4;
    opcodes_world_term_next = inventory_find_item(0x83cc6620, locals.item_id[0], '\x01');
    masked_value = (uint32_t)((opcodes_world_term_next + 2 & 0xffff) < 2);
    if ((masked_value == 0) &&
        (masked_value =
             (uint32_t)(*(uint16_t *)(&g_actors_inventory + opcodes_world_term_next * 4) <
                        (uint16_t)container_kind),
         masked_value == 0)) {
        if (opcodes_world_flag == '\x01') {
            inventory_remove_item_by_id(-0x7c3399e0, locals.item_id[0], 1,
                                        (uint16_t)container_kind);
            *cursor = 1;
        } else {
            *cursor = 1;
        }
        masked_value = (uint32_t)*script_data * 4 + 1 + locals.saved_value;
        *cursor = masked_value;
    }
    return masked_value;
}

/**
 * 解析脚本文本并生成剧情显示数据。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_format_text_state(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[224];
        struct __attribute__((packed)) {
            uint16_t substitutions[96];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 0, "local record offset");
    int text_length;
    uint32_t shifted_value;
    uint32_t operand_value;
    uint32_t operand_value_next;
    uint32_t opcodes_world_index;
    char *text;

    text = (char *)(script_data + *cursor + 1);
    *cursor = *cursor + 1;
    text_length = string_length(text);
    *cursor = *cursor + text_length + 1;
    bytes_fill((uint8_t *)locals.substitutions, '\0', 0xc0);
    text_replace_tokens(text, (int)locals.substitutions);
    bytes_fill((uint8_t *)&g_skills_learning_state, '\0', 0x78);
    opcodes_world_index = 0;
    shifted_value = 0;
    do {
        operand_value_next = opcodes_world_index >> 2;
        operand_value = opcodes_world_index & 3;
        opcodes_world_index = opcodes_world_index + 1 & 0xff;
        if (*(uint16_t *)((int)locals.substitutions + shifted_value) < 0x3a99) {
            (&g_skills_learning_state)[operand_value_next * 5 + operand_value] =
                *(uint16_t *)((int)locals.substitutions + shifted_value);
        }
        shifted_value = opcodes_world_index << 2;
    } while (opcodes_world_index < 0x30);
    return shifted_value;
}

/**
 * 读取图片编号与显示参数并准备资源。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_core_lifecycle_state_2, g_persistence_savegame_state_10,
 * g_persistence_savegame_state_11, g_core_session_state_limit。
 */
uint32_t script_op_load_image(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint16_t resource_id[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[4];
            int byte_count;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 4, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_term_next;
    uint32_t masked_value;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.resource_id,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    *cursor = *cursor + 2;
    g_persistence_savegame_state_14 = locals.resource_id[0];
    if (locals.resource_id[0] != 0) {
        g_core_lifecycle_state_2 =
            resource_load((uint32_t)locals.resource_id[0], &locals.byte_count);
        if (g_core_lifecycle_state_2 != 0) {
            g_persistence_savegame_state_11 = 1;
            g_persistence_savegame_state_10 = locals.byte_count;
            g_core_session_state_limit = 0;
        }
    }
    bytes_copy_forward((uint8_t *)locals.resource_id, (uint8_t *)(script_data + *cursor), 2);
    *cursor = *cursor + 2;
    g_persistence_savegame_state_15 = locals.resource_id[0];
    if (locals.resource_id[0] == 0) {
        masked_value = 0;
    } else {
        g_core_lifecycle_state_7 =
            resource_load((uint32_t)locals.resource_id[0], &locals.byte_count);
        masked_value = 0;
        if (g_core_lifecycle_state_7 != 0) {
            g_persistence_savegame_state_19 = 1;
            g_persistence_savegame_state_18 = locals.byte_count;
            g_persistence_savegame_state_20 = 0;
        }
    }
    do {
        bytes_copy_forward((uint8_t *)locals.resource_id, (uint8_t *)(script_data + *cursor), 2);
        opcodes_world_term = masked_value * 0x24;
        *cursor = *cursor + 2;
        (&g_persistence_savegame_state_16)[masked_value] = locals.resource_id[0];
        if (locals.resource_id[0] == 0) {
            (&g_core_session_state_part)[opcodes_world_term] = 0xff;
            (&g_persistence_savegame_state_13)[opcodes_world_term] = 0;
            (&g_core_lifecycle_state_3)[masked_value * 9] = 0;
            (&g_persistence_savegame_state_12)[masked_value * 9] = 0;
        } else {
            opcodes_world_term_next =
                resource_load((uint32_t)locals.resource_id[0], &locals.byte_count);
            (&g_persistence_savegame_state_12)[masked_value * 9] = locals.byte_count;
            (&g_core_session_state_part)[opcodes_world_term] = 1;
            (&g_persistence_savegame_state_13)[opcodes_world_term] = 0;
            (&g_core_lifecycle_state_3)[masked_value * 9] = opcodes_world_term_next;
        }
        opcodes_world_term_next = masked_value + 1;
        masked_value = opcodes_world_term_next & 0xff;
    } while (masked_value < 5);
    return opcodes_world_term_next;
}

/**
 * 读取新脚本数据并切换执行上下文。
 * @param running 脚本运行标志，停止命令会清零。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_call_nested_script(uint32_t *running, int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t sample_group;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id[2];
            uint16_t resource_id;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_next[4];
            uint16_t resource_id_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_resource_id_previous[6];
            uint16_t resource_id_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), sample_group) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id) == 2, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), resource_id_previous) == 6, "local record offset");
    int opcodes_world_term;
    uint32_t allocation;
    uint32_t opcodes_world_term_next;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)&locals.sample_group,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.resource_id,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.resource_id_next,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    bytes_copy_forward((uint8_t *)&locals.resource_id_previous,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    *cursor = *cursor + 2;
    *running = 0;
    if (((locals.resource_id == 0) && (locals.resource_id_next == 0)) &&
        (locals.resource_id_previous == 0)) {
        (&g_audio_playback_state_converted)[(uint32_t)locals.sample_group * 8] = 0xff;
        return (uint32_t)locals.sample_group * 8;
    }
    opcodes_world_term_next = (uint32_t)locals.sample_group;
    allocation = opcodes_world_term_next * 8;
    if ((&g_audio_playback_state_converted)[allocation] != '\0') {
        return allocation;
    }
    allocation = (*h1_gui->heap_allocate)(100);
    (&g_audio_playback_state_scaled)[opcodes_world_term_next * 2] = allocation;
    if ((uint8_t *)(&g_audio_playback_state_scaled)[(uint32_t)locals.sample_group * 2] ==
        (uint8_t *)0x0) {
        return allocation;
    }
    bytes_fill((uint8_t *)(&g_audio_playback_state_scaled)[(uint32_t)locals.sample_group * 2], '\0',
               100);
    if (locals.resource_id != 0) {
        opcodes_world_term_next = audio_read_sample_data(&g_audio_playback_state_scaled +
                                                             (uint32_t)locals.sample_group * 2,
                                                         0, locals.resource_id);
        allocation = (uint32_t)locals.sample_group;
        if (opcodes_world_term_next == 1) {
            (&g_audio_playback_state_converted)[allocation * 8] =
                (&g_audio_playback_state_converted)[allocation * 8] + '\x01';
            goto continue_opcodes_world;
        }
    }
    allocation = (uint32_t)locals.sample_group;
continue_opcodes_world:
    if (locals.resource_id_next != 0) {
        allocation = audio_read_sample_data(&g_audio_playback_state_scaled + allocation * 2, 1,
                                            locals.resource_id_next);
        if (allocation == 1) {
            allocation = (uint32_t)locals.sample_group;
            (&g_audio_playback_state_converted)[allocation * 8] =
                (&g_audio_playback_state_converted)[allocation * 8] + '\x01';
        } else {
            allocation = (uint32_t)locals.sample_group;
        }
    }
    if (locals.resource_id_previous != 0) {
        allocation = audio_read_sample_data(&g_audio_playback_state_scaled + allocation * 2, 2,
                                            locals.resource_id_previous);
        if (allocation == 1) {
            allocation = (uint32_t)locals.sample_group;
            (&g_audio_playback_state_converted)[allocation * 8] =
                (&g_audio_playback_state_converted)[allocation * 8] + '\x01';
        } else {
            allocation = (uint32_t)locals.sample_group;
        }
    }
    allocation = allocation * 8;
    opcodes_world_term_next = allocation;
    if ((&g_audio_playback_state_converted)[allocation] == '\0') {
        opcodes_world_term_next = 0xfffffffe;
        (&g_audio_playback_state_converted)[allocation] = 0xfe;
    }
    return opcodes_world_term_next;
}

/**
 * 读取文本与替换参数并生成字符串。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_persistence_savegame_state_next, g_persistence_savegame_state_previous,
 * g_persistence_savegame_state_converted, g_persistence_savegame_state_5。
 */
uint32_t script_op_expand_text(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[2];
            uint16_t record_buffer[3];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 2, "local record offset");
    char opcodes_world_term;
    int text_length;
    uint32_t opcodes_world_result;
    int opcodes_world_term_next;
    char *text;

    text_length = *cursor;
    *cursor = text_length + 1;
    bytes_copy_forward((uint8_t *)&locals.saved_value, (uint8_t *)(script_data + text_length + 1),
                       2);
    text_length = *cursor;
    *cursor = text_length + 2;
    bytes_copy_forward((uint8_t *)locals.record_buffer, (uint8_t *)(script_data + text_length + 2),
                       2);
    text = (char *)(script_data + *cursor + 2);
    *cursor = *cursor + 2;
    text_length = string_length(text);
    opcodes_world_term_next = *cursor;
    opcodes_world_result = opcodes_world_term_next + text_length + 1;
    *cursor = opcodes_world_result;
    opcodes_world_term = *(char *)(script_data + opcodes_world_result);
    *cursor = opcodes_world_term_next + text_length + 2;
    if (opcodes_world_term != '\0') {
        bytes_fill(&g_persistence_savegame_state_9, '\0', 0x2a);
        string_copy(&g_persistence_savegame_state_9, text);
        g_persistence_savegame_state_next = locals.record_buffer[0];
        g_persistence_savegame_state_converted = locals.saved_value;
        text_length = string_length(&g_persistence_savegame_state_9);
        g_persistence_savegame_state_5 = (short)text_length * 6 + 0x10;
        opcodes_world_result = 1;
        g_persistence_savegame_state_previous = 1;
    }
    return opcodes_world_result;
}

/**
 * 解析剧情进度参数并更新对应记录。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_update_progress(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[128];
        struct __attribute__((packed)) {
            uint8_t value[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_substitutions[8];
            uint16_t substitutions[40];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 8, "local record offset");
    uint8_t opcodes_world_index;
    int remainder;
    uint32_t remainder_next;
    char *text;
    uint32_t masked_value;
    uint32_t masked_value_next;

    remainder = *cursor;
    *cursor = remainder + 1;
    bytes_copy_forward(locals.value, (uint8_t *)(script_data + remainder + 1), 2);
    text = (char *)(script_data + *cursor + 2);
    *cursor = *cursor + 2;
    remainder = string_length(text);
    *cursor = *cursor + remainder + 1;
    bytes_fill((uint8_t *)locals.substitutions, '\0', 0x50);
    text_replace_tokens(text, (int)locals.substitutions);
    if (0x14 < locals.value[0]) {
        locals.value[0] = 0x14;
    }
    remainder_next = (uint32_t)(locals.value[0] < 3);
    masked_value_next = 1;
    if (remainder_next == 0) {
        if (locals.value[0] == 0) {
            return 0;
        }
        remainder_next = runtime_random();
        remainder = integer_absolute((int)remainder_next % 3);
        remainder_next = remainder + 1;
        masked_value_next = remainder_next & 0xff;
    }
    masked_value = 0;
    if (masked_value_next != 0) {
        opcodes_world_index = 0;
    continue_opcodes_world:
        do {
            remainder_next = runtime_random();
            if (locals.value[0] == 0) {
                trap(7);
            }
            remainder_next = integer_absolute((int)remainder_next % (int)(uint32_t)locals.value[0]);
            remainder_next = remainder_next & 0xff;
            opcodes_world_index = opcodes_world_index + 1;
            if (*(int *)(locals.substitutions + remainder_next * 2) == 0) {
                if (opcodes_world_index < 200)
                    goto continue_opcodes_world;
            } else {
                loot_queue_add_item(locals.substitutions[remainder_next * 2]);
                (locals.substitutions + remainder_next * 2)[0] = 0;
                (locals.substitutions + remainder_next * 2)[1] = 0;
            }
            remainder_next = masked_value + 1;
            masked_value = remainder_next & 0xff;
            opcodes_world_index = 0;
        } while (masked_value < masked_value_next);
    }
    return remainder_next;
}

/**
 * 读取带随机条件的剧情参数并计算下一步状态。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_actors_money。
 */
uint32_t script_op_randomized_branch(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint8_t padding_before_record_buffer[24];
            uint16_t record_buffer[4];
        };
        struct __attribute__((packed)) {
            int substitutions[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[16];
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), substitutions) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 16, "local record offset");
    int remainder;
    int text_length;
    uint32_t remainder_next;
    uint8_t opcodes_world_index;
    uint32_t masked_value;
    uint32_t opcodes_world_term;

    remainder = *cursor;
    *cursor = remainder + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer, (uint8_t *)(script_data + remainder + 1),
                       2);
    *cursor = *cursor + 2;
    if (g_actors_record_field_36 == '\0') {
        opcodes_world_term = (uint32_t)(locals.record_buffer[0] >> 1);
        remainder_next = runtime_random();
        if (opcodes_world_term == 0) {
            trap(7);
        }
        remainder = integer_absolute((int)remainder_next % (int)opcodes_world_term);
        masked_value = remainder + opcodes_world_term & 0xffff;
        remainder = g_actors_money + masked_value;
        g_actors_money = 999999999;
        if (remainder < 1000000000) {
            g_actors_money = remainder;
        }
    }
    remainder = *cursor;
    text_length = string_length((char *)(script_data + remainder));
    *cursor = *cursor + text_length + 1;
    if (g_actors_record_field_36 == '\x01') {
        bytes_fill((uint8_t *)locals.substitutions, '\0', 0x14);
        text_replace_tokens((char *)(script_data + remainder), (int)locals.substitutions);
        if ((((locals.substitutions[0] == 0) && (locals.substitutions[1] == 0)) &&
             (locals.substitutions[2] == 0)) &&
            ((locals.substitutions[3] == 0 && (locals.saved_value == 0)))) {
            remainder = masked_value << 2;
        } else {
            do {
                remainder_next = runtime_random();
                remainder_next = integer_absolute((int)remainder_next % 5);
                masked_value = remainder_next & 0xffff;
                remainder = masked_value * 4;
            } while (locals.substitutions[masked_value] == 0);
        }
        loot_queue_add_item(*(uint16_t *)((int)locals.substitutions + remainder));
        remainder = *cursor;
    } else {
        remainder = *cursor;
    }
    text_length = string_length((char *)(script_data + remainder));
    *cursor = *cursor + text_length + 1;
    if (g_actors_record_field_36 == '\x02') {
        bytes_fill((uint8_t *)locals.substitutions, '\0', 0x14);
        text_replace_tokens((char *)(script_data + remainder), (int)locals.substitutions);
        if (((locals.substitutions[0] == 0) && (locals.substitutions[1] == 0)) &&
            ((locals.substitutions[2] == 0 &&
              ((locals.substitutions[3] == 0 && (locals.saved_value == 0)))))) {
            remainder = masked_value << 2;
        } else {
            do {
                remainder_next = runtime_random();
                remainder_next = integer_absolute((int)remainder_next % 5);
                remainder = (remainder_next & 0xffff) * 4;
            } while (locals.substitutions[remainder_next & 0xffff] == 0);
        }
        loot_queue_add_item(*(uint16_t *)((int)locals.substitutions + remainder));
        remainder = *cursor;
    } else {
        remainder = *cursor;
    }
    text_length = string_length((char *)(script_data + remainder));
    *cursor = *cursor + text_length + 1;
    remainder_next = 3;
    if (g_actors_record_field_36 == '\x03') {
        bytes_fill((uint8_t *)locals.substitutions, '\0', 0x14);
        text_replace_tokens((char *)(script_data + remainder), (int)locals.substitutions);
        if ((((locals.substitutions[0] != 0) || (locals.substitutions[1] != 0)) ||
             (locals.substitutions[2] != 0)) ||
            ((locals.substitutions[3] != 0 || (remainder_next = 0, locals.saved_value != 0)))) {
            opcodes_world_index = 0;
            do {
                do {
                    remainder_next = runtime_random();
                    remainder_next = integer_absolute((int)remainder_next % 5);
                } while (locals.substitutions[remainder_next & 0xffff] == 0);
                loot_queue_add_item(
                    *(uint16_t *)(locals.substitutions + (remainder_next & 0xffff)));
                opcodes_world_index = opcodes_world_index + 1;
            } while (opcodes_world_index < 3);
            remainder_next = 0;
        }
    }
    return remainder_next;
}

/**
 * 显示离开游戏的确认界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_confirm_exit(uint32_t reserved, int *cursor)
{
    uint32_t opcodes_world_result;

    *cursor = *cursor + 1;
    opcodes_world_result = exit_confirmation_run();
    return opcodes_world_result;
}

/**
 * 刷新角色派生属性及装备特殊加成。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 * 修改状态：g_actors_physique, g_actors_agility, g_actors_record_field_20, g_actors_spirit_points。
 */
uint32_t script_op_refresh_equipment_stats(int script_data, int *cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t record_buffer[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), record_buffer) == 0, "local record offset");
    int opcodes_world_term;
    uint32_t opcodes_world_result;

    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 1;
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 1), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    g_actors_physique = locals.record_buffer[0];
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    g_actors_agility = locals.record_buffer[0];
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    g_actors_record_field_20 = locals.record_buffer[0];
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    g_actors_spirit_points = locals.record_buffer[0];
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    g_actors_skill_points = locals.record_buffer[0];
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    opcodes_world_term = *cursor;
    *cursor = opcodes_world_term + 2;
    g_actors_level = locals.record_buffer[0];
    bytes_copy_forward((uint8_t *)locals.record_buffer,
                       (uint8_t *)(script_data + opcodes_world_term + 2), 2);
    *cursor = *cursor + 2;
    g_actors_progression_level = locals.record_buffer[0];
    actor_rebuild_derived_stats(-0x7c3399e0);
    opcodes_world_result = actor_apply_equipment_special_bonuses(-0x7c3399e0, '\0', '\x01');
    return opcodes_world_result;
}
