#ifndef MISSION_MAP_VIEW_H
#define MISSION_MAP_VIEW_H
#include "platform/runtime.h"

/** 当前地图视野的逻辑边界，与菜单坐标独立。 */
int map_view_left(const SdlGameRuntime *runtime);
int map_view_top(const SdlGameRuntime *runtime);
int map_view_right(const SdlGameRuntime *runtime);
int map_view_bottom(const SdlGameRuntime *runtime);
/** 将正常界面坐标逆映射到地图坐标；HUD 命中检测应先按原坐标完成。 */
int map_view_input_x(const SdlGameRuntime *runtime, int screen_x);
int map_view_input_y(const SdlGameRuntime *runtime, int screen_y);
/** 原子保存单项设置，保留其他 INI 内容；失败时不应用新值。 */
int map_view_save(SdlGameRuntime *runtime, int percent);
#endif
