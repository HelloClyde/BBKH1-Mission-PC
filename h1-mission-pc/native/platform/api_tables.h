#ifndef MISSION_API_TABLES_H
#define MISSION_API_TABLES_H
#include <stdint.h>
/* Typed host services retain the original 32-bit table offsets. */
/** 显示带标题和按钮类型的宿主消息窗口。 */
typedef uint32_t H1GuiApi_message_box_extended_Fn(uint32_t owner, uint32_t message, uint32_t title,
                                                  uint32_t buttons);
/** 应用原程序的启用请求。 */
typedef uint32_t H1GuiApi_application_enable_Fn(uint32_t enabled);
/** 报告 SDL 应用环境已经就绪。 */
typedef uint32_t H1GuiApi_application_ready_Fn(void);
/** 开始桌面游戏会话。 */
typedef uint32_t H1GuiApi_session_begin_Fn(void);
/** 结束桌面游戏会话。 */
typedef uint32_t H1GuiApi_session_end_Fn(void);
/** 轮询输入、定时器及窗口事件，写入三字事件记录。 */
typedef uint32_t H1GuiApi_event_poll_Fn(uint32_t event);
/** 向游戏事件队列写入一个事件。 */
typedef uint32_t H1GuiApi_event_post_Fn(uint32_t event_type, uint32_t event_code,
                                        uint32_t event_position);
/** 清空待处理的游戏事件。 */
typedef uint32_t H1GuiApi_event_clear_queue_Fn(void);
/** 分配原生内存，返回 32 位指针。 */
typedef uint32_t H1GuiApi_heap_allocate_Fn(uint32_t byte_count);
/** 释放原生内存。 */
typedef uint32_t H1GuiApi_heap_release_Fn(uint32_t allocation);
/** 保留原格式化接口的参数契约。 */
typedef uint32_t H1GuiApi_format_string_Fn(uint32_t destination, uint32_t format,
                                           uint32_t first_argument, uint32_t second_argument);
/** 复制零结尾字节串。 */
typedef uint32_t H1GuiApi_string_copy_Fn(uint32_t destination, uint32_t source);
/** 取得零结尾字节串长度。 */
typedef uint32_t H1GuiApi_string_length_Fn(uint32_t text);
/** 比较两个零结尾字节串。 */
typedef uint32_t H1GuiApi_string_compare_Fn(uint32_t left, uint32_t right);
/** 按允许重叠的规则移动字节。 */
typedef uint32_t H1GuiApi_bytes_move_Fn(uint32_t destination, uint32_t source, uint32_t byte_count);
/** 按指定字节值填充缓冲区。 */
typedef uint32_t H1GuiApi_bytes_fill_Fn(uint32_t destination, uint32_t value, uint32_t byte_count);
/** 按指定进制格式化整数。 */
typedef uint32_t H1GuiApi_integer_format_Fn(uint32_t value, uint32_t destination, uint32_t base);
/** 读取逻辑屏幕和客户区矩形。 */
typedef uint32_t H1GuiApi_screen_bounds_Fn(uint32_t screen_rectangles);
/** 设置宿主兼容随机数的初值。 */
typedef uint32_t H1GuiApi_random_seed_Fn(uint32_t seed);
/** 返回宿主兼容伪随机数。 */
typedef uint32_t H1GuiApi_random_next_Fn(void);
/** 启动游戏定时事件。 */
typedef uint32_t H1GuiApi_timer_start_Fn(uint32_t timer_id, uint32_t interval_ms);
/** 停止游戏定时事件。 */
typedef uint32_t H1GuiApi_timer_stop_Fn(uint32_t timer_id);
/** 创建一个逻辑屏幕大小的独立画布。 */
typedef uint32_t H1GuiApi_canvas_create_Fn(void);
/** 释放独立画布。 */
typedef uint32_t H1GuiApi_canvas_release_Fn(uint32_t canvas);
/** 把源画布复制到目标画布。 */
typedef uint32_t H1GuiApi_canvas_copy_Fn(uint32_t destination_canvas, uint32_t source_canvas);
/** 在画布之间复制指定矩形区域。 */
typedef uint32_t H1GuiApi_canvas_copy_region_Fn(uint32_t destination_x, uint32_t destination_y,
                                                uint32_t width, uint32_t height, uint32_t source_x,
                                                uint32_t source_y, uint32_t destination_canvas,
                                                uint32_t source_canvas);
/** 把画布清为默认背景。 */
typedef uint32_t H1GuiApi_canvas_clear_Fn(uint32_t canvas);
/** 按原接口规则清理画布区域。 */
typedef uint32_t H1GuiApi_canvas_clear_region_Fn(uint32_t left, uint32_t top, uint32_t right,
                                                 uint32_t bottom, uint32_t canvas);
/** 绘制已解码图片中的指定区域。 */
typedef uint32_t H1GuiApi_image_blit_Fn(uint32_t destination_x, uint32_t destination_y,
                                        uint32_t width, uint32_t height, uint32_t source_x,
                                        uint32_t source_y, uint32_t image, uint32_t draw_flags,
                                        uint32_t source_stride, uint32_t canvas, uint32_t opaque);
/** 按透明和混合参数绘制图片。 */
typedef uint32_t H1GuiApi_image_blit_alpha_Fn(uint32_t destination_x, uint32_t destination_y,
                                              uint32_t width, uint32_t height, uint32_t source_x,
                                              uint32_t source_y, uint32_t image,
                                              uint32_t draw_flags, uint32_t source_stride,
                                              uint32_t canvas, uint32_t opaque, uint32_t opacity);
/** 在目标画布上绘制线段。 */
typedef uint32_t H1GuiApi_line_draw_Fn(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2,
                                       uint32_t color, uint32_t line_style, uint32_t canvas);
/** 绘制矩形边框。 */
typedef uint32_t H1GuiApi_rectangle_outline_Fn(uint32_t left, uint32_t top, uint32_t right,
                                               uint32_t bottom, uint32_t color, uint32_t line_style,
                                               uint32_t canvas);
/** 用指定颜色填充矩形。 */
typedef uint32_t H1GuiApi_rectangle_fill_Fn(uint32_t left, uint32_t top, uint32_t right,
                                            uint32_t bottom, uint32_t color, uint32_t canvas);
/** 返回画布像素指针，用于原截图接口。 */
typedef uint32_t H1GuiApi_canvas_read_pixels_Fn(uint32_t pixel_pointer_out, uint32_t canvas);
/** 处理原固件画布刷新请求。 */
typedef uint32_t H1GuiApi_canvas_flush_Fn(uint32_t canvas, uint32_t reserved);
/** 设置指定画布的文字背景色。 */
typedef uint32_t H1GuiApi_text_background_set_Fn(uint32_t color, uint32_t canvas);
/** 设置指定画布的文字前景色。 */
typedef uint32_t H1GuiApi_text_foreground_set_Fn(uint32_t color, uint32_t canvas);
/** 应用原文字样式选项。 */
typedef uint32_t H1GuiApi_text_style_set_Fn(uint32_t text_style, uint32_t canvas);
/** 选择与原字号对应的字体。 */
typedef uint32_t H1GuiApi_font_select_Fn(uint32_t font_id, uint32_t canvas);
/** 取得当前字体字宽和字高。 */
typedef uint32_t H1GuiApi_font_metrics_Fn(uint32_t font_metrics, uint32_t canvas);
/** 在指定位置绘制文字。 */
typedef uint32_t H1GuiApi_text_draw_Fn(uint32_t x, uint32_t y, uint32_t text, uint32_t canvas);
/** 按透明或不透明模式绘制文字。 */
typedef uint32_t H1GuiApi_text_draw_mode_Fn(uint32_t x, uint32_t y, uint32_t text, uint32_t canvas,
                                            uint32_t background_mode);
/** 删除原游戏路径对应的宿主数据文件。 */
typedef uint32_t H1GuiApi_file_remove_Fn(uint32_t path);
/** 关闭宿主文件句柄。 */
typedef uint32_t H1GuiApi_file_close_Fn(uint32_t file_handle);
/** 按原游戏路径和模式打开宿主数据文件。 */
typedef uint32_t H1GuiApi_file_open_Fn(uint32_t path, uint32_t mode);
/** 向文件写入一个字节。 */
typedef uint32_t H1GuiApi_file_write_character_Fn(uint32_t character, uint32_t file_handle);
/** 保留原单字符读取接口的参数布局。 */
typedef uint32_t H1GuiApi_file_read_character_Fn(uint32_t file_handle, uint32_t reserved);
/** 从文件读取固定大小的记录。 */
typedef uint32_t H1GuiApi_file_read_Fn(uint32_t destination, uint32_t element_size,
                                       uint32_t element_count, uint32_t file_handle);
/** 按指定基准移动文件位置。 */
typedef uint32_t H1GuiApi_file_seek_Fn(uint32_t file_handle, uint32_t offset, uint32_t origin);
/** 返回文件当前位置。 */
typedef uint32_t H1GuiApi_file_position_Fn(uint32_t file_handle);
/** 向文件写入固定大小的记录。 */
typedef uint32_t H1GuiApi_file_write_Fn(uint32_t source, uint32_t element_size,
                                        uint32_t element_count, uint32_t file_handle);
/** 创建图片描述并解码原格式数据。 */
typedef uint32_t H1GuiApi_image_decode_Fn(uint32_t image_descriptor, uint32_t encoded_data,
                                          uint32_t decode_flags, uint32_t byte_count);
/** 释放已解码图片的像素数据。 */
typedef uint32_t H1GuiApi_image_release_Fn(uint32_t image_descriptor);
/** 取得图片像素、尺寸及步长描述。 */
typedef uint32_t H1GuiApi_image_pixels_lock_Fn(uint32_t pixel_descriptor,
                                               uint32_t image_descriptor);
/** 处理无线接口配置；桌面独立运行时不连接物理网络。 */
typedef uint32_t H1GuiApi_wireless_configure_Fn(uint32_t configuration, uint32_t flags);
/** 初始化无线兼容接口；桌面后端没有对端。 */
typedef uint32_t H1GuiApi_wireless_initialize_Fn(uint32_t timeout);
/** 应用原无线发送通道配置。 */
typedef uint32_t H1GuiApi_wireless_tx_configure_Fn(uint32_t configuration);
/** 应用原无线接收通道配置。 */
typedef uint32_t H1GuiApi_wireless_rx_configure_Fn(uint32_t configuration);
/** 尝试接收原无线数据；独立桌面后端无对端数据。 */
typedef uint32_t H1GuiApi_wireless_receive_Fn(uint32_t channel, uint32_t buffer,
                                              uint32_t byte_count, uint32_t flags);
/** 尝试发送原无线数据；独立桌面后端返回不可发送。 */
typedef uint32_t H1GuiApi_wireless_send_Fn(uint32_t buffer, uint32_t byte_count, uint32_t flags);
/** 返回无线兼容层的初始化状态。 */
typedef uint32_t H1GuiApi_wireless_ready_Fn(void);
/** 查询原 H1 键码对应的按下状态。 */
typedef uint32_t H1GuiApi_key_is_down_Fn(uint32_t key_code);
/** 显示宿主消息窗口并返回按钮结果。 */
typedef uint32_t H1GuiApi_message_box_Fn(uint32_t message, uint32_t title, uint32_t buttons);
/** 通过宿主窗口收集文字并转换为 GBK。 */
typedef uint32_t H1GuiApi_text_input_dialog_Fn(uint32_t text_buffer, uint32_t capacity,
                                               uint32_t title);
/** 取得图片像素和尺寸描述。 */
typedef uint32_t H1GuiApi_image_pixels_query_Fn(uint32_t pixel_descriptor,
                                                uint32_t image_descriptor);
/** 记录原应用的会话注册请求。 */
typedef uint32_t H1GuiApi_application_register_Fn(uint32_t application_name, uint32_t flags);
/** 结束原应用的会话注册。 */
typedef uint32_t H1GuiApi_application_unregister_Fn(uint32_t application_name, uint32_t flags);
/** 应用原输入法开关请求。 */
typedef uint32_t H1GuiApi_input_method_enable_Fn(uint32_t enabled);
/** 查询宿主输入法兼容状态。 */
typedef uint32_t H1GuiApi_input_method_status_Fn(void);

typedef struct H1GuiApi {
    uint8_t reserved_0[696];
    H1GuiApi_message_box_extended_Fn *message_box_extended;
    uint8_t reserved_2bc[1004];
    H1GuiApi_application_enable_Fn *application_enable;
    uint8_t reserved_6ac[52];
    H1GuiApi_application_ready_Fn *application_ready;
    uint8_t reserved_6e4[360];
    H1GuiApi_session_begin_Fn *session_begin;
    H1GuiApi_session_end_Fn *session_end;
    H1GuiApi_event_poll_Fn *event_poll;
    H1GuiApi_event_post_Fn *event_post;
    H1GuiApi_event_clear_queue_Fn *event_clear_queue;
    H1GuiApi_heap_allocate_Fn *heap_allocate;
    H1GuiApi_heap_release_Fn *heap_release;
    H1GuiApi_format_string_Fn *format_string;
    H1GuiApi_string_copy_Fn *string_copy;
    H1GuiApi_string_length_Fn *string_length;
    H1GuiApi_string_compare_Fn *string_compare;
    H1GuiApi_bytes_move_Fn *bytes_move;
    H1GuiApi_bytes_fill_Fn *bytes_fill;
    H1GuiApi_integer_format_Fn *integer_format;
    H1GuiApi_screen_bounds_Fn *screen_bounds;
    H1GuiApi_random_seed_Fn *random_seed;
    H1GuiApi_random_next_Fn *random_next;
    H1GuiApi_timer_start_Fn *timer_start;
    H1GuiApi_timer_stop_Fn *timer_stop;
    H1GuiApi_canvas_create_Fn *canvas_create;
    H1GuiApi_canvas_release_Fn *canvas_release;
    H1GuiApi_canvas_copy_Fn *canvas_copy;
    uint8_t reserved_8a4[4];
    H1GuiApi_canvas_copy_region_Fn *canvas_copy_region;
    uint8_t reserved_8ac[16];
    H1GuiApi_canvas_clear_Fn *canvas_clear;
    H1GuiApi_canvas_clear_region_Fn *canvas_clear_region;
    H1GuiApi_image_blit_Fn *image_blit;
    H1GuiApi_image_blit_alpha_Fn *image_blit_alpha;
    uint8_t reserved_8cc[16];
    H1GuiApi_line_draw_Fn *line_draw;
    H1GuiApi_rectangle_outline_Fn *rectangle_outline;
    H1GuiApi_rectangle_fill_Fn *rectangle_fill;
    uint8_t reserved_8e8[12];
    H1GuiApi_canvas_read_pixels_Fn *canvas_read_pixels;
    H1GuiApi_canvas_flush_Fn *canvas_flush;
    H1GuiApi_text_background_set_Fn *text_background_set;
    H1GuiApi_text_foreground_set_Fn *text_foreground_set;
    H1GuiApi_text_style_set_Fn *text_style_set;
    H1GuiApi_font_select_Fn *font_select;
    H1GuiApi_font_metrics_Fn *font_metrics;
    H1GuiApi_text_draw_Fn *text_draw;
    H1GuiApi_text_draw_mode_Fn *text_draw_mode;
    uint8_t reserved_918[4];
    H1GuiApi_file_remove_Fn *file_remove;
    uint8_t reserved_920[4];
    H1GuiApi_file_close_Fn *file_close;
    uint8_t reserved_928[12];
    H1GuiApi_file_open_Fn *file_open;
    H1GuiApi_file_write_character_Fn *file_write_character;
    H1GuiApi_file_read_character_Fn *file_read_character;
    H1GuiApi_file_read_Fn *file_read;
    H1GuiApi_file_seek_Fn *file_seek;
    H1GuiApi_file_position_Fn *file_position;
    H1GuiApi_file_write_Fn *file_write;
    uint8_t reserved_950[60];
    H1GuiApi_image_decode_Fn *image_decode;
    H1GuiApi_image_release_Fn *image_release;
    H1GuiApi_image_pixels_lock_Fn *image_pixels_lock;
    H1GuiApi_wireless_configure_Fn *wireless_configure;
    H1GuiApi_wireless_initialize_Fn *wireless_initialize;
    H1GuiApi_wireless_tx_configure_Fn *wireless_tx_configure;
    H1GuiApi_wireless_rx_configure_Fn *wireless_rx_configure;
    uint8_t reserved_9a8[20];
    H1GuiApi_wireless_receive_Fn *wireless_receive;
    H1GuiApi_wireless_send_Fn *wireless_send;
    H1GuiApi_wireless_ready_Fn *wireless_ready;
    uint8_t reserved_9c8[16];
    H1GuiApi_key_is_down_Fn *key_is_down;
    H1GuiApi_message_box_Fn *message_box;
    uint8_t reserved_9e0[8];
    H1GuiApi_text_input_dialog_Fn *text_input_dialog;
    uint8_t reserved_9ec[8];
    H1GuiApi_image_pixels_query_Fn *image_pixels_query;
    uint8_t reserved_9f8[172];
    H1GuiApi_application_register_Fn *application_register;
    H1GuiApi_application_unregister_Fn *application_unregister;
    uint8_t reserved_aac[44];
    H1GuiApi_input_method_enable_Fn *input_method_enable;
    H1GuiApi_input_method_status_Fn *input_method_status;
} H1GuiApi;
extern H1GuiApi native_gui;

/** 设置全局音量并同步 SDL 混音器。 */
typedef uint32_t H1SystemApi_audio_volume_set_Fn(uint32_t volume);
/** 取得全局音量。 */
typedef uint32_t H1SystemApi_audio_volume_get_Fn(void);
/** 处理指定声音通道的停止请求。 */
typedef uint32_t H1SystemApi_audio_channel_stop_Fn(uint32_t channel);
/** 释放声音描述引用的采样数据。 */
typedef uint32_t H1SystemApi_audio_sample_release_Fn(uint32_t sample_descriptor);
/** 按原配置建立 SDL 音频设备。 */
typedef uint32_t H1SystemApi_audio_device_open_Fn(uint32_t audio_configuration);
/** 把声音描述加入指定通道。 */
typedef uint32_t H1SystemApi_audio_channel_play_Fn(uint32_t channel, uint32_t sample_descriptor,
                                                   uint32_t loop, uint32_t enabled);
/** 继续 SDL 音频设备。 */
typedef uint32_t H1SystemApi_audio_device_resume_Fn(void);
/** 暂停 SDL 音频设备。 */
typedef uint32_t H1SystemApi_audio_device_pause_Fn(void);
/** 关闭 SDL 音频设备并清理混音状态。 */
typedef uint32_t H1SystemApi_audio_device_close_Fn(void);
/** 返回桌面兼容层系统状态。 */
typedef uint32_t H1SystemApi_system_status_Fn(void);
/** 返回桌面兼容层的能力标志。 */
typedef uint32_t H1SystemApi_system_capabilities_Fn(void);

typedef struct H1SystemApi {
    uint8_t reserved_0[64];
    H1SystemApi_audio_volume_set_Fn *audio_volume_set;
    H1SystemApi_audio_volume_get_Fn *audio_volume_get;
    uint8_t reserved_48[8];
    H1SystemApi_audio_channel_stop_Fn *audio_channel_stop;
    H1SystemApi_audio_sample_release_Fn *audio_sample_release;
    H1SystemApi_audio_device_open_Fn *audio_device_open;
    H1SystemApi_audio_channel_play_Fn *audio_channel_play;
    H1SystemApi_audio_device_resume_Fn *audio_device_resume;
    H1SystemApi_audio_device_pause_Fn *audio_device_pause;
    H1SystemApi_audio_device_close_Fn *audio_device_close;
    uint8_t reserved_6c[32];
    H1SystemApi_system_status_Fn *system_status;
    H1SystemApi_system_capabilities_Fn *system_capabilities;
} H1SystemApi;
extern H1SystemApi native_sys;

/** 取得总单元、可用单元、每单元扇区数及每扇区字节数。 */
typedef uint32_t H1FileApi_filesystem_capacity_Fn(uint32_t device, uint32_t capacity);

typedef struct H1FileApi {
    uint8_t reserved_0[72];
    H1FileApi_filesystem_capacity_Fn *filesystem_capacity;
} H1FileApi;
extern H1FileApi native_files;

/** 接收原程序的诊断消息。 */
typedef uint32_t H1ResourceApi_diagnostic_log_Fn(uint32_t format, uint32_t value);

typedef struct H1ResourceApi {
    uint8_t reserved_0[148];
    H1ResourceApi_diagnostic_log_Fn *diagnostic_log;
} H1ResourceApi;
extern H1ResourceApi native_resources;

#endif
