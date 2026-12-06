#include "platform/display.h"
#include "platform/runtime.h"
#include "platform/weather.h"
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** 就地去除配置项首尾空白。 */
static char *trim_setting(char *text)
{
    while (isspace((unsigned char)*text))
        ++text;
    size_t length = strlen(text);
    while (length && isspace((unsigned char)text[length - 1]))
        text[--length] = 0;
    return text;
}

/** 解析有限范围的十进制设置，拒绝溢出和尾随字符。 */
static int setting_integer(const char *text, int minimum, int maximum, int *result)
{
    char *end;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno || end == text || *end || value < minimum || value > maximum)
        return 0;
    *result = (int)value;
    return 1;
}

/** 读取明确分组的窗口、画布、滤镜和纹理缓存配置。 */
int display_settings_load(DisplaySettings *settings, const char *path, int required)
{
    *settings = (DisplaySettings){960, 544, 960, 544, 0, 64u * 1024u * 1024u, "data/textures", 100, 60, WEATHER_AUTO, 70, DISPLAY_DEFAULT_GPU_CACHE_BYTES};
    FILE *file = fopen(path, "r");
    if (!file) {
        if (!required && errno == ENOENT)
            return 1;
        fprintf(stderr, "Cannot open display config: %s\n", path);
        return 0;
    }
    char line[512], section[32] = "";
    unsigned line_number = 0;
    while (fgets(line, sizeof(line), file)) {
        ++line_number;
        char *start = line;
        if (line_number == 1 && !strncmp(start, "\xef\xbb\xbf", 3))
            start += 3;
        char *key = trim_setting(start);
        if (!*key || *key == '#' || *key == ';')
            continue;
        if (*key == '[') {
            char *end = strchr(key, ']');
            if (!end || end[1] || (size_t)(end - key - 1) >= sizeof(section))
                goto invalid;
            *end = 0;
            strcpy(section, key + 1);
            continue;
        }
        char *value = strchr(key, '=');
        if (!value)
            goto invalid;
        *value++ = 0;
        key = trim_setting(key);
        value = trim_setting(value);
        int *dimension = NULL;
        if (!strcmp(section, "display")) {
            if (!strcmp(key, "window_width"))
                dimension = &settings->window_width;
            else if (!strcmp(key, "window_height"))
                dimension = &settings->window_height;
            else if (!strcmp(key, "render_width"))
                dimension = &settings->render_width;
            else if (!strcmp(key, "render_height"))
                dimension = &settings->render_height;
            else if (!strcmp(key, "render_fps")) {
                if (!setting_integer(value, 30, 60, &settings->render_fps))
                    goto invalid;
            } else if (!strcmp(key, "filter")) {
                if (strcmp(value, "nearest") && strcmp(value, "linear"))
                    goto invalid;
                settings->linear_filter = !strcmp(value, "linear");
            } else
                goto invalid;
            if (dimension && !setting_integer(value, 1, 16384, dimension))
                goto invalid;
        } else if (!strcmp(section, "assets") && !strcmp(key, "texture_directory")) {
            if (!*value || strlen(value) >= sizeof(settings->texture_directory))
                goto invalid;
            strcpy(settings->texture_directory, value);
        } else if (!strcmp(section, "assets") && !strcmp(key, "gpu_cache_mb")) {
            int cache_mb;
            if (!setting_integer(value, 1, 1024, &cache_mb)) goto invalid;
            settings->gpu_cache_bytes = (size_t)cache_mb * 1024u * 1024u;
        } else if (!strcmp(section, "assets") && !strcmp(key, "cache_mb")) {
            int cache_mb;
            if (!setting_integer(value, 1, 512, &cache_mb))
                goto invalid;
            settings->texture_cache_bytes = (size_t)cache_mb * 1024u * 1024u;
        } else if (!strcmp(section, "gameplay") && !strcmp(key, "map_view_percent")) {
            if (!setting_integer(value, 100, 300, &settings->map_view_percent))
                goto invalid;
        } else if (!strcmp(section, "weather") && !strcmp(key, "mode")) {
            if (!strcmp(value,"auto")) settings->weather_mode=WEATHER_AUTO;
            else if (!strcmp(value,"off")) settings->weather_mode=WEATHER_CLEAR;
            else if (!strcmp(value,"rain")) settings->weather_mode=WEATHER_RAIN;
            else if (!strcmp(value,"snow")) settings->weather_mode=WEATHER_SNOW;
            else if (!strcmp(value,"heat")) settings->weather_mode=WEATHER_HEAT;
            else if (!strcmp(value,"volcanic")) settings->weather_mode=WEATHER_VOLCANIC;
            else if (!strcmp(value,"sand")) settings->weather_mode=WEATHER_SAND;
            else if (!strcmp(value,"leaves")) settings->weather_mode=WEATHER_LEAVES;
            else if (!strcmp(value,"mist")) settings->weather_mode=WEATHER_MIST;
            else goto invalid;
        } else if (!strcmp(section, "weather") && !strcmp(key, "intensity")) {
            if (!setting_integer(value,0,100,&settings->weather_intensity)) goto invalid;
        } else
            goto invalid;
    }
    if (ferror(file))
        goto invalid;
    fclose(file);
    if ((uint64_t)settings->render_width * settings->render_height > 16777216u) {
        fprintf(stderr, "Render resolution exceeds 16 million pixels\n");
        return 0;
    }
    return 1;
invalid:
    fprintf(stderr, "Invalid display config %s:%u\n", path, line_number);
    fclose(file);
    return 0;
}

/** 返回实际画布宽度，兼容没有配置的独立图形探针。 */
int display_width(const SdlGameRuntime *runtime)
{
    return runtime->display.render_width ? runtime->display.render_width : H1_PC_WIDTH;
}

/** 返回实际画布高度，兼容没有配置的独立图形探针。 */
int display_height(const SdlGameRuntime *runtime)
{
    return runtime->display.render_height ? runtime->display.render_height : H1_PC_HEIGHT;
}

/** 按实际分辨率计算完整 RGB888 画布占用。 */
size_t display_canvas_bytes(const SdlGameRuntime *runtime)
{
    return (size_t)display_width(runtime) * display_height(runtime) * sizeof(uint32_t);
}

/** 使用向下取整的整数映射，保证相邻逻辑矩形的物理边界相接。 */
static int scale_boundary(int value, int physical_size, int logical_size)
{
    int64_t scaled = (int64_t)value * physical_size;
    return (int)(scaled >= 0 ? scaled / logical_size
                             : -((-scaled + logical_size - 1) / logical_size));
}

/** 把横向逻辑边界映射到实际画布。 */
int display_x(const SdlGameRuntime *runtime, int logical_x)
{
    return scale_boundary(logical_x - display_left(runtime), display_width(runtime), display_logical_width(runtime));
}

/** 把纵向逻辑边界映射到实际画布。 */
int display_y(const SdlGameRuntime *runtime, int logical_y)
{
    return scale_boundary(logical_y - display_top(runtime), display_height(runtime), display_logical_height(runtime));
}

/** 未配置或非地图绘制时使用原始逻辑宽度。 */
int display_logical_width(const SdlGameRuntime *runtime)
{
    int percent = runtime->world_projection ? runtime->display.map_view_percent : 100;
    return H1_PC_WIDTH * (percent >= 100 && percent <= 300 ? percent : 100) / 100;
}

/** 地图与人物使用同一纵向缩放，避免拉伸。 */
int display_logical_height(const SdlGameRuntime *runtime)
{
    int percent = runtime->world_projection ? runtime->display.map_view_percent : 100;
    return H1_PC_HEIGHT * (percent >= 100 && percent <= 300 ? percent : 100) / 100;
}

/** 以原视口中心向两侧扩展，游戏相机和存档坐标不变。 */
int display_left(const SdlGameRuntime *runtime) { return (H1_PC_WIDTH - display_logical_width(runtime)) / 2; }
/** 以原视口中心向上下扩展。 */
int display_top(const SdlGameRuntime *runtime) { return (H1_PC_HEIGHT - display_logical_height(runtime)) / 2; }

/** 输入映射显式跨过实际画布与游戏坐标边界，窗口大小可随时改变。 */
int display_input_coordinates(const SdlGameRuntime *runtime, float canvas_x, float canvas_y,
                              int *game_x, int *game_y)
{
    if (!(canvas_x >= 0 && canvas_x < display_width(runtime) && canvas_y >= 0 &&
          canvas_y < display_height(runtime)))
        return 0;
    *game_x = (int)(canvas_x * H1_PC_WIDTH / display_width(runtime));
    *game_y = (int)(canvas_y * H1_PC_HEIGHT / display_height(runtime));
    return 1;
}

/** 仅在旧游戏主动读取像素时降采样；实际呈现始终使用完整画布。 */
uint32_t *display_legacy_pixels(SdlGameRuntime *runtime)
{
    if (!runtime->legacy_pixels)
        runtime->legacy_pixels = malloc(H1_PC_WIDTH * H1_PC_HEIGHT * 4);
    if (!runtime->legacy_pixels) {
        runtime_fail(runtime, 0, "legacy pixel snapshot allocation");
        return NULL;
    }
    int stride = display_width(runtime);
    for (int y = 0; y < H1_PC_HEIGHT; ++y)
        for (int x = 0; x < H1_PC_WIDTH; ++x)
            runtime->legacy_pixels[y * H1_PC_WIDTH + x] =
                runtime->active_pixels[display_y(runtime, y) * stride + display_x(runtime, x)];
    return runtime->legacy_pixels;
}
