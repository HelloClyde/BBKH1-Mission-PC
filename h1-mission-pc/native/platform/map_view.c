#include "platform/map_view.h"
#include <string.h>
#include <ctype.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#endif

/** 为未初始化测试上下文保留 100% 默认值。 */
static int view_percent(const SdlGameRuntime *runtime)
{
    int value = runtime->display.map_view_percent;
    return value >= 100 && value <= 300 ? value : 100;
}
/** 地图左边界，保持原视口中心不动。 */
int map_view_left(const SdlGameRuntime *r) { return (480 - 480 * view_percent(r) / 100) / 2; }
/** 地图上边界，保持原视口中心不动。 */
int map_view_top(const SdlGameRuntime *r) { return (272 - 272 * view_percent(r) / 100) / 2; }
/** 地图右边界。 */
int map_view_right(const SdlGameRuntime *r) { return map_view_left(r) + 480 * view_percent(r) / 100; }
/** 地图下边界。 */
int map_view_bottom(const SdlGameRuntime *r) { return map_view_top(r) + 272 * view_percent(r) / 100; }
/** 反向投影横向输入，避免扩大视野后点选错位。 */
int map_view_input_x(const SdlGameRuntime *r, int x) { return map_view_left(r) + x * (map_view_right(r) - map_view_left(r)) / 480; }
/** 反向投影纵向输入，避免扩大视野后点选错位。 */
int map_view_input_y(const SdlGameRuntime *r, int y) { return map_view_top(r) + y * (map_view_bottom(r) - map_view_top(r)) / 272; }

/** 保留原 INI 的其他分组、键和值，只替换或补充地图视野。 */
int map_view_save(SdlGameRuntime *runtime, int percent)
{
    if (percent < 100 || percent > 300)
        return 0;
    if (percent == view_percent(runtime))
        return 1;
    const char *path = runtime->display_config_path[0] ? runtime->display_config_path : "mission-pc.ini";
    char temporary[544];
    if (snprintf(temporary, sizeof(temporary), "%s.map-view.tmp", path) >= sizeof(temporary))
        return 0;
    FILE *input = fopen(path, "rb");
    if (!input && errno != ENOENT) return 0;
    FILE *output = fopen(temporary, "wb");
    if (!output) { if (input) fclose(input); return 0; }
    char line[1024]; int gameplay = 0, written = 0, error = 0;
    while (input && fgets(line, sizeof(line), input)) {
        char *text = line;
        if (!strncmp(text, "\xef\xbb\xbf", 3)) text += 3;
        while (isspace((unsigned char)*text)) ++text;
        if (*text == '[') {
            if (gameplay && !written) { fprintf(output, "map_view_percent=%d\n", percent); written = 1; }
            gameplay = !strncmp(text, "[gameplay]", 10);
        }
        if (gameplay && !strncmp(text, "map_view_percent", 16) &&
            (text[16] == '=' || isspace((unsigned char)text[16]))) {
            if (!written) fprintf(output, "map_view_percent=%d\n", percent);
            written = 1;
        } else if (fputs(line, output) == EOF) error = 1;
    }
    if (input) { error |= ferror(input); fclose(input); }
    if (!written) fprintf(output, "\n%smap_view_percent=%d\n", gameplay ? "" : "[gameplay]\n", percent);
    error |= ferror(output);
    if (fclose(output)) error = 1;
    if (!error) {
#ifdef _WIN32
        error = !MoveFileExA(temporary, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
#else
        error = rename(temporary, path) != 0;
#endif
    }
    if (error) { remove(temporary); return 0; }
    runtime->display.map_view_percent = percent;
    if (runtime->trace_log) fprintf(runtime->trace_log, "MAP_VIEW saved=%d\n", percent);
    return 1;
}
