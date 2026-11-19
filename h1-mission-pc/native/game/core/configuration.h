#ifndef MISSION_CORE_CONFIGURATION_H
#define MISSION_CORE_CONFIGURATION_H
#include "compat/scalar_types.h"

/**
 * 从游戏约定路径加载用户配置。
 */
uint32_t settings_load_default_path(void);

/**
 * 在十七项键位表中检查指定键码是否尚未分配。
 */
uint32_t settings_key_is_unassigned(int key_bindings, short key_code);

#endif
