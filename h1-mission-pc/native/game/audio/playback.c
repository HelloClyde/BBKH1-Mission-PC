/** @file playback.c
 * audio/playback：按职责组织的原生 C 实现。
 */
#include "game/audio/playback.h"
#include "compat/data_layout.h"
#include "game/resources/archive.h"
#include "runtime/strings.h"
#include "game/script/execution.h"

/**
 * 将声音资源描述交给宿主播放接口。
 */
uint32_t audio_play_sample(uint32_t channel, int *sample_descriptor, uint32_t loop,
                           uint32_t enabled)
{
    if (sample_descriptor == (int *)0x0) {
        loop = 0;
        enabled = 0;
    } else {
        if (*sample_descriptor == 0) {
            return 0;
        }
        if (sample_descriptor[1] == 0) {
            return 0;
        }
    }
    (*h1_system->audio_channel_play)(channel, (uint32_t)sample_descriptor, loop, enabled);
    return 1;
}

/**
 * 按场景中的声音事件更新音效通道。
 * 修改状态：k_audio_playback_data_next, g_ui_inventory_state。
 */
uint32_t audio_update_world_effects(int sound_state, short world_position)
{
    uint32_t sample_index;
    H1SystemApi_audio_channel_play_Fn *playback_value;
    int playback_value_next;
    uint8_t playback_term;
    int *channel;
    uint32_t effect_id;
    int remainder;
    int playback_term_next;

    playback_term = *(uint8_t *)(sound_state + 10);
    remainder = (int)world_position;
    if (6 < playback_term) {
        return 0;
    }
    sample_index = (uint32_t)playback_term * 4;
    switch (playback_term) {
    case 0:
    case 3:
        break;
    case 2:
        playback_term_next = *(int *)(sound_state + 0x10);
        if (*(char *)(playback_term_next + 9) == '\0') {
            return 0;
        }
        if (*(uint8_t *)(playback_term_next + 0x21) != 0) {
            return (uint32_t)*(uint8_t *)(playback_term_next + 0x21);
        }
        remainder = (remainder % 0x15) * 0x10000 >> 0x10;
        if (remainder - 3U < 8) {
            if ((remainder == 3) || (remainder == 7)) {
                sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                remainder = (sample_index * 9 + (uint32_t)(k_audio_playback_data_next >> 2)) * 0x20;
                channel = (int *)(&g_persistence_savegame_state_6 + remainder);
                if ((channel != (int *)0x0) &&
                    ((*channel != 0 &&
                      (*(int *)(&g_audio_playback_state_previous + remainder) != 0)))) {
                    (*h1_system->audio_channel_stop)((uint32_t)channel);
                    sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                }
                remainder = (sample_index * 9 + (uint32_t)(k_audio_playback_data_next >> 2)) * 0x20;
                channel = (int *)(&g_persistence_savegame_state_6 + remainder);
                if (channel == (int *)0x0) {
                    channel = (int *)0x0;
                    playback_value = h1_system->audio_channel_play;
                    sample_index = 0;
                    effect_id = 0;
                continue_playback:
                    (*playback_value)(2, (uint32_t)channel, sample_index, effect_id);
                    goto continue_playback_next;
                }
                playback_term = k_audio_playback_data_next + 1;
                if ((*channel != 0) &&
                    (*(int *)(&g_audio_playback_state_previous + remainder) != 0)) {
                    sample_index = 1;
                    playback_value = h1_system->audio_channel_play;
                    effect_id = 1;
                    goto continue_playback;
                }
            } else {
            continue_playback_next:
                playback_term = k_audio_playback_data_next + 1;
            }
            sample_index = 1;
            k_audio_playback_data_next = playback_term;
            if (0xf < playback_term) {
                k_audio_playback_data_next = 1;
            }
        } else if (remainder == 0x13) {
            sample_index = g_actors_record_field_aa & 0x10;
            if ((g_actors_record_field_aa & 0x10) != 0) {
                sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                channel = (int *)(&g_persistence_savegame_state_7 + sample_index * 0x120);
                remainder = sample_index << 3;
                if ((channel != (int *)0x0) && (remainder = sample_index << 3, *channel != 0)) {
                    if (*(int *)(&g_audio_playback_state_part + sample_index * 0x120) != 0) {
                        (*h1_system->audio_channel_stop)((uint32_t)channel);
                        sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                    }
                    remainder = sample_index << 3;
                }
                channel =
                    (int *)(&g_persistence_savegame_state_7 + (remainder + sample_index) * 0x20);
                goto continue_playback_previous;
            }
        } else {
            sample_index = 0x14;
            if (remainder < 0x14) {
                sample_index = 0xb;
                if (remainder == 0xb) {
                    sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                    channel = (int *)(&g_audio_playback_state_candidate + sample_index * 0x120);
                    remainder = sample_index << 3;
                    if ((channel != (int *)0x0) && (remainder = sample_index << 3, *channel != 0)) {
                        if (*(int *)(&g_audio_playback_state_limit + sample_index * 0x120) != 0) {
                            (*h1_system->audio_channel_stop)((uint32_t)channel);
                            sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                        }
                        remainder = sample_index << 3;
                    }
                    channel = (int *)(&g_audio_playback_state_candidate +
                                      (remainder + sample_index) * 0x20);
                continue_playback_previous:
                    sample_index = 0;
                    if (channel == (int *)0x0) {
                        channel = (int *)0x0;
                        playback_value = h1_system->audio_channel_play;
                        effect_id = 0;
                    continue_playback_candidate:
                        sample_index =
                            (*playback_value)(2, (uint32_t)channel, sample_index, effect_id);
                        *(uint8_t *)(playback_term_next + 9) = 0;
                        return sample_index;
                    }
                    sample_index = 0;
                    if ((*channel != 0) && (sample_index = 0, channel[1] != 0)) {
                        sample_index = 1;
                        playback_value = h1_system->audio_channel_play;
                        effect_id = 1;
                        goto continue_playback_candidate;
                    }
                }
            } else if (remainder == 0x14) {
                sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                channel = (int *)(&g_persistence_savegame_state_8 + sample_index * 0x120);
                remainder = sample_index << 3;
                if ((channel != (int *)0x0) && (remainder = sample_index << 3, *channel != 0)) {
                    if (*(int *)(&g_audio_playback_state_saved + sample_index * 0x120) != 0) {
                        (*h1_system->audio_channel_stop)((uint32_t)channel);
                        sample_index = (uint32_t)g_persistence_savegame_state_remaining;
                    }
                    remainder = sample_index << 3;
                }
                channel =
                    (int *)(&g_persistence_savegame_state_8 + (remainder + sample_index) * 0x20);
                goto continue_playback_previous;
            }
        }
        *(uint8_t *)(playback_term_next + 9) = 0;
        break;
    case 6:
        playback_term_next = *(int *)(sound_state + 0x10);
        if (*(char *)(playback_term_next + 0xd) == '\0') {
            return 0;
        }
        if (*(char *)(playback_term_next + 0xb) == '\x03') {
            remainder = (remainder % 0x11) * 0x10000 >> 0x10;
            if (remainder == 8)
                goto continue_playback_saved;
            playback_value_next = 0x10;
            if (remainder < 9)
                goto continue_playback_converted;
        continue_playback_limit:
            sample_index = 2;
            if (remainder == playback_value_next) {
                effect_id = (uint32_t)*(uint16_t *)(playback_term_next + 0x18);
                goto continue_playback_remaining;
            }
        continue_playback_part:
            *(uint8_t *)(playback_term_next + 0xd) = 0;
        } else {
            playback_value_next = remainder + 7;
            if (-1 < remainder) {
                playback_value_next = remainder;
            }
            remainder = (remainder + (playback_value_next >> 3) * -8) * 0x10000 >> 0x10;
            if (remainder == 4) {
            continue_playback_saved:
                sample_index = runtime_random();
                remainder = integer_absolute((int)sample_index % 100);
                sample_index = 1;
                if (0x31 < remainder) {
                continue_playback_scaled:
                    *(uint8_t *)(playback_term_next + 0xd) = 0;
                    return 0;
                }
                effect_id = (uint32_t)*(uint16_t *)(playback_term_next + 0x18);
            } else {
                playback_value_next = 7;
                if (4 < remainder)
                    goto continue_playback_limit;
            continue_playback_converted:
                if (remainder != 0)
                    goto continue_playback_part;
                sample_index = runtime_random();
                remainder = integer_absolute((int)sample_index % 100);
                sample_index = 0;
                if (4 < remainder)
                    goto continue_playback_scaled;
                effect_id = (uint32_t)*(uint16_t *)(playback_term_next + 0x18);
            }
        continue_playback_remaining:
            audio_play_effect(effect_id, sample_index, &g_ui_inventory_state, '\0');
            *(uint8_t *)(playback_term_next + 0xd) = 0;
        }
    default:
        g_ui_inventory_state = g_ui_inventory_state + 1;
        sample_index = 3;
        if (7 < g_ui_inventory_state) {
            g_ui_inventory_state = 3;
            return 3;
        }
    }
    return sample_index;
}

/**
 * 按音效编号加载资源并选择播放通道。
 */
uint32_t audio_play_effect(uint32_t effect_id, uint32_t sample_index, uint8_t *channel_cursor,
                           char enabled)
{
    char playback_term;
    uint32_t masked_value;
    H1SystemApi_audio_channel_play_Fn *playback_value;
    uint32_t entry_index;
    int *channel;
    int masked_value_next;

    entry_index = effect_id & 0xffff;
    playback_term = (&g_audio_playback_state_converted)[entry_index * 8];
    if (playback_term == '\0') {
        script_run_resource(0x61, '\x05', entry_index);
        playback_term = (&g_audio_playback_state_converted)[entry_index * 8];
    }
    masked_value = (uint32_t)((uint8_t)(playback_term + 2U) < 2);
    if (masked_value != 0) {
        return masked_value;
    }
    masked_value = (sample_index & 0xff) + (&g_audio_playback_state_scaled)[entry_index * 2];
    masked_value_next = (sample_index & 0xff) * 0x20;
    if (*(char *)(masked_value + 0x60) != '\x01') {
        return masked_value;
    }
    channel = (int *)((&g_audio_playback_state_scaled)[entry_index * 2] + masked_value_next);
    if (((channel != (int *)0x0) && (*channel != 0)) && (channel[1] != 0)) {
        (*h1_system->audio_channel_stop)((uint32_t)channel);
    }
    channel = (int *)((&g_audio_playback_state_scaled)[entry_index * 2] + masked_value_next);
    if (channel == (int *)0x0) {
        channel = (int *)0x0;
        entry_index = 0;
        playback_value = h1_system->audio_channel_play;
        masked_value = 0;
    } else {
        masked_value = 0;
        if (*channel == 0)
            goto continue_playback;
        entry_index = 1;
        masked_value = 0;
        if (channel[1] == 0)
            goto continue_playback;
        masked_value = 1;
        playback_value = h1_system->audio_channel_play;
    }
    masked_value =
        (*playback_value)((uint32_t)*channel_cursor, (uint32_t)channel, entry_index, masked_value);
continue_playback:
    if (enabled != '\0') {
        masked_value = (uint32_t)((uint8_t)(*channel_cursor + 1) < 8);
        *channel_cursor = *channel_cursor + 1;
        if (masked_value == 0) {
            masked_value = 3;
            *channel_cursor = '\x03';
        }
    }
    return masked_value;
}

/**
 * 读取声音资源的采样描述和数据位置。
 * @param resource_id 资源索引中的编号。
 */
uint32_t audio_read_sample_descriptor(uint16_t resource_id, int *sample_descriptor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            int byte_count[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 0, "local record offset");
    uint32_t playback_term;

    playback_term = resource_load((uint32_t)resource_id, locals.byte_count);
    *sample_descriptor = playback_term;
    if (playback_term != 0) {
        sample_descriptor[1] = locals.byte_count[0];
    } else {
        sample_descriptor[1] = 0;
    }
    return (uint32_t)(playback_term != 0);
}

/**
 * 读取声音资源并准备指定长度的采样缓冲区。
 * @param resource_id 资源索引中的编号。
 */
uint32_t audio_read_sample_data(int *sample_group, uint32_t sample_index, uint16_t resource_id)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            int byte_count[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 0, "local record offset");
    uint8_t playback_value;
    int playback_term;
    uint32_t playback_term_next;
    int playback_term_previous;
    int *playback_term_candidate;
    uint32_t masked_value;

    masked_value = sample_index & 0xff;
    playback_term_next = 0;
    if (masked_value < 3) {
        playback_term_previous = *sample_group;
        playback_term_next = resource_load((uint32_t)resource_id, locals.byte_count);
        playback_term = *sample_group;
        *(uint32_t *)(masked_value * 0x20 + playback_term_previous) = playback_term_next;
        playback_term_candidate = (int *)(masked_value * 0x20 + playback_term);
        if (*playback_term_candidate != 0) {
            playback_value = 1;
            playback_term_candidate[1] = locals.byte_count[0];
        } else {
            playback_value = 0xff;
            playback_term_candidate[1] = 0;
        }
        playback_term_next = (uint32_t)(*playback_term_candidate != 0);
        *(uint8_t *)(masked_value + playback_term + 0x60) = playback_value;
    }
    return playback_term_next;
}

/**
 * 加载资源并播放背景音乐。
 * @param resource_id 资源索引中的编号。
 * 修改状态：g_ui_inventory_state, g_audio_playback_state, g_audio_playback_state_next。
 */
/* WARNING: Removing unreachable block (ram,0x83c3c498) */

uint32_t audio_play_music_resource(uint16_t resource_id)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[32];
        struct __attribute__((packed)) {
            int byte_count[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 0, "local record offset");
    uint32_t playback_result;

    g_audio_playback_state = resource_load((uint32_t)resource_id, locals.byte_count);
    g_audio_playback_state_next = locals.byte_count[0];
    if (g_audio_playback_state == 0) {
        g_audio_playback_state_next = 0;
    } else if (locals.byte_count[0] != 0) {
        (*h1_system->audio_channel_stop)(0x83c79540);
    }
    if ((g_audio_playback_state != 0) && (g_audio_playback_state_next != 0)) {
        (*h1_system->audio_channel_play)((uint32_t)g_ui_inventory_state, 0x83c79540, 1, 1);
    }
    g_ui_inventory_state = g_ui_inventory_state + 1;
    playback_result = (uint32_t)(g_ui_inventory_state < 8);
    if (playback_result == 0) {
        playback_result = 3;
        g_ui_inventory_state = 3;
    }
    return playback_result;
}

/**
 * 播放与场景实体或位置相关的音效。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t audio_play_positional_effect(uint16_t effect_id, int item_definition, uint32_t reserved,
                                      uint8_t *channel_cursor)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[72];
        struct __attribute__((packed)) {
            uint32_t channel;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[32];
            int byte_count[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), channel) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    uint32_t playback_result;
    uint8_t channel;

    if (effect_id < 15000) {
        playback_result = audio_play_effect((uint32_t)effect_id, 0, channel_cursor, '\x01');
    } else {
        playback_result = 0;
        if (item_definition != 0) {
            locals.channel = resource_load(
                (uint32_t)*(uint16_t *)(&k_audio_playback_data +
                                        (uint32_t)*(uint8_t *)(item_definition + 1) * 2),
                locals.byte_count);
            if (locals.channel == 0) {
                locals.saved_value = 0;
            } else {
                locals.saved_value = locals.byte_count[0];
                if (locals.byte_count[0] != 0) {
                    (*h1_system->audio_channel_stop)((uint32_t)&locals.channel);
                }
            }
            channel = *channel_cursor;
            if ((locals.channel != 0) && (locals.saved_value != 0)) {
                (*h1_system->audio_channel_play)((uint32_t)channel, (uint32_t)&locals.channel, 1,
                                                 1);
                channel = *channel_cursor;
            }
            playback_result = (uint32_t)((uint8_t)(channel + 1) < 8);
            *channel_cursor = channel + 1;
            if (playback_result == 0) {
                playback_result = 3;
                *channel_cursor = '\x03';
            }
        }
    }
    return playback_result;
}

/**
 * 释放动态读取的声音缓冲区。
 */
uint32_t audio_release_sample_buffers(void)
{
    uint32_t allocation;
    uint32_t masked_value;

    masked_value = 0;
    do {
        allocation = (&g_audio_playback_state_scaled)[masked_value * 2];
        if (allocation != 0) {
            (*h1_gui->heap_release)(allocation);
            (&g_audio_playback_state_converted)[masked_value * 8] = 0;
            (&g_audio_playback_state_scaled)[masked_value * 2] = 0;
        }
        allocation = masked_value + 1;
        masked_value = allocation & 0xffff;
    } while (masked_value < 10000);
    return allocation;
}

/**
 * 将配置中的音量值应用到宿主音频接口。
 */
uint32_t audio_apply_volume(uint32_t volume)
{
    uint32_t masked_value;

    if ((volume & 0xff) < 100) {
        masked_value = (*h1_system->audio_volume_set)(volume & 0xff);
    } else {
        masked_value = 0;
    }
    return masked_value;
}
