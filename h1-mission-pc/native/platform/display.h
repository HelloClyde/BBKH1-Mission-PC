#ifndef MISSION_DISPLAY_H
#define MISSION_DISPLAY_H
#include <stddef.h>
#include <stdint.h>

#ifdef __ANDROID__
#define DISPLAY_DEFAULT_GPU_CACHE_BYTES (256u * 1024u * 1024u)
#else
#define DISPLAY_DEFAULT_GPU_CACHE_BYTES (512u * 1024u * 1024u)
#endif

typedef struct DisplaySettings {
    int window_width, window_height;
    int render_width, render_height;
    int linear_filter;
    size_t texture_cache_bytes;
    char texture_directory[256];
    int map_view_percent;
    int render_fps;
    int weather_mode, weather_intensity;
    size_t gpu_cache_bytes;
} DisplaySettings;
struct SdlGameRuntime;

/** 加载 PC 显示配置；缺省文件使用默认值，显式指定的缺失文件报错。 */
int display_settings_load(DisplaySettings *settings, const char *path, int required);
/** 实际画布宽高；未初始化的宿主测试上下文沿用原逻辑尺寸。 */
int display_width(const struct SdlGameRuntime *runtime);
int display_height(const struct SdlGameRuntime *runtime);
/** 当前绘制阶段的逻辑范围；地图阶段扩大视野，界面阶段保持原尺寸。 */
int display_logical_width(const struct SdlGameRuntime *runtime);
int display_logical_height(const struct SdlGameRuntime *runtime);
int display_left(const struct SdlGameRuntime *runtime);
int display_top(const struct SdlGameRuntime *runtime);
/** 返回当前配置下单个画布的字节数。 */
size_t display_canvas_bytes(const struct SdlGameRuntime *runtime);
/** 将逻辑边界映射为物理像素边界，支持负坐标裁剪。 */
int display_x(const struct SdlGameRuntime *runtime, int logical_x);
int display_y(const struct SdlGameRuntime *runtime, int logical_y);
/** 将 SDL 视口返回的实际画布坐标逆映射到游戏坐标，拒绝窗口留边点击。 */
int display_input_coordinates(const struct SdlGameRuntime *runtime, float canvas_x, float canvas_y,
                              int *game_x, int *game_y);
/** 为原截图/像素读取接口生成连续的原逻辑尺寸视图。 */
uint32_t *display_legacy_pixels(struct SdlGameRuntime *runtime);
#endif
