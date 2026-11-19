#ifndef MISSION_RUNTIME_STRINGS_H
#define MISSION_RUNTIME_STRINGS_H
#include "compat/scalar_types.h"

/**
 * 返回零结尾字符串的字节数，空指针返回零。
 */
int string_length(char *text);

/**
 * 按十进制解析字符串中的整数。
 */
uint32_t string_to_decimal(uint32_t text);

/**
 * 复制字符串及其末尾零字节，返回目标地址。
 */
char *string_copy(char *destination, char *source);

/**
 * 将指定字节重复写入目标缓冲区。
 */
uint8_t *bytes_fill(uint8_t *destination, uint8_t value, int byte_count);

/**
 * 按地址递增顺序复制字节；保持原版重叠复制规则。
 */
uint8_t *bytes_copy_forward(uint8_t *destination, uint8_t *source, int byte_count);

/**
 * 判断字符是否为十进制数字，保留原返回约定。
 */
int ascii_digit_value(char character);

/**
 * 把源字符串追加到目标字符串末尾。
 */
char *string_append(char *destination, char *source);

/**
 * 按无符号字节比较两个零结尾字符串。
 */
int string_compare(uint8_t *left, uint8_t *right);

/**
 * 比较固定长度的两个字节区间。
 */
int bytes_compare(uint8_t *left, uint8_t *right, uint32_t byte_count);

/**
 * 返回原运行库的整数绝对值。
 */
int integer_absolute(int value);

/**
 * 推进原运行库随机状态并返回伪随机数。
 */
uint32_t runtime_random(void);

#endif
