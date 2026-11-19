#ifndef MISSION_RUNTIME_FORMATTING_H
#define MISSION_RUNTIME_FORMATTING_H
#include "compat/scalar_types.h"

/**
 * 返回原运行库错误码的存储地址。
 */
uint8_t *runtime_errno_address(void);

/**
 * 保留原数学运行库的空消息钩子。
 */
uint32_t runtime_math_message_hook(void);

/**
 * 向原运行库的标准流接口写出零结尾字符串。
 */
uint32_t runtime_write_text(char *text, int stream_handle);

/**
 * 按格式串和原字参数序列向缓冲区写入文本。
 */
int format_to_buffer(uint8_t *destination, uint32_t format, uint32_t first_argument,
                     uint32_t second_argument);

#endif
