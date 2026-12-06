#include "internal.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

/* Windows优先较新的上传路径；显式SDL驱动提示优先，失败则保留原驱动回退。 */
static SDL_Renderer *create_renderer(SDL_Window *window)
{
#ifdef _WIN32
    const char *video=SDL_GetCurrentVideoDriver();
    if (video && !strcmp(video,"windows") && !SDL_GetHint(SDL_HINT_RENDER_DRIVER)) {
        for (int index=0;index<SDL_GetNumRenderDrivers();++index) {
            SDL_RendererInfo info={0};
            if (SDL_GetRenderDriverInfo(index,&info)==0 && !strcmp(info.name,"direct3d11")) {
                SDL_Renderer *renderer=SDL_CreateRenderer(window,index,SDL_RENDERER_ACCELERATED|SDL_RENDERER_TARGETTEXTURE);
                if (renderer) return renderer;
            }
        }
    }
#endif
    return SDL_CreateRenderer(window,-1,0);
}

/* 初始化主机子系统，建立已清屏的 RGB565 窗口。 */
H1Pc *h1_pc_open(const char *title, int scale)
{
    if (scale <= 0 || scale > INT_MAX / H1_PC_WIDTH) {
        SDL_SetError("Invalid H1 window scale");
        return NULL;
    }
    return h1_pc_open_window(title, H1_PC_WIDTH * scale, H1_PC_HEIGHT * scale);
}

/* 窗口尺寸独立于游戏逻辑坐标；SDL 负责缩放、留边及鼠标逆映射。 */
H1Pc *h1_pc_open_window(const char *title, int width, int height)
{
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384) {
        SDL_SetError("Invalid H1 window dimensions");
        return NULL;
    }

    SDL_SetMainReady();
    if (SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_TIMER) < 0) {
        return NULL;
    }

    H1Pc *pc = calloc(1, sizeof(*pc));
    if (!pc) {
        SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_TIMER);
        SDL_OutOfMemory();
        return NULL;
    }

    Uint32 window_flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
#ifdef __ANDROID__
    /* SDL's resizable-window orientation otherwise overrides the Java manifest. */
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    window_flags = SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_ALLOW_HIGHDPI;
#endif
    pc->window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width,
                                  height, window_flags);
    if (pc->window) {
        pc->renderer = create_renderer(pc->window);
    }
    if (pc->renderer) {
        pc->texture = SDL_CreateTexture(pc->renderer, SDL_PIXELFORMAT_RGB565,
                                        SDL_TEXTUREACCESS_STREAMING, H1_PC_WIDTH, H1_PC_HEIGHT);
    }
    if (!pc->texture || SDL_RenderSetLogicalSize(pc->renderer, H1_PC_WIDTH, H1_PC_HEIGHT) < 0 ||
        SDL_SetTextureScaleMode(pc->texture, SDL_ScaleModeNearest) < 0 ||
        h1_pc_present(pc, 0, 0, 0, 0) < 0) {
        char error[512];
        SDL_strlcpy(error, SDL_GetError(), sizeof(error));
        h1_pc_close(pc);
        SDL_SetError("%s", error);
        return NULL;
    }

    pc->start_ms = SDL_GetTicks64();
    pc->input_focused = true;
    if (h1_touch_bind(pc)<0) {
        h1_pc_close(pc);
        return NULL;
    }
    h1_controllers_open(pc);
    return pc;
}

/* 按 SDL 对象的依赖顺序释放运行时。 */
void h1_pc_close(H1Pc *pc)
{
    if (!pc) {
        return;
    }
    h1_touch_unbind(pc);
    h1_controllers_close(pc);
    if (pc->audio) {
        SDL_CloseAudioDevice(pc->audio);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    if (pc->renderer) {
        SDL_DestroyTexture(pc->rgb_texture);
        SDL_DestroyRenderer(pc->renderer);
    }
    if (pc->window) {
        SDL_DestroyWindow(pc->window);
    }
    free(pc);
    SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_TIMER);
}

/* 每次窗口重建后查询当前 ID，避免把输入发给已经关闭的窗口。 */
uint32_t h1_pc_window_id(const H1Pc *pc)
{
    return pc && pc->window ? SDL_GetWindowID(pc->window) : 0;
}

/* 返回 SDL 保存在当前线程上的诊断消息。 */
const char *h1_pc_error(void)
{
    return SDL_GetError();
}

/* 用单调时钟计量运行时已打开的时间。 */
uint64_t h1_pc_ticks_ms(const H1Pc *pc)
{
    return SDL_GetTicks64() - pc->start_ms;
}

/* 把毫秒向下取整为 80 Hz 的 32 位 tick。 */
uint32_t h1_pc_ticks_80hz(const H1Pc *pc)
{
    uint64_t ms = h1_pc_ticks_ms(pc);
    return (uint32_t)((ms / 1000) * 80 + (ms % 1000) * 80 / 1000);
}

/* 在游戏帧间交还主线程的执行时间。 */
void h1_pc_delay(uint32_t ms)
{
    SDL_Delay(ms);
}
