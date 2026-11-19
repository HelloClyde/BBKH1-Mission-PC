#include "platform/runtime.h"
#include "platform/api_tables.h"
/** 显示带标题和按钮类型的宿主消息窗口。 */
static uint32_t sdl_gui_message_box_extended(uint32_t owner, uint32_t message, uint32_t title,
                                             uint32_t buttons)
{
    const uint32_t arguments[12] = {owner, message, title, buttons};
    return sdl_api_call(0, 0x2b8, arguments);
}
/** 应用原程序的启用请求。 */
static uint32_t sdl_gui_application_enable(uint32_t enabled)
{
    const uint32_t arguments[12] = {enabled};
    return sdl_api_call(0, 0x6a8, arguments);
}
/** 报告 SDL 应用环境已经就绪。 */
static uint32_t sdl_gui_application_ready(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x6e0, arguments);
}
/** 开始桌面游戏会话。 */
static uint32_t sdl_gui_session_begin(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x84c, arguments);
}
/** 结束桌面游戏会话。 */
static uint32_t sdl_gui_session_end(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x850, arguments);
}
/** 轮询输入、定时器及窗口事件，写入三字事件记录。 */
static uint32_t sdl_gui_event_poll(uint32_t event)
{
    const uint32_t arguments[12] = {event};
    return sdl_api_call(0, 0x854, arguments);
}
/** 向游戏事件队列写入一个事件。 */
static uint32_t sdl_gui_event_post(uint32_t event_type, uint32_t event_code,
                                   uint32_t event_position)
{
    const uint32_t arguments[12] = {event_type, event_code, event_position};
    return sdl_api_call(0, 0x858, arguments);
}
/** 清空待处理的游戏事件。 */
static uint32_t sdl_gui_event_clear_queue(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x85c, arguments);
}
/** 分配原生内存，返回 32 位指针。 */
static uint32_t sdl_gui_heap_allocate(uint32_t byte_count)
{
    const uint32_t arguments[12] = {byte_count};
    return sdl_api_call(0, 0x860, arguments);
}
/** 释放原生内存。 */
static uint32_t sdl_gui_heap_release(uint32_t allocation)
{
    const uint32_t arguments[12] = {allocation};
    return sdl_api_call(0, 0x864, arguments);
}
/** 保留原格式化接口的参数契约。 */
static uint32_t sdl_gui_format_string(uint32_t destination, uint32_t format,
                                      uint32_t first_argument, uint32_t second_argument)
{
    const uint32_t arguments[12] = {destination, format, first_argument, second_argument};
    return sdl_api_call(0, 0x868, arguments);
}
/** 复制零结尾字节串。 */
static uint32_t sdl_gui_string_copy(uint32_t destination, uint32_t source)
{
    const uint32_t arguments[12] = {destination, source};
    return sdl_api_call(0, 0x86c, arguments);
}
/** 取得零结尾字节串长度。 */
static uint32_t sdl_gui_string_length(uint32_t text)
{
    const uint32_t arguments[12] = {text};
    return sdl_api_call(0, 0x870, arguments);
}
/** 比较两个零结尾字节串。 */
static uint32_t sdl_gui_string_compare(uint32_t left, uint32_t right)
{
    const uint32_t arguments[12] = {left, right};
    return sdl_api_call(0, 0x874, arguments);
}
/** 按允许重叠的规则移动字节。 */
static uint32_t sdl_gui_bytes_move(uint32_t destination, uint32_t source, uint32_t byte_count)
{
    const uint32_t arguments[12] = {destination, source, byte_count};
    return sdl_api_call(0, 0x878, arguments);
}
/** 按指定字节值填充缓冲区。 */
static uint32_t sdl_gui_bytes_fill(uint32_t destination, uint32_t value, uint32_t byte_count)
{
    const uint32_t arguments[12] = {destination, value, byte_count};
    return sdl_api_call(0, 0x87c, arguments);
}
/** 按指定进制格式化整数。 */
static uint32_t sdl_gui_integer_format(uint32_t value, uint32_t destination, uint32_t base)
{
    const uint32_t arguments[12] = {value, destination, base};
    return sdl_api_call(0, 0x880, arguments);
}
/** 读取逻辑屏幕和客户区矩形。 */
static uint32_t sdl_gui_screen_bounds(uint32_t screen_rectangles)
{
    const uint32_t arguments[12] = {screen_rectangles};
    return sdl_api_call(0, 0x884, arguments);
}
/** 设置宿主兼容随机数的初值。 */
static uint32_t sdl_gui_random_seed(uint32_t seed)
{
    const uint32_t arguments[12] = {seed};
    return sdl_api_call(0, 0x888, arguments);
}
/** 返回宿主兼容伪随机数。 */
static uint32_t sdl_gui_random_next(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x88c, arguments);
}
/** 启动游戏定时事件。 */
static uint32_t sdl_gui_timer_start(uint32_t timer_id, uint32_t interval_ms)
{
    const uint32_t arguments[12] = {timer_id, interval_ms};
    return sdl_api_call(0, 0x890, arguments);
}
/** 停止游戏定时事件。 */
static uint32_t sdl_gui_timer_stop(uint32_t timer_id)
{
    const uint32_t arguments[12] = {timer_id};
    return sdl_api_call(0, 0x894, arguments);
}
/** 创建一个逻辑屏幕大小的独立画布。 */
static uint32_t sdl_gui_canvas_create(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x898, arguments);
}
/** 释放独立画布。 */
static uint32_t sdl_gui_canvas_release(uint32_t canvas)
{
    const uint32_t arguments[12] = {canvas};
    return sdl_api_call(0, 0x89c, arguments);
}
/** 把源画布复制到目标画布。 */
static uint32_t sdl_gui_canvas_copy(uint32_t destination_canvas, uint32_t source_canvas)
{
    const uint32_t arguments[12] = {destination_canvas, source_canvas};
    return sdl_api_call(0, 0x8a0, arguments);
}
/** 在画布之间复制指定矩形区域。 */
static uint32_t sdl_gui_canvas_copy_region(uint32_t destination_x, uint32_t destination_y,
                                           uint32_t width, uint32_t height, uint32_t source_x,
                                           uint32_t source_y, uint32_t destination_canvas,
                                           uint32_t source_canvas)
{
    const uint32_t arguments[12] = {
        destination_x, destination_y,      width,        height, source_x,
        source_y,      destination_canvas, source_canvas};
    return sdl_api_call(0, 0x8a8, arguments);
}
/** 把画布清为默认背景。 */
static uint32_t sdl_gui_canvas_clear(uint32_t canvas)
{
    const uint32_t arguments[12] = {canvas};
    return sdl_api_call(0, 0x8bc, arguments);
}
/** 按原接口规则清理画布区域。 */
static uint32_t sdl_gui_canvas_clear_region(uint32_t left, uint32_t top, uint32_t right,
                                            uint32_t bottom, uint32_t canvas)
{
    const uint32_t arguments[12] = {left, top, right, bottom, canvas};
    return sdl_api_call(0, 0x8c0, arguments);
}
/** 绘制已解码图片中的指定区域。 */
static uint32_t sdl_gui_image_blit(uint32_t destination_x, uint32_t destination_y, uint32_t width,
                                   uint32_t height, uint32_t source_x, uint32_t source_y,
                                   uint32_t image, uint32_t draw_flags, uint32_t source_stride,
                                   uint32_t canvas, uint32_t opaque)
{
    const uint32_t arguments[12] = {destination_x, destination_y, width, height,
                                    source_x,      source_y,      image, draw_flags,
                                    source_stride, canvas,        opaque};
    return sdl_api_call(0, 0x8c4, arguments);
}
/** 按透明和混合参数绘制图片。 */
static uint32_t sdl_gui_image_blit_alpha(uint32_t destination_x, uint32_t destination_y,
                                         uint32_t width, uint32_t height, uint32_t source_x,
                                         uint32_t source_y, uint32_t image, uint32_t draw_flags,
                                         uint32_t source_stride, uint32_t canvas, uint32_t opaque,
                                         uint32_t opacity)
{
    const uint32_t arguments[12] = {destination_x, destination_y, width,  height,
                                    source_x,      source_y,      image,  draw_flags,
                                    source_stride, canvas,        opaque, opacity};
    return sdl_api_call(0, 0x8c8, arguments);
}
/** 在目标画布上绘制线段。 */
static uint32_t sdl_gui_line_draw(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2,
                                  uint32_t color, uint32_t line_style, uint32_t canvas)
{
    const uint32_t arguments[12] = {x1, y1, x2, y2, color, line_style, canvas};
    return sdl_api_call(0, 0x8dc, arguments);
}
/** 绘制矩形边框。 */
static uint32_t sdl_gui_rectangle_outline(uint32_t left, uint32_t top, uint32_t right,
                                          uint32_t bottom, uint32_t color, uint32_t line_style,
                                          uint32_t canvas)
{
    const uint32_t arguments[12] = {left, top, right, bottom, color, line_style, canvas};
    return sdl_api_call(0, 0x8e0, arguments);
}
/** 用指定颜色填充矩形。 */
static uint32_t sdl_gui_rectangle_fill(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom,
                                       uint32_t color, uint32_t canvas)
{
    const uint32_t arguments[12] = {left, top, right, bottom, color, canvas};
    return sdl_api_call(0, 0x8e4, arguments);
}
/** 返回画布像素指针，用于原截图接口。 */
static uint32_t sdl_gui_canvas_read_pixels(uint32_t pixel_pointer_out, uint32_t canvas)
{
    const uint32_t arguments[12] = {pixel_pointer_out, canvas};
    return sdl_api_call(0, 0x8f4, arguments);
}
/** 处理原固件画布刷新请求。 */
static uint32_t sdl_gui_canvas_flush(uint32_t canvas, uint32_t reserved)
{
    const uint32_t arguments[12] = {canvas, reserved};
    return sdl_api_call(0, 0x8f8, arguments);
}
/** 设置指定画布的文字背景色。 */
static uint32_t sdl_gui_text_background_set(uint32_t color, uint32_t canvas)
{
    const uint32_t arguments[12] = {color, canvas};
    return sdl_api_call(0, 0x8fc, arguments);
}
/** 设置指定画布的文字前景色。 */
static uint32_t sdl_gui_text_foreground_set(uint32_t color, uint32_t canvas)
{
    const uint32_t arguments[12] = {color, canvas};
    return sdl_api_call(0, 0x900, arguments);
}
/** 应用原文字样式选项。 */
static uint32_t sdl_gui_text_style_set(uint32_t text_style, uint32_t canvas)
{
    const uint32_t arguments[12] = {text_style, canvas};
    return sdl_api_call(0, 0x904, arguments);
}
/** 选择与原字号对应的字体。 */
static uint32_t sdl_gui_font_select(uint32_t font_id, uint32_t canvas)
{
    const uint32_t arguments[12] = {font_id, canvas};
    return sdl_api_call(0, 0x908, arguments);
}
/** 取得当前字体字宽和字高。 */
static uint32_t sdl_gui_font_metrics(uint32_t font_metrics, uint32_t canvas)
{
    const uint32_t arguments[12] = {font_metrics, canvas};
    return sdl_api_call(0, 0x90c, arguments);
}
/** 在指定位置绘制文字。 */
static uint32_t sdl_gui_text_draw(uint32_t x, uint32_t y, uint32_t text, uint32_t canvas)
{
    const uint32_t arguments[12] = {x, y, text, canvas};
    return sdl_api_call(0, 0x910, arguments);
}
/** 按透明或不透明模式绘制文字。 */
static uint32_t sdl_gui_text_draw_mode(uint32_t x, uint32_t y, uint32_t text, uint32_t canvas,
                                       uint32_t background_mode)
{
    const uint32_t arguments[12] = {x, y, text, canvas, background_mode};
    return sdl_api_call(0, 0x914, arguments);
}
/** 删除原游戏路径对应的宿主数据文件。 */
static uint32_t sdl_gui_file_remove(uint32_t path)
{
    const uint32_t arguments[12] = {path};
    return sdl_api_call(0, 0x91c, arguments);
}
/** 关闭宿主文件句柄。 */
static uint32_t sdl_gui_file_close(uint32_t file_handle)
{
    const uint32_t arguments[12] = {file_handle};
    return sdl_api_call(0, 0x924, arguments);
}
/** 按原游戏路径和模式打开宿主数据文件。 */
static uint32_t sdl_gui_file_open(uint32_t path, uint32_t mode)
{
    const uint32_t arguments[12] = {path, mode};
    return sdl_api_call(0, 0x934, arguments);
}
/** 向文件写入一个字节。 */
static uint32_t sdl_gui_file_write_character(uint32_t character, uint32_t file_handle)
{
    const uint32_t arguments[12] = {character, file_handle};
    return sdl_api_call(0, 0x938, arguments);
}
/** 保留原单字符读取接口的参数布局。 */
static uint32_t sdl_gui_file_read_character(uint32_t file_handle, uint32_t reserved)
{
    const uint32_t arguments[12] = {file_handle, reserved};
    return sdl_api_call(0, 0x93c, arguments);
}
/** 从文件读取固定大小的记录。 */
static uint32_t sdl_gui_file_read(uint32_t destination, uint32_t element_size,
                                  uint32_t element_count, uint32_t file_handle)
{
    const uint32_t arguments[12] = {destination, element_size, element_count, file_handle};
    return sdl_api_call(0, 0x940, arguments);
}
/** 按指定基准移动文件位置。 */
static uint32_t sdl_gui_file_seek(uint32_t file_handle, uint32_t offset, uint32_t origin)
{
    const uint32_t arguments[12] = {file_handle, offset, origin};
    return sdl_api_call(0, 0x944, arguments);
}
/** 返回文件当前位置。 */
static uint32_t sdl_gui_file_position(uint32_t file_handle)
{
    const uint32_t arguments[12] = {file_handle};
    return sdl_api_call(0, 0x948, arguments);
}
/** 向文件写入固定大小的记录。 */
static uint32_t sdl_gui_file_write(uint32_t source, uint32_t element_size, uint32_t element_count,
                                   uint32_t file_handle)
{
    const uint32_t arguments[12] = {source, element_size, element_count, file_handle};
    return sdl_api_call(0, 0x94c, arguments);
}
/** 创建图片描述并解码原格式数据。 */
static uint32_t sdl_gui_image_decode(uint32_t image_descriptor, uint32_t encoded_data,
                                     uint32_t decode_flags, uint32_t byte_count)
{
    const uint32_t arguments[12] = {image_descriptor, encoded_data, decode_flags, byte_count};
    return sdl_api_call(0, 0x98c, arguments);
}
/** 释放已解码图片的像素数据。 */
static uint32_t sdl_gui_image_release(uint32_t image_descriptor)
{
    const uint32_t arguments[12] = {image_descriptor};
    return sdl_api_call(0, 0x990, arguments);
}
/** 取得图片像素、尺寸及步长描述。 */
static uint32_t sdl_gui_image_pixels_lock(uint32_t pixel_descriptor, uint32_t image_descriptor)
{
    const uint32_t arguments[12] = {pixel_descriptor, image_descriptor};
    return sdl_api_call(0, 0x994, arguments);
}
/** 处理无线接口配置；桌面独立运行时不连接物理网络。 */
static uint32_t sdl_gui_wireless_configure(uint32_t configuration, uint32_t flags)
{
    const uint32_t arguments[12] = {configuration, flags};
    return sdl_api_call(0, 0x998, arguments);
}
/** 初始化无线兼容接口；桌面后端没有对端。 */
static uint32_t sdl_gui_wireless_initialize(uint32_t timeout)
{
    const uint32_t arguments[12] = {timeout};
    return sdl_api_call(0, 0x99c, arguments);
}
/** 应用原无线发送通道配置。 */
static uint32_t sdl_gui_wireless_tx_configure(uint32_t configuration)
{
    const uint32_t arguments[12] = {configuration};
    return sdl_api_call(0, 0x9a0, arguments);
}
/** 应用原无线接收通道配置。 */
static uint32_t sdl_gui_wireless_rx_configure(uint32_t configuration)
{
    const uint32_t arguments[12] = {configuration};
    return sdl_api_call(0, 0x9a4, arguments);
}
/** 尝试接收原无线数据；独立桌面后端无对端数据。 */
static uint32_t sdl_gui_wireless_receive(uint32_t channel, uint32_t buffer, uint32_t byte_count,
                                         uint32_t flags)
{
    const uint32_t arguments[12] = {channel, buffer, byte_count, flags};
    return sdl_api_call(0, 0x9bc, arguments);
}
/** 尝试发送原无线数据；独立桌面后端返回不可发送。 */
static uint32_t sdl_gui_wireless_send(uint32_t buffer, uint32_t byte_count, uint32_t flags)
{
    const uint32_t arguments[12] = {buffer, byte_count, flags};
    return sdl_api_call(0, 0x9c0, arguments);
}
/** 返回无线兼容层的初始化状态。 */
static uint32_t sdl_gui_wireless_ready(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0x9c4, arguments);
}
/** 查询原 H1 键码对应的按下状态。 */
static uint32_t sdl_gui_key_is_down(uint32_t key_code)
{
    const uint32_t arguments[12] = {key_code};
    return sdl_api_call(0, 0x9d8, arguments);
}
/** 显示宿主消息窗口并返回按钮结果。 */
static uint32_t sdl_gui_message_box(uint32_t message, uint32_t title, uint32_t buttons)
{
    const uint32_t arguments[12] = {message, title, buttons};
    return sdl_api_call(0, 0x9dc, arguments);
}
/** 通过宿主窗口收集文字并转换为 GBK。 */
static uint32_t sdl_gui_text_input_dialog(uint32_t text_buffer, uint32_t capacity, uint32_t title)
{
    const uint32_t arguments[12] = {text_buffer, capacity, title};
    return sdl_api_call(0, 0x9e8, arguments);
}
/** 取得图片像素和尺寸描述。 */
static uint32_t sdl_gui_image_pixels_query(uint32_t pixel_descriptor, uint32_t image_descriptor)
{
    const uint32_t arguments[12] = {pixel_descriptor, image_descriptor};
    return sdl_api_call(0, 0x9f4, arguments);
}
/** 记录原应用的会话注册请求。 */
static uint32_t sdl_gui_application_register(uint32_t application_name, uint32_t flags)
{
    const uint32_t arguments[12] = {application_name, flags};
    return sdl_api_call(0, 0xaa4, arguments);
}
/** 结束原应用的会话注册。 */
static uint32_t sdl_gui_application_unregister(uint32_t application_name, uint32_t flags)
{
    const uint32_t arguments[12] = {application_name, flags};
    return sdl_api_call(0, 0xaa8, arguments);
}
/** 应用原输入法开关请求。 */
static uint32_t sdl_gui_input_method_enable(uint32_t enabled)
{
    const uint32_t arguments[12] = {enabled};
    return sdl_api_call(0, 0xad8, arguments);
}
/** 查询宿主输入法兼容状态。 */
static uint32_t sdl_gui_input_method_status(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(0, 0xadc, arguments);
}
H1GuiApi native_gui = {
    .message_box_extended = sdl_gui_message_box_extended,
    .application_enable = sdl_gui_application_enable,
    .application_ready = sdl_gui_application_ready,
    .session_begin = sdl_gui_session_begin,
    .session_end = sdl_gui_session_end,
    .event_poll = sdl_gui_event_poll,
    .event_post = sdl_gui_event_post,
    .event_clear_queue = sdl_gui_event_clear_queue,
    .heap_allocate = sdl_gui_heap_allocate,
    .heap_release = sdl_gui_heap_release,
    .format_string = sdl_gui_format_string,
    .string_copy = sdl_gui_string_copy,
    .string_length = sdl_gui_string_length,
    .string_compare = sdl_gui_string_compare,
    .bytes_move = sdl_gui_bytes_move,
    .bytes_fill = sdl_gui_bytes_fill,
    .integer_format = sdl_gui_integer_format,
    .screen_bounds = sdl_gui_screen_bounds,
    .random_seed = sdl_gui_random_seed,
    .random_next = sdl_gui_random_next,
    .timer_start = sdl_gui_timer_start,
    .timer_stop = sdl_gui_timer_stop,
    .canvas_create = sdl_gui_canvas_create,
    .canvas_release = sdl_gui_canvas_release,
    .canvas_copy = sdl_gui_canvas_copy,
    .canvas_copy_region = sdl_gui_canvas_copy_region,
    .canvas_clear = sdl_gui_canvas_clear,
    .canvas_clear_region = sdl_gui_canvas_clear_region,
    .image_blit = sdl_gui_image_blit,
    .image_blit_alpha = sdl_gui_image_blit_alpha,
    .line_draw = sdl_gui_line_draw,
    .rectangle_outline = sdl_gui_rectangle_outline,
    .rectangle_fill = sdl_gui_rectangle_fill,
    .canvas_read_pixels = sdl_gui_canvas_read_pixels,
    .canvas_flush = sdl_gui_canvas_flush,
    .text_background_set = sdl_gui_text_background_set,
    .text_foreground_set = sdl_gui_text_foreground_set,
    .text_style_set = sdl_gui_text_style_set,
    .font_select = sdl_gui_font_select,
    .font_metrics = sdl_gui_font_metrics,
    .text_draw = sdl_gui_text_draw,
    .text_draw_mode = sdl_gui_text_draw_mode,
    .file_remove = sdl_gui_file_remove,
    .file_close = sdl_gui_file_close,
    .file_open = sdl_gui_file_open,
    .file_write_character = sdl_gui_file_write_character,
    .file_read_character = sdl_gui_file_read_character,
    .file_read = sdl_gui_file_read,
    .file_seek = sdl_gui_file_seek,
    .file_position = sdl_gui_file_position,
    .file_write = sdl_gui_file_write,
    .image_decode = sdl_gui_image_decode,
    .image_release = sdl_gui_image_release,
    .image_pixels_lock = sdl_gui_image_pixels_lock,
    .wireless_configure = sdl_gui_wireless_configure,
    .wireless_initialize = sdl_gui_wireless_initialize,
    .wireless_tx_configure = sdl_gui_wireless_tx_configure,
    .wireless_rx_configure = sdl_gui_wireless_rx_configure,
    .wireless_receive = sdl_gui_wireless_receive,
    .wireless_send = sdl_gui_wireless_send,
    .wireless_ready = sdl_gui_wireless_ready,
    .key_is_down = sdl_gui_key_is_down,
    .message_box = sdl_gui_message_box,
    .text_input_dialog = sdl_gui_text_input_dialog,
    .image_pixels_query = sdl_gui_image_pixels_query,
    .application_register = sdl_gui_application_register,
    .application_unregister = sdl_gui_application_unregister,
    .input_method_enable = sdl_gui_input_method_enable,
    .input_method_status = sdl_gui_input_method_status,
};

/** 设置全局音量并同步 SDL 混音器。 */
static uint32_t sdl_system_audio_volume_set(uint32_t volume)
{
    const uint32_t arguments[12] = {volume};
    return sdl_api_call(2, 0x40, arguments);
}
/** 取得全局音量。 */
static uint32_t sdl_system_audio_volume_get(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(2, 0x44, arguments);
}
/** 处理指定声音通道的停止请求。 */
static uint32_t sdl_system_audio_channel_stop(uint32_t channel)
{
    const uint32_t arguments[12] = {channel};
    return sdl_api_call(2, 0x50, arguments);
}
/** 释放声音描述引用的采样数据。 */
static uint32_t sdl_system_audio_sample_release(uint32_t sample_descriptor)
{
    const uint32_t arguments[12] = {sample_descriptor};
    return sdl_api_call(2, 0x54, arguments);
}
/** 按原配置建立 SDL 音频设备。 */
static uint32_t sdl_system_audio_device_open(uint32_t audio_configuration)
{
    const uint32_t arguments[12] = {audio_configuration};
    return sdl_api_call(2, 0x58, arguments);
}
/** 把声音描述加入指定通道。 */
static uint32_t sdl_system_audio_channel_play(uint32_t channel, uint32_t sample_descriptor,
                                              uint32_t loop, uint32_t enabled)
{
    const uint32_t arguments[12] = {channel, sample_descriptor, loop, enabled};
    return sdl_api_call(2, 0x5c, arguments);
}
/** 继续 SDL 音频设备。 */
static uint32_t sdl_system_audio_device_resume(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(2, 0x60, arguments);
}
/** 暂停 SDL 音频设备。 */
static uint32_t sdl_system_audio_device_pause(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(2, 0x64, arguments);
}
/** 关闭 SDL 音频设备并清理混音状态。 */
static uint32_t sdl_system_audio_device_close(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(2, 0x68, arguments);
}
/** 返回桌面兼容层系统状态。 */
static uint32_t sdl_system_system_status(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(2, 0x8c, arguments);
}
/** 返回桌面兼容层的能力标志。 */
static uint32_t sdl_system_system_capabilities(void)
{
    const uint32_t arguments[12] = {0};
    return sdl_api_call(2, 0x90, arguments);
}
H1SystemApi native_sys = {
    .audio_volume_set = sdl_system_audio_volume_set,
    .audio_volume_get = sdl_system_audio_volume_get,
    .audio_channel_stop = sdl_system_audio_channel_stop,
    .audio_sample_release = sdl_system_audio_sample_release,
    .audio_device_open = sdl_system_audio_device_open,
    .audio_channel_play = sdl_system_audio_channel_play,
    .audio_device_resume = sdl_system_audio_device_resume,
    .audio_device_pause = sdl_system_audio_device_pause,
    .audio_device_close = sdl_system_audio_device_close,
    .system_status = sdl_system_system_status,
    .system_capabilities = sdl_system_system_capabilities,
};

/** 取得总单元、可用单元、每单元扇区数及每扇区字节数。 */
static uint32_t sdl_files_filesystem_capacity(uint32_t device, uint32_t capacity)
{
    const uint32_t arguments[12] = {device, capacity};
    return sdl_api_call(1, 0x48, arguments);
}
H1FileApi native_files = {
    .filesystem_capacity = sdl_files_filesystem_capacity,
};

/** 接收原程序的诊断消息。 */
static uint32_t sdl_resources_diagnostic_log(uint32_t format, uint32_t value)
{
    const uint32_t arguments[12] = {format, value};
    return sdl_api_call(4, 0x94, arguments);
}
H1ResourceApi native_resources = {
    .diagnostic_log = sdl_resources_diagnostic_log,
};
