#ifndef H1_PC_H
#define H1_PC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define H1_PC_WIDTH 480
#define H1_PC_HEIGHT 272

typedef struct H1Pc H1Pc;
struct SDL_Renderer;
/* 提供同一窗口的 SDL 绘制器，供原生高清合成使用；所有调用限主线程。 */
struct SDL_Renderer *h1_pc_renderer(H1Pc *pc);
/* Return the live window ID, including when an Android activity reopens in one process. */
uint32_t h1_pc_window_id(const H1Pc *pc);
typedef struct SDL_RWops H1PcFile;
union SDL_Event;

/* 键值与 H1 SDK 的事件矩阵编号一致。 */
typedef enum {
    H1_PC_KEY_NONE,
    H1_PC_KEY_Q,
    H1_PC_KEY_W,
    H1_PC_KEY_E,
    H1_PC_KEY_R,
    H1_PC_KEY_T,
    H1_PC_KEY_Y,
    H1_PC_KEY_U,
    H1_PC_KEY_A,
    H1_PC_KEY_S,
    H1_PC_KEY_D,
    H1_PC_KEY_F,
    H1_PC_KEY_G,
    H1_PC_KEY_H,
    H1_PC_KEY_J,
    H1_PC_KEY_PAGE_UP,
    H1_PC_KEY_Z,
    H1_PC_KEY_X,
    H1_PC_KEY_C,
    H1_PC_KEY_V,
    H1_PC_KEY_B,
    H1_PC_KEY_N,
    H1_PC_KEY_PAGE_DOWN,
    H1_PC_KEY_SPACE,
    H1_PC_KEY_ESCAPE,
    H1_PC_KEY_ENTER,
    H1_PC_KEY_LEFT_ALT,
    H1_PC_KEY_DOWN,
    H1_PC_KEY_RIGHT_ALT,
    H1_PC_KEY_I,
    H1_PC_KEY_O,
    H1_PC_KEY_P,
    H1_PC_KEY_K,
    H1_PC_KEY_L,
    H1_PC_KEY_SYMBOL,
    H1_PC_KEY_RIGHT,
    H1_PC_KEY_M,
    H1_PC_KEY_UP,
    H1_PC_KEY_DELETE,
    H1_PC_KEY_CONFIRM,
    H1_PC_KEY_LEFT,
    H1_PC_KEY_BACK,
    H1_PC_KEY_SHIFT,
    H1_PC_KEY_FN,
    H1_PC_KEY_POWER,
    H1_PC_KEY_TAB, /* PC-only shortcut, appended to preserve every original key value. */
    H1_PC_KEY_COUNT
} H1PcKey;

typedef enum { H1_PC_EVENT_KEY_DOWN, H1_PC_EVENT_KEY_UP, H1_PC_EVENT_QUIT } H1PcEventType;

typedef struct {
    H1PcEventType type;
    H1PcKey key;
} H1PcEvent;

typedef enum { H1_PC_SEEK_SET, H1_PC_SEEK_CUR, H1_PC_SEEK_END } H1PcSeek;

/* 在主线程打开一个 SDL 窗口，scale 是初始整数放大倍数。失败返回 NULL。 */
H1Pc *h1_pc_open(const char *title, int scale);
/* 指定初始窗口尺寸，供可配置显示前端使用。 */
H1Pc *h1_pc_open_window(const char *title, int width, int height);
/* 直接呈现实际分辨率 RGB888 画布；SDL 视口坐标随画布尺寸更新。 */
int h1_pc_present_rgb(H1Pc *pc, const uint32_t *pixels, int width, int height, bool linear);
/* 释放窗口、音频和状态，允许传入 NULL。 */
void h1_pc_close(H1Pc *pc);
/* 获取当前线程最近一次 SDL 错误的文本。 */
const char *h1_pc_error(void);

/* 按行写入紧密排列的 RGB565 像素。矩形须完全位于逻辑屏幕内。 */
int h1_pc_blit(H1Pc *pc, int x, int y, int w, int h, const uint16_t *pixels);
/* 读回逻辑帧缓冲中指定矩形的 RGB565 像素。 */
int h1_pc_read(H1Pc *pc, int x, int y, int w, int h, uint16_t *pixels);
/* 提交闭区间矩形。与 H1 一样，四个坐标全为零时提交全屏。 */
int h1_pc_present(H1Pc *pc, int x1, int y1, int x2, int y2);

/* 消费一条有效事件并更新状态。每帧调用直至返回 false。 */
bool h1_pc_poll_event(H1Pc *pc, H1PcEvent *event);
/* 供保留 SDL_TEXTINPUT 的模态界面处理单条原始事件；与常规轮询共享输入状态。 */
bool h1_pc_handle_event(H1Pc *pc, const union SDL_Event *input, H1PcEvent *event);
/* 按事件矩阵编号查询键的持续状态。 */
bool h1_pc_key_down(const H1Pc *pc, H1PcKey key);
/* 按 H1 V1.41 GUI+0x9D8 使用的原生键码查询，合并共享键码。 */
bool h1_pc_native_key_down(const H1Pc *pc, unsigned code);
/* Follow the game's current attack/skill/potion bindings on controllers and touch. */
void h1_pc_set_action_keys(H1Pc *pc, const unsigned native_codes[4]);

/* Android virtual controls have their own input source, separate from physical devices. */
enum {
    H1_TOUCH_UP=1u, H1_TOUCH_DOWN=2u, H1_TOUCH_LEFT=4u, H1_TOUCH_RIGHT=8u,
    H1_TOUCH_ATTACK=16u, H1_TOUCH_SKILL=32u, H1_TOUCH_CONFIRM=64u,
    H1_TOUCH_BACK=128u, H1_TOUCH_MAP=256u, H1_TOUCH_ALL=511u
};
/* Thread-safe complete touch state; consumed by the existing SDL event loop. */
int h1_pc_queue_touch(uint32_t mask);
/* Last consumed touch state, for input diagnostics; never reads game memory off-thread. */
uint32_t h1_pc_touch_mask(void);

/* 返回打开运行时之后经过的单调毫秒数。 */
uint64_t h1_pc_ticks_ms(const H1Pc *pc);
/* 将经过的毫秒换算成 H1 的 80 Hz 计数。 */
uint32_t h1_pc_ticks_80hz(const H1Pc *pc);
/* 让出当前线程至少指定的毫秒数。 */
void h1_pc_delay(uint32_t ms);

/* 打开有符号 16 位 PCM 输出，支持单声道或立体声。 */
int h1_pc_audio_open(H1Pc *pc, int sample_rate, unsigned channels);
/* 将原生字节序、交错排列的 PCM 帧追加到 SDL 音频队列。 */
int h1_pc_audio_queue(H1Pc *pc, const int16_t *samples, size_t frames);
/* 返回仍在 SDL 队列中等待提交的 PCM 帧数。 */
size_t h1_pc_audio_queued(const H1Pc *pc);
/* 丢弃尚在 SDL 队列中的 PCM 帧。 */
void h1_pc_audio_clear(H1Pc *pc);

/* 按标准 fopen 模式打开 UTF-8 主机路径，失败返回 NULL。 */
H1PcFile *h1_pc_file_open(const char *path, const char *mode);
/* 关闭文件并返回 SDL 的关闭结果。 */
int h1_pc_file_close(H1PcFile *file);
/* 读取最多 count 个元素，返回完整读到的元素数。 */
size_t h1_pc_file_read(H1PcFile *file, void *data, size_t size, size_t count);
/* 写入最多 count 个元素，返回完整写入的元素数。 */
size_t h1_pc_file_write(H1PcFile *file, const void *data, size_t size, size_t count);
/* 移动文件位置，返回新的绝对偏移，失败返回 -1。 */
int64_t h1_pc_file_seek(H1PcFile *file, int64_t offset, H1PcSeek origin);

#endif
