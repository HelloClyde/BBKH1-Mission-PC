#ifndef MISSION_UI_QUESTS_H
#define MISSION_UI_QUESTS_H
#include "compat/scalar_types.h"

/**
 * 读取任务资源并写入当前角色的任务记录。
 */
uint32_t quest_add(short quest_id);

/**
 * 从当前角色的任务记录移除指定任务。
 */
uint32_t quest_remove(short quest_id);

/**
 * 显示任务列表与任务说明，处理选择和删除。
 */
uint32_t quest_dialog_run(void);

#endif
