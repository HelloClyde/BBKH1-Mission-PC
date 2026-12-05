#ifndef MISSION_MINIMAP_H
#define MISSION_MINIMAP_H
#include <stdint.h>
struct SdlGameRuntime;

/** 绑定当前地图和不含动态占位的地形指纹；地图或布局改变时重建有界导航底图。 */
void minimap_set_map(struct SdlGameRuntime *runtime, unsigned map_id, unsigned terrain_id,
                     unsigned columns, unsigned rows, const uint32_t *cells);
/** 离开当前地图时移除旧标记和底图，保留玩家选择的折叠状态。 */
void minimap_clear_map(struct SdlGameRuntime *runtime);
/** 在指定场景画布绘制贴合地图比例的紧凑面板、玩家朝向和实际视野框。 */
void minimap_draw(struct SdlGameRuntime *runtime, unsigned canvas, int player_x, int player_y,
                  unsigned direction, int camera_x, int camera_y);
/** 只在世界会话调用：Tab 折叠，地图区域的鼠标事件不会穿透为移动命令。 */
int minimap_handle_event(struct SdlGameRuntime *runtime, const uint32_t event[3]);
/** 将世界坐标投影至当前小地图的实际画布像素，边界位置安全夹紧。 */
int minimap_project(const struct SdlGameRuntime *runtime, int world_x, int world_y, int *x, int *y);
/** 释放缩略底图、边框和按分辨率缓存的面板。 */
void minimap_shutdown(struct SdlGameRuntime *runtime);
#endif
