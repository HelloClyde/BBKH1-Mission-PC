#ifndef MISSION_MINIMAP_H
#define MISSION_MINIMAP_H
#include <stdint.h>
struct SdlGameRuntime;
enum { MINIMAP_PORTAL=1, MINIMAP_BOSS=2 };
/** 开始本帧标记快照；实际场景每帧更新，死亡与切图不会留下旧标记。 */
void minimap_begin_markers(struct SdlGameRuntime *runtime);
/** 添加世界坐标标记；Boss 的矩形边界来自真实游荡范围，无范围时仅画位置。 */
void minimap_add_marker(struct SdlGameRuntime *runtime, unsigned kind, int x, int y,
                        int left, int top, int right, int bottom);
/** 读取当前快照中的标记数，用于集成检查。 */
unsigned minimap_marker_count(const struct SdlGameRuntime *runtime, unsigned kind);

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
