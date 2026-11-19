#ifndef MISSION_WORLD_PLAYER_TARGET_H
#define MISSION_WORLD_PLAYER_TARGET_H
#include "compat/scalar_types.h"

/**
 * 将触屏位置解析为移动、角色或敌人目标。
 */
uint32_t player_select_pointer_target(void);

/**
 * 按当前目标类型推进移动或交互动作。
 */
uint32_t player_update_selected_target(void);

#endif
