#ifndef MISSION_PERSISTENCE_SAVEGAME_H
#define MISSION_PERSISTENCE_SAVEGAME_H
#include "compat/scalar_types.h"

/**
 * 打开指定存档并恢复角色、场景及脚本状态。
 */
uint32_t savegame_load(uint32_t save_path);

/**
 * 按原存档格式还原字节流。
 */
uint32_t savegame_decode_bytes(int buffer, uint32_t length);

/**
 * 检查磁盘空间并将当前游戏保存到选定存档槽。
 */
uint32_t savegame_save_current_slot(uint8_t slot_index);

#endif
