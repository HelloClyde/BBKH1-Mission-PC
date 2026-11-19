#ifndef MISSION_SCRIPT_OPCODES_WORLD_H
#define MISSION_SCRIPT_OPCODES_WORLD_H
#include "compat/scalar_types.h"

/**
 * 读取名称、坐标、外观与行为参数后创建场景角色。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_spawn_npc(int script_data, int *cursor);

/**
 * 将脚本文本中的物品记录写入指定容器。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_define_item_container(int script_data, int *cursor);

/**
 * 更新脚本选中的图片资源编号。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_select_resource(int script_data, int *cursor);

/**
 * 读取角色和文本参数后显示场景对话。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_show_actor_dialog(int script_data, int *cursor);

/**
 * 读取金钱变化值并应用到当前角色。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_adjust_money(int script_data, int *cursor);

/**
 * 读取角色编号、动作与目标位置后执行移动。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_move_actor(int script_data, int *cursor);

/**
 * 读取角色编号与朝向并更新场景显示。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_turn_actor(int script_data, int *cursor);

/**
 * 读取等待参数并处理等待期间的宿主输入。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_wait(int script_data, int *cursor);

/**
 * 读取角色槽、外观和生成参数后创建玩家。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_create_player(int script_data, int *cursor);

/**
 * 读取玩家动作和目标坐标并执行移动。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_move_player(int script_data, int *cursor);

/**
 * 读取角色编号并设置其动作。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_actor_action(int script_data, int *cursor);

/**
 * 生成指定物品记录并加入玩家物品容器。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_give_generated_item(int script_data, int *cursor);

/**
 * 解析脚本文本并写入十项剧情数据表。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_define_small_table(int script_data, int *cursor);

/**
 * 解析脚本文本并写入五十项剧情数据表。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_define_large_table(int script_data, int *cursor);

/**
 * 读取敌人资源、位置和巡逻范围后生成敌人。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_spawn_enemy(int script_data, int *cursor);

/**
 * 解析敌人标识和路线文本并设置行走路径。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
/* WARNING: Type propagation algorithm not settling */ uint32_t
script_op_set_enemy_route(int script_data, int *cursor);

/**
 * 根据编号或资源匹配找到敌人并移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_remove_enemy(int script_data, int *cursor);

/**
 * 移除当前场景中的全部敌人。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_clear_enemies(int *cursor);

/**
 * 按角色标识显示或隐藏 NPC。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_npc_visibility(int script_data, int *cursor, char visibility);

/**
 * 清空当前场景的 NPC 状态。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_clear_npcs(int *cursor);

/**
 * 读取任务编号并添加到角色任务记录。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_add_quest(int script_data, int *cursor);

/**
 * 读取任务编号并从角色任务记录移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_remove_quest(int script_data, int *cursor);

/**
 * 读取角色槽和技能编号并执行学习。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_learn_skill(int script_data, int *cursor);

/**
 * 更新当前角色的经验阈值和经验差值字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_experience_target(int script_data, int *cursor);

/**
 * 对指定角色执行死亡经验扣除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_apply_death_penalty(int script_data, int *cursor);

/**
 * 解析声音资源与播放参数并提交音频描述。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_play_audio(int script_data, int *cursor);

/**
 * 读取商店参数后进入交易界面。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_shop(int script_data, int *cursor);

/**
 * 读取脚本参数并更新场景控制字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_scene_control(int script_data, int *cursor);

/**
 * 解析输入窗口的文本、选项和分支并等待用户输入。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_show_input_dialog(int script_data, int *cursor);

/**
 * 进入装备强化界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_upgrade_dialog(uint32_t reserved, int *cursor);

/**
 * 按另一种脚本入口打开装备强化界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_upgrade_variant(uint32_t reserved, int *cursor);

/**
 * 解析文本与数值并更新剧情对话状态。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_dialog_state(int script_data, int *cursor);

/**
 * 进入脚本定义的选择界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_dialog_choices(uint32_t reserved, int *cursor);

/**
 * 读取敌人参数并调整场景中的敌人状态。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_update_enemy_state(int script_data, int *cursor);

/**
 * 调用原脚本接口中的保留钩子。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_reserved_callback(uint32_t reserved, int *cursor);

/**
 * 读取物品编号与数量并从容器移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_remove_item(int script_data, int *cursor);

/**
 * 解析并写入脚本指定的角色字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_actor_values(int script_data, int *cursor);

/**
 * 按脚本参数增减角色字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_adjust_actor_values(int script_data, int *cursor);

/**
 * 按脚本参数复制或比较角色字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_copy_actor_values(int script_data, int *cursor);

/**
 * 进入物品存储界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_open_storage(uint32_t reserved, int *cursor);

/**
 * 读取文本后打开通用文本面板。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_show_text_panel(int script_data, int *cursor);

/**
 * 读取容器和物品参数并执行移除。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_take_container_item(uint8_t *script_data, int *cursor);

/**
 * 解析脚本文本并生成剧情显示数据。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_format_text_state(int script_data, int *cursor);

/**
 * 读取图片编号与显示参数并准备资源。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_load_image(int script_data, int *cursor);

/**
 * 读取新脚本数据并切换执行上下文。
 * @param running 脚本运行标志，停止命令会清零。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_call_nested_script(uint32_t *running, int script_data, int *cursor);

/**
 * 读取文本与替换参数并生成字符串。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_expand_text(int script_data, int *cursor);

/**
 * 解析剧情进度参数并更新对应记录。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_update_progress(int script_data, int *cursor);

/**
 * 读取带随机条件的剧情参数并计算下一步状态。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_randomized_branch(int script_data, int *cursor);

/**
 * 显示离开游戏的确认界面。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_confirm_exit(uint32_t reserved, int *cursor);

/**
 * 刷新角色派生属性及装备特殊加成。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_refresh_equipment_stats(int script_data, int *cursor);

#endif
