#include "platform/fonts.h"
#include "platform/runtime.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#define GBK_MAP_COUNT (126u * 190u)
#define GLYPH_CACHE_BYTES (8u * 1024u * 1024u)

typedef struct FontGlyph {
    unsigned codepoint;
    int cell_width, cell_height, half_width;
    int width, height, offset_x, offset_y;
    unsigned char *coverage;
    struct FontGlyph *next;
} FontGlyph;

typedef struct FontState {
    int checked, available;
    unsigned char *font_data;
    uint16_t gbk_unicode[GBK_MAP_COUNT];
    stbtt_fontinfo font;
    FontGlyph *glyphs;
    size_t cached_bytes;
} FontState;

/** 只加载随包发布的固定字体和完整 GBK 映射；未带高清字体的旧包仍可运行。 */
static FontState *font_state(SdlGameRuntime *runtime)
{
    if (!runtime->fonts)
        runtime->fonts = calloc(1, sizeof(FontState));
    FontState *state = runtime->fonts;
    if (!state || state->checked)
        return state;
    state->checked = 1;
    FILE *font = fopen("data/fonts/NotoSansCJKsc-Regular.otf", "rb");
    FILE *map = fopen("data/fonts/gbk-unicode.bin", "rb");
    unsigned char header[8];
    if (!font || !map || fread(header, 1, 8, map) != 8 || memcmp(header, "H1GM", 4) ||
        header[4] != 1 || header[5] || header[6] || header[7] ||
        fread(state->gbk_unicode, 2, GBK_MAP_COUNT, map) != GBK_MAP_COUNT ||
        fgetc(map) != EOF || fseek(font, 0, SEEK_END))
        goto done;
    long bytes = ftell(font);
    if (bytes <= 0 || bytes > 32 * 1024 * 1024 || fseek(font, 0, SEEK_SET))
        goto done;
    state->font_data = malloc((size_t)bytes);
    if (!state->font_data || fread(state->font_data, 1, (size_t)bytes, font) != (size_t)bytes)
        goto done;
    state->available = stbtt_InitFont(&state->font, state->font_data, 0);
done:
    if (font)
        fclose(font);
    if (map)
        fclose(map);
    if (runtime->trace_log)
        fprintf(runtime->trace_log, "FONT_HD %s NotoSansCJKsc-Regular version=2.004\n",
                state->available ? "ready" : "fallback");
    return state;
}

/** 按完整双字节 GBK 表查 Unicode，保留 ASCII 的半宽字格与原文字节推进。 */
static unsigned glyph_codepoint(FontState *state, unsigned lead, unsigned trail)
{
    if (lead < 128)
        return lead;
    if (lead < 0x81 || lead > 0xfe || trail < 0x40 || trail > 0xfe || trail == 0x7f)
        return 0;
    unsigned column = trail - (trail < 0x7f ? 0x40 : 0x41);
    return state->gbk_unicode[(lead - 0x81) * 190 + column];
}

/** 淘汰最久未使用的字形，内存上限不随剧情文字总量增长。 */
static void font_evict_last(FontState *state)
{
    FontGlyph **link = &state->glyphs;
    while ((*link)->next)
        link = &(*link)->next;
    FontGlyph *glyph = *link;
    state->cached_bytes -= (size_t)glyph->width * glyph->height;
    free(glyph->coverage);
    free(glyph);
    *link = NULL;
}

/** 以字体 em 和统一基线光栅化；标点保持本来位置，不逐字拉伸或居中。 */
static FontGlyph *font_glyph(FontState *state, unsigned codepoint, int width, int height,
                              int half_width)
{
    for (FontGlyph **link = &state->glyphs; *link; link = &(*link)->next) {
        FontGlyph *glyph = *link;
        if (glyph->codepoint == codepoint && glyph->cell_width == width &&
            glyph->cell_height == height && glyph->half_width == half_width) {
            *link = glyph->next;
            glyph->next = state->glyphs;
            return state->glyphs = glyph;
        }
    }
    int index = stbtt_FindGlyphIndex(&state->font, (int)codepoint);
    if (!index)
        return NULL;
    FontGlyph *glyph = calloc(1, sizeof(*glyph));
    if (!glyph)
        return NULL;
    int ink_left = 0, ink_bottom = 0, ink_right = 0, ink_top = 0;
    stbtt_GetGlyphBox(&state->font, index, &ink_left, &ink_bottom, &ink_right, &ink_top);
    float origin_x = width * .03f;
    float scale_x = stbtt_ScaleForMappingEmToPixels(&state->font, width * .94f);
    if (half_width) {
        int advance, bearing;
        stbtt_GetGlyphHMetrics(&state->font, index, &advance, &bearing);
        int first = ink_left < 0 ? ink_left : 0;
        int last = ink_right > advance ? ink_right : advance;
        if (last > first) {
            scale_x = width * .94f / (last - first);
            origin_x -= first * scale_x;
        }
    }
    float scale_y = stbtt_ScaleForMappingEmToPixels(&state->font, height * .88f);
    float baseline = height * .77f;
    if (ink_top > 0)
        scale_y = fminf(scale_y, (baseline - 1) / ink_top);
    if (ink_bottom < 0)
        scale_y = fminf(scale_y, (height - baseline - 1) / -ink_bottom);
    int left, top, right, bottom;
    stbtt_GetGlyphBitmapBox(&state->font, index, scale_x, scale_y, &left, &top, &right, &bottom);
    *glyph = (FontGlyph){codepoint, width, height, half_width, right - left, bottom - top,
                        (int)floorf(origin_x) + left, (int)floorf(baseline) + top,
                        NULL, NULL};
    size_t bytes = (size_t)glyph->width * glyph->height;
    if (bytes > GLYPH_CACHE_BYTES) {
        free(glyph);
        return NULL;
    }
    if (bytes) {
        glyph->coverage = malloc(bytes);
        if (!glyph->coverage) {
            free(glyph);
            return NULL;
        }
        stbtt_MakeGlyphBitmap(&state->font, glyph->coverage, glyph->width, glyph->height,
                             glyph->width, scale_x, scale_y, index);
    }
    while (state->glyphs && state->cached_bytes + bytes > GLYPH_CACHE_BYTES)
        font_evict_last(state);
    glyph->next = state->glyphs;
    state->glyphs = glyph;
    state->cached_bytes += bytes;
    return glyph;
}

/** 使用覆盖率合成当前前景色，保留透明文字下面的场景细节。 */
static uint32_t font_blend(uint32_t foreground, uint32_t background, unsigned alpha)
{
    uint32_t pixel = 0;
    for (unsigned shift = 0; shift < 24; shift += 8)
        pixel |= (((foreground >> shift & 255) * alpha +
                   (background >> shift & 255) * (255 - alpha) + 127) / 255) << shift;
    return pixel;
}

/** 只改变物理像素，字体宽度、透明模式、GBK 字节数和游戏点击布局均保持原约定。 */
int sdl_font_draw_glyph(SdlGameRuntime *runtime, int x, int y, unsigned lead,
                        unsigned trail, int transparent)
{
    if (display_width(runtime) <= H1_PC_WIDTH && display_height(runtime) <= H1_PC_HEIGHT)
        return 0;
    FontState *state = font_state(runtime);
    if (!state || !state->available)
        return 0;
    unsigned codepoint = glyph_codepoint(state, lead, trail);
    int logical_width = lead < 128 ? runtime->font_height / 2 : runtime->font_height;
    int left = display_x(runtime, x), top = display_y(runtime, y);
    int width = display_x(runtime, x + logical_width) - left;
    int height = display_y(runtime, y + runtime->font_height) - top;
    if (width <= 0 || height <= 0 || !codepoint)
        return 0;
    FontGlyph *glyph = font_glyph(state, codepoint, width, height, lead < 128);
    if (!glyph)
        return 0;
    int stride = display_width(runtime), rows = display_height(runtime);
    for (int row = 0; row < height; ++row) {
        if (top + row < 0 || top + row >= rows)
            continue;
        for (int column = 0; column < width; ++column) {
            if (left + column < 0 || left + column >= stride)
                continue;
            uint32_t *pixel = &runtime->active_pixels[(top + row) * stride + left + column];
            if (!transparent)
                *pixel = runtime->background_color | (runtime->gpu_overlay ? 0xff000000u : 0);
            int gx = column - glyph->offset_x, gy = row - glyph->offset_y;
            if (gx >= 0 && gx < glyph->width && gy >= 0 && gy < glyph->height) {
                unsigned alpha = glyph->coverage[gy * glyph->width + gx];
                unsigned output_alpha = alpha + ((*pixel >> 24) * (255 - alpha) + 127) / 255;
                *pixel = font_blend(runtime->foreground_color, *pixel, alpha) |
                         (runtime->gpu_overlay ? output_alpha << 24 : 0);
            }
        }
    }
    return 1;
}

/** 与宿主画布生命周期一致地释放字体状态。 */
void sdl_fonts_shutdown(SdlGameRuntime *runtime)
{
    FontState *state = runtime->fonts;
    if (!state)
        return;
    while (state->glyphs)
        font_evict_last(state);
    free(state->font_data);
    free(state);
    runtime->fonts = NULL;
}
