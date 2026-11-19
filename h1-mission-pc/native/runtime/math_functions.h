#ifndef MISSION_RUNTIME_MATH_FUNCTIONS_H
#define MISSION_RUNTIME_MATH_FUNCTIONS_H
#include "compat/scalar_types.h"

/**
 * 按原数学库错误处理约定计算双精度幂。
 */
uint64_t math_pow_words(uint32_t base_low, uint32_t base_high, uint32_t exponent_low,
                        uint32_t exponent_high);

/**
 * 计算双精度平方根，并处理负数域错误。
 */
uint64_t math_sqrt_words(uint32_t value_low, uint32_t value_high);

/**
 * 计算高精度幂辅助流程使用的对数近似项。
 */
uint32_t math_log_polynomial(uint32_t value_low, uint32_t value_high);

#endif
