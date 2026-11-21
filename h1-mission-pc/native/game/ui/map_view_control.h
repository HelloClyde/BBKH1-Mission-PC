#ifndef MISSION_MAP_VIEW_CONTROL_H
#define MISSION_MAP_VIEW_CONTROL_H
#include <stdint.h>
/** 处理显示设置中的视野加减按钮及方向键，修改尚未确认的值。 */
int map_view_control_event(const uint32_t *event, int *percent, int *pressed);
/** PageUp/Down 或手柄 LB/RB 在三个设置页之间切换。 */
int map_view_control_tab_event(const uint32_t *event, uint32_t *page);
/** 按显示页的统一布局绘制视野标签、数值及加减按钮。 */
void map_view_control_draw(uint32_t canvas, int percent, int pressed);
#endif
