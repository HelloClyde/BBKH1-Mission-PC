#include "platform/runtime.h"
#include "platform/gpu_scene.h"
#include "platform/bitmap.h"
#include "platform/fonts.h"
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
    if (x < display_left(runtime) || x >= display_left(runtime) + display_logical_width(runtime) ||
        y < display_top(runtime) || y >= display_top(runtime) + display_logical_height(runtime))
        return;
    int stride = display_width(runtime);
    for (int row = display_y(runtime, y); row < display_y(runtime, y + 1); ++row)
        for (int column = display_x(runtime, x); column < display_x(runtime, x + 1); ++column)
            runtime->active_pixels[row * stride + column] = color | (runtime->gpu_overlay ? 0xff000000u : 0);
}
/** 用指定颜色填充矩形，边界由像素写入函数裁剪。 */
static void fill_rectangle(SdlGameRuntime *runtime, int x, int y, int width, int height,
                           uint32_t color)
{
    int left = display_x(runtime, x), top = display_y(runtime, y);
    int right = display_x(runtime, x + width), bottom = display_y(runtime, y + height);
    int stride = display_width(runtime), rows = display_height(runtime);
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (right > stride)
        right = stride;
    if (bottom > rows)
        bottom = rows;
    for (int row = top; row < bottom; ++row)
        for (int column = left; column < right; ++column)
            runtime->active_pixels[row * stride + column] = color | (runtime->gpu_overlay ? 0xff000000u : 0);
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
    size_t byte_count = display_canvas_bytes(runtime);
    uint32_t *source_snapshot = malloc(byte_count);
    if (!source_snapshot) {
        runtime_fail(runtime, 0, "canvas copy allocation");
        return;
    }
    memcpy(source_snapshot, runtime->canvas_pixels[source_canvas], byte_count);
    int stride = display_width(runtime), rows = display_height(runtime);
    int destination_left = display_x(runtime, destination_x);
    int destination_top = display_y(runtime, destination_y);
    int source_left = display_x(runtime, source_x), source_top = display_y(runtime, source_y);
    int right = display_x(runtime, destination_x + width),
        bottom = display_y(runtime, destination_y + height);
    int first_x = destination_left < 0 ? 0 : destination_left;
    int first_y = destination_top < 0 ? 0 : destination_top;
    if (right > stride)
        right = stride;
    if (bottom > rows)
        bottom = rows;
    for (int row = first_y; row < bottom; ++row) {
        int read_y = source_top + row - destination_top;
        if (read_y < 0 || read_y >= rows)
            continue;
        for (int column = first_x; column < right; ++column) {
            int read_x = source_left + column - destination_left;
            if (read_x >= 0 && read_x < stride)
                runtime->active_pixels[row * stride + column] =
                    source_snapshot[read_y * stride + read_x];
        }
    }
    free(source_snapshot);
}
/** 将完整实际分辨率的 RGB888 主画布交给 SDL，保留高清细节。 */
void sdl_present_frame(SdlGameRuntime *runtime)
{
    uint64_t profile_start = sdl_profile_clock(runtime);
    if (!sdl_gpu_scene_present(runtime) && runtime->host &&
        h1_pc_present_rgb(runtime->host, runtime->canvas_pixels[0], display_width(runtime),
                          display_height(runtime), runtime->display.linear_filter) < 0)
        runtime_fail(runtime, 0, h1_pc_error());
    sdl_profile_section(runtime, PROFILE_PRESENT, profile_start);
    sdl_profile_display(runtime);
}

/** Keep actual-resolution canvas storage private to the native SDL host. */
void sdl_canvas_clear(SdlGameRuntime *runtime, unsigned canvas)
{
    if (canvas >= 64 || !runtime->canvas_pixels[canvas])
        runtime_fail(runtime, 0, "invalid canvas to clear");
    memset(runtime->canvas_pixels[canvas], 0, display_canvas_bytes(runtime));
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
        unsigned trail_byte = lead_byte >= 128 ? native_read_u8(runtime, text_address + 1) : 0;
        if (sdl_font_draw_glyph(runtime, x, y, lead_byte, trail_byte, transparent)) {
            text_address += lead_byte >= 128 ? 2 : 1;
            x += lead_byte >= 128 ? runtime->font_height : runtime->font_height / 2;
            continue;
        }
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
    sdl_gpu_scene_materialize(runtime);
    char input_gbk[256];
    if (capacity > 250)
        capacity = 250;
    uint32_t *saved_pixels = malloc(display_canvas_bytes(runtime));
    if (!saved_pixels)
        return 0;
    memcpy(saved_pixels, runtime->canvas_pixels[0], display_canvas_bytes(runtime));
    runtime->active_pixels = runtime->canvas_pixels[0];
    snprintf(input_gbk, sizeof(input_gbk), "%.*s", (int)capacity,
             (char *)native_pointer(runtime, destination, capacity + 1));
    SDL_StartTextInput();
    SDL_Rect input_rectangle = {100, 125, 280, 28};
    SDL_Renderer *input_renderer = SDL_GetRenderer(SDL_GetWindowFromID(h1_pc_window_id(runtime->host)));
    int input_right, input_bottom;
    SDL_RenderLogicalToWindow(input_renderer, display_x(runtime, 100), display_y(runtime, 125),
                              &input_rectangle.x, &input_rectangle.y);
    SDL_RenderLogicalToWindow(input_renderer, display_x(runtime, 380), display_y(runtime, 153),
                              &input_right, &input_bottom);
    input_rectangle.w = input_right - input_rectangle.x;
    input_rectangle.h = input_bottom - input_rectangle.y;
    SDL_SetTextInputRect(&input_rectangle);
    uint32_t result = 0;
    while (!runtime->quit_requested) {
        memcpy(runtime->active_pixels, saved_pixels, display_canvas_bytes(runtime));
        fill_rectangle(runtime, 75, 85, 330, 100, 0x3a260f);
        fill_rectangle(runtime, 92, 120, 296, 32, 0x111111);
        runtime->font_height = 16;
        runtime->foreground_color = 0xffffff;
        runtime->background_color = 0x111111;
        draw_gbk_text(runtime, 95, 95, title, 1);
#ifdef H1_PORTABLE_NATIVE
        uint32_t input_address = native_allocate(runtime, (uint32_t)strlen(input_gbk) + 1);
        if (!input_address) runtime_fail(runtime, 0, "text input buffer allocation");
        memcpy(native_pointer(runtime, input_address, (uint32_t)strlen(input_gbk) + 1),
               input_gbk, strlen(input_gbk) + 1);
        draw_gbk_text(runtime, 100, 128, input_address, 1);
        native_release(runtime, input_address);
#else
        draw_gbk_text(runtime, 100, 128, (uint32_t)(uintptr_t)input_gbk, 1);
#endif
        sdl_present_frame(runtime);
        sdl_pump_events(runtime);
        SDL_Event event;
        if (!SDL_WaitEventTimeout(&event, 16))
            continue;
        H1PcEvent host_event;
        if (h1_pc_handle_event(runtime->host, &event, &host_event)) {
            if (host_event.type == H1_PC_EVENT_QUIT) {
                runtime->quit_requested = 1;
                break;
            }
            if (host_event.type == H1_PC_EVENT_KEY_DOWN && host_event.key == H1_PC_KEY_ESCAPE)
                break;
            if (host_event.type == H1_PC_EVENT_KEY_DOWN &&
                (host_event.key == H1_PC_KEY_ENTER || host_event.key == H1_PC_KEY_CONFIRM)) {
                result = 1;
                break;
            }
        }
        /* 编辑仍接收系统的退格连发，手柄 B 对应 Escape，不删除名字。 */
        if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_BACKSPACE) {
            size_t text_length = strlen(input_gbk), byte_index = 0, last_character = 0;
            while (byte_index < text_length) {
                last_character = byte_index;
                byte_index += (uint8_t)input_gbk[byte_index] >= 128 ? 2 : 1;
            }
            input_gbk[last_character] = 0;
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
    memcpy(runtime->canvas_pixels[0], saved_pixels, display_canvas_bytes(runtime));
    free(saved_pixels);
    sdl_present_frame(runtime);
    return result;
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
                uint32_t *pixels = calloc(1, display_canvas_bytes(runtime));
                if (pixels) {
                    runtime->canvas_pixels[canvas_slot] = pixels;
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
            free(runtime->canvas_pixels[first_argument]);
            runtime->canvas_pixels[first_argument] = NULL;
        }
        return 1;
    case 0x8a0:
        if (sdl_gpu_scene_copy(runtime, first_argument, second_argument))
            return 1;
        if (second_argument >= 64 || !runtime->canvas_pixels[second_argument])
            runtime_fail(runtime, 0, "invalid source canvas");
        else
            memmove(runtime->active_pixels, runtime->canvas_pixels[second_argument], display_canvas_bytes(runtime));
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
#ifdef H1_PORTABLE_NATIVE
        if (!runtime->legacy_game_pixels)
            runtime->legacy_game_pixels = native_allocate(runtime, H1_PC_WIDTH * H1_PC_HEIGHT * 4);
        if (!runtime->legacy_game_pixels) runtime_fail(runtime, 0, "legacy pixel view allocation");
        memcpy(native_pointer(runtime, runtime->legacy_game_pixels, H1_PC_WIDTH * H1_PC_HEIGHT * 4),
               display_legacy_pixels(runtime), H1_PC_WIDTH * H1_PC_HEIGHT * 4);
        *result = runtime->legacy_game_pixels;
#else
        *result = (uint32_t)(uintptr_t)display_legacy_pixels(runtime);
#endif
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
        for (int y = display_y(runtime, (int16_t)second_argument);
             y < display_y(runtime, (int16_t)fourth_argument + 1); ++y)
            for (int x = display_x(runtime, (int16_t)first_argument);
                 x < display_x(runtime, (int16_t)third_argument + 1); ++x)
                if (x >= 0 && x < display_width(runtime) && y >= 0 && y < display_height(runtime))
                    runtime->active_pixels[y * display_width(runtime) + x] ^= 0xffffff;
        return 1;
    case 0x8c4:
    case 0x8c8:
        sdl_draw_bitmap(runtime, (int16_t)first_argument, (int16_t)second_argument,
                        (int16_t)third_argument, (int16_t)fourth_argument,
                        (int16_t)service_argument(runtime, 4),
                        (int16_t)service_argument(runtime, 5), service_argument(runtime, 6),
                        service_argument(runtime, 10) == 1,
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
        *result = 0;
        if ((int16_t)first_argument >= 0 && (int16_t)first_argument < H1_PC_WIDTH &&
            (int16_t)second_argument >= 0 && (int16_t)second_argument < H1_PC_HEIGHT)
            *result = color_bgr_to_rgb(
                runtime->active_pixels[display_y(runtime, (int16_t)second_argument) *
                                           display_width(runtime) +
                                       display_x(runtime, (int16_t)first_argument)]);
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
    if (!runtime->gpu_building)
        sdl_gpu_scene_materialize(runtime);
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
