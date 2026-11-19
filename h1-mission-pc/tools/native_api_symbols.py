"""Named contracts for the H1 API slots implemented by the SDL adapter."""
APIS={}


def api(table,records):
    for line in records.strip().splitlines():
        offset,name,summary,*roles=line.split('|')
        APIS[table,int(offset,16)]=dict(name=name,summary=summary,
            parameters=roles[0].split(',') if roles and roles[0] else [])


api('gui','''
2b8|message_box_extended|显示带标题和按钮类型的宿主消息窗口。|owner,message,title,buttons
6e0|application_ready|报告 SDL 应用环境已经就绪。
6a8|application_enable|应用原程序的启用请求。|enabled
84c|session_begin|开始桌面游戏会话。
850|session_end|结束桌面游戏会话。
854|event_poll|轮询输入、定时器及窗口事件，写入三字事件记录。|event
858|event_post|向游戏事件队列写入一个事件。|event_type,event_code,event_position
85c|event_clear_queue|清空待处理的游戏事件。
860|heap_allocate|分配原生内存，返回 32 位指针。|byte_count
864|heap_release|释放原生内存。|allocation
868|format_string|保留原格式化接口的参数契约。|destination,format,first_argument,second_argument
86c|string_copy|复制零结尾字节串。|destination,source
870|string_length|取得零结尾字节串长度。|text
874|string_compare|比较两个零结尾字节串。|left,right
878|bytes_move|按允许重叠的规则移动字节。|destination,source,byte_count
87c|bytes_fill|按指定字节值填充缓冲区。|destination,value,byte_count
880|integer_format|按指定进制格式化整数。|value,destination,base
884|screen_bounds|读取逻辑屏幕和客户区矩形。|screen_rectangles
888|random_seed|设置宿主兼容随机数的初值。|seed
88c|random_next|返回宿主兼容伪随机数。
890|timer_start|启动游戏定时事件。|timer_id,interval_ms
894|timer_stop|停止游戏定时事件。|timer_id
898|canvas_create|创建一个逻辑屏幕大小的独立画布。
89c|canvas_release|释放独立画布。|canvas
8a0|canvas_copy|把源画布复制到目标画布。|destination_canvas,source_canvas
8a8|canvas_copy_region|在画布之间复制指定矩形区域。|destination_x,destination_y,width,height,source_x,source_y,destination_canvas,source_canvas
8bc|canvas_clear|把画布清为默认背景。|canvas
8c0|canvas_clear_region|按原接口规则清理画布区域。|left,top,right,bottom,canvas
8c4|image_blit|绘制已解码图片中的指定区域。|destination_x,destination_y,width,height,source_x,source_y,image,draw_flags,source_stride,canvas,opaque
8c8|image_blit_alpha|按透明和混合参数绘制图片。|destination_x,destination_y,width,height,source_x,source_y,image,draw_flags,source_stride,canvas,opaque,opacity
8dc|line_draw|在目标画布上绘制线段。|x1,y1,x2,y2,color,line_style,canvas
8e0|rectangle_outline|绘制矩形边框。|left,top,right,bottom,color,line_style,canvas
8e4|rectangle_fill|用指定颜色填充矩形。|left,top,right,bottom,color,canvas
8f4|canvas_read_pixels|返回画布像素指针，用于原截图接口。|pixel_pointer_out,canvas
8f8|canvas_flush|处理原固件画布刷新请求。|canvas,reserved
8fc|text_background_set|设置指定画布的文字背景色。|color,canvas
900|text_foreground_set|设置指定画布的文字前景色。|color,canvas
904|text_style_set|应用原文字样式选项。|text_style,canvas
908|font_select|选择与原字号对应的字体。|font_id,canvas
90c|font_metrics|取得当前字体字宽和字高。|font_metrics,canvas
910|text_draw|在指定位置绘制文字。|x,y,text,canvas
914|text_draw_mode|按透明或不透明模式绘制文字。|x,y,text,canvas,background_mode
91c|file_remove|删除原游戏路径对应的宿主数据文件。|path
924|file_close|关闭宿主文件句柄。|file_handle
934|file_open|按原游戏路径和模式打开宿主数据文件。|path,mode
938|file_write_character|向文件写入一个字节。|character,file_handle
93c|file_read_character|保留原单字符读取接口的参数布局。|file_handle,reserved
940|file_read|从文件读取固定大小的记录。|destination,element_size,element_count,file_handle
944|file_seek|按指定基准移动文件位置。|file_handle,offset,origin
948|file_position|返回文件当前位置。|file_handle
94c|file_write|向文件写入固定大小的记录。|source,element_size,element_count,file_handle
98c|image_decode|创建图片描述并解码原格式数据。|image_descriptor,encoded_data,decode_flags,byte_count
990|image_release|释放已解码图片的像素数据。|image_descriptor
994|image_pixels_lock|取得图片像素、尺寸及步长描述。|pixel_descriptor,image_descriptor
998|wireless_configure|处理无线接口配置；桌面独立运行时不连接物理网络。|configuration,flags
99c|wireless_initialize|初始化无线兼容接口；桌面后端没有对端。|timeout
9a0|wireless_tx_configure|应用原无线发送通道配置。|configuration
9a4|wireless_rx_configure|应用原无线接收通道配置。|configuration
9bc|wireless_receive|尝试接收原无线数据；独立桌面后端无对端数据。|channel,buffer,byte_count,flags
9c0|wireless_send|尝试发送原无线数据；独立桌面后端返回不可发送。|buffer,byte_count,flags
9c4|wireless_ready|返回无线兼容层的初始化状态。
9d8|key_is_down|查询原 H1 键码对应的按下状态。|key_code
9dc|message_box|显示宿主消息窗口并返回按钮结果。|message,title,buttons
9e8|text_input_dialog|通过宿主窗口收集文字并转换为 GBK。|text_buffer,capacity,title
9f4|image_pixels_query|取得图片像素和尺寸描述。|pixel_descriptor,image_descriptor
aa4|application_register|记录原应用的会话注册请求。|application_name,flags
aa8|application_unregister|结束原应用的会话注册。|application_name,flags
ad8|input_method_enable|应用原输入法开关请求。|enabled
adc|input_method_status|查询宿主输入法兼容状态。
''')

api('system','''
40|audio_volume_set|设置全局音量并同步 SDL 混音器。|volume
44|audio_volume_get|取得全局音量。
50|audio_channel_stop|处理指定声音通道的停止请求。|channel
54|audio_sample_release|释放声音描述引用的采样数据。|sample_descriptor
58|audio_device_open|按原配置建立 SDL 音频设备。|audio_configuration
5c|audio_channel_play|把声音描述加入指定通道。|channel,sample_descriptor,loop,enabled
60|audio_device_resume|继续 SDL 音频设备。
64|audio_device_pause|暂停 SDL 音频设备。
68|audio_device_close|关闭 SDL 音频设备并清理混音状态。
8c|system_status|返回桌面兼容层系统状态。
90|system_capabilities|返回桌面兼容层的能力标志。
''')

api('files','''
48|filesystem_capacity|取得总单元、可用单元、每单元扇区数及每扇区字节数。|device,capacity
''')

api('resources','''
94|diagnostic_log|接收原程序的诊断消息。|format,value
''')


def identifier_map():
    names={}
    for (table,offset),info in APIS.items():
        # Only overlapping slot 0x48 is outside the GUI table; slot names are
        # unique across the contracts used by the recovered game.
        names['api_'+format(offset,'x')]=info['name']
        table_type={'gui':'H1GuiApi','system':'H1SystemApi','files':'H1FileApi','resources':'H1ResourceApi'}[table]
        names[table_type+'_'+format(offset,'x')]=table_type+'_'+info['name']+'_Fn'
    return names
