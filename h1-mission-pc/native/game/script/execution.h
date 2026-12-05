#ifndef MISSION_SCRIPT_EXECUTION_H
#define MISSION_SCRIPT_EXECUTION_H
#include "compat/scalar_types.h"

/**
 * 调整角色金钱并限制上界。
 */
uint32_t actor_adjust_money(int amount);

/**
 * 按角色编号设置动作状态并标记场景需要刷新。
 */
uint32_t actor_set_world_action(short actor_id, uint8_t action);

/**
 * 保留原脚本接口中的空钩子；调用方不依赖返回值。
 */
uint32_t script_reserved_hook(void);

/**
 * 校验 SCRIPT 资源头，定位入口并执行游戏脚本。
 * @param resource_id 资源索引中的编号。
 */
uint32_t script_run_resource(uint16_t resource_id, uint8_t entry_kind, uint32_t entry_index);

/**
 * 按游戏脚本操作码执行剧情命令，直到停止或出现错误。
 * @param running 脚本运行标志，停止命令会清零。
 * @param script_data 游戏剧情脚本的数据地址。
 * @param cursor 脚本数据内的当前字节偏移，按命令参数推进。
 */
uint32_t script_execute(int *running, int script_data, int *cursor);

/**
 * 为剧情标志位集合分配空间。
 */
uint32_t script_flags_allocate(void);

/**
 * 释放剧情标志位集合。
 */
uint32_t script_flags_release(void);

/**
 * 读取场景脚本，校验头部并执行默认入口。
 * @param resource_id 资源索引中的编号。
 */
uint32_t script_start_scenario(uint16_t resource_id);

/**
 * 重新绑定存档对应的场景脚本，不立即执行。
 * @param resource_id 资源索引中的编号。
 */
uint32_t script_restore_scenario(uint16_t resource_id);

/**
 * 从场景脚本入口表定位并执行指定入口。
 */
uint32_t script_run_scenario_entry(uint32_t entry_index);

/** 检查场景入口是否有正文；偏移 0 是未定义入口，不能当作地图初始化执行。 */
int script_scenario_entry_is_defined(uint32_t entry_index);

#endif
