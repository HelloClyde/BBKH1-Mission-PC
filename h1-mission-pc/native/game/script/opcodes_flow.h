#ifndef MISSION_SCRIPT_OPCODES_FLOW_H
#define MISSION_SCRIPT_OPCODES_FLOW_H
#include "compat/scalar_types.h"

/**
 * 读取场景脚本编号，结束旧场景并执行新场景入口。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_switch_scenario(int script_data, int *cursor);

/**
 * 读取地图编号和初始坐标后切换地图。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_enter_map(int script_data, int *cursor);

/**
 * 清除脚本运行标志并跨过停止命令。
 * @param running 脚本运行标志，停止命令会清零。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_stop(uint32_t *running, uint32_t reserved, int *cursor);

/**
 * 标志位置位时跳转到指定脚本偏移。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_branch_if_flag_set(uint8_t *script_data, int *cursor);

/**
 * 将指定剧情标志位置位。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_flag(int script_data, int *cursor);

/**
 * 清除指定剧情标志位。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_clear_flag(int script_data, int *cursor);

/**
 * 读取脚本相对入口区的目标偏移并跳转。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_jump(uint8_t *script_data, int *cursor);

/**
 * 显示确认窗口，按用户选择执行不同分支。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_confirm_branch(uint8_t *script_data, int *cursor);

/**
 * 启用脚本控制的场景标志。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_enable_scene_flag(int *cursor);

/**
 * 关闭脚本控制的场景标志。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_disable_scene_flag(int *cursor);

/**
 * 跨过原格式保留的单字节命令。
 * @param reserved 原接口保留的参数；当前函数不读取。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_reserved_noop(uint32_t reserved, int *cursor);

/**
 * 跨过未产生游戏状态变更的保留命令。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_reserved_advance(int *cursor);

/**
 * 读取并更新脚本模式字段。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_set_mode(int script_data, int *cursor);

/**
 * 消耗原格式保留的四字节参数。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_skip_dword(int script_data, int *cursor);

/**
 * 标志位未置位时跳转到指定脚本偏移。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_op_branch_if_flag_clear(uint8_t *script_data, int *cursor);

#endif
