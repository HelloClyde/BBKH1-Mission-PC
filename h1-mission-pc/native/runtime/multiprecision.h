#ifndef MISSION_RUNTIME_MULTIPRECISION_H
#define MISSION_RUNTIME_MULTIPRECISION_H
#include "compat/scalar_types.h"

/**
 * 根据指数范围选择多精度数的双精度转换方法。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_to_f64_words(int *source, uint32_t *result, uint32_t precision);

/**
 * 把双精度字对展开成指定精度的数字序列。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_from_f64_words(uint32_t value_low, uint32_t value_high, uint32_t *result,
                           int precision);

/**
 * 按符号选择多精度绝对值加减并规范化结果。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_add(int left, int right, int result, uint32_t precision);

/**
 * 计算两个多精度数之差并保留结果符号。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_subtract(int left, int right, int result, uint32_t precision);

/**
 * 逐段卷积两个多精度数字序列并规范化乘积。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_multiply(int *left, int *right, int *result, int precision);

/**
 * 用多精度倒数与乘法求商。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_divide(int numerator, uint32_t denominator, int result, uint32_t precision);

/**
 * 对多精度参数比值进行对数辅助计算。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_log_ratio(int numerator, int denominator, uint32_t result, uint32_t precision);

#endif
