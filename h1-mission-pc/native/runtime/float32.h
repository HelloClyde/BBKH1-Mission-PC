#ifndef MISSION_RUNTIME_FLOAT32_H
#define MISSION_RUNTIME_FLOAT32_H
#include "compat/scalar_types.h"

/**
 * 把单精度位模式转换为原约定的无符号整数。
 * @param value_word IEEE 754 单精度位模式。
 */
int soft_f32_to_u32(uint32_t value_word);

/**
 * 计算两个单精度位模式的和。
 */
uint32_t soft_f32_add(uint32_t left_word, uint32_t right_word);

/**
 * 计算两个单精度位模式的差。
 */
uint32_t soft_f32_subtract(uint32_t left_word, uint32_t right_word);

/**
 * 计算两个单精度位模式的乘积。
 */
uint32_t soft_f32_multiply(uint32_t left_word, uint32_t right_word);

/**
 * 计算两个单精度位模式的商。
 */
uint32_t soft_f32_divide(uint32_t numerator_word, uint32_t denominator_word);

/**
 * 比较单精度数；无序比较返回正值。
 */
uint32_t soft_f32_compare_unordered_positive(uint32_t left_word, uint32_t right_word);

/**
 * 比较单精度数，保持原小于等于辅助入口的无序约定。
 */
uint32_t soft_f32_compare_for_less_equal(uint32_t left_word, uint32_t right_word);

/**
 * 将有符号整数转换为单精度位模式。
 */
uint32_t soft_i32_to_f32(uint32_t value);

/**
 * 按原舍入约定将单精度位模式转换为有符号整数。
 * @param value_word IEEE 754 单精度位模式。
 */
uint32_t soft_f32_to_i32(uint32_t value_word);

/**
 * 将单精度位模式扩展为双精度字对。
 * @param value_word IEEE 754 单精度位模式。
 */
uint64_t soft_f32_to_f64(uint32_t value_word);

/**
 * 按独立参数提供的各字段构建单精度位模式。
 */
uint32_t soft_f32_pack_components(uint32_t classification, uint32_t sign, uint32_t exponent,
                                  uint32_t mantissa);

#endif
