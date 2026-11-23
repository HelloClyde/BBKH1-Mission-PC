#include "platform/runtime.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>

/** 一段已复制到宿主内存的单声道 PCM；每个声道按链表顺序播放。 */
typedef struct AudioVoice {
    struct AudioVoice *next;
    uint32_t descriptor_address, sample_count, sample_position, repeats;
    int16_t samples[];
} AudioVoice;

/** 释放声道的全部待播 PCM，并清空链表头。 */
static void audio_discard_voices(AudioVoice **head)
{
    while (*head) {
        AudioVoice *voice = *head;
        *head = voice->next;
        free(voice);
    }
}

/** SDL 音频线程：混合八个单声道队列，限幅后应用游戏音量。 */
static void audio_mix_callback(void *userdata, Uint8 *stream, int byte_count)
{
    SdlGameRuntime *runtime = userdata;
    int16_t *output = (int16_t *)stream;
    for (int sample_index = 0; sample_index < byte_count / 2; ++sample_index) {
        int mixed_sample = 0;
        for (unsigned channel = 0; channel < 8; ++channel) {
            AudioVoice *voice = runtime->voices[channel];
            if (!voice)
                continue;
            if (voice->sample_position == voice->sample_count) {
                if (voice->repeats == 0 || --voice->repeats != 0) {
                    voice->sample_position = 0;
                } else {
                    runtime->voices[channel] = voice->next;
                    free(voice);
                    voice = runtime->voices[channel];
                    if (!voice)
                        continue;
                }
            }
            mixed_sample += voice->samples[voice->sample_position++];
        }
        if (mixed_sample > 32767)
            mixed_sample = 32767;
        if (mixed_sample < -32768)
            mixed_sample = -32768;
        output[sample_index] = (int16_t)(mixed_sample * (int)runtime->volume_percent / 100);
        ++runtime->mixed_pcm_samples;
        if (output[sample_index])
            ++runtime->nonzero_pcm_samples;
    }
}

/** 先停止 SDL 回调，再释放所有声道；允许重复关闭。 */
void sdl_audio_shutdown(SdlGameRuntime *runtime)
{
    if (runtime->audio_device) {
        SDL_CloseAudioDevice(runtime->audio_device);
        runtime->audio_device = 0;
    }
    for (unsigned channel = 0; channel < 8; ++channel)
        audio_discard_voices(&runtime->voices[channel]);
    if (runtime->audio_initialized) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        runtime->audio_initialized = 0;
    }
}

/** 将 H1 音频服务转换为 SDL 设备、音量和声道队列操作。返回是否识别该服务。 */
int sdl_audio_dispatch(SdlGameRuntime *runtime, unsigned offset, uint32_t *result)
{
    const uint32_t *arguments = runtime->service_arguments;
    *result = 1;
    switch (offset) {
    case 0x58: { /* audio_initialize(format_descriptor) */
        if (runtime->audio_device)
            return 1;
        if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) { *result = 0; return 1; }
        runtime->audio_initialized = 1;
        SDL_AudioSpec requested = {0};
        requested.freq = (int)native_read_u32(runtime, arguments[0]);
        requested.format = AUDIO_S16SYS;
        requested.channels = 1;
        requested.samples = 512;
        requested.callback = audio_mix_callback;
        requested.userdata = runtime;
        runtime->audio_device = SDL_OpenAudioDevice(NULL, 0, &requested, NULL, 0);
        *result = runtime->audio_device != 0;
        if (!*result)
            fprintf(stderr, "SDL audio: %s\n", SDL_GetError());
        return 1;
    }
    case 0x60:
        if (runtime->audio_device)
            SDL_PauseAudioDevice(runtime->audio_device, 0);
        return 1;
    case 0x64:
        if (runtime->audio_device)
            SDL_PauseAudioDevice(runtime->audio_device, 1);
        return 1;
    case 0x68:
        sdl_audio_shutdown(runtime);
        return 1;
    case 0x44:
        *result = runtime->volume_percent;
        return 1;
    case 0x40:
        if (runtime->audio_device)
            SDL_LockAudioDevice(runtime->audio_device);
        runtime->volume_percent = arguments[0] > 100 ? 100 : arguments[0];
        if (runtime->audio_device)
            SDL_UnlockAudioDevice(runtime->audio_device);
        return 1;
    case 0x50:
        return 1;
    case 0x54: { /* 删除引用指定游戏音频描述符的队列节点。 */
        uint32_t descriptor_address = arguments[0];
        if (runtime->audio_device)
            SDL_LockAudioDevice(runtime->audio_device);
        for (unsigned channel = 0; channel < 8; ++channel) {
            for (AudioVoice **link = &runtime->voices[channel]; *link;) {
                if ((*link)->descriptor_address == descriptor_address) {
                    AudioVoice *removed = *link;
                    *link = removed->next;
                    free(removed);
                } else {
                    link = &(*link)->next;
                }
            }
        }
        if (runtime->audio_device)
            SDL_UnlockAudioDevice(runtime->audio_device);
        return 1;
    }
    case 0x5c: {
        uint32_t channel = arguments[0], descriptor_address = arguments[1];
        uint32_t repeats = arguments[2], flags = arguments[3];
        if (channel >= 8) {
            *result = 0;
            return 1;
        }
        AudioVoice *voice = NULL;
        if (descriptor_address) {
            uint32_t pcm_address = native_read_u32(runtime, descriptor_address);
            uint32_t pcm_bytes = native_read_u32(runtime, descriptor_address + 4);
            if (!pcm_address || pcm_bytes < 2 || pcm_bytes > 0x2000000) {
                *result = 0;
                return 1;
            }
            voice = malloc(sizeof(*voice) + pcm_bytes);
            if (!voice) {
                *result = 0;
                return 1;
            }
            *voice = (AudioVoice){NULL, descriptor_address, pcm_bytes / 2, 0, repeats};
            memcpy(voice->samples, native_pointer(runtime, pcm_address, pcm_bytes), pcm_bytes);
        }
        if (runtime->audio_device)
            SDL_LockAudioDevice(runtime->audio_device);
        if (!descriptor_address || (flags & 1))
            audio_discard_voices(&runtime->voices[channel]);
        if (voice) {
            AudioVoice **tail = &runtime->voices[channel];
            while (*tail)
                tail = &(*tail)->next;
            *tail = voice;
        }
        if (runtime->audio_device)
            SDL_UnlockAudioDevice(runtime->audio_device);
        return 1;
    }
    default:
        return 0;
    }
}
