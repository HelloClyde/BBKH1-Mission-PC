#include "game/ui/map_view_control.h"
#include "game/ui/settings_layout.h"
#include "compat/data_layout.h"
#include "platform/map_view_skin.h"
#include <stdio.h>

/** 返回按键编号：1 减小视野，2 扩大视野。 */
static int view_button(int x, int y)
{
    y += DISPLAY_SETTINGS_RISE;
    if (y < 132 || y >= 153) return 0;
    if (x >= 253 && x < 276) return 1;
    if (x >= 331 && x < 354) return 2;
    return 0;
}

/** 按 25% 步进并限定在 100%～300%，到达边界后保持边界值。 */
static void adjust_view(int *percent, int direction)
{
    *percent += direction * 25;
    if (*percent < 100) *percent = 100;
    if (*percent > 300) *percent = 300;
}

/** 肩键切页和方向键调整分开，手柄能够完整到达显示设置。 */
int map_view_control_tab_event(const uint32_t *event, uint32_t *page)
{
    if (event[0] != 0x10 || (event[1] != 0x68 && event[1] != 0x6d)) return 0;
    *page = (*page + (event[1] == 0x68 ? 2 : 1)) % 3;
    return 1;
}

/** 只消费本控件的鼠标或方向键事件，恢复默认交回原设置逻辑继续处理。 */
int map_view_control_event(const uint32_t *event, int *percent, int *pressed)
{
    if (event[0] == 0x10 && (event[1] == 0x69 || event[1] == 0x6a)) {
        adjust_view(percent, event[1] == 0x69 ? -1 : 1);
        return 1;
    }
    int x = (int16_t)event[2], y = (int16_t)(event[2] >> 16);
    if (event[0] == 1) {
        *pressed = view_button(x, y);
        return *pressed != 0;
    }
    if (event[0] == 2) {
        int previous = *pressed;
        *pressed = 0;
        if (previous) {
            if (view_button(x, y) == previous) adjust_view(percent, previous == 1 ? -1 : 1);
            return 1;
        }
        if (x > 248 && x < 315 && y > 178 - DISPLAY_SETTINGS_RISE && y < 205 - DISPLAY_SETTINGS_RISE) *percent = 100;
    }
    return 0;
}

/** 优先使用与原菜单一致的生成贴图；文字回退保证缺少独立素材时仍可设置。 */
void map_view_control_draw(uint32_t canvas, int percent, int pressed)
{
    if (map_view_skin_draw(canvas,percent,pressed)) return;
    static const char label[] = "\xb5\xd8\xcd\xbc\xca\xd3\xd2\xb0\xa3\xba";
    char value[16];
    snprintf(value, sizeof(value), "%d%%", percent);
    (*h1_gui->text_foreground_set)(0x15f9fc, canvas);
    (*h1_gui->font_select)(0, canvas);
    (*h1_gui->text_draw_mode)(178, 136 - DISPLAY_SETTINGS_RISE, (uint32_t)label, canvas, 1);
    for (int button = 1; button <= 2; ++button) {
        int left = button == 1 ? 253 : 331;
        (*h1_gui->rectangle_fill)(left, 132 - DISPLAY_SETTINGS_RISE, left + 22, 152 - DISPLAY_SETTINGS_RISE, pressed == button ? 0x24465a : 0x0b1c29, canvas);
        (*h1_gui->rectangle_outline)(left, 132 - DISPLAY_SETTINGS_RISE, left + 22, 152 - DISPLAY_SETTINGS_RISE, 0x159ac7, 0, canvas);
        (*h1_gui->text_draw_mode)(left + 8, 136 - DISPLAY_SETTINGS_RISE, (uint32_t)(button == 1 ? "-" : "+"), canvas, 1);
    }
    (*h1_gui->text_draw_mode)(289, 136 - DISPLAY_SETTINGS_RISE, (uint32_t)value, canvas, 1);
}
