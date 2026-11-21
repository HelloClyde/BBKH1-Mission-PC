#ifndef MISSION_MAP_VIEW_SKIN_H
#define MISSION_MAP_VIEW_SKIN_H
#include <stdint.h>
/** 用独立 GPT 贴图绘制地图视野控件；缺少贴图时返回 0，保留可操作的文字回退。 */
int map_view_skin_draw(uint32_t canvas, int percent, int pressed);
#endif
