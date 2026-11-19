#ifndef MISSION_UI_CHARACTER_CREATION_H
#define MISSION_UI_CHARACTER_CREATION_H
#include "compat/scalar_types.h"

/**
 * 选择新角色外观并输入姓名，校验角色名称和存档冲突。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t character_creation_run(int actor_address);

#endif
