#include "platform/runtime.h"
SdlGameRuntime g_sdl_runtime;
#include <stdlib.h>
#include <string.h>

#define CHECK(test) do { if (!(test)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #test); return 1; } } while (0)

static uint32_t call(SdlGameRuntime *m, unsigned off, uint32_t a, uint32_t b,
                     uint32_t c, uint32_t d, uint32_t e, uint32_t f)
{
    uint32_t result = 0;
    const uint32_t arguments[12] = {a,b,c,d,e,f};
    m->service_arguments = arguments;
    if (!sdl_graphics_dispatch(m, off, &result)) m->runtime_failed = 1;
    return result;
}

static unsigned count_color(const uint32_t *frame, int x, int y, int w, int h,
                            uint32_t color)
{
    unsigned count = 0;
    for (int row = y; row < y + h; ++row)
        for (int col = x; col < x + w; ++col)
            if (frame[row * 480 + col] == color) ++count;
    return count;
}

int main(void)
{
    SdlGameRuntime m = {0};
    m.active_pixels = m.canvas_pixels[0] = calloc(480 * 272, sizeof(uint32_t));
    CHECK(m.active_pixels);
    m.canvas_fonts[0] = 12;
    uint32_t canvas = call(&m, 0x898, 0, 0, 0, 0, 0, 0);
    CHECK(canvas != 0);

    /* The original toast uses +8FC for black background and +900 for white text. */
    call(&m, 0x8fc, 0, canvas, 0, 0, 0, 0);
    call(&m, 0x900, 0xffffff, canvas, 0, 0, 0, 0);
    CHECK(m.canvas_background[canvas] == 0 && m.canvas_foreground[canvas] == 0xffffff);
    const uint8_t city[] = {0xb9, 0xe2, 0xc3, 0xf7, 0xb3, 0xc7, 0}; /* 光明城 */
    uint32_t city_address=(uint32_t)(uintptr_t)city;
    call(&m, 0x8e4, 216, 34, 263, 61, 0, canvas);
    call(&m, 0x910, 222, 42, city_address, canvas, 0, 0);
    unsigned city_white = count_color(m.canvas_pixels[canvas], 222, 42, 36, 12, 0xffffff);
    CHECK(city_white > 30 && city_white < 400);
    CHECK(count_color(m.canvas_pixels[canvas], 222, 42, 36, 12, 0) > 30);

    /* A second context must keep its own COLORREF-to-RGB colors. */
    call(&m, 0x8fc, 0xff0000, 0, 0, 0, 0, 0); /* blue */
    call(&m, 0x900, 0x0000ff, 0, 0, 0, 0, 0); /* red */
    CHECK(m.canvas_background[0] == 0x0000ff && m.canvas_foreground[0] == 0xff0000);
    CHECK(m.canvas_background[canvas] == 0 && m.canvas_foreground[canvas] == 0xffffff);
    const char letter[] = "A";
    call(&m, 0x8e4, 10, 10, 15, 21, 0xff0000, 0);
    call(&m, 0x914, 10, 10, (uint32_t)(uintptr_t)letter, 0, 2, 0); /* opaque */
    CHECK(count_color(m.canvas_pixels[0], 10, 10, 6, 12, 0xff0000) > 5);
    CHECK(count_color(m.canvas_pixels[0], 10, 10, 6, 12, 0x0000ff) > 5);
    CHECK(!m.runtime_failed);
    printf("PASS foreground/background contracts, independent canvases, GUI+910 and GUI+914; city glyph pixels=%u\n", city_white);
    for (unsigned i=0;i<64;i++) free(m.canvas_pixels[i]);
    return 0;
}
