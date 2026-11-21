#ifndef MISSION_SETTINGS_LAYOUT_H
#define MISSION_SETTINGS_LAYOUT_H

/* Three display rows share one vertical adjustment. Keep the frame, tabs and
 * bottom confirmation buttons in their original positions. */
enum { DISPLAY_SETTINGS_RISE = 20 };

/** 将显示页内容区的点击映回原设置逻辑；页签与底部按键不偏移。 */
static inline int settings_display_pointer_y(int x, int y)
{
    return x >= 117 && x < 447 && y >= 47 && y < 207
               ? y + DISPLAY_SETTINGS_RISE : y;
}

#endif
