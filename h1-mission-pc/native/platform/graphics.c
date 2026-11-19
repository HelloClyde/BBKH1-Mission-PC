#include "platform/runtime.h"
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
/** 读取图形服务显式参数序列中的指定参数。 */
static uint32_t service_argument(SdlGameRuntime *runtime, unsigned index)
{
    return runtime->service_arguments[index];
}
/** 把 H1 BGR 颜色转换为宿主 RGB 像素。 */
static uint32_t color_bgr_to_rgb(uint32_t bgr_color)
{
    return (bgr_color & 255) << 16 | (bgr_color & 0xff00) | (bgr_color >> 16 & 255);
}
/** 裁剪后向当前画布写入一个像素。 */
static void plot_pixel(SdlGameRuntime *runtime, int x, int y, uint32_t color)
{
    if (x >= 0 && x < 480 && y >= 0 && y < 272)
        runtime->active_pixels[y * 480 + x] = color;
}
/** 用指定颜色填充矩形，边界由像素写入函数裁剪。 */
static void fill_rectangle(SdlGameRuntime *runtime, int x, int y, int width, int height,
                           uint32_t color)
{
    for (int row = 0; row < height; row++)
        for (int column = 0; column < width; column++)
            plot_pixel(runtime, x + column, y + row, color);
}
/** 使用整数 Bresenham 算法绘制包含两端点的线段。 */
static void draw_line(SdlGameRuntime *runtime, int x, int y, int x2, int y2, uint32_t color)
{
    int delta_x = abs(x2 - x), step_x = x < x2 ? 1 : -1, delta_y = -abs(y2 - y),
        step_y = y < y2 ? 1 : -1, error = delta_x + delta_y;
    for (;;) {
        plot_pixel(runtime, x, y, color);
        if (x == x2 && y == y2)
            break;
        int twice_error = 2 * error;
        if (twice_error >= delta_y) {
            error += delta_y;
            x += step_x;
        }
        if (twice_error <= delta_x) {
            error += delta_x;
            y += step_y;
        }
    }
}
/** 先复制源画布快照再搬移矩形，支持同一画布内重叠复制。 */
static void canvas_copy_region(SdlGameRuntime *runtime, uint32_t source_canvas, int destination_x,
                               int destination_y, int width, int height, int source_x, int source_y)
{
    if (source_canvas >= 64 || !runtime->canvas_pixels[source_canvas]) {
        runtime_fail(runtime, 0, "invalid source canvas");
        return;
    }
    uint32_t *source_snapshot = malloc(480 * 272 * 4);
    if (!source_snapshot)
        return;
    memcpy(source_snapshot, runtime->canvas_pixels[source_canvas], 480 * 272 * 4);
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            if (source_x + x >= 0 && source_x + x < 480 && source_y + y >= 0 && source_y + y < 272)
                plot_pixel(runtime, destination_x + x, destination_y + y,
                           source_snapshot[(source_y + y) * 480 + source_x + x]);
    free(source_snapshot);
}
/** 将当前 RGB 画布转为 RGB565，通过 SDL 宿主呈现。 */
void sdl_present_frame(SdlGameRuntime *runtime)
{
    uint16_t rgb565_pixels[480 * 272];
    for (int pixel_index = 0; pixel_index < 480 * 272; pixel_index++) {
        uint32_t color = runtime->active_pixels[pixel_index];
        rgb565_pixels[pixel_index] =
            (uint16_t)((color >> 8 & 0xf800) | (color >> 5 & 0x7e0) | (color >> 3 & 31));
    }
    h1_pc_blit(runtime->host, 0, 0, 480, 272, rgb565_pixels);
    h1_pc_present(runtime->host, 0, 0, 0, 0);
}
/** 按小端读取原位图格式的 24 位颜色。 */
static uint32_t native_read_u24(SdlGameRuntime *runtime, uint32_t address)
{
    return native_read_u8(runtime, address) | (uint32_t)native_read_u8(runtime, address + 1) << 8 |
           (uint32_t)native_read_u8(runtime, address + 2) << 16;
}
/** 按 GBK 字节解析汉字与 ASCII，按前景色和背景色绘制字模。 */
static void draw_gbk_text(SdlGameRuntime *runtime, int x, int y, uint32_t text_address,
                          int transparent)
{
    static FILE *font_gbk, *font_ascii, *font_gbk16;
    if (!font_gbk)
        font_gbk = fopen("data/HZK_LIB.BIN", "rb");
    if (!font_ascii)
        font_ascii = fopen("data/ascii.bin", "rb");
    if (!font_gbk16)
        font_gbk16 = fopen("data/cjk16.bin", "rb");
    for (unsigned lead_byte = native_read_u8(runtime, text_address); lead_byte;
         lead_byte = native_read_u8(runtime, text_address)) {
        unsigned height = runtime->font_height, width = height / 2, stride = (width + 7) / 8;
        uint8_t glyph[72] = {0};
        if (lead_byte >= 128) {
            unsigned trail_byte = native_read_u8(runtime, text_address + 1),
                     glyph_index =
                         lead_byte * 190 + trail_byte - (trail_byte < 128 ? 0x5ffe : 0x5fff);
            width = height;
            stride = (width + 7) / 8;
            FILE *font_file = height == 16 ? font_gbk16 : font_gbk;
            long glyph_base = height == 12 ? 0x1a84b0 : 0;
            if (font_file) {
                fseek(font_file, glyph_base + glyph_index * stride * height, SEEK_SET);
                fread(glyph, 1, stride * height, font_file);
            }
            text_address += 2;
        } else {
            unsigned glyph_bytes = height == 12   ? 12
                                   : height == 16 ? 16
                                                  : 48,
                     glyph_base = height == 12   ? 0
                                  : height == 16 ? 3072
                                                 : 7168;
            if (font_ascii) {
                fseek(font_ascii, glyph_base + lead_byte * glyph_bytes, SEEK_SET);
                fread(glyph, 1, glyph_bytes, font_ascii);
            }
            text_address++;
        }
        for (unsigned row = 0; row < height; row++)
            for (unsigned column = 0; column < width; column++) {
                int pixel_is_set = glyph[row * stride + column / 8] & (0x80 >> (column % 8));
                if (pixel_is_set || !transparent)
                    plot_pixel(runtime, x + column, y + row,
                               pixel_is_set ? runtime->foreground_color
                                            : runtime->background_color);
            }
        x += width;
    }
}
/** 显示 SDL 文字输入框；确认时按 GBK 字节容量写回游戏缓冲区。 */
uint32_t sdl_text_input_dialog(SdlGameRuntime *runtime, uint32_t title, uint32_t destination,
                               uint32_t capacity)
{
    char input_gbk[256];
    if (capacity > 250)
        capacity = 250;
    uint32_t *saved_pixels = malloc(480 * 272 * 4);
    if (!saved_pixels)
        return 0;
    memcpy(saved_pixels, runtime->canvas_pixels[0], 480 * 272 * 4);
    runtime->active_pixels = runtime->canvas_pixels[0];
    snprintf(input_gbk, sizeof(input_gbk), "%.*s", (int)capacity,
             (char *)native_pointer(runtime, destination, capacity + 1));
    SDL_StartTextInput();
    SDL_Rect input_rectangle = {100, 125, 280, 28};
    SDL_SetTextInputRect(&input_rectangle);
    uint32_t result = 0;
    while (!runtime->quit_requested) {
        memcpy(runtime->active_pixels, saved_pixels, 480 * 272 * 4);
        fill_rectangle(runtime, 75, 85, 330, 100, 0x3a260f);
        fill_rectangle(runtime, 92, 120, 296, 32, 0x111111);
        runtime->font_height = 16;
        runtime->foreground_color = 0xffffff;
        runtime->background_color = 0x111111;
        draw_gbk_text(runtime, 95, 95, title, 1);
        memcpy(native_pointer(runtime, 0x80009000, 256), input_gbk, strlen(input_gbk) + 1);
        draw_gbk_text(runtime, 100, 128, 0x80009000, 1);
        sdl_present_frame(runtime);
        sdl_pump_events(runtime);
        SDL_Event event;
        if (!SDL_WaitEventTimeout(&event, 16))
            continue;
        if (event.type == SDL_QUIT) {
            runtime->quit_requested = 1;
            break;
        }
        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                break;
            if (event.key.keysym.scancode == SDL_SCANCODE_RETURN) {
                result = 1;
                break;
            }
            if (event.key.keysym.scancode == SDL_SCANCODE_BACKSPACE) {
                size_t text_length = strlen(input_gbk), byte_index = 0, last_character = 0;
                while (byte_index < text_length) {
                    last_character = byte_index;
                    byte_index += (uint8_t)input_gbk[byte_index] >= 128 ? 2 : 1;
                }
                input_gbk[last_character] = 0;
            }
        }
        if (event.type == SDL_TEXTINPUT) {
            char *converted_gbk = text_utf8_to_gbk(event.text.text);
            if (converted_gbk) {
                if (strlen(input_gbk) + strlen(converted_gbk) <= capacity)
                    strcat(input_gbk, converted_gbk);
                free(converted_gbk);
            }
        }
    }
    if (result)
        memcpy(native_pointer(runtime, destination, capacity + 1), input_gbk,
               strlen(input_gbk) + 1);
    SDL_StopTextInput();
    memcpy(runtime->canvas_pixels[0], saved_pixels, 480 * 272 * 4);
    free(saved_pixels);
    sdl_present_frame(runtime);
    return result;
}
/** 解码平铺或 RLE 位图，裁剪源区域并应用透明色和百分比混合。 */
static void draw_bitmap(SdlGameRuntime *runtime, int x, int y, int width, int height, int source_x,
                        int source_y, uint32_t image_address, int transparent,
                        unsigned opacity_percent)
{
    unsigned tile_width = native_read_u16(runtime, image_address),
             tile_height = native_read_u16(runtime, image_address + 2),
             bits_per_pixel = native_read_u8(runtime, image_address + 4),
             image_flags = native_read_u8(runtime, image_address + 5),
             sheet_width = native_read_u16(runtime, image_address + 8);
    if (!tile_width || !tile_height || tile_width > 4096 || tile_height > 4096)
        return;
    uint32_t encoded_address = image_address + 12;
    if (image_flags & 4) {
        unsigned tile_column = (unsigned)source_x / tile_width,
                 tile_row = (unsigned)source_y / tile_height;
        encoded_address =
            image_address +
            native_read_u32(runtime, image_address + 12 +
                                         (tile_row * (sheet_width / tile_width) + tile_column) * 4);
        source_x %= tile_width;
        source_y %= tile_height;
    }
    uint32_t pixel_count = tile_width * tile_height, *pixels = malloc((size_t)pixel_count * 4);
    if (!pixels)
        return;
    if (image_flags & 2) {
        for (uint32_t pixel_index = 0; pixel_index < pixel_count;) {
            unsigned run_header = native_read_u16(runtime, encoded_address);
            encoded_address += 2;
            unsigned run_length = run_header & 0x7fff;
            if (!run_length) {
                free(pixels);
                runtime_fail(runtime, 0, "invalid bitmap RLE");
                return;
            }
            if (run_length > pixel_count - pixel_index)
                run_length =
                    pixel_count - pixel_index; /* Encoder may include a trailing guard pixel. */
            for (unsigned row_index = 0; row_index < run_length; row_index++) {
                uint32_t color = bits_per_pixel == 24 ? native_read_u24(runtime, encoded_address)
                                                      : native_read_u16(runtime, encoded_address);
                if (bits_per_pixel == 16)
                    color = ((color & 0xf800) << 8) | ((color & 0x7e0) << 5) | ((color & 31) << 3);
                pixels[pixel_index++] = color;
                if (run_header & 0x8000)
                    encoded_address += bits_per_pixel / 8;
            }
            if (!(run_header & 0x8000))
                encoded_address += bits_per_pixel / 8;
        }
    } else {
        for (unsigned pixel_index = 0; pixel_index < pixel_count; pixel_index++) {
            uint32_t color = bits_per_pixel == 24
                                 ? native_read_u24(runtime, encoded_address + pixel_index * 3)
                                 : native_read_u16(runtime, encoded_address + pixel_index * 2);
            if (bits_per_pixel == 16)
                color = ((color & 0xf800) << 8) | ((color & 0x7e0) << 5) | ((color & 31) << 3);
            pixels[pixel_index] = color;
        }
    }
    for (int row_index = 0; row_index < height; row_index++)
        for (int pixel_index = 0; pixel_index < width; pixel_index++)
            if (source_x + pixel_index >= 0 && source_y + row_index >= 0 &&
                (unsigned)(source_x + pixel_index) < tile_width &&
                (unsigned)(source_y + row_index) < tile_height) {
                uint32_t color =
                    pixels[(source_y + row_index) * tile_width + source_x + pixel_index];
                if (!transparent || color != 0xff00ff) {
                    if (opacity_percent < 100 && x + pixel_index >= 0 && x + pixel_index < 480 &&
                        y + row_index >= 0 && y + row_index < 272) {
                        uint32_t background_pixel =
                                     runtime
                                         ->active_pixels[(y + row_index) * 480 + x + pixel_index],
                                 blended_pixel = 0;
                        for (unsigned channel_shift = 0; channel_shift < 24; channel_shift += 8)
                            blended_pixel |= ((((color >> channel_shift & 255) * opacity_percent +
                                                (background_pixel >> channel_shift & 255) *
                                                    (100 - opacity_percent)) /
                                               100)
                                              << channel_shift);
                        color = blended_pixel;
                    }
                    plot_pixel(runtime, x + pixel_index, y + row_index, color);
                }
            }
    free(pixels);
}
/** 在已选定的目标画布上执行一个 H1 图形接口操作。 */
static int graphics_apply_service(SdlGameRuntime *runtime, unsigned offset, uint32_t *result)
{
    uint32_t first_argument = service_argument(runtime, 0),
             second_argument = service_argument(runtime, 1),
             third_argument = service_argument(runtime, 2),
             fourth_argument = service_argument(runtime, 3);
    *result = 1;
    switch (offset) {
    case 0x898:
        *result = 0;
        for (unsigned canvas_slot = 1; canvas_slot < 64; canvas_slot++)
            if (!runtime->canvas_pixels[canvas_slot]) {
                uint32_t allocation_address = native_allocate(runtime, 480 * 272 * 4);
                if (allocation_address) {
                    runtime->canvas_pixels[canvas_slot] =
                        (uint32_t *)native_pointer(runtime, allocation_address, 480 * 272 * 4);
                    memset(runtime->canvas_pixels[canvas_slot], 0, 480 * 272 * 4);
                    runtime->canvas_foreground[canvas_slot] =
                        runtime->canvas_background[canvas_slot] = 0;
                    runtime->canvas_fonts[canvas_slot] = 12;
                    *result = canvas_slot;
                }
                break;
            }
        return 1;
    case 0x89c:
        if (first_argument && first_argument < 64 && runtime->canvas_pixels[first_argument]) {
            native_release(runtime, (uint32_t)(uintptr_t)runtime->canvas_pixels[first_argument]);
            runtime->canvas_pixels[first_argument] = NULL;
        }
        return 1;
    case 0x8a0:
        canvas_copy_region(runtime, second_argument, 0, 0, 480, 272, 0, 0);
        return 1;
    case 0x8a8:
        canvas_copy_region(runtime, service_argument(runtime, 7), (int16_t)first_argument,
                           (int16_t)second_argument, (int)third_argument, (int)fourth_argument,
                           (int16_t)service_argument(runtime, 4),
                           (int16_t)service_argument(runtime, 5));
        return 1;
    /* V1.41: +8FC writes HDC+14 (background); +900 writes HDC+50 (text).
       GUI+910 reads those same fields as the glyph background/foreground. */
    case 0x8fc:
        runtime->background_color = color_bgr_to_rgb(first_argument);
        return 1;
    case 0x900:
        runtime->foreground_color = color_bgr_to_rgb(first_argument);
        return 1;
    case 0x904:
        return 1;
    case 0x908:
        runtime->font_height = first_argument < 3 ? 12 : first_argument < 6 ? 16 : 24;
        return 1;
    case 0x8f8:
        return 1;
    case 0x8f4:
        if (first_argument) {
            native_write_u16(runtime, first_argument + 2, 480);
            native_write_u16(runtime, first_argument + 4, 272);
            native_write_u16(runtime, first_argument + 6, 1920);
            native_write_u16(runtime, first_argument + 10, 32);
        }
        *result = (uint32_t)(uintptr_t)runtime->active_pixels;
        return 1;
    case 0x8bc:
        fill_rectangle(runtime, 0, 0, 480, 272, 0xffffff);
        return 1;
    case 0x8b8:
    case 0x8e4: {
        int x = (int16_t)first_argument, y = (int16_t)second_argument, x2 = (int16_t)third_argument,
            y2 = (int16_t)fourth_argument;
        if (x > x2) {
            int swapped_coordinate = x;
            x = x2;
            x2 = swapped_coordinate;
        }
        if (y > y2) {
            int swapped_coordinate = y;
            y = y2;
            y2 = swapped_coordinate;
        }
        fill_rectangle(runtime, x, y, x2 - x + 1, y2 - y + 1,
                       color_bgr_to_rgb(service_argument(runtime, 4)));
        return 1;
    }
    case 0x8e0: {
        int x = (int16_t)first_argument, y = (int16_t)second_argument, x2 = (int16_t)third_argument,
            y2 = (int16_t)fourth_argument;
        uint32_t color = color_bgr_to_rgb(service_argument(runtime, 4));
        fill_rectangle(runtime, x, y, x2 - x + 1, 1, color);
        fill_rectangle(runtime, x, y2, x2 - x + 1, 1, color);
        fill_rectangle(runtime, x, y, 1, y2 - y + 1, color);
        fill_rectangle(runtime, x2, y, 1, y2 - y + 1, color);
        return 1;
    }
    case 0x8dc:
        draw_line(runtime, (int16_t)first_argument, (int16_t)second_argument,
                  (int16_t)third_argument, (int16_t)fourth_argument,
                  color_bgr_to_rgb(service_argument(runtime, 4)));
        return 1;
    case 0x8c0:
        for (int y = (int16_t)second_argument; y <= (int16_t)fourth_argument; y++)
            for (int x = (int16_t)first_argument; x <= (int16_t)third_argument; x++)
                if (x >= 0 && x < 480 && y >= 0 && y < 272)
                    runtime->active_pixels[y * 480 + x] ^= 0xffffff;
        return 1;
    case 0x8c4:
    case 0x8c8:
        draw_bitmap(runtime, (int16_t)first_argument, (int16_t)second_argument,
                    (int16_t)third_argument, (int16_t)fourth_argument,
                    (int16_t)service_argument(runtime, 4), (int16_t)service_argument(runtime, 5),
                    service_argument(runtime, 6), service_argument(runtime, 10) == 1,
                    offset == 0x8c8 ? service_argument(runtime, 11) : 100);
        return 1;
    case 0x8d0:
        if (first_argument) {
            native_write_u32(runtime, fourth_argument,
                             native_read_u16(runtime, first_argument + 8));
            native_write_u32(runtime, service_argument(runtime, 4),
                             native_read_u16(runtime, first_argument + 10));
        }
        return 1;
    case 0x8d4:
        plot_pixel(runtime, (int16_t)first_argument, (int16_t)second_argument,
                   color_bgr_to_rgb(third_argument));
        return 1;
    case 0x8d8:
        *result = color_bgr_to_rgb(runtime->active_pixels[((int16_t)second_argument % 272) * 480 +
                                                          (int16_t)first_argument % 480]);
        return 1;
    case 0x90c:
        native_write_u16(runtime, first_argument, runtime->font_height / 2);
        native_write_u16(runtime, first_argument + 2, runtime->font_height);
        return 1;
    case 0x910:
    case 0x914:
        draw_gbk_text(runtime, (int16_t)first_argument, (int16_t)second_argument, third_argument,
                      offset == 0x914 ? service_argument(runtime, 4) == 1 : 1);
        return 1;
    default:
        return 0;
    }
}
/** 按接口参数选择画布，恢复绘图属性，执行后保存属性并切回主画布。 */
int sdl_graphics_dispatch(SdlGameRuntime *runtime, unsigned offset, uint32_t *result)
{
    uint32_t target_canvas = 0;
    switch (offset) {
    case 0x8a0:
    case 0x8bc:
        target_canvas = service_argument(runtime, 0);
        break;
    case 0x8a8:
        target_canvas = service_argument(runtime, 6);
        break;
    case 0x8fc:
    case 0x900:
    case 0x904:
    case 0x908:
    case 0x90c:
        target_canvas = service_argument(runtime, 1);
        break;
    case 0x8c4:
    case 0x8c8:
        target_canvas = service_argument(runtime, 9);
        break;
    case 0x8b8:
    case 0x8e4:
        target_canvas = service_argument(runtime, 5);
        break;
    case 0x8dc:
    case 0x8e0:
        target_canvas = service_argument(runtime, 6);
        break;
    case 0x8f4:
        target_canvas = service_argument(runtime, 1);
        break;
    case 0x8c0:
        target_canvas = service_argument(runtime, 4);
        break;
    case 0x8d4:
    case 0x910:
    case 0x914:
        target_canvas = service_argument(runtime, 3);
        break;
    case 0x8d8:
        target_canvas = service_argument(runtime, 2);
        break;
    }
    if (target_canvas >= 64 || !runtime->canvas_pixels[target_canvas]) {
        runtime_fail(runtime, 0, "invalid destination canvas");
        return 1;
    }
    runtime->active_pixels = runtime->canvas_pixels[target_canvas];
    runtime->foreground_color = runtime->canvas_foreground[target_canvas];
    runtime->background_color = runtime->canvas_background[target_canvas];
    runtime->font_height = runtime->canvas_fonts[target_canvas];
    int result_code = graphics_apply_service(runtime, offset, result);
    runtime->canvas_foreground[target_canvas] = runtime->foreground_color;
    runtime->canvas_background[target_canvas] = runtime->background_color;
    runtime->canvas_fonts[target_canvas] = runtime->font_height;
    runtime->active_pixels = runtime->canvas_pixels[0];
    return result_code;
}
