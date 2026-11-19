#ifndef MISSION_UI_SYSTEM_MENU_H
#define MISSION_UI_SYSTEM_MENU_H
#include "compat/scalar_types.h"

/**
 * 绘制系统菜单并处理选项选择。
 */
uint32_t system_menu_run(void);

/**
 * 显示是否离开游戏的确认窗口。
 */
uint32_t exit_confirmation_run(void);

#endif
