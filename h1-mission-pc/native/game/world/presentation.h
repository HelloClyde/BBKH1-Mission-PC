#ifndef MISSION_WORLD_PRESENTATION_H
#define MISSION_WORLD_PRESENTATION_H
#include <stdint.h>
/** 地图会话开始时丢弃上个地图/菜单的插值历史。 */
void world_presentation_reset(void);
/** 逻辑更新前后记录位置；游戏逻辑仍然只按原来的计时事件运行。 */
void world_presentation_tick_begin(void);
void world_presentation_tick_end(uint64_t time_ms);
/** 显示帧临时应用插值位置，结束后恢复真实坐标；不写存档或推进战斗。 */
void world_presentation_prepare(uint64_t time_ms);
void world_presentation_restore(void);
/** 按已经显示的位置选怪，避免鼠标点击范围落在下一逻辑帧的位置上。 */
void world_presentation_enemy_position(unsigned slot, int *x, int *y);
#endif
