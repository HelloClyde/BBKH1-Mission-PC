#ifndef MISSION_UI_DIALOGS_H
#define MISSION_UI_DIALOGS_H
#include "compat/scalar_types.h"

/**
 * 绘制确认窗口并返回用户选择。
 */
int dialog_confirm_run(uint32_t message);

/**
 * 绘制消息窗口并等待用户确认。
 */
uint32_t dialog_message_run(uint32_t message);

/**
 * 按窗口宽度计算换行后的文本尺寸。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
char text_measure_wrapped_lines(short left, uint32_t reserved, short right, uint32_t reserved_4,
                                int text, char font_kind);

/**
 * 在指定矩形内分行绘制文本。
 * @param canvas 目标画布编号。
 */
uint32_t text_draw_wrapped(short left, short top, short right, short bottom, int text,
                           uint8_t align, uint32_t canvas, char transparent, uint32_t line_spacing);

/**
 * 显示带滚动文本的通用内容面板。
 */
uint32_t dialog_text_panel_run(uint32_t text);

/**
 * 把空格、制表符、逗号或分号分隔的脚本数字依次写入 32 位字段。
 */
uint32_t text_replace_tokens(char *text, int substitutions);

/**
 * 等待确认或取消输入，并处理截图快捷键。
 */
uint32_t dialog_wait_confirmation(int wait_mode);

/**
 * 等待一个有效按键或触屏事件。
 */
uint32_t dialog_wait_key(int wait_ticks);

/**
 * 绘制短消息提示并播放提示音。
 */
uint32_t dialog_notice_show(uint32_t message, uint32_t delay_ticks, uint32_t wait_mode);

/**
 * 绘制通用选项窗口，返回选中的条目。
 */
uint32_t dialog_choice_run(void);

/**
 * 等待关闭消息窗口的输入事件。
 */
uint32_t dialog_wait_dismissal(void);

#endif
