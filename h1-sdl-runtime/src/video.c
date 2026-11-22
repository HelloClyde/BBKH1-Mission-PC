#include "internal.h"

#include <string.h>

/* 高清场景与原界面共享窗口和输入视口，不另建窗口或绘制线程。 */
SDL_Renderer *h1_pc_renderer(H1Pc *pc)
{
    return pc ? pc->renderer : NULL;
}

/* 验证矩形的边界，避免用有符号加法处理任意宽高。 */
static bool valid_region(int x, int y, int w, int h)
{
    return x >= 0 && y >= 0 && x < H1_PC_WIDTH && y < H1_PC_HEIGHT && w > 0 &&
           w <= H1_PC_WIDTH - x && h > 0 && h <= H1_PC_HEIGHT - y;
}

/* 将调用方的紧密排列像素逐行拷入逻辑帧缓冲。 */
int h1_pc_blit(H1Pc *pc, int x, int y, int w, int h, const uint16_t *pixels)
{
    if (!pixels || !valid_region(x, y, w, h)) {
        return SDL_SetError("Invalid H1 blit region or pixels");
    }
    for (int row = 0; row < h; ++row) {
        memcpy(&pc->pixels[(y + row) * H1_PC_WIDTH + x], pixels + row * w,
               (size_t)w * sizeof(*pixels));
    }
    return 0;
}

/* 将逻辑帧缓冲中的矩形逐行复制到调用方的像素数组。 */
int h1_pc_read(H1Pc *pc, int x, int y, int w, int h, uint16_t *pixels)
{
    if (!pixels || !valid_region(x, y, w, h)) {
        return SDL_SetError("Invalid H1 read region or pixels");
    }
    for (int row = 0; row < h; ++row) {
        memcpy(pixels + row * w, &pc->pixels[(y + row) * H1_PC_WIDTH + x],
               (size_t)w * sizeof(*pixels));
    }
    return 0;
}

/* 只更新指定纹理区域，再将完整纹理绘制到窗口。 */
int h1_pc_present(H1Pc *pc, int x1, int y1, int x2, int y2)
{
    if (x1 == 0 && y1 == 0 && x2 == 0 && y2 == 0) {
        x2 = H1_PC_WIDTH - 1;
        y2 = H1_PC_HEIGHT - 1;
    }
    if (x1 < 0 || y1 < 0 || x1 > x2 || y1 > y2 || x2 >= H1_PC_WIDTH || y2 >= H1_PC_HEIGHT) {
        return SDL_SetError("Invalid H1 present region");
    }
    const SDL_Rect rect = {x1, y1, x2 - x1 + 1, y2 - y1 + 1};
    if (SDL_RenderSetLogicalSize(pc->renderer, H1_PC_WIDTH, H1_PC_HEIGHT) < 0 ||
        SDL_UpdateTexture(pc->texture, &rect, &pc->pixels[y1 * H1_PC_WIDTH + x1],
                          H1_PC_WIDTH * (int)sizeof(pc->pixels[0])) < 0 ||
        SDL_RenderClear(pc->renderer) < 0 ||
        SDL_RenderCopy(pc->renderer, pc->texture, NULL, NULL) < 0) {
        return -1;
    }
    SDL_RenderPresent(pc->renderer);
    return 0;
}

/* 呈现独立分辨率的真彩色画布，保留 SDL 的逻辑视口和输入映射。 */
int h1_pc_present_rgb(H1Pc *pc, const uint32_t *pixels, int width, int height, bool linear)
{
    if (!pc || !pixels || width <= 0 || height <= 0 || width > 16384 || height > 16384)
        return SDL_SetError("Invalid RGB presentation dimensions");
    if (!pc->rgb_texture || pc->rgb_width != width || pc->rgb_height != height) {
        SDL_DestroyTexture(pc->rgb_texture);
        pc->rgb_texture = SDL_CreateTexture(pc->renderer, SDL_PIXELFORMAT_RGB888,
                                            SDL_TEXTUREACCESS_STREAMING, width, height);
        pc->rgb_width = width;
        pc->rgb_height = height;
        if (!pc->rgb_texture)
            return -1;
        SDL_SetTextureBlendMode(pc->rgb_texture, SDL_BLENDMODE_NONE);
    }
    if (SDL_RenderSetLogicalSize(pc->renderer, width, height) < 0 ||
        SDL_SetTextureScaleMode(pc->rgb_texture,
                                linear ? SDL_ScaleModeLinear : SDL_ScaleModeNearest) < 0 ||
        SDL_UpdateTexture(pc->rgb_texture, NULL, pixels, width * 4) < 0 ||
        SDL_RenderClear(pc->renderer) < 0 ||
        SDL_RenderCopy(pc->renderer, pc->rgb_texture, NULL, NULL) < 0)
        return -1;
    SDL_RenderPresent(pc->renderer);
    return 0;
}
