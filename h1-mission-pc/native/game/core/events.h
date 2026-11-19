#ifndef MISSION_CORE_EVENTS_H
#define MISSION_CORE_EVENTS_H
#include "compat/scalar_types.h"

/**
 * 抓取当前画布并按原文件格式写出截图。
 */
uint32_t screenshot_capture(void);

/**
 * 停止声音并释放当前游戏会话中的临时资源。
 */
uint32_t game_abort_to_title(void);

/**
 * 清空原游戏事件记录。
 */
uint32_t event_clear(void);

/**
 * 处理通用事件中的截图等快捷操作。
 */
uint32_t event_handle_common_shortcuts(int *event);

/**
 * 根据槽位编号构造存档文件路径。
 */
uint32_t save_slot_format_path(uint32_t slot_index, uint32_t path_buffer);

/**
 * 按小端顺序读取未对齐的四字节整数。
 */
int script_read_u32_unaligned(uint8_t *source);

#endif
