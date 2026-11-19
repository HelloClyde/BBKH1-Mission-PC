#include "h1_pc.h"

#include <stdio.h>

enum { BLOCK = 16, SAMPLE_RATE = 22050, BEEP_FRAMES = 1102 };

/* 限制方块的左上角，使整个方块留在画面里。 */
static int clamp_position(int position, int limit)
{
    if (position < 0) {
        return 0;
    }
    return position > limit ? limit : position;
}

/* 绘制原创几何测试图形，验证 RGB565 提交路径。 */
static int draw_frame(H1Pc *pc, int x, int y)
{
    static uint16_t image[H1_PC_HEIGHT * H1_PC_WIDTH];
    for (int row = 0; row < H1_PC_HEIGHT; ++row) {
        for (int col = 0; col < H1_PC_WIDTH; ++col) {
            bool block = row >= y && row < y + BLOCK && col >= x && col < x + BLOCK;
            bool grid = ((row / BLOCK) + (col / BLOCK)) % 2 != 0;
            image[row * H1_PC_WIDTH + col] = block ? 0xffe0 : (grid ? 0x1909 : 0x218c);
        }
    }
    if (h1_pc_blit(pc, 0, 0, H1_PC_WIDTH, H1_PC_HEIGHT, image) < 0) {
        return -1;
    }
    return h1_pc_present(pc, 0, 0, 0, 0);
}

/* 合成一段短音，验证事件触发的 SDL PCM 播放。 */
static int beep(H1Pc *pc)
{
    if (h1_pc_audio_queued(pc) > BEEP_FRAMES) {
        return 0;
    }
    int16_t samples[BEEP_FRAMES];
    for (int i = 0; i < BEEP_FRAMES; ++i) {
        int amplitude = 2400 * (BEEP_FRAMES - i) / BEEP_FRAMES;
        samples[i] = (int16_t)((i / 25) % 2 ? -amplitude : amplitude);
    }
    return h1_pc_audio_queue(pc, samples, BEEP_FRAMES);
}

/* 打开 SDL 窗口，运行方向键和空格键的交互示例。 */
int main(void)
{
    H1Pc *pc = h1_pc_open("H1 SDL Runtime - Arrows / Space / Esc", 2);
    if (!pc) {
        fprintf(stderr, "%s\n", h1_pc_error());
        return 1;
    }
    bool audio = h1_pc_audio_open(pc, SAMPLE_RATE, 1) == 0;
    if (!audio) {
        fprintf(stderr, "Audio: %s\n", h1_pc_error());
    }

    int x = (H1_PC_WIDTH - BLOCK) / 2;
    int y = (H1_PC_HEIGHT - BLOCK) / 2;
    int result = 0;
    bool running = true;
    while (running) {
        H1PcEvent event;
        while (h1_pc_poll_event(pc, &event)) {
            if (event.type == H1_PC_EVENT_QUIT ||
                (event.type == H1_PC_EVENT_KEY_DOWN && event.key == H1_PC_KEY_ESCAPE)) {
                running = false;
                break;
            }
            if (audio && event.type == H1_PC_EVENT_KEY_DOWN && event.key == H1_PC_KEY_SPACE &&
                beep(pc) < 0) {
                fprintf(stderr, "Audio: %s\n", h1_pc_error());
            }
        }
        if (!running) {
            break;
        }

        int dx = h1_pc_key_down(pc, H1_PC_KEY_RIGHT) - h1_pc_key_down(pc, H1_PC_KEY_LEFT);
        int dy = h1_pc_key_down(pc, H1_PC_KEY_DOWN) - h1_pc_key_down(pc, H1_PC_KEY_UP);
        x = clamp_position(x + 2 * dx, H1_PC_WIDTH - BLOCK);
        y = clamp_position(y + 2 * dy, H1_PC_HEIGHT - BLOCK);
        if (draw_frame(pc, x, y) < 0) {
            fprintf(stderr, "%s\n", h1_pc_error());
            result = 1;
            break;
        }
        h1_pc_delay(16);
    }
    h1_pc_close(pc);
    return result;
}
