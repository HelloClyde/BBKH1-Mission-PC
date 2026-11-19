/** 验证真实资源绑定、AI 覆盖优先级、可配置密度及数字字格裁剪。 */
#include "platform/runtime.h"
#include "platform/textures.h"
#include <direct.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(test) do { if (!(test)) { fprintf(stderr, "FAIL %d: %s\n", __LINE__, #test); return 1; } } while (0)

/** 按逻辑字格中心取样，检查 0 的孔洞及 8 的中间连笔没有混淆。 */
static uint32_t sample(const TextureTile *tile, unsigned slot, float x, float y)
{
    unsigned px = (unsigned)(x * tile->width / 8);
    unsigned py = (unsigned)((slot * 12 + y) * tile->height / 240);
    return tile->pixels[(size_t)py * tile->width + px] & 0xffffff;
}

/** 导出 C 渲染器的真实像素，预览图直接从此文件转换，不另写一套绘制算法。 */
static int export_preview(const TextureTile *tile)
{
    FILE *file = fopen("ui-digits-2k.ppm", "wb");
    if (!file) return 0;
    fprintf(file, "P6\n%u %u\n255\n", tile->width, tile->height);
    for (unsigned y = 0; y < tile->height; ++y)
        for (unsigned x = 0; x < tile->width; ++x) {
            uint32_t pixel = tile->pixels[(size_t)y * tile->width + x];
            unsigned char rgb[3] = {pixel >> 16, pixel >> 8, pixel};
            fwrite(rgb, 1, 3, file);
        }
    return fclose(file) == 0;
}

int main(void)
{
    _mkdir("ui-digits-probe-textures");
    FILE *old_ai = fopen("ui-digits-probe-textures/00017.h1tx", "wb");
    CHECK(old_ai);
    fputs("Invalid old AI digit texture must never be used", old_ai);
    fclose(old_ai);
    const unsigned resolutions[][2] = {{480, 272}, {1280, 720}, {2560, 1440}, {3840, 2160}};
    unsigned source_marker = 0;
    for (unsigned resolution = 0; resolution < 4; ++resolution) {
        SdlGameRuntime *runtime = &g_sdl_runtime;
        runtime->display.render_width = resolutions[resolution][0];
        runtime->display.render_height = resolutions[resolution][1];
        strcpy(runtime->display.texture_directory, "ui-digits-probe-textures");
        sdl_texture_source_register(17, (uint32_t)(uintptr_t)&source_marker);
        sdl_texture_bind_decoded(runtime, (uint32_t)(uintptr_t)&source_marker, 0x4321);
        const TextureTile *tile = sdl_texture_tile(runtime, 0x4321, 0, 8, 240);
        CHECK(tile && !runtime->runtime_failed);
        CHECK(tile->width == (resolutions[resolution][0] * 8 + 479) / 480);
        CHECK(tile->height == (resolutions[resolution][1] * 240 + 271) / 272);
        CHECK(sdl_texture_tile(runtime, 0x4321, 0, 8, 240) == tile);
        CHECK(sample(tile, 0, 4, 5.5f) == 0);
        CHECK(sample(tile, 10, 4, 5.5f) == 0x281400);
        CHECK((sample(tile, 8, 4, 5.5f) >> 16) > 200);
        CHECK((sample(tile, 18, 4, 5.5f) >> 16) > 200);
        unsigned antialiased = 0;
        for (unsigned slot = 0; slot < 20; ++slot) {
            unsigned ink = 0, background = 0;
            for (unsigned y = (slot * tile->height + 19) / 20;
                 y < (slot + 1) * tile->height / 20; ++y) {
                for (unsigned x = 0; x < tile->width; ++x) {
                    uint32_t pixel = tile->pixels[(size_t)y * tile->width + x];
                    CHECK((pixel >> 24) == 255);
                    unsigned red = pixel >> 16 & 255;
                    if (red > 200) ++ink;
                    if ((pixel & 0xffffff) == (slot < 10 ? 0 : 0x281400)) ++background;
                    if (slot < 10 && red && red < 255) ++antialiased;
                }
            }
            CHECK(ink > 3 && background > 3);
        }
        CHECK(antialiased > 20);
        if (resolution == 2) CHECK(export_preview(tile));
        sdl_texture_unbind_decoded(runtime, 0x4321);
        CHECK(!sdl_texture_tile(runtime, 0x4321, 0, 8, 240));
        sdl_textures_shutdown(runtime);
        printf("PASS C digits %ux%u: 20 glyphs, white/gold, antialias, cache, AI bypass\n",
               resolutions[resolution][0], resolutions[resolution][1]);
    }
    remove("ui-digits-probe-textures/00017.h1tx");
    _rmdir("ui-digits-probe-textures");
    return 0;
}
