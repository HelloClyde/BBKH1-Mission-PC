#include "platform/bitmap.h"
#include "platform/runtime.h"
#include "platform/textures.h"
#include <stdlib.h>

/** 从原图数据中读取一个像素并统一为 ARGB，24 位颜色使用不透明 alpha。 */
static uint32_t bitmap_color(SdlGameRuntime *runtime, uint32_t address, unsigned depth)
{
    if (depth == 32)
        return native_read_u32(runtime, address);
    if (depth == 24)
        return 0xff000000u | native_read_u8(runtime, address) |
               (uint32_t)native_read_u8(runtime, address + 1) << 8 |
               (uint32_t)native_read_u8(runtime, address + 2) << 16;
    uint32_t color = native_read_u16(runtime, address);
    return 0xff000000u | ((color & 0xf800) << 8) | ((color & 0x7e0) << 5) | ((color & 31) << 3);
}

/** 解码一个原始图格；图格尾部保护像素按原渲染规则截断。 */
static uint32_t *bitmap_decode_tile(SdlGameRuntime *runtime, uint32_t address, uint32_t count,
                                    unsigned depth, unsigned flags)
{
    uint32_t *pixels = malloc((size_t)count * 4);
    if (!pixels) {
        runtime_fail(runtime, 0, "bitmap tile allocation");
        return NULL;
    }
    uint32_t written = 0;
    while (written < count) {
        unsigned run = flags & 2 ? native_read_u16(runtime, address)
                                 : 0x8000u | (count > 0x7fff ? 0x7fff : count);
        if (flags & 2)
            address += 2;
        unsigned length = run & 0x7fff;
        if (!length) {
            free(pixels);
            runtime_fail(runtime, 0, "invalid bitmap RLE");
            return NULL;
        }
        if (length > count - written)
            length = count - written;
        for (unsigned index = 0; index < length; ++index) {
            pixels[written++] = bitmap_color(runtime, address, depth);
            if (run & 0x8000)
                address += depth / 8;
        }
        if (!(run & 0x8000))
            address += depth / 8;
    }
    return pixels;
}

/** 用有效 alpha 合成真彩色像素，结果不经过 RGB565 量化。 */
static uint32_t bitmap_blend(uint32_t foreground, uint32_t background, unsigned alpha)
{
    uint32_t output = 0;
    for (unsigned shift = 0; shift < 24; shift += 8)
        output |=
            (((foreground >> shift & 255) * alpha + (background >> shift & 255) * (255 - alpha)) /
             255)
            << shift;
    return output;
}

/** 对一格的实际像素进行采样，独立处理逻辑裁剪和物理目标边界。 */
static void bitmap_raster_tile(SdlGameRuntime *runtime, const uint32_t *pixels, int texture_width,
                               int texture_height, int tile_x, int tile_y, int tile_width,
                               int tile_height, int x, int y, int width, int height, int source_x,
                               int source_y, int transparent, int color_key,
                               unsigned opacity_percent)
{
    int left = source_x > tile_x ? source_x : tile_x;
    int top = source_y > tile_y ? source_y : tile_y;
    int right = source_x + width < tile_x + tile_width ? source_x + width : tile_x + tile_width;
    int bottom =
        source_y + height < tile_y + tile_height ? source_y + height : tile_y + tile_height;
    int first_x = display_x(runtime, x + left - source_x);
    int first_y = display_y(runtime, y + top - source_y);
    int last_x = display_x(runtime, x + right - source_x);
    int last_y = display_y(runtime, y + bottom - source_y);
    int stride = display_width(runtime), rows = display_height(runtime);
    if (first_x < 0)
        first_x = 0;
    if (first_y < 0)
        first_y = 0;
    if (last_x > stride)
        last_x = stride;
    if (last_y > rows)
        last_y = rows;
    double step_x = (double)H1_PC_WIDTH * texture_width / ((double)stride * tile_width);
    double step_y = (double)H1_PC_HEIGHT * texture_height / ((double)rows * tile_height);
    double origin_x = (double)(source_x - x - tile_x) * texture_width / tile_width;
    double origin_y = (double)(source_y - y - tile_y) * texture_height / tile_height;
    for (int output_y = first_y; output_y < last_y; ++output_y) {
        int sample_y = (int)(origin_y + (output_y + 0.5) * step_y);
        if (sample_y < 0)
            sample_y = 0;
        if (sample_y >= texture_height)
            sample_y = texture_height - 1;
        for (int output_x = first_x; output_x < last_x; ++output_x) {
            int sample_x = (int)(origin_x + (output_x + 0.5) * step_x);
            if (sample_x < 0)
                sample_x = 0;
            if (sample_x >= texture_width)
                sample_x = texture_width - 1;
            uint32_t color = pixels[sample_y * texture_width + sample_x];
            if (transparent && color_key && (color & 0xffffff) == 0xff00ff)
                continue;
            unsigned alpha = (transparent ? color >> 24 : 255) * opacity_percent / 100;
            uint32_t *target = &runtime->active_pixels[output_y * stride + output_x];
            if (alpha == 255)
                *target = color & 0xffffff;
            else if (alpha)
                *target = bitmap_blend(color, *target, alpha);
        }
    }
}

/** 按图格遍历源区域，在原坐标不变的情况下绘制任意实际尺寸纹理。 */
void sdl_draw_bitmap(SdlGameRuntime *runtime, int x, int y, int width, int height, int source_x,
                     int source_y, uint32_t image_address, int transparent,
                     unsigned opacity_percent)
{
    int tile_width = native_read_u16(runtime, image_address);
    int tile_height = native_read_u16(runtime, image_address + 2);
    unsigned depth = native_read_u8(runtime, image_address + 4);
    unsigned flags = native_read_u8(runtime, image_address + 5);
    int sheet_width = flags & 4 ? native_read_u16(runtime, image_address + 8) : tile_width;
    int sheet_height = flags & 4 ? native_read_u16(runtime, image_address + 10) : tile_height;
    if (runtime->trace_log && width > 0 && height > 0 && (source_x >= sheet_width || source_y >= sheet_height ||
                              source_x + width <= 0 || source_y + height <= 0))
        fprintf(runtime->trace_log,
                "BITMAP_OUTSIDE resource=%u source=%d,%d size=%dx%d sheet=%dx%d at=%d,%d\n",
                sdl_texture_resource_id(runtime, image_address), source_x, source_y,
                width, height, sheet_width, sheet_height, x, y);
    if (tile_width <= 0 || tile_height <= 0 || tile_width > 4096 || tile_height > 4096 ||
        sheet_width <= 0 || sheet_height <= 0 || sheet_width % tile_width ||
        sheet_height % tile_height || (depth != 16 && depth != 24 && depth != 32) || width <= 0 ||
        height <= 0)
        return;
    if (opacity_percent > 100)
        opacity_percent = 100;
    int start_x = source_x > 0 ? source_x / tile_width : 0;
    int start_y = source_y > 0 ? source_y / tile_height : 0;
    int columns = sheet_width / tile_width, rows = sheet_height / tile_height;
    for (int row = start_y; row < rows && row * tile_height < source_y + height; ++row) {
        for (int column = start_x; column < columns && column * tile_width < source_x + width;
             ++column) {
            unsigned tile_index = row * columns + column;
            const TextureTile *replacement =
                sdl_texture_tile(runtime, image_address, tile_index, tile_width, tile_height);
            uint32_t *decoded = NULL;
            const uint32_t *pixels;
            int actual_width = tile_width, actual_height = tile_height;
            if (replacement) {
                pixels = replacement->pixels;
                actual_width = replacement->width;
                actual_height = replacement->height;
            } else {
                uint32_t address = image_address + 12;
                if (flags & 4)
                    address = image_address + native_read_u32(runtime, address + tile_index * 4);
                decoded =
                    bitmap_decode_tile(runtime, address, tile_width * tile_height, depth, flags);
                pixels = decoded;
            }
            bitmap_raster_tile(runtime, pixels, actual_width, actual_height, column * tile_width,
                               row * tile_height, tile_width, tile_height, x, y, width, height,
                               source_x, source_y, transparent, replacement == NULL,
                               opacity_percent);
            free(decoded);
        }
    }
}
