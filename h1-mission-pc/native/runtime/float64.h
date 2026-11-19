#ifndef MISSION_RUNTIME_FLOAT64_H
#define MISSION_RUNTIME_FLOAT64_H
#include "compat/scalar_types.h"

/**
 * 计算两个双精度字对的和，返回完整 64 位结果。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint64_t soft_f64_add(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                      uint32_t right_high);

/**
 * 计算两个双精度字对的差。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint64_t soft_f64_subtract(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                           uint32_t right_high);

/**
 * 计算两个双精度字对的乘积。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint64_t soft_f64_multiply(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                           uint32_t right_high);

/**
 * 计算两个双精度字对的商。
 */
uint64_t soft_f64_divide(uint32_t numerator_low, uint32_t numerator_high, uint32_t denominator_low,
                         uint32_t denominator_high);

/**
 * 比较双精度字对，保持原相等判定入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                uint32_t right_high);

/**
 * 比较双精度字对，保持原不等判定入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_not_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                    uint32_t right_high);

/**
 * 比较双精度字对，无序时返回负值。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_greater(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                  uint32_t right_high);

/**
 * 比较双精度字对，保持原大于等于入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_greater_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                        uint32_t right_high);

/**
 * 比较双精度字对，无序时返回正值。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_less(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                               uint32_t right_high);

/**
 * 比较双精度字对，保持原小于等于入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_less_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                     uint32_t right_high);

/**
 * 将有符号整数转换为双精度字对。
 */
uint64_t soft_i32_to_f64(uint32_t value);

/**
 * 将双精度字对转换为有符号整数。
 */
uint32_t soft_f64_to_i32(uint32_t value_low, uint32_t value_high);

/**
 * 反转双精度数的符号，保留特殊值约定。
 */
uint64_t soft_f64_negate(uint32_t value_low, uint32_t value_high);

/**
 * 按独立字段构造展开格式，再打包成双精度字对。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint64_t soft_f64_pack_components(uint32_t classification, uint32_t sign, uint32_t exponent,
                                  uint32_t reserved, uint32_t mantissa_high, uint32_t guard_bits);

/**
 * 将双精度字对舍入为单精度位模式。
 */
uint32_t soft_f64_to_f32(uint32_t value_low, uint32_t value_high);

#endif
