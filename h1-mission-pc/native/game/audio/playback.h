#ifndef MISSION_AUDIO_PLAYBACK_H
#define MISSION_AUDIO_PLAYBACK_H
#include "compat/scalar_types.h"

/**
 * 将声音资源描述交给宿主播放接口。
 */
uint32_t audio_play_sample(uint32_t channel, int *sample_descriptor, uint32_t loop,
                           uint32_t enabled);

/**
 * 按场景中的声音事件更新音效通道。
 */
uint32_t audio_update_world_effects(int sound_state, short world_position);

/**
 * 按音效编号加载资源并选择播放通道。
 */
uint32_t audio_play_effect(uint32_t effect_id, uint32_t sample_index, uint8_t *channel_cursor,
                           char enabled);

/**
 * 读取声音资源的采样描述和数据位置。
 * @param resource_id 资源索引中的编号。
 */
uint32_t audio_read_sample_descriptor(uint16_t resource_id, int *sample_descriptor);

/**
 * 读取声音资源并准备指定长度的采样缓冲区。
 * @param resource_id 资源索引中的编号。
 */
uint32_t audio_read_sample_data(int *sample_group, uint32_t sample_index, uint16_t resource_id);

/**
 * 加载资源并播放背景音乐。
 * @param resource_id 资源索引中的编号。
 */
/* WARNING: Removing unreachable block (ram,0x83c3c498) */ uint32_t
audio_play_music_resource(uint16_t resource_id);

/**
 * 播放与场景实体或位置相关的音效。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t audio_play_positional_effect(uint16_t effect_id, int item_definition, uint32_t reserved,
                                      uint8_t *channel_cursor);

/**
 * 释放动态读取的声音缓冲区。
 */
uint32_t audio_release_sample_buffers(void);

/**
 * 将配置中的音量值应用到宿主音频接口。
 */
uint32_t audio_apply_volume(uint32_t volume);

#endif
