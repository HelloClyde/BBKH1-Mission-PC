#include "internal.h"

/* 用队列模式打开 SDL 默认输出，保留调用方指定的 PCM 格式。 */
int h1_pc_audio_open(H1Pc *pc, int sample_rate, unsigned channels)
{
    if (pc->audio || sample_rate <= 0 || (channels != 1 && channels != 2)) {
        return SDL_SetError("Invalid H1 PCM format or audio already open");
    }
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) {
        return -1;
    }
    SDL_AudioSpec desired = {0};
    desired.freq = sample_rate;
    desired.format = AUDIO_S16SYS;
    desired.channels = (Uint8)channels;
    desired.samples = 1024;
    pc->audio = SDL_OpenAudioDevice(NULL, 0, &desired, NULL, 0);
    if (!pc->audio) {
        char error[512];
        SDL_strlcpy(error, SDL_GetError(), sizeof(error));
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return SDL_SetError("%s", error);
    }
    pc->audio_channels = channels;
    SDL_PauseAudioDevice(pc->audio, 0);
    return 0;
}

/* 把 PCM 帧数安全转换成 SDL 要求的字节长度。 */
int h1_pc_audio_queue(H1Pc *pc, const int16_t *samples, size_t frames)
{
    if (!pc->audio) {
        return SDL_SetError("H1 audio is not open");
    }
    if (frames == 0) {
        return 0;
    }
    const size_t frame_size = pc->audio_channels * sizeof(*samples);
    if (!samples || frames > UINT32_MAX / frame_size) {
        return SDL_SetError("Invalid H1 PCM buffer");
    }
    return SDL_QueueAudio(pc->audio, samples, (Uint32)(frames * frame_size));
}

/* 以帧为单位读取 SDL 仍未提交的音频长度。 */
size_t h1_pc_audio_queued(const H1Pc *pc)
{
    if (!pc->audio) {
        return 0;
    }
    return SDL_GetQueuedAudioSize(pc->audio) / (pc->audio_channels * sizeof(int16_t));
}

/* 清空等待播放的 SDL 队列。 */
void h1_pc_audio_clear(H1Pc *pc)
{
    if (pc->audio) {
        SDL_ClearQueuedAudio(pc->audio);
    }
}
