#ifndef MISSION_UI_STORY_H
#define MISSION_UI_STORY_H
#include "compat/scalar_types.h"

/**
 * 显示场景角色头像与剧情文本，等待对话推进。
 */
uint32_t story_dialog_run(uint8_t actor_kind, short actor_id, uint32_t text);

/**
 * 按剧情参数推进角色移动并在期间重绘场景。
 */
uint32_t story_move_npc(short actor_id, uint8_t action, short x, short y, uint32_t wait);

/**
 * 改变剧情角色朝向并重绘场景。
 */
uint32_t story_turn_npc(short actor_id, uint8_t direction);

/**
 * 按剧情参数推进玩家移动并处理等待。
 */
uint32_t story_move_player(short actor_id, uint8_t action, short x, short y, uint32_t wait);

/**
 * 显示剧情输入窗口并收集玩家输入或选项。
 */
/* WARNING: Type propagation algorithm not settling */ uint32_t
story_input_dialog_run(short dialog_id, uint32_t layout_resource, char *text, int response_data);

/**
 * 复制脚本提供的对话状态字段。
 */
uint32_t story_dialog_set_state(char dialog_mode, uint16_t dialog_id, uint16_t option_id,
                                uint32_t dialog_data);

/**
 * 显示剧情选择列表并返回用户选择。
 */
uint32_t story_choices_run(void);

/**
 * 根据剧情声音状态切换或停止背景音乐。
 * @param resource_id 资源索引中的编号。
 */
uint32_t story_update_music(char enabled, uint32_t resource_id);

#endif
