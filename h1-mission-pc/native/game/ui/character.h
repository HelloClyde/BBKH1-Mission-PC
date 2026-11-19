#ifndef MISSION_UI_CHARACTER_H
#define MISSION_UI_CHARACTER_H
#include "compat/scalar_types.h"

/**
 * 绘制角色属性、装备图标及状态提示。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t character_draw_status_panel(int actor_address);

/**
 * 从背包中查找恢复类物品，更新角色的快捷使用物品。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t actor_refresh_quick_items(int actor_address);

/**
 * 处理角色属性、加点及装备状态窗口。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t character_dialog_run(int actor_address);

#endif
