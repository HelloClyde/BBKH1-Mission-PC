#ifndef MISSION_CORE_LIFECYCLE_H
#define MISSION_CORE_LIFECYCLE_H
#include "compat/scalar_types.h"

/**
 * 查询文件系统容量，判断是否至少能保存一个存档。
 */
uint32_t game_has_save_space(void);

/**
 * 设置退出标志，让主流程返回宿主。
 */
uint32_t game_request_exit(void);

/**
 * 初始化平台接口后进入游戏主流程。
 */
uint32_t game_entry(void);

#endif
