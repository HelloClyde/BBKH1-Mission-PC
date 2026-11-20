#include "platform/runtime.h"
#include "platform/fonts.h"
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(test) do { if (!(test)) { fprintf(stderr, "FAIL font line %d: %s\n", __LINE__, #test); return 1; } } while (0)

/** 通过真实图形服务绘制混合 GBK/ASCII 文本，检查字格推进和颜色契约。 */
static int check_resolution(int width, int height)
{
    SdlGameRuntime *runtime = &g_sdl_runtime;
    runtime->display.render_width = width;
    runtime->display.render_height = height;
    size_t count = (size_t)width * height;
    uint32_t *guarded = malloc((count + 2) * sizeof(uint32_t));
    CHECK(guarded);
    guarded[0] = guarded[count + 1] = 0xdeadbeef;
    runtime->active_pixels = runtime->canvas_pixels[0] = guarded + 1;
    for (size_t i = 0; i < count; ++i)
        runtime->active_pixels[i] = 0x123456;
    runtime->font_height = runtime->canvas_fonts[0] = 16;
    runtime->foreground_color = runtime->canvas_foreground[0] = 0xffffff;
    runtime->background_color = runtime->canvas_background[0] = 0;
    const unsigned char mixed[] = {0xb9, 0xe2, 'A', 0xc3, 0xf7, 0}; /* 光A明 */
    const uint32_t arguments[12] = {10, 10, (uint32_t)(uintptr_t)mixed, 0, 1};
    runtime->service_arguments = arguments;
    uint32_t result = 0;
    CHECK(sdl_graphics_dispatch(runtime, 0x914, &result));
    unsigned ink = 0, partial = 0;
    int left = display_x(runtime, 10), top = display_y(runtime, 10);
    int right = display_x(runtime, 50), bottom = display_y(runtime, 26);
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x) {
            uint32_t pixel = runtime->active_pixels[(size_t)y * width + x];
            if (x < left || x >= right || y < top || y >= bottom)
                CHECK(pixel == 0x123456);
            else if (pixel != 0x123456) {
                ++ink;
                partial += pixel != 0xffffff;
            }
        }
    CHECK(ink > 100 && partial > 30);
    /* Transparent rendering preserves the scene under glyph holes and whitespace. */
    CHECK(runtime->active_pixels[(size_t)top * width + left] == 0x123456);
    /* Opaque text paints only its original half-width ASCII cell. */
    CHECK(sdl_font_draw_glyph(runtime, 60, 10, 'g', 0, 0));
    CHECK(runtime->active_pixels[(size_t)top * width + display_x(runtime, 60)] == 0);
    CHECK(runtime->active_pixels[(size_t)top * width + display_x(runtime, 68)] == 0x123456);
    for (int x = display_x(runtime, 60); x < display_x(runtime, 68); ++x)
        CHECK(runtime->active_pixels[(size_t)(bottom-1) * width + x] == 0);
    /* Punctuation remains at the lower end of the em box, not enlarged to a full glyph. */
    CHECK(sdl_font_draw_glyph(runtime, 80, 10, 0xa3, 0xac, 1));
    unsigned punctuation_top = 0, punctuation_bottom = 0;
    for (int y = top; y < bottom; ++y)
        for (int x = display_x(runtime, 80); x < display_x(runtime, 96); ++x)
            if (runtime->active_pixels[(size_t)y * width + x] != 0x123456) {
                if (y < (top + bottom) / 2) ++punctuation_top;
                else ++punctuation_bottom;
            }
    CHECK(punctuation_bottom > 0 && punctuation_top == 0);
    /* Proportional-font W must fit the original fixed half-width cell without clipping. */
    CHECK(sdl_font_draw_glyph(runtime, 110, 10, 'W', 0, 0));
    int last = display_x(runtime, 118) - 1;
    for (int y = top; y < bottom; ++y)
        CHECK(runtime->active_pixels[(size_t)y * width + last] != 0xffffff);
    CHECK(sdl_font_draw_glyph(runtime, 130, 10, ' ', 0, 1));
    for (int y = top; y < bottom; ++y)
        for (int x = display_x(runtime, 130); x < display_x(runtime, 138); ++x)
            CHECK(runtime->active_pixels[(size_t)y * width + x] == 0x123456);
    CHECK(sdl_font_draw_glyph(runtime, -6, -6, 0xb9, 0xe2, 1));
    CHECK(sdl_font_draw_glyph(runtime, 479, 271, 0xc3, 0xf7, 0));
    CHECK(guarded[0] == 0xdeadbeef && guarded[count + 1] == 0xdeadbeef);
    CHECK(!runtime->runtime_failed);
    printf("PASS HD font %dx%d mixed GBK/ASCII ink=%u antialias=%u, punctuation, opaque/transparent, clipping\n", width, height, ink, partial);
    free(guarded);
    runtime->active_pixels = runtime->canvas_pixels[0] = NULL;
    return 0;
}

/** 覆盖两种实际分辨率、非整数缩放和旧点阵回退边界。 */
int main(void)
{
    CHECK(check_resolution(960, 544) == 0);
    CHECK(check_resolution(2560, 1440) == 0);
    sdl_fonts_shutdown(&g_sdl_runtime);
    CHECK(!g_sdl_runtime.fonts);
    g_sdl_runtime.display.render_width = 480;
    g_sdl_runtime.display.render_height = 272;
    CHECK(!sdl_font_draw_glyph(&g_sdl_runtime, 0, 0, 'A', 0, 1));
    return 0;
}
