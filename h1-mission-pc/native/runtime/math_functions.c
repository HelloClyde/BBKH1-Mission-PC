/** @file math_functions.c
 * runtime/math_functions：按职责组织的原生 C 实现。
 */
#include "runtime/math_functions.h"
#include "compat/data_layout.h"
#include "runtime/float32.h"
#include "runtime/float64.h"
#include "runtime/formatting.h"
#include "runtime/multiprecision.h"

static uint32_t math_f64_is_nan(uint32_t value_low, uint32_t value_high);
static int64_t math_report_domain_error(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                        uint32_t right_high, int error_kind);
static uint32_t math_error_user_hook(void);
static uint64_t math_pow_kernel(int base_low, uint32_t base_high, int exponent_low,
                                uint32_t exponent_high);
static uint64_t math_pow_high_precision(uint32_t base_low, uint32_t base_high,
                                        uint32_t exponent_low, uint32_t exponent_high,
                                        uint32_t sign_low, uint32_t sign_high, uint32_t result_low,
                                        uint32_t result_high);
static uint64_t math_apply_result_sign(uint32_t sign_low, uint32_t sign_high, uint32_t result_low,
                                       uint32_t result_high);
static uint64_t math_pow_refine_precision(uint32_t base_low, uint32_t base_high,
                                          uint32_t exponent_low, uint32_t exponent_high,
                                          uint32_t *precision);
static uint64_t math_sqrt_kernel(int value_low, uint32_t value_high);
static uint64_t math_round_to_integer_word_pair(uint32_t value_low, uint32_t value_high);
static uint64_t math_copy_sign_words(uint32_t value_low, uint32_t value_high, uint32_t reserved,
                                     uint32_t sign_high);

/**
 * 按原数学库错误处理约定计算双精度幂。
 */
uint64_t math_pow_words(uint32_t base_low, uint32_t base_high, uint32_t exponent_low,
                        uint32_t exponent_high)
{
    uint32_t math_function_value;
    uint64_t math_function_result;

    math_function_result = math_pow_kernel(base_low, base_high, exponent_low, exponent_high);
    if ((((g_math_error_mode == 0) &&
          (math_function_value = math_f64_is_nan(exponent_low, exponent_high),
           math_function_value == 0)) &&
         (math_function_value = math_f64_is_nan(base_low, base_high), math_function_value == 0)) &&
        ((math_function_value = soft_f64_compare_equal(exponent_low, exponent_high, 0, 0),
          math_function_value == 0 &&
              (math_function_value = soft_f64_compare_equal(base_low, base_high, 0, 0),
               math_function_value == 0)))) {
        math_function_result =
            math_report_domain_error(base_low, base_high, exponent_low, exponent_high, 3);
    }
    return math_function_result;
}

/**
 * 计算双精度平方根，并处理负数域错误。
 */
uint64_t math_sqrt_words(uint32_t value_low, uint32_t value_high)
{
    uint32_t math_function_value;
    uint64_t math_function_result;

    math_function_result = math_sqrt_kernel(value_low, value_high);
    if (((g_math_error_mode != -1) && (math_function_value = math_f64_is_nan(value_low, value_high),
                                       math_function_value == 0)) &&
        (math_function_value = soft_f64_compare_less(value_low, value_high, 0, 0),
         (int)math_function_value < 0)) {
        math_function_result =
            math_report_domain_error(value_low, value_high, value_low, value_high, 0x1a);
    }
    return math_function_result;
}

/**
 * 通过指数和尾数字段判断双精度 NaN。
 */
static uint32_t math_f64_is_nan(uint32_t value_low, uint32_t value_high)
{
    return 0x7ff00000 - (value_high & 0x7fffffff | (-value_low | value_low) >> 0x1f) >> 0x1f;
}

/**
 * 按数学错误类型更新错误码和兼容返回值。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 * 修改状态：g_math_error_mode。
 */
static int64_t math_report_domain_error(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                        uint32_t right_high, int error_kind)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint64_t saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    uint32_t high_word;
    uint32_t math_function_value;
    uint8_t *math_function_value_next;
    uint32_t value_high;
    uint32_t inherited_high_word;
    char *text;
    int math_function_value_previous;
    uint64_t value_low;
    uint64_t left_low_next;

    math_function_value_previous = g_math_error_mode;
    switch (error_kind) {
    case 1:
    case 0x65:
    case 0xc9:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_174, k_runtime_math_functions_data_173);
        } else {
            locals.saved_value = soft_f32_to_f64(0x7fbfffff);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_acos__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 2:
    case 0x66:
    case 0xca:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_174, k_runtime_math_functions_data_173);
        } else {
            locals.saved_value = soft_f32_to_f64(0x7fbfffff);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_asin__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 3:
    case 0x67:
    case 0xcb:
        if (g_math_error_mode != 0) {
            runtime_math_message_hook();
            return (uint64_t)inherited_high_word << 0x20;
        }
        locals.saved_value =
            CONCAT44(k_runtime_math_functions_data_174, k_runtime_math_functions_data_173);
        math_function_value = math_error_user_hook();
        if (math_function_value == 0) {
            if (g_math_error_mode == 0) {
                runtime_write_text(k_text_atan2__domain_error, g_runtime_formatting_state_next);
            }
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        }
        break;
    case 4:
    case 0x68:
    case 0xcc:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 5:
    case 0x69:
    case 0xcd:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 6:
    case 0x6a:
    case 0xce:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 7:
    case 0x6b:
    case 0xcf:
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 8:
    case 0x6c:
    case 0xd0:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_y0__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 9:
    case 0x6d:
    case 0xd1:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_y0__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 10:
    case 0x6e:
    case 0xd2:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_y1__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0xb:
    case 0x6f:
    case 0xd3:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_y1__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0xc:
    case 0x70:
    case 0xd4:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_yn__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0xd:
    case 0x71:
    case 0xd5:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_yn__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0xe:
    case 0x72:
    case 0xd6:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0xf:
    case 0x73:
    case 0xd7:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_lgamma__sing_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x10:
    case 0x74:
    case 0xd8:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_log__sing_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x11:
    case 0x75:
    case 0xd9:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_178, k_runtime_math_functions_data_177);
        } else {
            locals.saved_value = soft_f32_to_f64(0x7fbfffff);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_log__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x12:
    case 0x76:
    case 0xda:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_log10__sing_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x13:
    case 0x77:
    case 0xdb:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_178, k_runtime_math_functions_data_177);
        } else {
            locals.saved_value = soft_f32_to_f64(0x7fbfffff);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_log10__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x14:
    case 0x78:
    case 0xdc:
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 0) {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                runtime_write_text(k_text_pow_0_0___domain_error, g_runtime_formatting_state_next);
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        } else {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_182, k_runtime_math_functions_data_181);
        }
        break;
    case 0x15:
    case 0x79:
    case 0xdd:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_174, k_runtime_math_functions_data_173);
            value_low = soft_f64_multiply(right_low, right_high, k_world_player_target_data,
                                          k_world_player_target_data_next);
            value_high = (uint32_t)(value_low >> 0x20);
            math_function_value =
                soft_f64_compare_less(left_low, left_high, g_runtime_math_functions_state,
                                      g_runtime_math_functions_state_next);
            if ((int)math_function_value < 0) {
                left_low_next = math_round_to_integer_word_pair((uint32_t)value_low, value_high);
                high_word = soft_f64_compare_not_equal((uint32_t)left_low_next,
                                                       (uint32_t)(left_low_next >> 0x20),
                                                       (uint32_t)value_low, value_high);
                math_function_value = k_runtime_math_functions_data_177;
                value_high = k_runtime_math_functions_data_178;
                math_function_value_previous = g_math_error_mode;
            joined_r0x83c52ec8:
                g_math_error_mode = math_function_value_previous;
                if (high_word != 0) {
                    locals.saved_value = CONCAT44(value_high, math_function_value);
                }
            }
        } else {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_176, k_runtime_math_functions_data_175);
            value_low = soft_f64_multiply(right_low, right_high, k_world_player_target_data,
                                          k_world_player_target_data_next);
            value_high = (uint32_t)(value_low >> 0x20);
            math_function_value =
                soft_f64_compare_less(left_low, left_high, g_runtime_math_functions_state,
                                      g_runtime_math_functions_state_next);
            if ((int)math_function_value < 0) {
                left_low_next = math_round_to_integer_word_pair((uint32_t)value_low, value_high);
                high_word = soft_f64_compare_not_equal((uint32_t)left_low_next,
                                                       (uint32_t)(left_low_next >> 0x20),
                                                       (uint32_t)value_low, value_high);
                math_function_value = k_runtime_math_functions_data_179;
                value_high = k_runtime_math_functions_data_180;
                math_function_value_previous = g_math_error_mode;
                goto joined_r0x83c52ec8;
            }
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x16:
    case 0x7a:
    case 0xde:
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x17:
    case 0x7b:
    case 0xdf:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = g_runtime_math_functions_state;
            value_high = g_runtime_math_functions_state_next;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_pow_0_neg___domain_error,
                                       g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x18:
    case 0x7c:
    case 0xe0:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        } else {
            locals.saved_value = soft_f64_divide(
                g_runtime_math_functions_state, g_runtime_math_functions_state_next,
                g_runtime_math_functions_state, g_runtime_math_functions_state_next);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_neg__non_integral__domain_error,
                                       g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x19:
    case 0x7d:
    case 0xe1:
        if (g_math_error_mode == 0) {
            high_word =
                soft_f64_compare_greater(left_low, left_high, g_runtime_math_functions_state,
                                         g_runtime_math_functions_state_next);
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
            if (0 < (int)high_word) {
                math_function_value = k_runtime_math_functions_data_173;
                value_high = k_runtime_math_functions_data_174;
            }
        } else {
            high_word =
                soft_f64_compare_greater(left_low, left_high, g_runtime_math_functions_state,
                                         g_runtime_math_functions_state_next);
            math_function_value = k_runtime_math_functions_data_179;
            value_high = k_runtime_math_functions_data_180;
            if (0 < (int)high_word) {
                math_function_value = k_runtime_math_functions_data_175;
                value_high = k_runtime_math_functions_data_176;
            }
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x1a:
    case 0x7e:
    case 0xe2:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        } else {
            locals.saved_value = soft_f64_divide(
                g_runtime_math_functions_state, g_runtime_math_functions_state_next,
                g_runtime_math_functions_state, g_runtime_math_functions_state_next);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_sqrt__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x1b:
    case 0x7f:
    case 0xe3:
        if (g_math_error_mode == 0) {
            locals.saved_value = CONCAT44(left_high, left_low);
        } else {
            locals.saved_value = soft_f64_divide(
                g_runtime_math_functions_state, g_runtime_math_functions_state_next,
                g_runtime_math_functions_state, g_runtime_math_functions_state_next);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_fmod__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x1c:
    case 0x80:
    case 0xe4:
        locals.saved_value =
            soft_f64_divide(g_runtime_math_functions_state, g_runtime_math_functions_state_next,
                            g_runtime_math_functions_state, g_runtime_math_functions_state_next);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_remainder__domain_error,
                                       g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x1d:
    case 0x81:
    case 0xe5:
        locals.saved_value =
            soft_f64_divide(g_runtime_math_functions_state, g_runtime_math_functions_state_next,
                            g_runtime_math_functions_state, g_runtime_math_functions_state_next);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_acosh__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x1e:
    case 0x82:
    case 0xe6:
        locals.saved_value =
            soft_f64_divide(g_runtime_math_functions_state, g_runtime_math_functions_state_next,
                            g_runtime_math_functions_state, g_runtime_math_functions_state_next);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_atanh__domain_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x1f:
    case 0x83:
    case 0xe7:
        locals.saved_value = soft_f64_divide(left_low, left_high, g_runtime_math_functions_state,
                                             g_runtime_math_functions_state_next);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_atanh__sing_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x20:
    case 0x84:
    case 0xe8:
        high_word = soft_f64_compare_greater(left_low, left_high, g_runtime_math_functions_state,
                                             g_runtime_math_functions_state_next);
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (0 < (int)high_word) {
            math_function_value = k_runtime_math_functions_data_175;
            value_high = k_runtime_math_functions_data_176;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x21:
    case 0x85:
    case 0xe9:
        locals.saved_value =
            math_copy_sign_words(g_runtime_math_functions_state,
                                 g_runtime_math_functions_state_next, left_low, left_high);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x22:
    case 0x86:
    case 0xea:
        text = &k_runtime_math_functions_data_remaining;
        if ((99 < error_kind) && (text = &k_runtime_math_functions_data_2, 199 < error_kind)) {
            text = &k_runtime_math_functions_data_3;
        }
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(text, g_runtime_formatting_state_next);
                    runtime_write_text(k_text_tloss_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x23:
    case 0x87:
    case 0xeb:
        text = &k_runtime_math_functions_data;
        if ((99 < error_kind) && (text = &k_runtime_math_functions_data_next, 199 < error_kind)) {
            text = &k_runtime_math_functions_data_previous;
        }
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(text, g_runtime_formatting_state_next);
                    runtime_write_text(k_text_tloss_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x24:
    case 0x88:
    case 0xec:
        text = &k_runtime_math_functions_data_4;
        if ((99 < error_kind) && (text = &k_runtime_math_functions_data_5, 199 < error_kind)) {
            text = &k_runtime_math_functions_data_6;
        }
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(text, g_runtime_formatting_state_next);
                    runtime_write_text(k_text_tloss_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x25:
    case 0x89:
    case 0xed:
        text = &k_runtime_math_functions_data_candidate;
        if ((99 < error_kind) && (text = &k_runtime_math_functions_data_limit, 199 < error_kind)) {
            text = &k_runtime_math_functions_data_part;
        }
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(text, g_runtime_formatting_state_next);
                    runtime_write_text(k_text_tloss_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x26:
    case 0x8a:
    case 0xee:
        text = &k_runtime_math_functions_data_7;
        if ((99 < error_kind) && (text = &k_runtime_math_functions_data_8, 199 < error_kind)) {
            text = &k_runtime_math_functions_data_9;
        }
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(text, g_runtime_formatting_state_next);
                    runtime_write_text(k_text_tloss_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x27:
    case 0x8b:
    case 0xef:
        text = &k_runtime_math_functions_data_saved;
        if ((99 < error_kind) && (text = &k_runtime_math_functions_data_scaled, 199 < error_kind)) {
            text = &k_runtime_math_functions_data_converted;
        }
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(text, g_runtime_formatting_state_next);
                    runtime_write_text(k_text_tloss_error, g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x28:
    case 0x8c:
    case 0xf0:
        locals.saved_value =
            CONCAT44(k_runtime_math_functions_data_176, k_runtime_math_functions_data_175);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x29:
    case 0x8d:
    case 0xf1:
        locals.saved_value = soft_f32_to_f64(0x7fbfffff);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_tgamma__sing_error, g_runtime_formatting_state_next);
                    locals.saved_value = CONCAT44(k_runtime_math_functions_data_176,
                                                  k_runtime_math_functions_data_175);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x2a:
    case 0x8e:
    case 0xf2:
        locals.saved_value = CONCAT44(left_high, left_low);
        if ((g_math_error_mode == -1) || (g_math_error_mode == 2)) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_182, k_runtime_math_functions_data_181);
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x2b:
    case 0x8f:
    case 0xf3:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = g_runtime_math_functions_state;
            value_high = g_runtime_math_functions_state_next;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                if (g_math_error_mode == 0) {
                    runtime_write_text(k_text_pow_0_neg___domain_error,
                                       g_runtime_formatting_state_next);
                }
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x2c:
    case 0x90:
    case 0xf4:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x2d:
    case 0x91:
    case 0xf5:
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x2e:
    case 0x92:
    case 0xf6:
        math_function_value = k_runtime_math_functions_data_175;
        value_high = k_runtime_math_functions_data_176;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_173;
            value_high = k_runtime_math_functions_data_174;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x2f:
    case 0x93:
    case 0xf7:
        locals.saved_value =
            CONCAT44(g_runtime_math_functions_state_next, g_runtime_math_functions_state);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '\"';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x30:
    case 0x94:
    case 0xf8:
        math_function_value = k_runtime_math_functions_data_179;
        value_high = k_runtime_math_functions_data_180;
        if (g_math_error_mode == 0) {
            math_function_value = k_runtime_math_functions_data_177;
            value_high = k_runtime_math_functions_data_178;
        }
        locals.saved_value = CONCAT44(value_high, math_function_value);
        if (g_math_error_mode == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '\"';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
        break;
    case 0x31:
    case 0x95:
    case 0xf9:
        if (g_math_error_mode == 0) {
            locals.saved_value =
                CONCAT44(k_runtime_math_functions_data_178, k_runtime_math_functions_data_177);
        } else {
            locals.saved_value = soft_f32_to_f64(0x7fbfffff);
        }
        if (math_function_value_previous == 2) {
            math_function_value_next = runtime_errno_address();
            math_function_value_next[0] = '!';
            math_function_value_next[1] = '\0';
            math_function_value_next[2] = '\0';
            math_function_value_next[3] = '\0';
        } else {
            math_function_value = math_error_user_hook();
            if (math_function_value == 0) {
                math_function_value_next = runtime_errno_address();
                math_function_value_next[0] = '!';
                math_function_value_next[1] = '\0';
                math_function_value_next[2] = '\0';
                math_function_value_next[3] = '\0';
            }
        }
    }
    return locals.saved_value;
}

/**
 * 返回原数学库用户错误处理钩子的默认结果。
 */
static uint32_t math_error_user_hook(void)
{
    return 0;
}

/**
 * 执行双精度幂的范围归约、多项式近似和边界处理。
 */
static uint64_t math_pow_kernel(int base_low, uint32_t base_high, int exponent_low,
                                uint32_t exponent_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[168];
        struct __attribute__((packed)) {
            uint64_t left_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_next[16];
            uint32_t left_low_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high[20];
            uint32_t left_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low[56];
            uint32_t right_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_high[60];
            uint32_t right_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_previous[48];
            uint32_t left_low_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high_next[52];
            uint32_t left_high_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_candidate[24];
            uint32_t left_low_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high_previous[28];
            uint32_t left_high_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low_next[8];
            uint32_t right_low_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_high_next[12];
            uint32_t right_high_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low_previous[40];
            uint32_t right_low_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_high_previous[44];
            uint32_t right_high_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_limit[32];
            uint64_t left_low_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low_candidate[72];
            uint64_t right_low_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low_limit[64];
            uint64_t right_low_limit;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left_low) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_high) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_previous) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high_next) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_candidate) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high_previous) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_high_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low_previous) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_high_previous) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_limit) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low_candidate) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low_limit) == 64, "local record offset");
    uint32_t left_low;
    uint32_t left_high;
    uint32_t left_low_next;
    uint32_t right_high;
    uint32_t left_low_previous;
    uint32_t right_high_next;
    uint32_t left_high_next;
    uint32_t left_high_previous;
    uint32_t right_high_previous;
    int masked_value;
    uint32_t left_high_candidate;
    uint32_t math_function_value;
    uint32_t math_function_value_next;
    int math_function_term;
    uint64_t left_low_candidate;
    uint64_t left_low_limit;
    uint64_t right_low;
    uint64_t right_low_next;
    uint64_t left_low_part;
    uint64_t left_low_saved;

    if ((((exponent_high & 0x7ff00000) == 0x7ff00000) &&
         (left_low = exponent_low, left_low_previous = exponent_high,
          (exponent_high & 0xfffff) != 0 || exponent_low != 0)) ||
        (((base_high & 0x7ff00000) == 0x7ff00000 &&
          (left_low = base_low, left_low_previous = base_high,
           (base_high & 0xfffff) != 0 || base_low != 0)))) {
        left_low_limit = soft_f64_add(left_low, left_low_previous, left_low, left_low_previous);
        return left_low_limit;
    }
    if (base_high == 0) {
        if (base_low == 0) {
            if (-1 < (int)exponent_high) {
                return CONCAT44(k_runtime_math_functions_data_95, k_runtime_math_functions_data_94);
            }
            goto continue_math_functions_limit;
        }
    } else if ((base_high == 0x80000000) && (base_low == 0)) {
        if (-1 < (int)exponent_high)
            goto continue_math_functions_previous;
        goto continue_math_functions_candidate;
    }
    left_low = soft_f64_compare_equal(exponent_low, exponent_high, k_runtime_math_functions_data_94,
                                      k_runtime_math_functions_data_95);
    if (left_low == 0) {
        if ((int)base_high < 0) {
        continue_math_functions:
            return CONCAT44(k_runtime_math_functions_data_111, k_runtime_math_functions_data_110);
        }
    continue_math_functions_next:
        return CONCAT44(k_runtime_math_functions_data_107, k_runtime_math_functions_data_106);
    }
    if (exponent_high == 0x7ff00000) {
        if (exponent_low == 0) {
            if (base_high == 0x7ff00000) {
                if (base_low == 0) {
                    return CONCAT44(k_runtime_math_functions_data_113,
                                    k_runtime_math_functions_data_112);
                }
            } else {
                if (base_high != 0xfff00000) {
                    if (-1 < (int)base_high) {
                        return CONCAT44(k_runtime_math_functions_data_95,
                                        k_runtime_math_functions_data_94);
                    }
                continue_math_functions_previous:
                    return CONCAT44(k_runtime_math_functions_data_97,
                                    k_runtime_math_functions_data_96);
                }
                if (base_low == 0) {
                    return CONCAT44(k_runtime_math_functions_data_115,
                                    k_runtime_math_functions_data_114);
                }
            }
        }
    } else if ((exponent_high == 0xfff00000) && (exponent_low == 0)) {
        if (base_high == 0x7ff00000) {
            if (base_low == 0) {
                return CONCAT44(k_runtime_math_functions_data_117,
                                k_runtime_math_functions_data_116);
            }
        } else {
            if (base_high != 0xfff00000) {
                if ((int)base_high < 0)
                    goto continue_math_functions_candidate;
                goto continue_math_functions_limit;
            }
            if (base_low == 0) {
                return CONCAT44(k_runtime_math_functions_data_119,
                                k_runtime_math_functions_data_118);
            }
        }
    }
    if (base_high == 0x7ff00000) {
        if (base_low == 0)
            goto continue_math_functions_next;
    } else if ((base_high == 0xfff00000) && (base_low == 0))
        goto continue_math_functions;
    left_low = soft_f64_compare_less(exponent_low, exponent_high, k_runtime_math_functions_data_94,
                                     k_runtime_math_functions_data_95);
    left_low_limit = CONCAT44(exponent_high, exponent_low);
    if ((int)left_low < 0) {
        left_low_limit = soft_f64_negate(exponent_low, exponent_high);
    }
    left_low_next = (uint32_t)(left_low_limit >> 0x20);
    left_low_previous = (uint32_t)left_low_limit;
    left_low = soft_f64_compare_less(base_low, base_high, k_runtime_math_functions_data_94,
                                     k_runtime_math_functions_data_95);
    left_low_candidate = CONCAT44(base_high, base_low);
    if ((int)left_low < 0) {
        left_low_candidate = soft_f64_negate(base_low, base_high);
    }
    right_high = k_runtime_math_functions_data_162;
    left_low = k_runtime_math_functions_data_161;
    right_high_next = (uint32_t)(left_low_candidate >> 0x20);
    left_high_candidate = (uint32_t)left_low_candidate;
    masked_value = (base_high & 0x7ff00000) - (exponent_high & 0x7ff00000);
    if (0x38fffff < masked_value) {
        left_low = soft_f64_compare_greater(base_low, base_high, k_runtime_math_functions_data_94,
                                            k_runtime_math_functions_data_95);
        if ((int)left_low < 1)
            goto continue_math_functions;
        goto continue_math_functions_next;
    }
    if (masked_value < -0x38fffff) {
        left_low =
            soft_f64_compare_greater(exponent_low, exponent_high, k_runtime_math_functions_data_94,
                                     k_runtime_math_functions_data_95);
        if ((int)left_low < 1) {
            left_low =
                soft_f64_compare_greater(base_low, base_high, k_runtime_math_functions_data_94,
                                         k_runtime_math_functions_data_95);
            if ((int)left_low < 1) {
            continue_math_functions_candidate:
                return CONCAT44(k_runtime_math_functions_data_105,
                                k_runtime_math_functions_data_104);
            }
        continue_math_functions_limit:
            return CONCAT44(k_runtime_math_functions_data_101, k_runtime_math_functions_data_100);
        }
        left_low_candidate =
            soft_f64_divide(left_high_candidate, right_high_next, left_low_previous, left_low_next);
        right_high = (uint32_t)(left_low_candidate >> 0x20);
        left_low = soft_f64_compare_less((uint32_t)left_low_candidate, right_high,
                                         k_runtime_math_functions_data_163,
                                         k_runtime_math_functions_data_164);
        if ((int)left_low < 0) {
            left_low_limit = math_pow_high_precision(
                left_low_previous, left_low_next, left_high_candidate, right_high_next, base_low,
                base_high, (uint32_t)left_low_candidate, right_high);
            return left_low_limit;
        }
        goto continue_math_functions_3;
    }
    left_high =
        soft_f64_compare_less(left_low_previous, left_low_next, k_runtime_math_functions_data_161,
                              k_runtime_math_functions_data_162);
    if (((int)left_high < 0) || (left_low = soft_f64_compare_less(
                                     left_high_candidate, right_high_next, left_low, right_high),
                                 (int)left_low < 0)) {
        right_high = k_runtime_math_functions_data_160;
        left_low = k_runtime_math_functions_data_159;
        left_low_limit =
            soft_f64_multiply(left_low_previous, left_low_next, k_runtime_math_functions_data_159,
                              k_runtime_math_functions_data_160);
        left_low_candidate =
            soft_f64_multiply(left_high_candidate, right_high_next, left_low, right_high);
    }
    left_low_next = (uint32_t)(left_low_candidate >> 0x20);
    left_low_previous = (uint32_t)left_low_candidate;
    left_high_candidate = (uint32_t)(left_low_limit >> 0x20);
    right_high = (uint32_t)left_low_limit;
    left_low =
        soft_f64_compare_less(left_low_previous, left_low_next, right_high, left_high_candidate);
    if ((int)left_low < 0) {
        left_low_candidate =
            soft_f64_divide(left_low_previous, left_low_next, right_high, left_high_candidate);
        right_low_next =
            soft_f64_multiply(right_high, left_high_candidate, k_runtime_math_functions_data_183,
                              k_runtime_math_functions_data_184);
        left_low = (uint32_t)(right_low_next >> 0x20);
        right_low =
            soft_f64_subtract(right_high, left_high_candidate, (uint32_t)right_low_next, left_low);
        right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                      (uint32_t)right_low_next, left_low);
        left_high = (uint32_t)(right_low_next >> 0x20);
        left_low = (uint32_t)right_low_next;
        right_low_next = soft_f64_subtract(right_high, left_high_candidate, left_low, left_high);
        FIELD4(locals.left_low, 0) = (uint32_t)left_low_candidate;
        FIELD4(locals.left_low, 4) = (uint32_t)(left_low_candidate >> 0x20);
        right_low =
            soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                              k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
        right_high_next = (uint32_t)(right_low >> 0x20);
        left_low_part = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                          (uint32_t)right_low, right_high_next);
        right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low, right_high_next);
        left_high_next = (uint32_t)(right_low >> 0x20);
        right_high_next = (uint32_t)right_low;
        right_low = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      right_high_next, left_high_next);
        left_low_part = soft_f64_multiply(right_high, left_high_candidate,
                                          (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
        left_low_saved = soft_f64_multiply(left_low, left_high, right_high_next, left_high_next);
        locals.left_low_next = (uint32_t)left_low_part;
        locals.left_high = (uint32_t)(left_low_part >> 0x20);
        left_low_part =
            soft_f64_subtract((uint32_t)left_low_saved, (uint32_t)(left_low_saved >> 0x20),
                              locals.left_low_next, locals.left_high);
        locals.right_low = (uint32_t)right_low;
        locals.right_high = (uint32_t)(right_low >> 0x20);
        right_low = soft_f64_multiply(left_low, left_high, locals.right_low, locals.right_high);
        right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
        locals.left_low_previous = (uint32_t)right_low_next;
        locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
        right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                           right_high_next, left_high_next);
        right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                      locals.right_low, locals.right_high);
        right_low_next = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
        right_low = soft_f64_subtract(left_low_previous, left_low_next, locals.left_low_next,
                                      locals.left_high);
        locals.left_low_candidate = (uint32_t)right_low_next;
        locals.left_high_previous = (uint32_t)(right_low_next >> 0x20);
        right_low_next = soft_f64_subtract((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                           locals.left_low_candidate, locals.left_high_previous);
        locals.left_low = left_low_candidate;
    } else {
        right_low =
            soft_f64_divide(right_high, left_high_candidate, left_low_previous, left_low_next);
        left_low_limit =
            soft_f64_multiply(left_low_previous, left_low_next, k_runtime_math_functions_data_183,
                              k_runtime_math_functions_data_184);
        left_low = (uint32_t)(left_low_limit >> 0x20);
        right_low_next =
            soft_f64_subtract(left_low_previous, left_low_next, (uint32_t)left_low_limit, left_low);
        left_low_limit = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)left_low_limit, left_low);
        left_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        left_low_limit = soft_f64_subtract(left_low_previous, left_low_next, left_low, left_high);
        FIELD4(locals.left_low, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low, 4) = (uint32_t)(right_low >> 0x20);
        right_low_next =
            soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                              k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
        right_high_next = (uint32_t)(right_low_next >> 0x20);
        left_low_part = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                          (uint32_t)right_low_next, right_high_next);
        right_low_next = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                      (uint32_t)right_low_next, right_high_next);
        left_high_next = (uint32_t)(right_low_next >> 0x20);
        right_high_next = (uint32_t)right_low_next;
        right_low_next = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                           right_high_next, left_high_next);
        left_low_part = soft_f64_multiply(left_low_previous, left_low_next,
                                          (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
        left_low_saved = soft_f64_multiply(left_low, left_high, right_high_next, left_high_next);
        locals.left_low_next = (uint32_t)left_low_part;
        locals.left_high = (uint32_t)(left_low_part >> 0x20);
        left_low_part =
            soft_f64_subtract((uint32_t)left_low_saved, (uint32_t)(left_low_saved >> 0x20),
                              locals.left_low_next, locals.left_high);
        locals.right_low = (uint32_t)right_low_next;
        locals.right_high = (uint32_t)(right_low_next >> 0x20);
        right_low_next =
            soft_f64_multiply(left_low, left_high, locals.right_low, locals.right_high);
        right_low_next = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        locals.left_low_previous = (uint32_t)left_low_limit;
        locals.left_high_next = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                           right_high_next, left_high_next);
        left_low_limit = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                           locals.right_low, locals.right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        right_low_next = soft_f64_subtract(right_high, left_high_candidate, locals.left_low_next,
                                           locals.left_high);
        locals.left_low_candidate = (uint32_t)left_low_limit;
        locals.left_high_previous = (uint32_t)(left_low_limit >> 0x20);
        right_low_next =
            soft_f64_subtract((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                              locals.left_low_candidate, locals.left_high_previous);
        left_low_limit = left_low_candidate;
        locals.left_low = right_low;
    }
    left_low_limit = soft_f64_divide((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                     (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
    left_low =
        soft_f64_compare_greater(exponent_low, exponent_high, k_runtime_math_functions_data_94,
                                 k_runtime_math_functions_data_95);
    locals.right_low_next = (uint32_t)left_low_limit;
    locals.right_high_next = (uint32_t)(left_low_limit >> 0x20);
    if ((int)left_low < 1) {
        left_low = soft_f64_compare_less(right_high, left_high_candidate, left_low_previous,
                                         left_low_next);
        if ((int)left_low < 0) {
            left_low = soft_f64_compare_less((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             k_runtime_math_functions_data_98,
                                             k_runtime_math_functions_data_99);
            if ((int)left_low < 0) {
                left_low_candidate =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      left_low, left_low_previous);
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, k_runtime_math_functions_data_66,
                                      k_runtime_math_functions_data_67);
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_64, k_runtime_math_functions_data_65,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_62, k_runtime_math_functions_data_63,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_60, k_runtime_math_functions_data_61,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_58, k_runtime_math_functions_data_59,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_56, k_runtime_math_functions_data_57,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next = soft_f64_multiply(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_previous = k_runtime_math_functions_data_107;
                left_low = k_runtime_math_functions_data_106;
                left_low_candidate =
                    CONCAT44(k_runtime_math_functions_data_107, k_runtime_math_functions_data_106);
                right_low = soft_f64_add(k_runtime_math_functions_data_106,
                                         k_runtime_math_functions_data_107,
                                         (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_next = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
                if ((int)left_low_next < 0) {
                    left_low_candidate = soft_f64_negate(left_low, left_low_previous);
                }
                left_low_next = soft_f64_compare_less((uint32_t)locals.left_low,
                                                      FIELD4(locals.left_low, 4), 0, 0);
                left_low_part = locals.left_low;
                if ((int)left_low_next < 0) {
                    left_low_part =
                        soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                }
                left_low_next = soft_f64_compare_greater(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
                locals.right_low_previous = (uint32_t)right_low;
                locals.right_high_previous = (uint32_t)(right_low >> 0x20);
                if ((int)left_low_next < 1) {
                    left_low_candidate =
                        soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                          locals.right_low_previous, locals.right_high_previous);
                    left_low_next = left_low;
                    right_high = left_low_previous;
                } else {
                    left_low_candidate =
                        soft_f64_subtract(left_low, left_low_previous, locals.right_low_previous,
                                          locals.right_high_previous);
                    left_low_next = (uint32_t)locals.left_low;
                    right_high = FIELD4(locals.left_low, 4);
                }
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_candidate,
                                 (uint32_t)(left_low_candidate >> 0x20), left_low_next, right_high);
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_108, k_runtime_math_functions_data_109,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  locals.right_low_next, locals.right_high_next);
                right_low_next = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high = k_runtime_math_functions_data_125;
                left_low_next = k_runtime_math_functions_data_124;
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)right_low_next, left_high_candidate,
                    k_runtime_math_functions_data_124, k_runtime_math_functions_data_125);
                left_low_candidate = soft_f64_add(
                    locals.right_low_previous, locals.right_high_previous,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                right_low_next = soft_f64_add((uint32_t)right_low_next, left_high_candidate,
                                              left_low_next, right_high);
                right_low_next =
                    soft_f64_add(locals.right_low_previous, locals.right_high_previous,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_next = soft_f64_compare_equal(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                if (left_low_next == 0)
                    goto continue_math_functions_3;
                left_low_candidate = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
                left_low_next = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next =
                    soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      (uint32_t)left_low_candidate, left_low_next);
                left_low_candidate =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_low_next);
                left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
                right_high = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      right_high, left_high_candidate);
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4), right_high,
                                  left_high_candidate);
                locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate = soft_f64_multiply(right_high, left_high_candidate, right_high,
                                                       left_high_candidate);
                right_low_next = soft_f64_multiply(right_high, left_high_candidate, left_low_next,
                                                   locals.left_high_next);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_add((uint32_t)right_low_next, right_high,
                                              (uint32_t)right_low_next, right_high);
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, left_high_candidate);
                right_high_next = (uint32_t)(left_low_candidate >> 0x20);
                right_high = (uint32_t)left_low_candidate;
                left_low_candidate = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4), right_high,
                                                       right_high_next);
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  (uint32_t)right_low_next, left_high_candidate);
                right_low_next = soft_f64_multiply(left_low_next, locals.left_high_next,
                                                   left_low_next, locals.left_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      locals.right_low_next, locals.right_high_next);
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_add((uint32_t)right_low_next, left_low_next,
                                              (uint32_t)right_low_next, left_low_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_next = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next = soft_f64_add(right_high, right_high_next,
                                              (uint32_t)left_low_candidate, left_low_next);
                left_high_next = (uint32_t)(right_low_next >> 0x20);
                left_high_candidate = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(right_high, right_high_next, left_high_candidate,
                                                   left_high_next);
                right_low =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_low_next);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       k_runtime_math_functions_data_92,
                                                       k_runtime_math_functions_data_93);
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_90, k_runtime_math_functions_data_91,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_88, k_runtime_math_functions_data_89,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_86, k_runtime_math_functions_data_87,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_84, k_runtime_math_functions_data_85,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                right_high = k_runtime_math_functions_data_81;
                left_low_next = k_runtime_math_functions_data_80;
                left_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_81, k_runtime_math_functions_data_80);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_80, k_runtime_math_functions_data_81,
                                 right_high_next, left_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, left_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, left_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, left_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_82, k_runtime_math_functions_data_83);
                    left_low_next = k_runtime_math_functions_data_94;
                    right_high = k_runtime_math_functions_data_95;
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, left_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                    left_low_next = k_runtime_math_functions_data_82;
                    right_high = k_runtime_math_functions_data_83;
                }
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_candidate,
                                 (uint32_t)(left_low_candidate >> 0x20), left_low_next, right_high);
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                left_low_part = soft_f64_subtract(left_high_candidate, left_high_next,
                                                  (uint32_t)right_low_next, right_high);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                left_low_part =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(left_low_part >> 0x20);
                left_low_saved = soft_f64_subtract(left_low_next, left_high,
                                                   (uint32_t)left_low_part, right_high_next);
                left_low_part =
                    soft_f64_add((uint32_t)left_low_saved, (uint32_t)(left_low_saved >> 0x20),
                                 (uint32_t)left_low_part, right_high_next);
                right_high_previous = (uint32_t)(left_low_part >> 0x20);
                right_high_next = (uint32_t)left_low_part;
                left_low_part = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                                  right_high_previous);
                left_low_saved = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                   right_high_previous);
                locals.right_low = (uint32_t)left_low_part;
                locals.right_high = (uint32_t)(left_low_part >> 0x20);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                                  locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_saved;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_saved >> 0x20);
                left_low_part =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(left_low_part >> 0x20);
                right_high = (uint32_t)left_low_part;
                left_low_part = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                  FIELD4(locals.left_low_limit, 4), right_high,
                                                  left_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, right_high_next);
                left_low_part = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                  locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                locals.left_low_candidate = (uint32_t)right_low;
                locals.left_high_previous = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_77;
                left_low_next = k_runtime_math_functions_data_76;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_77, k_runtime_math_functions_data_76);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_76, k_runtime_math_functions_data_77,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_78, k_runtime_math_functions_data_79);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_78;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_79;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_73;
                left_low_next = k_runtime_math_functions_data_72;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_73, k_runtime_math_functions_data_72);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_72, k_runtime_math_functions_data_73,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_74, k_runtime_math_functions_data_75);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_74;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_75;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_69;
                left_low_next = k_runtime_math_functions_data_68;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_69, k_runtime_math_functions_data_68);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_68, k_runtime_math_functions_data_69,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_70, k_runtime_math_functions_data_71);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_70;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_71;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                left_low_candidate = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next = soft_f64_add(right_high, left_high_previous,
                                              (uint32_t)left_low_candidate, left_high_candidate);
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                left_low_next = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(right_high, left_high_previous, left_low_next,
                                                   right_high_next);
                left_low_candidate =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_high_candidate);
                right_low_next = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4), right_high, left_high);
                right_low = soft_f64_multiply(left_low_next, right_high_next,
                                              k_runtime_math_functions_data_183,
                                              k_runtime_math_functions_data_184);
                left_high_candidate = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, right_high_next,
                                                  (uint32_t)right_low, left_high_candidate);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, left_high_candidate);
                left_high_next = (uint32_t)(right_low >> 0x20);
                left_high_candidate = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                              left_high_next);
                left_low_part =
                    soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low =
                    soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, left_high_candidate);
                left_high = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), right_high, left_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, left_high_candidate);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_limit, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                right_low = soft_f64_multiply(locals.right_low_next, locals.right_high_next,
                                              left_low_next, right_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high, (uint32_t)right_low_next,
                                                  left_high_candidate);
                right_high_next = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                right_low =
                    soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_high_candidate);
                left_low_part = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             left_low_next, right_high_next);
                right_high = soft_f64_compare_less((uint32_t)locals.left_low,
                                                   FIELD4(locals.left_low, 4), 0, 0);
                right_low_next = locals.left_low;
                if ((int)right_high < 0) {
                    right_low_next =
                        soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                }
                right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
                if ((int)right_high < 0) {
                    left_low_candidate = soft_f64_negate(left_low_next, right_high_next);
                }
                right_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)right_high < 1) {
                    left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                    left_low_candidate =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     locals.right_low_next, locals.right_high_next);
                } else {
                    left_low_candidate = soft_f64_subtract(
                        (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                        (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high_next);
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      (uint32_t)locals.right_low_candidate,
                                                      FIELD4(locals.right_low_candidate, 4));
                    right_low = left_low_limit;
                }
                left_low_limit = soft_f64_add((uint32_t)left_low_candidate,
                                              (uint32_t)(left_low_candidate >> 0x20),
                                              (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                locals.right_low_previous = (uint32_t)left_low_limit;
                locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
                left_low_limit =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high_candidate = (uint32_t)(left_low_limit >> 0x20);
                left_low_next = (uint32_t)left_low_limit;
                left_low_candidate = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4),
                                                       left_low_next, left_high_candidate);
                right_low_next = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low =
                    soft_f64_add(left_low, left_low_previous, left_low_next, left_high_candidate);
                right_high = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
                left_low_candidate = CONCAT44(left_low_previous, left_low);
                if ((int)right_high < 0) {
                    left_low_candidate = soft_f64_negate(left_low, left_low_previous);
                }
                right_high = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
                if ((int)right_high < 0) {
                    left_low_limit = soft_f64_negate(left_low_next, left_high_candidate);
                }
                right_high = soft_f64_compare_greater(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
                if ((int)right_high < 1) {
                    left_low_limit = soft_f64_subtract(left_low_next, left_high_candidate,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     left_low, left_low_previous);
                    left_low_limit = soft_f64_add(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        k_runtime_math_functions_data_108, k_runtime_math_functions_data_109);
                } else {
                    left_low_limit = soft_f64_subtract(left_low, left_low_previous,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     left_low_next, left_high_candidate);
                    left_low_limit = soft_f64_add(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_108;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_109;
                }
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_limit;
                locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
                left_low_limit =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                locals.right_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                math_function_value = k_runtime_math_functions_data_132;
                math_function_value_next = k_runtime_math_functions_data_133;
                goto continue_math_functions_part;
            }
            left_low_candidate = soft_f64_multiply(
                k_runtime_math_functions_data_155, k_runtime_math_functions_data_156,
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
            left_low_previous = k_runtime_math_functions_data_158;
            left_low = k_runtime_math_functions_data_157;
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_157, k_runtime_math_functions_data_158,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate = soft_f64_subtract((uint32_t)left_low_candidate,
                                                   (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                   left_low_previous);
            left_low = soft_f64_to_i32((uint32_t)left_low_candidate,
                                       (uint32_t)(left_low_candidate >> 0x20));
            math_function_term = left_low - 0x10;
            masked_value = math_function_term * 0x38;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  *(uint32_t *)(&k_runtime_math_functions_data_10 + masked_value),
                                  *(uint32_t *)(&k_runtime_math_functions_data_11 + masked_value));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_next, locals.right_high_next);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous,
                                  *(uint32_t *)(&k_runtime_math_functions_data_22 + masked_value),
                                  *(uint32_t *)(&k_runtime_math_functions_data_23 + masked_value));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_20 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_21 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_18 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_19 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_16 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_17 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_14 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_15 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            right_low_next =
                soft_f64_add(k_runtime_math_functions_data_108, k_runtime_math_functions_data_109,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_106, k_runtime_math_functions_data_107,
                             *(uint32_t *)(&k_runtime_math_functions_data_12 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_13 + masked_value));
            left_low = k_runtime_math_functions_data_146;
            left_low_previous = k_runtime_math_functions_data_147;
            if (math_function_term < 0x70) {
                left_low = k_runtime_math_functions_data_144;
                left_low_previous = k_runtime_math_functions_data_145;
            }
            right_low = soft_f64_subtract((uint32_t)right_low_next, left_low_next, left_low,
                                          left_low_previous);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, left_low_next, left_low, left_low_previous);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low = soft_f64_compare_equal(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            math_function_term = math_function_term * 0x80;
            if (left_low == 0)
                goto continue_math_functions_3;
            right_low_next = soft_f64_subtract(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                *(uint32_t *)(&k_runtime_math_functions_data_24 + math_function_term),
                *(uint32_t *)(&k_runtime_math_functions_data_25 + math_function_term));
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            left_low = (uint32_t)right_low_next;
            right_low = soft_f64_add(left_low, left_low_next, locals.right_low_next,
                                     locals.right_high_next);
            left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
            left_low_candidate = right_low_next;
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low, left_low_next);
            }
            left_low_previous =
                soft_f64_compare_less(locals.right_low_next, locals.right_high_next, 0, 0);
            left_low_part = left_low_limit;
            if ((int)left_low_previous < 0) {
                left_low_part = soft_f64_negate(locals.right_low_next, locals.right_high_next);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
            locals.left_low_next = (uint32_t)right_low;
            locals.left_high = (uint32_t)(right_low >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_candidate =
                    soft_f64_subtract(locals.right_low_next, locals.right_high_next,
                                      locals.left_low_next, locals.left_high);
            } else {
                left_low_candidate = soft_f64_subtract(left_low, left_low_next,
                                                       locals.left_low_next, locals.left_high);
                right_low_next = left_low_limit;
            }
            right_low_next =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_limit = soft_f64_multiply(
                locals.left_low_next, locals.left_high,
                *(uint32_t *)(&k_runtime_math_functions_data_54 + math_function_term),
                *(uint32_t *)(&k_runtime_math_functions_data_55 + math_function_term));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_52 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_53 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_50 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_51 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_48 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_49 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_46 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_47 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_high =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_42 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_42 + math_function_term);
            right_low = soft_f64_add(right_high, left_high_candidate, left_low, left_low_next);
            left_low_previous = soft_f64_compare_less(right_high, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(right_high, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, left_low_next);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, left_low_next, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_42 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_44 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_45 + math_function_term));
                left_low = k_runtime_math_functions_data_94;
                left_low_previous = k_runtime_math_functions_data_95;
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_42 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, left_low_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                left_low = *(uint32_t *)(&k_runtime_math_functions_data_44 + math_function_term);
                left_low_previous =
                    *(uint32_t *)(&k_runtime_math_functions_data_45 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20), left_low,
                             left_low_previous);
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                          (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                          k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low >> 0x20);
            left_low_part =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low, left_low_next);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, left_low_next);
            right_high_next = (uint32_t)(right_low >> 0x20);
            left_low_next = (uint32_t)right_low;
            right_low = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            left_low_part = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                              right_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                          locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low >> 0x20);
            left_low_previous = (uint32_t)right_low;
            right_low =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)left_low_candidate, left_low_next);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            locals.left_low_candidate = (uint32_t)right_low_next;
            locals.left_high_previous = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_38 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_38 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_38 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_40 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_41 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_38 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_40 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_41 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low_next =
                soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            right_low =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate,
                                               locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_34 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_34 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_34 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_36 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_37 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_34 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_36 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_37 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low_next =
                soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            right_low =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate,
                                               locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_30 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_30 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_30 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_32 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_33 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_30 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_32 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_33 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low_next =
                soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            right_low =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate,
                                               locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_26 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_26 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_26 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_28 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_29 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_26 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_28 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_29 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_next = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, left_low_next);
            right_low_next =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low = soft_f64_add(k_runtime_math_functions_data_106,
                                     k_runtime_math_functions_data_107, left_low, left_low_next);
            left_low_previous = soft_f64_compare_less(k_runtime_math_functions_data_106,
                                                      k_runtime_math_functions_data_107, 0, 0);
            left_low_candidate =
                CONCAT44(k_runtime_math_functions_data_107, k_runtime_math_functions_data_106);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(k_runtime_math_functions_data_106,
                                                     k_runtime_math_functions_data_107);
            }
            left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, left_low_next);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(right_low_next >> 0x20);
            locals.left_low_limit = right_low;
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, left_low_next, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    k_runtime_math_functions_data_106, k_runtime_math_functions_data_107);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    k_runtime_math_functions_data_108, k_runtime_math_functions_data_109);
            } else {
                left_low_limit = soft_f64_subtract(
                    k_runtime_math_functions_data_106, k_runtime_math_functions_data_107,
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, left_low_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_candidate, FIELD4(locals.right_low_candidate, 4));
                FIELD4(locals.right_low_candidate, 0) = k_runtime_math_functions_data_108;
                FIELD4(locals.right_low_candidate, 4) = k_runtime_math_functions_data_109;
            }
        } else {
            left_low = soft_f64_compare_less((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             k_runtime_math_functions_data_98,
                                             k_runtime_math_functions_data_99);
            if ((int)left_low < 0) {
                left_low_candidate =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      left_low, left_low_previous);
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, k_runtime_math_functions_data_66,
                                      k_runtime_math_functions_data_67);
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_64, k_runtime_math_functions_data_65,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_62, k_runtime_math_functions_data_63,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_60, k_runtime_math_functions_data_61,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_58, k_runtime_math_functions_data_59,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_56, k_runtime_math_functions_data_57,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next = soft_f64_multiply(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_previous = k_runtime_math_functions_data_101;
                left_low = k_runtime_math_functions_data_100;
                left_low_candidate =
                    CONCAT44(k_runtime_math_functions_data_101, k_runtime_math_functions_data_100);
                right_low = soft_f64_subtract(
                    k_runtime_math_functions_data_100, k_runtime_math_functions_data_101,
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_next = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
                if ((int)left_low_next < 0) {
                    left_low_candidate = soft_f64_negate(left_low, left_low_previous);
                }
                left_low_next = soft_f64_compare_less((uint32_t)locals.left_low,
                                                      FIELD4(locals.left_low, 4), 0, 0);
                left_low_part = locals.left_low;
                if ((int)left_low_next < 0) {
                    left_low_part =
                        soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                }
                left_low_next = soft_f64_compare_greater(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
                locals.right_low_previous = (uint32_t)right_low;
                locals.right_high_previous = (uint32_t)(right_low >> 0x20);
                if ((int)left_low_next < 1) {
                    right_low = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             locals.right_low_previous, locals.right_high_previous);
                    left_low_candidate = CONCAT44(left_low_previous, left_low);
                } else {
                    left_low_candidate =
                        soft_f64_subtract(left_low, left_low_previous, locals.right_low_previous,
                                          locals.right_high_previous);
                    right_low = locals.left_low;
                }
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_102, k_runtime_math_functions_data_103,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_next, locals.right_high_next);
                right_low_next = soft_f64_subtract(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high = k_runtime_math_functions_data_127;
                left_low_next = k_runtime_math_functions_data_126;
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)right_low_next, left_high_candidate,
                    k_runtime_math_functions_data_126, k_runtime_math_functions_data_127);
                left_low_candidate = soft_f64_add(
                    locals.right_low_previous, locals.right_high_previous,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                right_low_next = soft_f64_add((uint32_t)right_low_next, left_high_candidate,
                                              left_low_next, right_high);
                right_low_next =
                    soft_f64_add(locals.right_low_previous, locals.right_high_previous,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_next = soft_f64_compare_equal(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                if (left_low_next == 0)
                    goto continue_math_functions_3;
                left_low_candidate = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
                left_low_next = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next =
                    soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      (uint32_t)left_low_candidate, left_low_next);
                left_low_candidate =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_low_next);
                left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
                right_high = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      right_high, left_high_candidate);
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4), right_high,
                                  left_high_candidate);
                locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate = soft_f64_multiply(right_high, left_high_candidate, right_high,
                                                       left_high_candidate);
                right_low_next = soft_f64_multiply(right_high, left_high_candidate, left_low_next,
                                                   locals.left_high_next);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_add((uint32_t)right_low_next, right_high,
                                              (uint32_t)right_low_next, right_high);
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, left_high_candidate);
                right_high_next = (uint32_t)(left_low_candidate >> 0x20);
                right_high = (uint32_t)left_low_candidate;
                left_low_candidate = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4), right_high,
                                                       right_high_next);
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  (uint32_t)right_low_next, left_high_candidate);
                right_low_next = soft_f64_multiply(left_low_next, locals.left_high_next,
                                                   left_low_next, locals.left_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      locals.right_low_next, locals.right_high_next);
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_add((uint32_t)right_low_next, left_low_next,
                                              (uint32_t)right_low_next, left_low_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_next = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next = soft_f64_add(right_high, right_high_next,
                                              (uint32_t)left_low_candidate, left_low_next);
                left_high_next = (uint32_t)(right_low_next >> 0x20);
                left_high_candidate = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(right_high, right_high_next, left_high_candidate,
                                                   left_high_next);
                right_low =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_low_next);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       k_runtime_math_functions_data_92,
                                                       k_runtime_math_functions_data_93);
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_90, k_runtime_math_functions_data_91,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_88, k_runtime_math_functions_data_89,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_86, k_runtime_math_functions_data_87,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_84, k_runtime_math_functions_data_85,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                right_high = k_runtime_math_functions_data_81;
                left_low_next = k_runtime_math_functions_data_80;
                left_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_81, k_runtime_math_functions_data_80);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_80, k_runtime_math_functions_data_81,
                                 right_high_next, left_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, left_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, left_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, left_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_82, k_runtime_math_functions_data_83);
                    left_low_next = k_runtime_math_functions_data_94;
                    right_high = k_runtime_math_functions_data_95;
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, left_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                    left_low_next = k_runtime_math_functions_data_82;
                    right_high = k_runtime_math_functions_data_83;
                }
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_candidate,
                                 (uint32_t)(left_low_candidate >> 0x20), left_low_next, right_high);
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                left_low_part = soft_f64_subtract(left_high_candidate, left_high_next,
                                                  (uint32_t)right_low_next, right_high);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                left_low_part =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(left_low_part >> 0x20);
                left_low_saved = soft_f64_subtract(left_low_next, left_high,
                                                   (uint32_t)left_low_part, right_high_next);
                left_low_part =
                    soft_f64_add((uint32_t)left_low_saved, (uint32_t)(left_low_saved >> 0x20),
                                 (uint32_t)left_low_part, right_high_next);
                right_high_previous = (uint32_t)(left_low_part >> 0x20);
                right_high_next = (uint32_t)left_low_part;
                left_low_part = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                                  right_high_previous);
                left_low_saved = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                   right_high_previous);
                locals.right_low = (uint32_t)left_low_part;
                locals.right_high = (uint32_t)(left_low_part >> 0x20);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                                  locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_saved;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_saved >> 0x20);
                left_low_part =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(left_low_part >> 0x20);
                right_high = (uint32_t)left_low_part;
                left_low_part = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                  FIELD4(locals.left_low_limit, 4), right_high,
                                                  left_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, right_high_next);
                left_low_part = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                  locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                locals.left_low_candidate = (uint32_t)right_low;
                locals.left_high_previous = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_77;
                left_low_next = k_runtime_math_functions_data_76;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_77, k_runtime_math_functions_data_76);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_76, k_runtime_math_functions_data_77,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_78, k_runtime_math_functions_data_79);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_78;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_79;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_73;
                left_low_next = k_runtime_math_functions_data_72;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_73, k_runtime_math_functions_data_72);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_72, k_runtime_math_functions_data_73,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_74, k_runtime_math_functions_data_75);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_74;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_75;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_69;
                left_low_next = k_runtime_math_functions_data_68;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_69, k_runtime_math_functions_data_68);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_68, k_runtime_math_functions_data_69,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_70, k_runtime_math_functions_data_71);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_70;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_71;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                left_low_candidate = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next = soft_f64_add(right_high, left_high_previous,
                                              (uint32_t)left_low_candidate, left_high_candidate);
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                left_low_next = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(right_high, left_high_previous, left_low_next,
                                                   right_high_next);
                left_low_candidate =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_high_candidate);
                right_low_next = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4), right_high, left_high);
                right_low = soft_f64_multiply(left_low_next, right_high_next,
                                              k_runtime_math_functions_data_183,
                                              k_runtime_math_functions_data_184);
                left_high_candidate = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, right_high_next,
                                                  (uint32_t)right_low, left_high_candidate);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, left_high_candidate);
                left_high_next = (uint32_t)(right_low >> 0x20);
                left_high_candidate = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                              left_high_next);
                left_low_part =
                    soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low =
                    soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, left_high_candidate);
                left_high = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), right_high, left_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, left_high_candidate);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_limit, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                right_low = soft_f64_multiply(locals.right_low_next, locals.right_high_next,
                                              left_low_next, right_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high, (uint32_t)right_low_next,
                                                  left_high_candidate);
                right_high_next = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                right_low =
                    soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_high_candidate);
                left_low_part = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             left_low_next, right_high_next);
                right_high = soft_f64_compare_less((uint32_t)locals.left_low,
                                                   FIELD4(locals.left_low, 4), 0, 0);
                right_low_next = locals.left_low;
                if ((int)right_high < 0) {
                    right_low_next =
                        soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                }
                right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
                if ((int)right_high < 0) {
                    left_low_candidate = soft_f64_negate(left_low_next, right_high_next);
                }
                right_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)right_high < 1) {
                    left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                    left_low_candidate =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     locals.right_low_next, locals.right_high_next);
                } else {
                    left_low_candidate = soft_f64_subtract(
                        (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                        (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high_next);
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      (uint32_t)locals.right_low_candidate,
                                                      FIELD4(locals.right_low_candidate, 4));
                    right_low = left_low_limit;
                }
                left_low_limit = soft_f64_add((uint32_t)left_low_candidate,
                                              (uint32_t)(left_low_candidate >> 0x20),
                                              (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                locals.right_low_previous = (uint32_t)left_low_limit;
                locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
                left_low_limit =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high_candidate = (uint32_t)(left_low_limit >> 0x20);
                left_low_next = (uint32_t)left_low_limit;
                left_low_candidate = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4),
                                                       left_low_next, left_high_candidate);
                right_low_next = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low = soft_f64_subtract(left_low, left_low_previous, left_low_next,
                                              left_high_candidate);
                right_high = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
                left_low_candidate = CONCAT44(left_low_previous, left_low);
                if ((int)right_high < 0) {
                    left_low_candidate = soft_f64_negate(left_low, left_low_previous);
                }
                right_high = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
                if ((int)right_high < 0) {
                    left_low_limit = soft_f64_negate(left_low_next, left_high_candidate);
                }
                right_high = soft_f64_compare_greater(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
                if ((int)right_high < 1) {
                    left_low_limit = soft_f64_add(left_low_next, left_high_candidate,
                                                  (uint32_t)locals.left_low_limit,
                                                  FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_subtract(left_low, left_low_previous, (uint32_t)left_low_limit,
                                          (uint32_t)(left_low_limit >> 0x20));
                    left_low_limit = soft_f64_add(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        k_runtime_math_functions_data_102, k_runtime_math_functions_data_103);
                    left_low_limit = soft_f64_subtract(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                } else {
                    left_low_limit = soft_f64_subtract(left_low, left_low_previous,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit = soft_f64_subtract((uint32_t)left_low_limit,
                                                       (uint32_t)(left_low_limit >> 0x20),
                                                       left_low_next, left_high_candidate);
                    left_low_limit = soft_f64_subtract(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    left_low_limit = soft_f64_add(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        k_runtime_math_functions_data_102, k_runtime_math_functions_data_103);
                }
                locals.right_low_previous = (uint32_t)left_low_limit;
                locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
                left_low_limit =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                locals.right_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                math_function_value = k_runtime_math_functions_data_134;
                math_function_value_next = k_runtime_math_functions_data_135;
            continue_math_functions_part:
                right_low_next = CONCAT44(math_function_value_next, math_function_value);
                goto continue_math_functions_2;
            }
            left_low_candidate = soft_f64_multiply(
                k_runtime_math_functions_data_155, k_runtime_math_functions_data_156,
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
            left_low_previous = k_runtime_math_functions_data_158;
            left_low = k_runtime_math_functions_data_157;
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_157, k_runtime_math_functions_data_158,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate = soft_f64_subtract((uint32_t)left_low_candidate,
                                                   (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                   left_low_previous);
            left_low = soft_f64_to_i32((uint32_t)left_low_candidate,
                                       (uint32_t)(left_low_candidate >> 0x20));
            math_function_term = left_low - 0x10;
            masked_value = math_function_term * 0x38;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  *(uint32_t *)(&k_runtime_math_functions_data_10 + masked_value),
                                  *(uint32_t *)(&k_runtime_math_functions_data_11 + masked_value));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_next, locals.right_high_next);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous,
                                  *(uint32_t *)(&k_runtime_math_functions_data_22 + masked_value),
                                  *(uint32_t *)(&k_runtime_math_functions_data_23 + masked_value));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_20 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_21 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_18 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_19 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_16 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_17 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_14 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_15 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            right_low_next = soft_f64_subtract(
                k_runtime_math_functions_data_102, k_runtime_math_functions_data_103,
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate = soft_f64_subtract(
                k_runtime_math_functions_data_100, k_runtime_math_functions_data_101,
                *(uint32_t *)(&k_runtime_math_functions_data_12 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_13 + masked_value));
            left_low = k_runtime_math_functions_data_146;
            left_low_previous = k_runtime_math_functions_data_147;
            if (math_function_term < 0x70) {
                left_low = k_runtime_math_functions_data_144;
                left_low_previous = k_runtime_math_functions_data_145;
            }
            right_low = soft_f64_subtract((uint32_t)right_low_next, left_low_next, left_low,
                                          left_low_previous);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, left_low_next, left_low, left_low_previous);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low = soft_f64_compare_equal(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            math_function_term = math_function_term * 0x80;
            if (left_low == 0)
                goto continue_math_functions_3;
            right_low_next = soft_f64_subtract(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                *(uint32_t *)(&k_runtime_math_functions_data_24 + math_function_term),
                *(uint32_t *)(&k_runtime_math_functions_data_25 + math_function_term));
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            left_low = (uint32_t)right_low_next;
            right_low = soft_f64_add(left_low, left_low_next, locals.right_low_next,
                                     locals.right_high_next);
            left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
            left_low_candidate = right_low_next;
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low, left_low_next);
            }
            left_low_previous =
                soft_f64_compare_less(locals.right_low_next, locals.right_high_next, 0, 0);
            left_low_part = left_low_limit;
            if ((int)left_low_previous < 0) {
                left_low_part = soft_f64_negate(locals.right_low_next, locals.right_high_next);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
            locals.left_low_next = (uint32_t)right_low;
            locals.left_high = (uint32_t)(right_low >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_candidate =
                    soft_f64_subtract(locals.right_low_next, locals.right_high_next,
                                      locals.left_low_next, locals.left_high);
            } else {
                left_low_candidate = soft_f64_subtract(left_low, left_low_next,
                                                       locals.left_low_next, locals.left_high);
                right_low_next = left_low_limit;
            }
            right_low_next =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_limit = soft_f64_multiply(
                locals.left_low_next, locals.left_high,
                *(uint32_t *)(&k_runtime_math_functions_data_54 + math_function_term),
                *(uint32_t *)(&k_runtime_math_functions_data_55 + math_function_term));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_52 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_53 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_50 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_51 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_48 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_49 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_46 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_47 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_high =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_42 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_42 + math_function_term);
            right_low = soft_f64_add(right_high, left_high_candidate, left_low, left_low_next);
            left_low_previous = soft_f64_compare_less(right_high, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(right_high, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, left_low_next);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, left_low_next, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_42 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_44 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_45 + math_function_term));
                left_low = k_runtime_math_functions_data_94;
                left_low_previous = k_runtime_math_functions_data_95;
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_42 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, left_low_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                left_low = *(uint32_t *)(&k_runtime_math_functions_data_44 + math_function_term);
                left_low_previous =
                    *(uint32_t *)(&k_runtime_math_functions_data_45 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20), left_low,
                             left_low_previous);
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                          (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                          k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low >> 0x20);
            left_low_part =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low, left_low_next);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, left_low_next);
            right_high_next = (uint32_t)(right_low >> 0x20);
            left_low_next = (uint32_t)right_low;
            right_low = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            left_low_part = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                              right_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                          locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low >> 0x20);
            left_low_previous = (uint32_t)right_low;
            right_low =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)left_low_candidate, left_low_next);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            locals.left_low_candidate = (uint32_t)right_low_next;
            locals.left_high_previous = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_38 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_38 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_38 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_40 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_41 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_38 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_40 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_41 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low_next =
                soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            right_low =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate,
                                               locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_34 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_34 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_34 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_36 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_37 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_34 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_36 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_37 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low_next =
                soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            right_low =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate,
                                               locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_30 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_30 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_30 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_32 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_33 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_30 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_32 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_33 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                                   left_low_previous, left_high_candidate);
            right_low_next =
                soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            right_low =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate,
                                               locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_low_next, right_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_low_next);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            left_low_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_26 + math_function_term);
            left_high_candidate =
                *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_26 + math_function_term);
            right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
            left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_26 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_28 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_29 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_26 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low, right_high);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_28 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_29 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_next = (uint32_t)(left_low_limit >> 0x20);
            left_low = (uint32_t)left_low_limit;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, left_low_next);
            locals.right_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next =
                soft_f64_subtract(k_runtime_math_functions_data_100,
                                  k_runtime_math_functions_data_101, left_low, left_low_next);
            left_low_previous = soft_f64_compare_less(k_runtime_math_functions_data_100,
                                                      k_runtime_math_functions_data_101, 0, 0);
            left_low_candidate =
                CONCAT44(k_runtime_math_functions_data_101, k_runtime_math_functions_data_100);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(k_runtime_math_functions_data_100,
                                                     k_runtime_math_functions_data_101);
            }
            left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_limit = soft_f64_negate(left_low, left_low_next);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            locals.left_low_limit = right_low_next;
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_add(left_low, left_low_next, (uint32_t)locals.left_low_limit,
                                 FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_subtract(
                    k_runtime_math_functions_data_100, k_runtime_math_functions_data_101,
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                left_low = k_runtime_math_functions_data_102;
                left_low_previous = k_runtime_math_functions_data_103;
                goto continue_math_functions_remaining;
            }
            left_low_limit = soft_f64_subtract(
                k_runtime_math_functions_data_100, k_runtime_math_functions_data_101,
                (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_subtract((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                  left_low, left_low_next);
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(locals.right_low_candidate >> 0x20);
            left_low_limit = soft_f64_subtract(
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                (uint32_t)locals.right_low_candidate, FIELD4(locals.right_low_candidate, 4));
            FIELD4(locals.right_low_candidate, 0) = k_runtime_math_functions_data_102;
            FIELD4(locals.right_low_candidate, 4) = k_runtime_math_functions_data_103;
        }
    continue_math_functions_saved:
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      (uint32_t)locals.right_low_candidate,
                                      FIELD4(locals.right_low_candidate, 4));
    continue_math_functions_scaled:
        locals.right_low_previous = (uint32_t)left_low_limit;
        locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         locals.right_low_previous, locals.right_high_previous);
        left_low_candidate =
            soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                              (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        locals.right_low_limit =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         locals.right_low_previous, locals.right_high_previous);
        right_low_next =
            CONCAT44(k_runtime_math_functions_data_151, k_runtime_math_functions_data_150);
    continue_math_functions_converted:
        left_low_candidate = soft_f64_subtract(
            (uint32_t)locals.right_low_limit, (uint32_t)(locals.right_low_limit >> 0x20),
            (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
    } else {
        left_low = soft_f64_compare_less(left_low_previous, left_low_next, right_high,
                                         left_high_candidate);
        if (-1 < (int)left_low) {
            left_low = soft_f64_compare_less((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             k_runtime_math_functions_data_98,
                                             k_runtime_math_functions_data_99);
            if ((int)left_low < 0) {
                left_low_candidate =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      left_low, left_low_previous);
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, k_runtime_math_functions_data_66,
                                      k_runtime_math_functions_data_67);
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_64, k_runtime_math_functions_data_65,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_62, k_runtime_math_functions_data_63,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_60, k_runtime_math_functions_data_61,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_58, k_runtime_math_functions_data_59,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_add(k_runtime_math_functions_data_56, k_runtime_math_functions_data_57,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next = soft_f64_multiply(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_previous = k_runtime_math_functions_data_107;
                left_low = k_runtime_math_functions_data_106;
                left_low_candidate =
                    CONCAT44(k_runtime_math_functions_data_107, k_runtime_math_functions_data_106);
                right_low = soft_f64_subtract(
                    k_runtime_math_functions_data_106, k_runtime_math_functions_data_107,
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_next = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
                if ((int)left_low_next < 0) {
                    left_low_candidate = soft_f64_negate(left_low, left_low_previous);
                }
                left_low_next = soft_f64_compare_less((uint32_t)locals.left_low,
                                                      FIELD4(locals.left_low, 4), 0, 0);
                left_low_part = locals.left_low;
                if ((int)left_low_next < 0) {
                    left_low_part =
                        soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                }
                left_low_next = soft_f64_compare_greater(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
                locals.right_low_previous = (uint32_t)right_low;
                locals.right_high_previous = (uint32_t)(right_low >> 0x20);
                if ((int)left_low_next < 1) {
                    right_low = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             locals.right_low_previous, locals.right_high_previous);
                    left_low_candidate = CONCAT44(left_low_previous, left_low);
                } else {
                    left_low_candidate =
                        soft_f64_subtract(left_low, left_low_previous, locals.right_low_previous,
                                          locals.right_high_previous);
                    right_low = locals.left_low;
                }
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_108, k_runtime_math_functions_data_109,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_next, locals.right_high_next);
                right_low_next = soft_f64_subtract(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high = k_runtime_math_functions_data_123;
                left_low_next = k_runtime_math_functions_data_122;
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)right_low_next, left_high_candidate,
                    k_runtime_math_functions_data_122, k_runtime_math_functions_data_123);
                left_low_candidate = soft_f64_add(
                    locals.right_low_previous, locals.right_high_previous,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                right_low_next = soft_f64_add((uint32_t)right_low_next, left_high_candidate,
                                              left_low_next, right_high);
                right_low_next =
                    soft_f64_add(locals.right_low_previous, locals.right_high_previous,
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_next = soft_f64_compare_equal(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                if (left_low_next == 0)
                    goto continue_math_functions_3;
                left_low_candidate = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
                left_low_next = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next =
                    soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      (uint32_t)left_low_candidate, left_low_next);
                left_low_candidate =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_low_next);
                left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
                right_high = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      right_high, left_high_candidate);
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4), right_high,
                                  left_high_candidate);
                locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate = soft_f64_multiply(right_high, left_high_candidate, right_high,
                                                       left_high_candidate);
                right_low_next = soft_f64_multiply(right_high, left_high_candidate, left_low_next,
                                                   locals.left_high_next);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_add((uint32_t)right_low_next, right_high,
                                              (uint32_t)right_low_next, right_high);
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, left_high_candidate);
                right_high_next = (uint32_t)(left_low_candidate >> 0x20);
                right_high = (uint32_t)left_low_candidate;
                left_low_candidate = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4), right_high,
                                                       right_high_next);
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  (uint32_t)right_low_next, left_high_candidate);
                right_low_next = soft_f64_multiply(left_low_next, locals.left_high_next,
                                                   left_low_next, locals.left_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_low_next =
                    soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                      locals.right_low_next, locals.right_high_next);
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_add((uint32_t)right_low_next, left_low_next,
                                              (uint32_t)right_low_next, left_low_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_low_next = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next = soft_f64_add(right_high, right_high_next,
                                              (uint32_t)left_low_candidate, left_low_next);
                left_high_next = (uint32_t)(right_low_next >> 0x20);
                left_high_candidate = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(right_high, right_high_next, left_high_candidate,
                                                   left_high_next);
                right_low =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_low_next);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       k_runtime_math_functions_data_92,
                                                       k_runtime_math_functions_data_93);
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_90, k_runtime_math_functions_data_91,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_88, k_runtime_math_functions_data_89,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_86, k_runtime_math_functions_data_87,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_add(
                    k_runtime_math_functions_data_84, k_runtime_math_functions_data_85,
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)left_low_candidate,
                                                       (uint32_t)(left_low_candidate >> 0x20));
                right_high = k_runtime_math_functions_data_81;
                left_low_next = k_runtime_math_functions_data_80;
                left_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_81, k_runtime_math_functions_data_80);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_80, k_runtime_math_functions_data_81,
                                 right_high_next, left_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, left_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, left_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, left_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_82, k_runtime_math_functions_data_83);
                    left_low_next = k_runtime_math_functions_data_94;
                    right_high = k_runtime_math_functions_data_95;
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, left_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                    left_low_next = k_runtime_math_functions_data_82;
                    right_high = k_runtime_math_functions_data_83;
                }
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_candidate,
                                 (uint32_t)(left_low_candidate >> 0x20), left_low_next, right_high);
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                left_low_part = soft_f64_subtract(left_high_candidate, left_high_next,
                                                  (uint32_t)right_low_next, right_high);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                left_low_part =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(left_low_part >> 0x20);
                left_low_saved = soft_f64_subtract(left_low_next, left_high,
                                                   (uint32_t)left_low_part, right_high_next);
                left_low_part =
                    soft_f64_add((uint32_t)left_low_saved, (uint32_t)(left_low_saved >> 0x20),
                                 (uint32_t)left_low_part, right_high_next);
                right_high_previous = (uint32_t)(left_low_part >> 0x20);
                right_high_next = (uint32_t)left_low_part;
                left_low_part = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                                  right_high_previous);
                left_low_saved = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                   right_high_previous);
                locals.right_low = (uint32_t)left_low_part;
                locals.right_high = (uint32_t)(left_low_part >> 0x20);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                                  locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_saved;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_saved >> 0x20);
                left_low_part =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(left_low_part >> 0x20);
                right_high = (uint32_t)left_low_part;
                left_low_part = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                  FIELD4(locals.left_low_limit, 4), right_high,
                                                  left_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low_next, right_high_next);
                left_low_part = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                  locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                locals.left_low_candidate = (uint32_t)right_low;
                locals.left_high_previous = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_77;
                left_low_next = k_runtime_math_functions_data_76;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_77, k_runtime_math_functions_data_76);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_76, k_runtime_math_functions_data_77,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_78, k_runtime_math_functions_data_79);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_78;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_79;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_73;
                left_low_next = k_runtime_math_functions_data_72;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_73, k_runtime_math_functions_data_72);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_72, k_runtime_math_functions_data_73,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_74, k_runtime_math_functions_data_75);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_74;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_75;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_low_next = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high_previous,
                                                  (uint32_t)right_low_next, left_low_next);
                right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                right_high_next = (uint32_t)left_low_candidate;
                right_low = soft_f64_subtract(right_high, left_high_previous, right_high_next,
                                              right_high_previous);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_low_next);
                right_high = k_runtime_math_functions_data_69;
                left_low_next = k_runtime_math_functions_data_68;
                right_low_next =
                    CONCAT44(k_runtime_math_functions_data_69, k_runtime_math_functions_data_68);
                left_low_part =
                    soft_f64_add(k_runtime_math_functions_data_68, k_runtime_math_functions_data_69,
                                 right_high_next, right_high_previous);
                left_high = soft_f64_compare_less(left_low_next, right_high, 0, 0);
                if ((int)left_high < 0) {
                    right_low_next = soft_f64_negate(left_low_next, right_high);
                }
                left_high = soft_f64_compare_less(right_high_next, right_high_previous, 0, 0);
                if ((int)left_high < 0) {
                    left_low_candidate = soft_f64_negate(right_high_next, right_high_previous);
                }
                left_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)left_high < 1) {
                    left_low_candidate = soft_f64_subtract(right_high_next, right_high_previous,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        k_runtime_math_functions_data_70, k_runtime_math_functions_data_71);
                } else {
                    left_low_candidate = soft_f64_subtract(left_low_next, right_high,
                                                           (uint32_t)locals.left_low_limit,
                                                           FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      right_high_next, right_high_previous);
                    left_low_candidate = soft_f64_add(
                        (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_70;
                    FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_71;
                }
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                locals.right_low_previous = (uint32_t)left_low_candidate;
                locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                left_low_candidate =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low_next = soft_f64_multiply(left_high_candidate, left_high_next,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract(left_high_candidate, left_high_next,
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high_previous = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(left_high_candidate, left_high_next, right_high,
                                                   left_high_previous);
                right_low =
                    soft_f64_multiply(left_low_next, left_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
                right_high_next = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, left_high, (uint32_t)right_low,
                                                  right_high_next);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, right_high_next);
                right_high_previous = (uint32_t)(right_low >> 0x20);
                right_high_next = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, left_high, right_high_next,
                                              right_high_previous);
                left_low_part = soft_f64_multiply(right_high, left_high_previous, right_high_next,
                                                  right_high_previous);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low = soft_f64_multiply(right_high, left_high_previous, locals.right_low,
                                              locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   right_high_next, right_high_previous);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, right_high_next);
                left_high_previous = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                              FIELD4(locals.left_low_limit, 4), right_high,
                                              left_high_previous);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high_next);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(left_high_candidate, left_high_next,
                                                       (uint32_t)locals.right_low_candidate,
                                                       FIELD4(locals.right_low_candidate, 4));
                right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                              left_low_next, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                left_low_candidate = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
                right_low_next = soft_f64_add(right_high, left_high_previous,
                                              (uint32_t)left_low_candidate, left_high_candidate);
                right_high_next = (uint32_t)(right_low_next >> 0x20);
                left_low_next = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(right_high, left_high_previous, left_low_next,
                                                   right_high_next);
                left_low_candidate =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)left_low_candidate, left_high_candidate);
                right_low_next = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
                right_high = (uint32_t)(right_low_next >> 0x20);
                right_low = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                              (uint32_t)right_low_next, right_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, right_high);
                left_high = (uint32_t)(right_low_next >> 0x20);
                right_high = (uint32_t)right_low_next;
                right_low_next = soft_f64_subtract(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4), right_high, left_high);
                right_low = soft_f64_multiply(left_low_next, right_high_next,
                                              k_runtime_math_functions_data_183,
                                              k_runtime_math_functions_data_184);
                left_high_candidate = (uint32_t)(right_low >> 0x20);
                left_low_part = soft_f64_subtract(left_low_next, right_high_next,
                                                  (uint32_t)right_low, left_high_candidate);
                right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                         (uint32_t)right_low, left_high_candidate);
                left_high_next = (uint32_t)(right_low >> 0x20);
                left_high_candidate = (uint32_t)right_low;
                right_low = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                              left_high_next);
                left_low_part =
                    soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
                locals.right_low = (uint32_t)right_low;
                locals.right_high = (uint32_t)(right_low >> 0x20);
                right_low =
                    soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
                locals.left_low_previous = (uint32_t)right_low_next;
                locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
                right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
                right_low_next =
                    soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                 (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                right_low =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)right_low_next, left_high_candidate);
                left_high = (uint32_t)(right_low >> 0x20);
                right_high = (uint32_t)right_low;
                right_low =
                    soft_f64_subtract((uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4), right_high, left_high);
                right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)right_low_next, left_high_candidate);
                right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
                right_low_next =
                    soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                FIELD4(locals.right_low_limit, 0) = (uint32_t)left_low_candidate;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
                left_low_candidate = soft_f64_multiply(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                right_low = soft_f64_multiply(locals.right_low_next, locals.right_high_next,
                                              left_low_next, right_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                right_low_next = soft_f64_add(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                left_high_candidate = (uint32_t)(right_low_next >> 0x20);
                left_low_candidate = soft_f64_add(right_high, left_high, (uint32_t)right_low_next,
                                                  left_high_candidate);
                right_high_next = (uint32_t)(left_low_candidate >> 0x20);
                left_low_next = (uint32_t)left_low_candidate;
                right_low =
                    soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
                right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                         (uint32_t)right_low_next, left_high_candidate);
                left_low_part = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                             left_low_next, right_high_next);
                right_high = soft_f64_compare_less((uint32_t)locals.left_low,
                                                   FIELD4(locals.left_low, 4), 0, 0);
                right_low_next = locals.left_low;
                if ((int)right_high < 0) {
                    right_low_next =
                        soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                }
                right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
                if ((int)right_high < 0) {
                    left_low_candidate = soft_f64_negate(left_low_next, right_high_next);
                }
                right_high = soft_f64_compare_greater(
                    (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
                FIELD4(locals.right_low_candidate, 0) = (uint32_t)right_low;
                FIELD4(locals.right_low_candidate, 4) = (uint32_t)(right_low >> 0x20);
                if ((int)right_high < 1) {
                    left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                    left_low_candidate =
                        soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                     locals.right_low_next, locals.right_high_next);
                } else {
                    left_low_candidate = soft_f64_subtract(
                        (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                        (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      left_low_next, right_high_next);
                    left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                      (uint32_t)(left_low_candidate >> 0x20),
                                                      (uint32_t)locals.right_low_candidate,
                                                      FIELD4(locals.right_low_candidate, 4));
                    right_low = left_low_limit;
                }
                left_low_limit = soft_f64_add((uint32_t)left_low_candidate,
                                              (uint32_t)(left_low_candidate >> 0x20),
                                              (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
                locals.right_low_previous = (uint32_t)left_low_limit;
                locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
                left_low_limit =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_high_candidate = (uint32_t)(left_low_limit >> 0x20);
                left_low_next = (uint32_t)left_low_limit;
                left_low_candidate = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4),
                                                       left_low_next, left_high_candidate);
                right_low_next = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                right_low = soft_f64_subtract(left_low, left_low_previous, left_low_next,
                                              left_high_candidate);
                right_high = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
                left_low_candidate = CONCAT44(left_low_previous, left_low);
                if ((int)right_high < 0) {
                    left_low_candidate = soft_f64_negate(left_low, left_low_previous);
                }
                right_high = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
                if ((int)right_high < 0) {
                    left_low_limit = soft_f64_negate(left_low_next, left_high_candidate);
                }
                right_high = soft_f64_compare_greater(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
                FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
                FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
                FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
                if ((int)right_high < 1) {
                    left_low_limit = soft_f64_add(left_low_next, left_high_candidate,
                                                  (uint32_t)locals.left_low_limit,
                                                  FIELD4(locals.left_low_limit, 4));
                    left_low_limit =
                        soft_f64_subtract(left_low, left_low_previous, (uint32_t)left_low_limit,
                                          (uint32_t)(left_low_limit >> 0x20));
                    left_low_limit = soft_f64_add(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        k_runtime_math_functions_data_108, k_runtime_math_functions_data_109);
                    left_low_limit = soft_f64_subtract(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                } else {
                    left_low_limit = soft_f64_subtract(left_low, left_low_previous,
                                                       (uint32_t)locals.left_low_limit,
                                                       FIELD4(locals.left_low_limit, 4));
                    left_low_limit = soft_f64_subtract((uint32_t)left_low_limit,
                                                       (uint32_t)(left_low_limit >> 0x20),
                                                       left_low_next, left_high_candidate);
                    left_low_limit = soft_f64_subtract(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                    left_low_limit = soft_f64_add(
                        (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                        k_runtime_math_functions_data_108, k_runtime_math_functions_data_109);
                }
                locals.right_low_previous = (uint32_t)left_low_limit;
                locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
                left_low_limit =
                    soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 locals.right_low_previous, locals.right_high_previous);
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
                locals.right_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    locals.right_low_previous, locals.right_high_previous);
                math_function_value = k_runtime_math_functions_data_130;
                math_function_value_next = k_runtime_math_functions_data_131;
                goto continue_math_functions_part;
            }
            left_low_candidate = soft_f64_multiply(
                k_runtime_math_functions_data_155, k_runtime_math_functions_data_156,
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
            left_low_previous = k_runtime_math_functions_data_158;
            left_low = k_runtime_math_functions_data_157;
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_157, k_runtime_math_functions_data_158,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate = soft_f64_subtract((uint32_t)left_low_candidate,
                                                   (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                   left_low_previous);
            left_low = soft_f64_to_i32((uint32_t)left_low_candidate,
                                       (uint32_t)(left_low_candidate >> 0x20));
            math_function_term = left_low - 0x10;
            masked_value = math_function_term * 0x38;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  *(uint32_t *)(&k_runtime_math_functions_data_10 + masked_value),
                                  *(uint32_t *)(&k_runtime_math_functions_data_11 + masked_value));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_next, locals.right_high_next);
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous,
                                  *(uint32_t *)(&k_runtime_math_functions_data_22 + masked_value),
                                  *(uint32_t *)(&k_runtime_math_functions_data_23 + masked_value));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_20 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_21 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_18 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_19 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_16 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_17 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_14 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_15 + masked_value),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            right_low_next = soft_f64_subtract(
                k_runtime_math_functions_data_108, k_runtime_math_functions_data_109,
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_previous = k_runtime_math_functions_data_107;
            left_low = k_runtime_math_functions_data_106;
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate = soft_f64_subtract(
                k_runtime_math_functions_data_106, k_runtime_math_functions_data_107,
                *(uint32_t *)(&k_runtime_math_functions_data_12 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_13 + masked_value));
            left_low_next = k_runtime_math_functions_data_146;
            right_high = k_runtime_math_functions_data_147;
            if (math_function_term < 0x70) {
                left_low_next = k_runtime_math_functions_data_144;
                right_high = k_runtime_math_functions_data_145;
            }
            right_low = soft_f64_subtract((uint32_t)right_low_next, left_high_candidate,
                                          left_low_next, right_high);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next = soft_f64_add((uint32_t)right_low_next, left_high_candidate,
                                          left_low_next, right_high);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_next = soft_f64_compare_equal(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            math_function_term = math_function_term * 0x80;
            if (left_low_next == 0)
                goto continue_math_functions_3;
            right_low_next = soft_f64_subtract(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                *(uint32_t *)(&k_runtime_math_functions_data_24 + math_function_term),
                *(uint32_t *)(&k_runtime_math_functions_data_25 + math_function_term));
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low = soft_f64_add(left_low_next, left_high_candidate, locals.right_low_next,
                                     locals.right_high_next);
            right_high = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            left_low_candidate = right_low_next;
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
            }
            right_high = soft_f64_compare_less(locals.right_low_next, locals.right_high_next, 0, 0);
            left_low_part = left_low_limit;
            if ((int)right_high < 0) {
                left_low_part = soft_f64_negate(locals.right_low_next, locals.right_high_next);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
            locals.left_low_next = (uint32_t)right_low;
            locals.left_high = (uint32_t)(right_low >> 0x20);
            if ((int)right_high < 1) {
                left_low_candidate =
                    soft_f64_subtract(locals.right_low_next, locals.right_high_next,
                                      locals.left_low_next, locals.left_high);
            } else {
                left_low_candidate = soft_f64_subtract(left_low_next, left_high_candidate,
                                                       locals.left_low_next, locals.left_high);
                right_low_next = left_low_limit;
            }
            right_low_next =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_limit = soft_f64_multiply(
                locals.left_low_next, locals.left_high,
                *(uint32_t *)(&k_runtime_math_functions_data_54 + math_function_term),
                *(uint32_t *)(&k_runtime_math_functions_data_55 + math_function_term));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_52 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_53 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_50 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_51 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_48 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_49 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_46 + math_function_term),
                             *(uint32_t *)(&k_runtime_math_functions_data_47 + math_function_term),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_low_limit =
                soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_high_candidate = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            right_high_next =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_42 + math_function_term);
            left_high = *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_42 + math_function_term);
            right_low =
                soft_f64_add(right_high_next, left_high, left_low_next, left_high_candidate);
            right_high = soft_f64_compare_less(right_high_next, left_high, 0, 0);
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(right_high_next, left_high);
            }
            right_high = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)right_high < 0) {
                left_low_limit = soft_f64_negate(left_low_next, left_high_candidate);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)right_high < 1) {
                left_low_limit = soft_f64_subtract(left_low_next, left_high_candidate,
                                                   (uint32_t)locals.left_low_limit,
                                                   FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_42 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_44 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_45 + math_function_term));
                left_low_next = k_runtime_math_functions_data_94;
                right_high = k_runtime_math_functions_data_95;
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_42 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_43 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low_next, left_high_candidate);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                left_low_next =
                    *(uint32_t *)(&k_runtime_math_functions_data_44 + math_function_term);
                right_high = *(uint32_t *)(&k_runtime_math_functions_data_45 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             left_low_next, right_high);
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            right_high = (uint32_t)(left_low_candidate >> 0x20);
            right_low = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                          (uint32_t)left_low_candidate, right_high);
            left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)left_low_candidate, right_high);
            left_high = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract(locals.left_low_next, locals.left_high, right_high, left_high);
            right_low =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_high_candidate = (uint32_t)(right_low >> 0x20);
            left_low_part = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low,
                                              left_high_candidate);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, left_high_candidate);
            left_high_next = (uint32_t)(right_low >> 0x20);
            left_high_candidate = (uint32_t)right_low;
            right_low = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                          left_high_next);
            left_low_part =
                soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low =
                soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high = (uint32_t)(right_low >> 0x20);
            right_high = (uint32_t)right_low;
            right_low = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                          FIELD4(locals.left_low_limit, 4), right_high, left_high);
            left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                              (uint32_t)left_low_candidate, left_high_candidate);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            locals.left_low_candidate = (uint32_t)right_low_next;
            locals.left_high_previous = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(right_high, left_high, (uint32_t)left_low_candidate,
                                          left_high_candidate);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high_candidate =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_38 + math_function_term);
            left_high = *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_38 + math_function_term);
            right_low =
                soft_f64_add(left_high_candidate, left_high, left_low_next, right_high_next);
            right_high = soft_f64_compare_less(left_high_candidate, left_high, 0, 0);
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(left_high_candidate, left_high);
            }
            right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
            if ((int)right_high < 0) {
                left_low_limit = soft_f64_negate(left_low_next, right_high_next);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)right_high < 1) {
                left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                   (uint32_t)locals.left_low_limit,
                                                   FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_38 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_40 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_41 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_38 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_39 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low_next, right_high_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_40 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_41 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            right_high = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, right_high);
            left_high = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract(locals.left_low_next, locals.left_high, right_high, left_high);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low_next,
                                          left_high_candidate);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_high_candidate);
            left_high_next = (uint32_t)(right_low_next >> 0x20);
            left_high_candidate = (uint32_t)right_low_next;
            right_low_next = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                               left_high_next);
            right_low =
                soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next =
                soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high = (uint32_t)(right_low_next >> 0x20);
            right_high = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  right_high, left_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(right_high, left_high, (uint32_t)left_low_candidate,
                                          left_high_candidate);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high_candidate =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_34 + math_function_term);
            left_high = *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_34 + math_function_term);
            right_low =
                soft_f64_add(left_high_candidate, left_high, left_low_next, right_high_next);
            right_high = soft_f64_compare_less(left_high_candidate, left_high, 0, 0);
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(left_high_candidate, left_high);
            }
            right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
            if ((int)right_high < 0) {
                left_low_limit = soft_f64_negate(left_low_next, right_high_next);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)right_high < 1) {
                left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                   (uint32_t)locals.left_low_limit,
                                                   FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_34 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_36 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_37 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_34 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_35 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low_next, right_high_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_36 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_37 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            right_high = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, right_high);
            left_high = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract(locals.left_low_next, locals.left_high, right_high, left_high);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low_next,
                                          left_high_candidate);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_high_candidate);
            left_high_next = (uint32_t)(right_low_next >> 0x20);
            left_high_candidate = (uint32_t)right_low_next;
            right_low_next = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                               left_high_next);
            right_low =
                soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next =
                soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high = (uint32_t)(right_low_next >> 0x20);
            right_high = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  right_high, left_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(right_high, left_high, (uint32_t)left_low_candidate,
                                          left_high_candidate);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high_candidate =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_30 + math_function_term);
            left_high = *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_30 + math_function_term);
            right_low =
                soft_f64_add(left_high_candidate, left_high, left_low_next, right_high_next);
            right_high = soft_f64_compare_less(left_high_candidate, left_high, 0, 0);
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(left_high_candidate, left_high);
            }
            right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
            if ((int)right_high < 0) {
                left_low_limit = soft_f64_negate(left_low_next, right_high_next);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)right_high < 1) {
                left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                   (uint32_t)locals.left_low_limit,
                                                   FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_30 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_32 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_33 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_30 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_31 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low_next, right_high_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_32 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_33 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            left_low_limit =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            left_low_candidate = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                                   k_runtime_math_functions_data_183,
                                                   k_runtime_math_functions_data_184);
            right_high = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               (uint32_t)left_low_candidate, right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, right_high);
            left_high = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract(locals.left_low_next, locals.left_high, right_high, left_high);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low_next,
                                          left_high_candidate);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_high_candidate);
            left_high_next = (uint32_t)(right_low_next >> 0x20);
            left_high_candidate = (uint32_t)right_low_next;
            right_low_next = soft_f64_subtract(left_low_next, right_high_next, left_high_candidate,
                                               left_high_next);
            right_low =
                soft_f64_multiply(right_high, left_high, left_high_candidate, left_high_next);
            locals.right_low = (uint32_t)right_low_next;
            locals.right_high = (uint32_t)(right_low_next >> 0x20);
            right_low_next =
                soft_f64_multiply(right_high, left_high, locals.right_low, locals.right_high);
            locals.left_low_previous = (uint32_t)left_low_candidate;
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                                   left_high_candidate, left_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high = (uint32_t)(right_low_next >> 0x20);
            right_high = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  right_high, left_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               locals.right_low, locals.right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                               (uint32_t)locals.right_low_candidate,
                                               FIELD4(locals.right_low_candidate, 4));
            right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                               left_low_next, right_high_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low_limit = soft_f64_add(right_high, left_high, (uint32_t)left_low_candidate,
                                          left_high_candidate);
            right_high_next = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            right_low_next =
                soft_f64_subtract(right_high, left_high, left_low_next, right_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_high_candidate);
            left_high_candidate =
                (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_26 + math_function_term);
            left_high = *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term);
            left_low_candidate =
                *(uint64_t *)(&k_runtime_math_functions_data_26 + math_function_term);
            right_low =
                soft_f64_add(left_high_candidate, left_high, left_low_next, right_high_next);
            right_high = soft_f64_compare_less(left_high_candidate, left_high, 0, 0);
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(left_high_candidate, left_high);
            }
            right_high = soft_f64_compare_less(left_low_next, right_high_next, 0, 0);
            if ((int)right_high < 0) {
                left_low_limit = soft_f64_negate(left_low_next, right_high_next);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            if ((int)right_high < 1) {
                left_low_limit = soft_f64_subtract(left_low_next, right_high_next,
                                                   (uint32_t)locals.left_low_limit,
                                                   FIELD4(locals.left_low_limit, 4));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_26 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term));
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    *(uint32_t *)(&k_runtime_math_functions_data_28 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_29 + math_function_term));
            } else {
                left_low_limit = soft_f64_subtract(
                    *(uint32_t *)(&k_runtime_math_functions_data_26 + math_function_term),
                    *(uint32_t *)(&k_runtime_math_functions_data_27 + math_function_term),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 left_low_next, right_high_next);
                left_low_limit = soft_f64_add(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) =
                    *(uint32_t *)(&k_runtime_math_functions_data_28 + math_function_term);
                FIELD4(locals.right_low_limit, 4) =
                    *(uint32_t *)(&k_runtime_math_functions_data_29 + math_function_term);
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_high_candidate = (uint32_t)(left_low_limit >> 0x20);
            left_low_next = (uint32_t)left_low_limit;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_next, left_high_candidate);
            locals.right_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next =
                soft_f64_subtract(left_low, left_low_previous, left_low_next, left_high_candidate);
            right_high = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
            left_low_candidate = CONCAT44(left_low_previous, left_low);
            if ((int)right_high < 0) {
                left_low_candidate = soft_f64_negate(left_low, left_low_previous);
            }
            right_high = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
            if ((int)right_high < 0) {
                left_low_limit = soft_f64_negate(left_low_next, left_high_candidate);
            }
            right_high = soft_f64_compare_greater(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low_next;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
            locals.left_low_limit = right_low_next;
            if (0 < (int)right_high) {
                left_low_limit =
                    soft_f64_subtract(left_low, left_low_previous, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_subtract((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      left_low_next, left_high_candidate);
                FIELD4(locals.right_low_candidate, 4) =
                    (uint32_t)(locals.right_low_candidate >> 0x20);
                left_low_limit = soft_f64_subtract(
                    (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                    (uint32_t)locals.right_low_candidate, FIELD4(locals.right_low_candidate, 4));
                FIELD4(locals.right_low_candidate, 0) = k_runtime_math_functions_data_108;
                FIELD4(locals.right_low_candidate, 4) = k_runtime_math_functions_data_109;
                goto continue_math_functions_saved;
            }
            left_low_limit =
                soft_f64_add(left_low_next, left_high_candidate, (uint32_t)locals.left_low_limit,
                             FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_subtract(left_low, left_low_previous, (uint32_t)left_low_limit,
                                  (uint32_t)(left_low_limit >> 0x20));
            left_low = k_runtime_math_functions_data_108;
            left_low_previous = k_runtime_math_functions_data_109;
        continue_math_functions_remaining:
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20), left_low,
                             left_low_previous);
            left_low_limit = soft_f64_subtract(
                (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                (uint32_t)locals.right_low_candidate, FIELD4(locals.right_low_candidate, 4));
            goto continue_math_functions_scaled;
        }
        left_low = soft_f64_compare_less((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                         k_runtime_math_functions_data_98,
                                         k_runtime_math_functions_data_99);
        if ((int)left_low < 0) {
            left_low_candidate =
                soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
            left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_multiply(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4), left_low, left_low_previous);
            right_low_next =
                soft_f64_multiply(left_low, left_low_previous, k_runtime_math_functions_data_66,
                                  k_runtime_math_functions_data_67);
            right_low_next =
                soft_f64_add(k_runtime_math_functions_data_64, k_runtime_math_functions_data_65,
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                  (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_add(k_runtime_math_functions_data_62, k_runtime_math_functions_data_63,
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                  (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_add(k_runtime_math_functions_data_60, k_runtime_math_functions_data_61,
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                  (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_add(k_runtime_math_functions_data_58, k_runtime_math_functions_data_59,
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_multiply(left_low, left_low_previous, (uint32_t)right_low_next,
                                  (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_add(k_runtime_math_functions_data_56, k_runtime_math_functions_data_57,
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_candidate = soft_f64_multiply(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_add(locals.right_low_next, locals.right_high_next,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_multiply(k_runtime_math_functions_data_120,
                                          k_runtime_math_functions_data_121,
                                          (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
            left_low_previous = (uint32_t)(right_low >> 0x20);
            left_low_candidate = soft_f64_subtract((uint32_t)right_low_next, left_low,
                                                   (uint32_t)right_low, left_low_previous);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            right_low_next = soft_f64_add((uint32_t)right_low_next, left_low, (uint32_t)right_low,
                                          left_low_previous);
            right_low_next =
                soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low = soft_f64_compare_equal(
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            if (left_low == 0)
                goto continue_math_functions_3;
            left_low_candidate = soft_f64_multiply(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
            left_low = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  (uint32_t)left_low_candidate, left_low);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low);
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  left_low_previous, left_low_next);
            soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                              left_low_previous, left_low_next);
            locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate = soft_f64_multiply(left_low_previous, left_low_next,
                                                   left_low_previous, left_low_next);
            right_low_next = soft_f64_multiply(left_low_previous, left_low_next, left_low,
                                               locals.left_high_next);
            left_low_previous = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_add((uint32_t)right_low_next, left_low_previous,
                                          (uint32_t)right_low_next, left_low_previous);
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, left_low_next);
            right_high = (uint32_t)(left_low_candidate >> 0x20);
            left_low_previous = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, left_low_next);
            right_low_next =
                soft_f64_multiply(left_low, locals.left_high_next, left_low, locals.left_high_next);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_low_next =
                soft_f64_multiply((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  locals.right_low_next, locals.right_high_next);
            left_low = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_add((uint32_t)right_low_next, left_low,
                                          (uint32_t)right_low_next, left_low);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next =
                soft_f64_add(left_low_previous, right_high, (uint32_t)left_low_candidate, left_low);
            right_high_next = (uint32_t)(right_low_next >> 0x20);
            left_low_next = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low_previous, right_high, left_low_next, right_high_next);
            right_low = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                     (uint32_t)left_low_candidate, left_low);
            left_low_candidate =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_92,
                                  k_runtime_math_functions_data_93);
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_90, k_runtime_math_functions_data_91,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low_next, right_high_next, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_88, k_runtime_math_functions_data_89,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low_next, right_high_next, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_86, k_runtime_math_functions_data_87,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low_next, right_high_next, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_add(k_runtime_math_functions_data_84, k_runtime_math_functions_data_85,
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_candidate =
                soft_f64_multiply(left_low_next, right_high_next, (uint32_t)left_low_candidate,
                                  (uint32_t)(left_low_candidate >> 0x20));
            left_low_previous = k_runtime_math_functions_data_81;
            left_low = k_runtime_math_functions_data_80;
            left_high = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            right_low_next =
                CONCAT44(k_runtime_math_functions_data_81, k_runtime_math_functions_data_80);
            left_low_part = soft_f64_add(k_runtime_math_functions_data_80,
                                         k_runtime_math_functions_data_81, right_high, left_high);
            left_high_candidate = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
            if ((int)left_high_candidate < 0) {
                right_low_next = soft_f64_negate(left_low, left_low_previous);
            }
            left_high_candidate = soft_f64_compare_less(right_high, left_high, 0, 0);
            if ((int)left_high_candidate < 0) {
                left_low_candidate = soft_f64_negate(right_high, left_high);
            }
            left_high_candidate = soft_f64_compare_greater(
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            if ((int)left_high_candidate < 1) {
                left_low_candidate =
                    soft_f64_subtract(right_high, left_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                  left_low_previous);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    k_runtime_math_functions_data_82, k_runtime_math_functions_data_83);
                left_low = k_runtime_math_functions_data_94;
                left_low_previous = k_runtime_math_functions_data_95;
            } else {
                left_low_candidate =
                    soft_f64_subtract(left_low, left_low_previous, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_candidate,
                                 (uint32_t)(left_low_candidate >> 0x20), right_high, left_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
                left_low = k_runtime_math_functions_data_82;
                left_low_previous = k_runtime_math_functions_data_83;
            }
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             left_low, left_low_previous);
            locals.right_low_previous = (uint32_t)left_low_candidate;
            locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(right_low_next >> 0x20);
            left_low_part = soft_f64_subtract(left_low_next, right_high_next,
                                              (uint32_t)right_low_next, left_low_previous);
            right_low_next =
                soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                             (uint32_t)right_low_next, left_low_previous);
            left_high = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low_next, right_high_next, left_low_previous, left_high);
            left_low_part =
                soft_f64_multiply(left_low, left_high_candidate, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            right_high = (uint32_t)(left_low_part >> 0x20);
            left_low_saved = soft_f64_subtract(left_low, left_high_candidate,
                                               (uint32_t)left_low_part, right_high);
            left_low_part =
                soft_f64_add((uint32_t)left_low_saved, (uint32_t)(left_low_saved >> 0x20),
                             (uint32_t)left_low_part, right_high);
            left_high_next = (uint32_t)(left_low_part >> 0x20);
            right_high = (uint32_t)left_low_part;
            left_low_part =
                soft_f64_subtract(left_low, left_high_candidate, right_high, left_high_next);
            left_low_saved =
                soft_f64_multiply(left_low_previous, left_high, right_high, left_high_next);
            locals.right_low = (uint32_t)left_low_part;
            locals.right_high = (uint32_t)(left_low_part >> 0x20);
            left_low_part = soft_f64_multiply(left_low_previous, left_high, locals.right_low,
                                              locals.right_high);
            locals.left_low_previous = (uint32_t)right_low_next;
            locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               right_high, left_high_next);
            right_low_next =
                soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_high = (uint32_t)(right_low_next >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_saved;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_saved >> 0x20);
            left_low_part =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, right_high);
            left_high = (uint32_t)(left_low_part >> 0x20);
            left_low_previous = (uint32_t)left_low_part;
            left_low_part =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high);
            right_low_next =
                soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                             (uint32_t)right_low_next, right_high);
            left_low_part = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                              locals.right_low, locals.right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(left_low_next, right_high_next,
                                                   (uint32_t)locals.right_low_candidate,
                                                   FIELD4(locals.right_low_candidate, 4));
            locals.left_low_candidate = (uint32_t)right_low;
            locals.left_high_previous = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                          left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate =
                soft_f64_add(left_low_previous, left_high, (uint32_t)right_low_next, left_low);
            left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            right_low = soft_f64_subtract(left_low_previous, left_high, right_high, left_high_next);
            right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                     (uint32_t)right_low_next, left_low);
            left_low_previous = k_runtime_math_functions_data_77;
            left_low = k_runtime_math_functions_data_76;
            right_low_next =
                CONCAT44(k_runtime_math_functions_data_77, k_runtime_math_functions_data_76);
            left_low_part =
                soft_f64_add(k_runtime_math_functions_data_76, k_runtime_math_functions_data_77,
                             right_high, left_high_next);
            left_high_candidate = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
            if ((int)left_high_candidate < 0) {
                right_low_next = soft_f64_negate(left_low, left_low_previous);
            }
            left_high_candidate = soft_f64_compare_less(right_high, left_high_next, 0, 0);
            if ((int)left_high_candidate < 0) {
                left_low_candidate = soft_f64_negate(right_high, left_high_next);
            }
            left_high_candidate = soft_f64_compare_greater(
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)left_high_candidate < 1) {
                left_low_candidate =
                    soft_f64_subtract(right_high, left_high_next, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                  left_low_previous);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    k_runtime_math_functions_data_78, k_runtime_math_functions_data_79);
            } else {
                left_low_candidate =
                    soft_f64_subtract(left_low, left_low_previous, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  right_high, left_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_78;
                FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_79;
            }
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_candidate;
            locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low_next,
                                          left_low_previous);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_previous);
            left_high = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low_next, right_high_next, left_low_previous, left_high);
            right_low =
                soft_f64_multiply(left_low, left_high_candidate, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            right_high = (uint32_t)(right_low >> 0x20);
            left_low_part =
                soft_f64_subtract(left_low, left_high_candidate, (uint32_t)right_low, right_high);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, right_high);
            left_high_next = (uint32_t)(right_low >> 0x20);
            right_high = (uint32_t)right_low;
            right_low =
                soft_f64_subtract(left_low, left_high_candidate, right_high, left_high_next);
            left_low_part =
                soft_f64_multiply(left_low_previous, left_high, right_high, left_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(left_low_previous, left_high, locals.right_low,
                                          locals.right_high);
            locals.left_low_previous = (uint32_t)right_low_next;
            locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               right_high, left_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_high = (uint32_t)(right_low_next >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, right_high);
            left_high = (uint32_t)(right_low >> 0x20);
            left_low_previous = (uint32_t)right_low;
            right_low =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, right_high);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(left_low_next, right_high_next,
                                                   (uint32_t)locals.right_low_candidate,
                                                   FIELD4(locals.right_low_candidate, 4));
            right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                          left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate =
                soft_f64_add(left_low_previous, left_high, (uint32_t)right_low_next, left_low);
            left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            right_low = soft_f64_subtract(left_low_previous, left_high, right_high, left_high_next);
            right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                     (uint32_t)right_low_next, left_low);
            left_low_previous = k_runtime_math_functions_data_73;
            left_low = k_runtime_math_functions_data_72;
            right_low_next =
                CONCAT44(k_runtime_math_functions_data_73, k_runtime_math_functions_data_72);
            left_low_part =
                soft_f64_add(k_runtime_math_functions_data_72, k_runtime_math_functions_data_73,
                             right_high, left_high_next);
            left_high_candidate = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
            if ((int)left_high_candidate < 0) {
                right_low_next = soft_f64_negate(left_low, left_low_previous);
            }
            left_high_candidate = soft_f64_compare_less(right_high, left_high_next, 0, 0);
            if ((int)left_high_candidate < 0) {
                left_low_candidate = soft_f64_negate(right_high, left_high_next);
            }
            left_high_candidate = soft_f64_compare_greater(
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)left_high_candidate < 1) {
                left_low_candidate =
                    soft_f64_subtract(right_high, left_high_next, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                  left_low_previous);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    k_runtime_math_functions_data_74, k_runtime_math_functions_data_75);
            } else {
                left_low_candidate =
                    soft_f64_subtract(left_low, left_low_previous, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  right_high, left_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_74;
                FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_75;
            }
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_candidate;
            locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low_next,
                                          left_low_previous);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_previous);
            left_high = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low_next, right_high_next, left_low_previous, left_high);
            right_low =
                soft_f64_multiply(left_low, left_high_candidate, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            right_high = (uint32_t)(right_low >> 0x20);
            left_low_part =
                soft_f64_subtract(left_low, left_high_candidate, (uint32_t)right_low, right_high);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, right_high);
            left_high_next = (uint32_t)(right_low >> 0x20);
            right_high = (uint32_t)right_low;
            right_low =
                soft_f64_subtract(left_low, left_high_candidate, right_high, left_high_next);
            left_low_part =
                soft_f64_multiply(left_low_previous, left_high, right_high, left_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(left_low_previous, left_high, locals.right_low,
                                          locals.right_high);
            locals.left_low_previous = (uint32_t)right_low_next;
            locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               right_high, left_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_high = (uint32_t)(right_low_next >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, right_high);
            left_high = (uint32_t)(right_low >> 0x20);
            left_low_previous = (uint32_t)right_low;
            right_low =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, right_high);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(left_low_next, right_high_next,
                                                   (uint32_t)locals.right_low_candidate,
                                                   FIELD4(locals.right_low_candidate, 4));
            right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                          left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate =
                soft_f64_add(left_low_previous, left_high, (uint32_t)right_low_next, left_low);
            left_high_next = (uint32_t)(left_low_candidate >> 0x20);
            right_high = (uint32_t)left_low_candidate;
            right_low = soft_f64_subtract(left_low_previous, left_high, right_high, left_high_next);
            right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                     (uint32_t)right_low_next, left_low);
            left_low_previous = k_runtime_math_functions_data_69;
            left_low = k_runtime_math_functions_data_68;
            right_low_next =
                CONCAT44(k_runtime_math_functions_data_69, k_runtime_math_functions_data_68);
            left_low_part =
                soft_f64_add(k_runtime_math_functions_data_68, k_runtime_math_functions_data_69,
                             right_high, left_high_next);
            left_high_candidate = soft_f64_compare_less(left_low, left_low_previous, 0, 0);
            if ((int)left_high_candidate < 0) {
                right_low_next = soft_f64_negate(left_low, left_low_previous);
            }
            left_high_candidate = soft_f64_compare_less(right_high, left_high_next, 0, 0);
            if ((int)left_high_candidate < 0) {
                left_low_candidate = soft_f64_negate(right_high, left_high_next);
            }
            left_high_candidate = soft_f64_compare_greater(
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)left_high_candidate < 1) {
                left_low_candidate =
                    soft_f64_subtract(right_high, left_high_next, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20), left_low,
                                                  left_low_previous);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    k_runtime_math_functions_data_70, k_runtime_math_functions_data_71);
            } else {
                left_low_candidate =
                    soft_f64_subtract(left_low, left_low_previous, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_candidate = soft_f64_add((uint32_t)left_low_candidate,
                                                  (uint32_t)(left_low_candidate >> 0x20),
                                                  right_high, left_high_next);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
                FIELD4(locals.right_low_limit, 0) = k_runtime_math_functions_data_70;
                FIELD4(locals.right_low_limit, 4) = k_runtime_math_functions_data_71;
            }
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            locals.right_low_previous = (uint32_t)left_low_candidate;
            locals.right_high_previous = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next =
                soft_f64_multiply(left_low_next, right_high_next, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract(left_low_next, right_high_next, (uint32_t)right_low_next,
                                          left_low_previous);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_previous);
            left_high = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract(left_low_next, right_high_next, left_low_previous, left_high);
            right_low =
                soft_f64_multiply(left_low, left_high_candidate, k_runtime_math_functions_data_183,
                                  k_runtime_math_functions_data_184);
            right_high = (uint32_t)(right_low >> 0x20);
            left_low_part =
                soft_f64_subtract(left_low, left_high_candidate, (uint32_t)right_low, right_high);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, right_high);
            left_high_next = (uint32_t)(right_low >> 0x20);
            right_high = (uint32_t)right_low;
            right_low =
                soft_f64_subtract(left_low, left_high_candidate, right_high, left_high_next);
            left_low_part =
                soft_f64_multiply(left_low_previous, left_high, right_high, left_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(left_low_previous, left_high, locals.right_low,
                                          locals.right_high);
            locals.left_low_previous = (uint32_t)right_low_next;
            locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               right_high, left_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            right_high = (uint32_t)(right_low_next >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, right_high);
            left_high = (uint32_t)(right_low >> 0x20);
            left_low_previous = (uint32_t)right_low;
            right_low =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, right_high);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(left_low_next, right_high_next,
                                                   (uint32_t)locals.right_low_candidate,
                                                   FIELD4(locals.right_low_candidate, 4));
            right_low = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                          left_low, left_high_candidate);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(left_low_candidate >> 0x20);
            right_low_next = soft_f64_add(left_low_previous, left_high,
                                          (uint32_t)left_low_candidate, left_low_next);
            right_high = (uint32_t)(right_low_next >> 0x20);
            left_low = (uint32_t)right_low_next;
            right_low_next = soft_f64_subtract(left_low_previous, left_high, left_low, right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, left_low_next);
            right_low_next = soft_f64_multiply(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
            left_low_previous = (uint32_t)(right_low_next >> 0x20);
            right_low = soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                          (uint32_t)right_low_next, left_low_previous);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_previous);
            left_high_candidate = (uint32_t)(right_low_next >> 0x20);
            left_low_previous = (uint32_t)right_low_next;
            right_low_next =
                soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                  left_low_previous, left_high_candidate);
            right_low = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                          k_runtime_math_functions_data_184);
            left_low_next = (uint32_t)(right_low >> 0x20);
            left_low_part =
                soft_f64_subtract(left_low, right_high, (uint32_t)right_low, left_low_next);
            right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                     (uint32_t)right_low, left_low_next);
            right_high_next = (uint32_t)(right_low >> 0x20);
            left_low_next = (uint32_t)right_low;
            right_low = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
            left_low_part = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                              right_high_next);
            locals.right_low = (uint32_t)right_low;
            locals.right_high = (uint32_t)(right_low >> 0x20);
            right_low = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                          locals.right_high);
            locals.left_low_previous = (uint32_t)right_low_next;
            locals.left_high_next = (uint32_t)(right_low_next >> 0x20);
            right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               left_low_next, right_high_next);
            right_low_next =
                soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            right_low =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             (uint32_t)right_low_next, left_low_next);
            left_high_candidate = (uint32_t)(right_low >> 0x20);
            left_low_previous = (uint32_t)right_low;
            right_low =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  left_low_previous, left_high_candidate);
            right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)right_low_next, left_low_next);
            right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                          locals.right_low, locals.right_high);
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            FIELD4(locals.right_low_limit, 0) = (uint32_t)left_low_candidate;
            FIELD4(locals.right_low_limit, 4) = (uint32_t)(left_low_candidate >> 0x20);
            left_low_candidate = soft_f64_multiply(
                (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            right_low = soft_f64_multiply(locals.right_low_next, locals.right_high_next, left_low,
                                          right_high);
            left_low_candidate =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            right_low_next =
                soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            left_low_next = (uint32_t)(right_low_next >> 0x20);
            left_low_candidate = soft_f64_add(left_low_previous, left_high_candidate,
                                              (uint32_t)right_low_next, left_low_next);
            right_high = (uint32_t)(left_low_candidate >> 0x20);
            left_low = (uint32_t)left_low_candidate;
            right_low =
                soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
            right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                     (uint32_t)right_low_next, left_low_next);
            left_low_part = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                         left_low, right_high);
            left_low_previous =
                soft_f64_compare_less((uint32_t)locals.left_low, FIELD4(locals.left_low, 4), 0, 0);
            right_low_next = locals.left_low;
            if ((int)left_low_previous < 0) {
                right_low_next =
                    soft_f64_negate((uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
            }
            left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
            if ((int)left_low_previous < 0) {
                left_low_candidate = soft_f64_negate(left_low, right_high);
            }
            left_low_previous = soft_f64_compare_greater(
                (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
            FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
            FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
            FIELD4(locals.right_low_candidate, 0) = (uint32_t)right_low;
            FIELD4(locals.right_low_candidate, 4) = (uint32_t)(right_low >> 0x20);
            if ((int)left_low_previous < 1) {
                left_low_limit =
                    soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                      FIELD4(locals.left_low_limit, 4));
                left_low_limit =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 locals.right_low_next, locals.right_high_next);
            } else {
                left_low_candidate = soft_f64_subtract(
                    (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                    (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
                left_low_candidate =
                    soft_f64_add((uint32_t)left_low_candidate,
                                 (uint32_t)(left_low_candidate >> 0x20), left_low, right_high);
                left_low_candidate = soft_f64_add(
                    (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                    (uint32_t)locals.right_low_candidate, FIELD4(locals.right_low_candidate, 4));
                right_low = left_low_limit;
            }
            left_low_limit =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
            locals.right_low_previous = (uint32_t)left_low_limit;
            locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
            left_low_limit =
                soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                             locals.right_low_previous, locals.right_high_previous);
            left_low = (uint32_t)(left_low_limit >> 0x20);
            left_low_candidate =
                soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                  (uint32_t)left_low_limit, left_low);
            locals.right_low_limit =
                soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                             locals.right_low_previous, locals.right_high_previous);
            right_low_next = soft_f64_multiply(k_runtime_math_functions_data_128,
                                               k_runtime_math_functions_data_129,
                                               (uint32_t)left_low_limit, left_low);
            goto continue_math_functions_converted;
        }
        left_low_candidate =
            soft_f64_multiply(k_runtime_math_functions_data_155, k_runtime_math_functions_data_156,
                              (uint32_t)locals.left_low, FIELD4(locals.left_low, 4));
        left_low_previous = k_runtime_math_functions_data_158;
        left_low = k_runtime_math_functions_data_157;
        left_low_candidate =
            soft_f64_add(k_runtime_math_functions_data_157, k_runtime_math_functions_data_158,
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        left_low_candidate =
            soft_f64_subtract((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                              left_low, left_low_previous);
        left_low =
            soft_f64_to_i32((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        masked_value = left_low - 0x10;
        right_low_next = soft_f64_subtract(
            (uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
            *(uint32_t *)(&k_runtime_math_functions_data_10 + masked_value * 0x38),
            *(uint32_t *)(&k_runtime_math_functions_data_11 + masked_value * 0x38));
        left_low_next = (uint32_t)(right_low_next >> 0x20);
        left_low = (uint32_t)right_low_next;
        right_low =
            soft_f64_add(left_low, left_low_next, locals.right_low_next, locals.right_high_next);
        left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
        left_low_candidate = right_low_next;
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(left_low, left_low_next);
        }
        left_low_previous =
            soft_f64_compare_less(locals.right_low_next, locals.right_high_next, 0, 0);
        left_low_part = left_low_limit;
        if ((int)left_low_previous < 0) {
            left_low_part = soft_f64_negate(locals.right_low_next, locals.right_high_next);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
        locals.left_low_next = (uint32_t)right_low;
        locals.left_high = (uint32_t)(right_low >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_candidate = soft_f64_subtract(locals.right_low_next, locals.right_high_next,
                                                   locals.left_low_next, locals.left_high);
        } else {
            left_low_candidate =
                soft_f64_subtract(left_low, left_low_next, locals.left_low_next, locals.left_high);
            right_low_next = left_low_limit;
        }
        math_function_term = masked_value * 0x38;
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low = *(uint32_t *)(&k_runtime_math_functions_data_14 + math_function_term);
        left_low_previous = *(uint32_t *)(&k_runtime_math_functions_data_15 + math_function_term);
        right_low_next =
            soft_f64_multiply(locals.left_low_next, locals.left_high, left_low, left_low_previous);
        left_low_candidate =
            soft_f64_multiply((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                              left_low, left_low_previous);
        right_low = soft_f64_multiply(locals.left_low_next, locals.left_high, locals.left_low_next,
                                      locals.left_high);
        left_low_part = soft_f64_multiply(
            locals.left_low_next, locals.left_high,
            *(uint32_t *)(&k_runtime_math_functions_data_22 + math_function_term),
            *(uint32_t *)(&k_runtime_math_functions_data_23 + math_function_term));
        left_low_part =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_20 + math_function_term),
                         *(uint32_t *)(&k_runtime_math_functions_data_21 + math_function_term),
                         (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
        left_low_part =
            soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_part,
                              (uint32_t)(left_low_part >> 0x20));
        left_low_part =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_18 + math_function_term),
                         *(uint32_t *)(&k_runtime_math_functions_data_19 + math_function_term),
                         (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
        left_low_part =
            soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_part,
                              (uint32_t)(left_low_part >> 0x20));
        left_low_part =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_16 + math_function_term),
                         *(uint32_t *)(&k_runtime_math_functions_data_17 + math_function_term),
                         (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
        right_low = soft_f64_multiply((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                      (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
        right_low_next =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        left_low = (uint32_t)(right_low_next >> 0x20);
        left_low_previous = *(uint32_t *)(&k_runtime_math_functions_data_12 + math_function_term);
        left_low_next = *(uint32_t *)(&k_runtime_math_functions_data_13 + math_function_term);
        if (masked_value < 0x70) {
            right_high = k_runtime_math_functions_data_138;
            left_high_candidate = k_runtime_math_functions_data_139;
            if (masked_value < 0x30) {
                right_high = k_runtime_math_functions_data_136;
                left_high_candidate = k_runtime_math_functions_data_137;
            }
        } else {
            right_high = k_runtime_math_functions_data_142;
            left_high_candidate = k_runtime_math_functions_data_143;
            if (masked_value < 0xb0) {
                right_high = k_runtime_math_functions_data_140;
                left_high_candidate = k_runtime_math_functions_data_141;
            }
        }
        right_low =
            soft_f64_multiply(right_high, left_high_candidate, left_low_previous, left_low_next);
        right_high = (uint32_t)(right_low >> 0x20);
        left_low_candidate =
            soft_f64_subtract((uint32_t)right_low_next, left_low, (uint32_t)right_low, right_high);
        left_low_candidate =
            soft_f64_add(left_low_previous, left_low_next, (uint32_t)left_low_candidate,
                         (uint32_t)(left_low_candidate >> 0x20));
        right_low_next =
            soft_f64_add((uint32_t)right_low_next, left_low, (uint32_t)right_low, right_high);
        right_low_next = soft_f64_add(left_low_previous, left_low_next, (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
        left_low = soft_f64_compare_equal(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        masked_value = masked_value * 0x80;
        if (left_low == 0)
            goto continue_math_functions_3;
        right_low_next =
            soft_f64_subtract((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                              *(uint32_t *)(&k_runtime_math_functions_data_24 + masked_value),
                              *(uint32_t *)(&k_runtime_math_functions_data_25 + masked_value));
        left_low_next = (uint32_t)(right_low_next >> 0x20);
        left_low = (uint32_t)right_low_next;
        right_low =
            soft_f64_add(left_low, left_low_next, locals.right_low_next, locals.right_high_next);
        left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
        left_low_candidate = right_low_next;
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(left_low, left_low_next);
        }
        left_low_previous =
            soft_f64_compare_less(locals.right_low_next, locals.right_high_next, 0, 0);
        left_low_part = left_low_limit;
        if ((int)left_low_previous < 0) {
            left_low_part = soft_f64_negate(locals.right_low_next, locals.right_high_next);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20));
        locals.left_low_next = (uint32_t)right_low;
        locals.left_high = (uint32_t)(right_low >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_candidate = soft_f64_subtract(locals.right_low_next, locals.right_high_next,
                                                   locals.left_low_next, locals.left_high);
        } else {
            left_low_candidate =
                soft_f64_subtract(left_low, left_low_next, locals.left_low_next, locals.left_high);
            right_low_next = left_low_limit;
        }
        right_low_next =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_limit =
            soft_f64_multiply(locals.left_low_next, locals.left_high,
                              *(uint32_t *)(&k_runtime_math_functions_data_54 + masked_value),
                              *(uint32_t *)(&k_runtime_math_functions_data_55 + masked_value));
        left_low_limit =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_52 + masked_value),
                         *(uint32_t *)(&k_runtime_math_functions_data_53 + masked_value),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                              (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_50 + masked_value),
                         *(uint32_t *)(&k_runtime_math_functions_data_51 + masked_value),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                              (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_48 + masked_value),
                         *(uint32_t *)(&k_runtime_math_functions_data_49 + masked_value),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                              (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_add(*(uint32_t *)(&k_runtime_math_functions_data_46 + masked_value),
                         *(uint32_t *)(&k_runtime_math_functions_data_47 + masked_value),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_limit =
            soft_f64_multiply(locals.left_low_next, locals.left_high, (uint32_t)left_low_limit,
                              (uint32_t)(left_low_limit >> 0x20));
        left_low_next = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        right_high = (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_42 + masked_value);
        left_high_candidate = *(uint32_t *)(&k_runtime_math_functions_data_43 + masked_value);
        left_low_candidate = *(uint64_t *)(&k_runtime_math_functions_data_42 + masked_value);
        right_low = soft_f64_add(right_high, left_high_candidate, left_low, left_low_next);
        left_low_previous = soft_f64_compare_less(right_high, left_high_candidate, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(right_high, left_high_candidate);
        }
        left_low_previous = soft_f64_compare_less(left_low, left_low_next, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_limit = soft_f64_negate(left_low, left_low_next);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_limit =
                soft_f64_subtract(left_low, left_low_next, (uint32_t)locals.left_low_limit,
                                  FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_42 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_43 + masked_value));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_44 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_45 + masked_value));
            left_low = k_runtime_math_functions_data_94;
            left_low_previous = k_runtime_math_functions_data_95;
        } else {
            left_low_limit = soft_f64_subtract(
                *(uint32_t *)(&k_runtime_math_functions_data_42 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_43 + masked_value),
                (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20), left_low,
                             left_low_next);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
            left_low = *(uint32_t *)(&k_runtime_math_functions_data_44 + masked_value);
            left_low_previous = *(uint32_t *)(&k_runtime_math_functions_data_45 + masked_value);
        }
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      left_low, left_low_previous);
        locals.right_low_previous = (uint32_t)left_low_limit;
        locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         locals.right_low_previous, locals.right_high_previous);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        left_low_limit = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                           FIELD4(locals.left_low_limit, 4), left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      locals.right_low_previous, locals.right_high_previous);
        left_low_candidate =
            soft_f64_multiply(locals.left_low_next, locals.left_high,
                              k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
        left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
        right_low = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                      (uint32_t)left_low_candidate, left_low_previous);
        left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)left_low_candidate, left_low_previous);
        left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
        left_low_previous = (uint32_t)left_low_candidate;
        left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               left_low_previous, left_high_candidate);
        right_low = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                      k_runtime_math_functions_data_184);
        left_low_next = (uint32_t)(right_low >> 0x20);
        left_low_part = soft_f64_subtract(left_low, right_high, (uint32_t)right_low, left_low_next);
        right_low = soft_f64_add((uint32_t)left_low_part, (uint32_t)(left_low_part >> 0x20),
                                 (uint32_t)right_low, left_low_next);
        right_high_next = (uint32_t)(right_low >> 0x20);
        left_low_next = (uint32_t)right_low;
        right_low = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
        left_low_part = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                          right_high_next);
        locals.right_low = (uint32_t)right_low;
        locals.right_high = (uint32_t)(right_low >> 0x20);
        right_low = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                      locals.right_high);
        locals.left_low_previous = (uint32_t)left_low_candidate;
        locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               left_low_next, right_high_next);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        FIELD4(locals.left_low_limit, 0) = (uint32_t)left_low_part;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(left_low_part >> 0x20);
        right_low = soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                                 (uint32_t)left_low_candidate, left_low_next);
        left_high_candidate = (uint32_t)(right_low >> 0x20);
        left_low_previous = (uint32_t)right_low;
        right_low =
            soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                              left_low_previous, left_high_candidate);
        left_low_candidate = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                          (uint32_t)left_low_candidate, left_low_next);
        right_low = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                      locals.right_low, locals.right_high);
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
        FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
        FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                           (uint32_t)locals.right_low_candidate,
                                           FIELD4(locals.right_low_candidate, 4));
        locals.left_low_candidate = (uint32_t)right_low_next;
        locals.left_high_previous = (uint32_t)(right_low_next >> 0x20);
        right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                           left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                      (uint32_t)left_low_candidate, left_low_next);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        right_low_next =
            soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
        right_low_next = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)left_low_candidate, left_low_next);
        left_low_next = (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_38 + masked_value);
        left_high_candidate = *(uint32_t *)(&k_runtime_math_functions_data_39 + masked_value);
        left_low_candidate = *(uint64_t *)(&k_runtime_math_functions_data_38 + masked_value);
        right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
        left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
        }
        left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_limit = soft_f64_negate(left_low, right_high);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
        FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_limit =
                soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                  FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_38 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_39 + masked_value));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_40 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_41 + masked_value));
        } else {
            left_low_limit = soft_f64_subtract(
                *(uint32_t *)(&k_runtime_math_functions_data_38 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_39 + masked_value),
                (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
            left_low_limit = soft_f64_add((uint32_t)left_low_limit,
                                          (uint32_t)(left_low_limit >> 0x20), left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            FIELD4(locals.right_low_limit, 0) =
                *(uint32_t *)(&k_runtime_math_functions_data_40 + masked_value);
            FIELD4(locals.right_low_limit, 4) =
                *(uint32_t *)(&k_runtime_math_functions_data_41 + masked_value);
        }
        left_low_limit =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
        locals.right_low_previous = (uint32_t)left_low_limit;
        locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         locals.right_low_previous, locals.right_high_previous);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        left_low_limit = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                           FIELD4(locals.left_low_limit, 4), left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      locals.right_low_previous, locals.right_high_previous);
        left_low_candidate =
            soft_f64_multiply(locals.left_low_next, locals.left_high,
                              k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
        left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
        right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                           (uint32_t)left_low_candidate, left_low_previous);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, left_low_previous);
        left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
        left_low_previous = (uint32_t)left_low_candidate;
        left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               left_low_previous, left_high_candidate);
        right_low_next = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                           k_runtime_math_functions_data_184);
        left_low_next = (uint32_t)(right_low_next >> 0x20);
        right_low =
            soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
        right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                      (uint32_t)right_low_next, left_low_next);
        right_high_next = (uint32_t)(right_low_next >> 0x20);
        left_low_next = (uint32_t)right_low_next;
        right_low_next = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
        right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                      right_high_next);
        locals.right_low = (uint32_t)right_low_next;
        locals.right_high = (uint32_t)(right_low_next >> 0x20);
        right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                           locals.right_high);
        locals.left_low_previous = (uint32_t)left_low_candidate;
        locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               left_low_next, right_high_next);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        right_low_next =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         (uint32_t)left_low_candidate, left_low_next);
        left_high_candidate = (uint32_t)(right_low_next >> 0x20);
        left_low_previous = (uint32_t)right_low_next;
        right_low_next =
            soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                              left_low_previous, left_high_candidate);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, left_low_next);
        right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                           locals.right_low, locals.right_high);
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
        FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                           (uint32_t)locals.right_low_candidate,
                                           FIELD4(locals.right_low_candidate, 4));
        right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                           left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                      (uint32_t)left_low_candidate, left_low_next);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        right_low_next =
            soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
        right_low_next = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)left_low_candidate, left_low_next);
        left_low_next = (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_34 + masked_value);
        left_high_candidate = *(uint32_t *)(&k_runtime_math_functions_data_35 + masked_value);
        left_low_candidate = *(uint64_t *)(&k_runtime_math_functions_data_34 + masked_value);
        right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
        left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
        }
        left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_limit = soft_f64_negate(left_low, right_high);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
        FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_limit =
                soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                  FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_34 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_35 + masked_value));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_36 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_37 + masked_value));
        } else {
            left_low_limit = soft_f64_subtract(
                *(uint32_t *)(&k_runtime_math_functions_data_34 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_35 + masked_value),
                (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
            left_low_limit = soft_f64_add((uint32_t)left_low_limit,
                                          (uint32_t)(left_low_limit >> 0x20), left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            FIELD4(locals.right_low_limit, 0) =
                *(uint32_t *)(&k_runtime_math_functions_data_36 + masked_value);
            FIELD4(locals.right_low_limit, 4) =
                *(uint32_t *)(&k_runtime_math_functions_data_37 + masked_value);
        }
        left_low_limit =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
        locals.right_low_previous = (uint32_t)left_low_limit;
        locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         locals.right_low_previous, locals.right_high_previous);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        left_low_limit = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                           FIELD4(locals.left_low_limit, 4), left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      locals.right_low_previous, locals.right_high_previous);
        left_low_candidate =
            soft_f64_multiply(locals.left_low_next, locals.left_high,
                              k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
        left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
        right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                           (uint32_t)left_low_candidate, left_low_previous);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, left_low_previous);
        left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
        left_low_previous = (uint32_t)left_low_candidate;
        left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               left_low_previous, left_high_candidate);
        right_low_next = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                           k_runtime_math_functions_data_184);
        left_low_next = (uint32_t)(right_low_next >> 0x20);
        right_low =
            soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
        right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                      (uint32_t)right_low_next, left_low_next);
        right_high_next = (uint32_t)(right_low_next >> 0x20);
        left_low_next = (uint32_t)right_low_next;
        right_low_next = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
        right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                      right_high_next);
        locals.right_low = (uint32_t)right_low_next;
        locals.right_high = (uint32_t)(right_low_next >> 0x20);
        right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                           locals.right_high);
        locals.left_low_previous = (uint32_t)left_low_candidate;
        locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               left_low_next, right_high_next);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        right_low_next =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         (uint32_t)left_low_candidate, left_low_next);
        left_high_candidate = (uint32_t)(right_low_next >> 0x20);
        left_low_previous = (uint32_t)right_low_next;
        right_low_next =
            soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                              left_low_previous, left_high_candidate);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, left_low_next);
        right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                           locals.right_low, locals.right_high);
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
        FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                           (uint32_t)locals.right_low_candidate,
                                           FIELD4(locals.right_low_candidate, 4));
        right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                           left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                      (uint32_t)left_low_candidate, left_low_next);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        right_low_next =
            soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
        right_low_next = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)left_low_candidate, left_low_next);
        left_low_next = (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_30 + masked_value);
        left_high_candidate = *(uint32_t *)(&k_runtime_math_functions_data_31 + masked_value);
        left_low_candidate = *(uint64_t *)(&k_runtime_math_functions_data_30 + masked_value);
        right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
        left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
        }
        left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_limit = soft_f64_negate(left_low, right_high);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
        FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_limit =
                soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                  FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_30 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_31 + masked_value));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_32 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_33 + masked_value));
        } else {
            left_low_limit = soft_f64_subtract(
                *(uint32_t *)(&k_runtime_math_functions_data_30 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_31 + masked_value),
                (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
            left_low_limit = soft_f64_add((uint32_t)left_low_limit,
                                          (uint32_t)(left_low_limit >> 0x20), left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            FIELD4(locals.right_low_limit, 0) =
                *(uint32_t *)(&k_runtime_math_functions_data_32 + masked_value);
            FIELD4(locals.right_low_limit, 4) =
                *(uint32_t *)(&k_runtime_math_functions_data_33 + masked_value);
        }
        left_low_limit =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
        locals.right_low_previous = (uint32_t)left_low_limit;
        locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         locals.right_low_previous, locals.right_high_previous);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        left_low_limit = soft_f64_subtract((uint32_t)locals.left_low_limit,
                                           FIELD4(locals.left_low_limit, 4), left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      locals.right_low_previous, locals.right_high_previous);
        left_low_candidate =
            soft_f64_multiply(locals.left_low_next, locals.left_high,
                              k_runtime_math_functions_data_183, k_runtime_math_functions_data_184);
        left_low_previous = (uint32_t)(left_low_candidate >> 0x20);
        right_low_next = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                           (uint32_t)left_low_candidate, left_low_previous);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, left_low_previous);
        left_high_candidate = (uint32_t)(left_low_candidate >> 0x20);
        left_low_previous = (uint32_t)left_low_candidate;
        left_low_candidate = soft_f64_subtract(locals.left_low_next, locals.left_high,
                                               left_low_previous, left_high_candidate);
        right_low_next = soft_f64_multiply(left_low, right_high, k_runtime_math_functions_data_183,
                                           k_runtime_math_functions_data_184);
        left_low_next = (uint32_t)(right_low_next >> 0x20);
        right_low =
            soft_f64_subtract(left_low, right_high, (uint32_t)right_low_next, left_low_next);
        right_low_next = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                                      (uint32_t)right_low_next, left_low_next);
        right_high_next = (uint32_t)(right_low_next >> 0x20);
        left_low_next = (uint32_t)right_low_next;
        right_low_next = soft_f64_subtract(left_low, right_high, left_low_next, right_high_next);
        right_low = soft_f64_multiply(left_low_previous, left_high_candidate, left_low_next,
                                      right_high_next);
        locals.right_low = (uint32_t)right_low_next;
        locals.right_high = (uint32_t)(right_low_next >> 0x20);
        right_low_next = soft_f64_multiply(left_low_previous, left_high_candidate, locals.right_low,
                                           locals.right_high);
        locals.left_low_previous = (uint32_t)left_low_candidate;
        locals.left_high_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_candidate = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                               left_low_next, right_high_next);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        right_low_next =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         (uint32_t)left_low_candidate, left_low_next);
        left_high_candidate = (uint32_t)(right_low_next >> 0x20);
        left_low_previous = (uint32_t)right_low_next;
        right_low_next =
            soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                              left_low_previous, left_high_candidate);
        left_low_candidate =
            soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                         (uint32_t)left_low_candidate, left_low_next);
        right_low_next = soft_f64_multiply(locals.left_low_previous, locals.left_high_next,
                                           locals.right_low, locals.right_high);
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        FIELD4(locals.right_low_candidate, 0) = (uint32_t)left_low_limit;
        FIELD4(locals.right_low_candidate, 4) = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit = soft_f64_multiply(locals.left_low_next, locals.left_high,
                                           (uint32_t)locals.right_low_candidate,
                                           FIELD4(locals.right_low_candidate, 4));
        right_low_next = soft_f64_multiply(locals.left_low_candidate, locals.left_high_previous,
                                           left_low, right_high);
        left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                      (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        left_low_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_limit = soft_f64_add(left_low_previous, left_high_candidate,
                                      (uint32_t)left_low_candidate, left_low_next);
        right_high = (uint32_t)(left_low_limit >> 0x20);
        left_low = (uint32_t)left_low_limit;
        right_low_next =
            soft_f64_subtract(left_low_previous, left_high_candidate, left_low, right_high);
        right_low_next = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                                      (uint32_t)left_low_candidate, left_low_next);
        left_low_next = (uint32_t)*(uint64_t *)(&k_runtime_math_functions_data_26 + masked_value);
        left_high_candidate = *(uint32_t *)(&k_runtime_math_functions_data_27 + masked_value);
        left_low_candidate = *(uint64_t *)(&k_runtime_math_functions_data_26 + masked_value);
        right_low = soft_f64_add(left_low_next, left_high_candidate, left_low, right_high);
        left_low_previous = soft_f64_compare_less(left_low_next, left_high_candidate, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_candidate = soft_f64_negate(left_low_next, left_high_candidate);
        }
        left_low_previous = soft_f64_compare_less(left_low, right_high, 0, 0);
        if ((int)left_low_previous < 0) {
            left_low_limit = soft_f64_negate(left_low, right_high);
        }
        left_low_previous = soft_f64_compare_greater(
            (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
            (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
        FIELD4(locals.left_low_limit, 0) = (uint32_t)right_low;
        FIELD4(locals.left_low_limit, 4) = (uint32_t)(right_low >> 0x20);
        FIELD4(locals.right_low_limit, 0) = (uint32_t)right_low_next;
        FIELD4(locals.right_low_limit, 4) = (uint32_t)(right_low_next >> 0x20);
        if ((int)left_low_previous < 1) {
            left_low_limit =
                soft_f64_subtract(left_low, right_high, (uint32_t)locals.left_low_limit,
                                  FIELD4(locals.left_low_limit, 4));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_26 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_27 + masked_value));
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             *(uint32_t *)(&k_runtime_math_functions_data_28 + masked_value),
                             *(uint32_t *)(&k_runtime_math_functions_data_29 + masked_value));
        } else {
            left_low_limit = soft_f64_subtract(
                *(uint32_t *)(&k_runtime_math_functions_data_26 + masked_value),
                *(uint32_t *)(&k_runtime_math_functions_data_27 + masked_value),
                (uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4));
            left_low_limit = soft_f64_add((uint32_t)left_low_limit,
                                          (uint32_t)(left_low_limit >> 0x20), left_low, right_high);
            left_low_limit =
                soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                             (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
            FIELD4(locals.right_low_limit, 0) =
                *(uint32_t *)(&k_runtime_math_functions_data_28 + masked_value);
            FIELD4(locals.right_low_limit, 4) =
                *(uint32_t *)(&k_runtime_math_functions_data_29 + masked_value);
        }
        left_low_limit =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)locals.right_low_limit, FIELD4(locals.right_low_limit, 4));
        locals.right_low_previous = (uint32_t)left_low_limit;
        locals.right_high_previous = (uint32_t)(left_low_limit >> 0x20);
        left_low_limit =
            soft_f64_add((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                         locals.right_low_previous, locals.right_high_previous);
        left_low = (uint32_t)(left_low_limit >> 0x20);
        left_low_candidate =
            soft_f64_subtract((uint32_t)locals.left_low_limit, FIELD4(locals.left_low_limit, 4),
                              (uint32_t)left_low_limit, left_low);
        locals.right_low_candidate =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         locals.right_low_previous, locals.right_high_previous);
        right_low_next =
            soft_f64_multiply(k_runtime_math_functions_data_148, k_runtime_math_functions_data_149,
                              (uint32_t)left_low_limit, left_low);
    continue_math_functions_2:
        left_low_candidate = soft_f64_subtract(
            (uint32_t)locals.right_low_candidate, (uint32_t)(locals.right_low_candidate >> 0x20),
            (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
        left_low_candidate =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20));
        locals.right_low_limit = locals.right_low_candidate;
    }
    right_low_next =
        soft_f64_add((uint32_t)locals.right_low_limit, (uint32_t)(locals.right_low_limit >> 0x20),
                     (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
    left_low_limit = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                  (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
    left_low =
        soft_f64_compare_equal((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                               (uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20));
    if (left_low != 0) {
        left_low_limit = math_pow_refine_precision(exponent_low, exponent_high, base_low, base_high,
                                                   (uint32_t *)&k_runtime_math_functions_data_209);
        return left_low_limit;
    }
continue_math_functions_3:
    left_low_limit = math_apply_result_sign(base_low, base_high, (uint32_t)left_low_candidate,
                                            (uint32_t)(left_low_candidate >> 0x20));
    return left_low_limit;
}

/**
 * 在多精度工作区重算幂函数的边界结果。
 */
static uint64_t math_pow_high_precision(uint32_t base_low, uint32_t base_high,
                                        uint32_t exponent_low, uint32_t exponent_high,
                                        uint32_t sign_low, uint32_t sign_high, uint32_t result_low,
                                        uint32_t result_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[2008];
        struct __attribute__((packed)) {
            uint32_t result[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_next[328];
            uint32_t result_next[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left[656];
            int left[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_previous[1640];
            uint32_t result_previous[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_candidate[984];
            int result_candidate[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_limit[1312];
            int result_limit[82];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), result) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_next) == 328, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left) == 656, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_previous) == 1640, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_candidate) == 984, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_limit) == 1312, "local record offset");
    uint64_t math_function_result;

    mp_from_f64_words(base_low, base_high, locals.result, 6);
    mp_from_f64_words(exponent_low, exponent_high, locals.result_next, 6);
    mp_divide((int)locals.result_next, (uint32_t)locals.result, (int)locals.left, 6);
    mp_from_f64_words(k_runtime_math_functions_data_153, k_runtime_math_functions_data_154,
                      locals.result_previous, 6);
    mp_multiply(locals.left, (int *)locals.result_previous, locals.result_candidate, 6);
    mp_subtract((int)locals.left, (int)locals.result_candidate, (int)locals.result_limit, 6);
    mp_to_f64_words(locals.result_limit, &result_low, 6);
    math_function_result = math_apply_result_sign(sign_low, sign_high, result_low, result_high);
    return math_function_result;
}

/**
 * 根据原符号判定规则修正双精度结果的符号。
 */
static uint64_t math_apply_result_sign(uint32_t sign_low, uint32_t sign_high, uint32_t result_low,
                                       uint32_t result_high)
{
    uint32_t math_function_value;
    uint64_t math_function_result;

    math_function_result = CONCAT44(result_high, result_low);
    math_function_value = soft_f64_compare_less(
        sign_low, sign_high, k_runtime_math_functions_data_94, k_runtime_math_functions_data_95);
    if ((int)math_function_value < 0) {
        math_function_result = soft_f64_negate(result_low, result_high);
    }
    return math_function_result;
}

/**
 * 逐步提高工作精度，直到幂函数结果满足舍入条件。
 * @param precision 多精度数字段的有效长度。
 */
static uint64_t math_pow_refine_precision(uint32_t base_low, uint32_t base_high,
                                          uint32_t exponent_low, uint32_t exponent_high,
                                          uint32_t *precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[2368];
        struct __attribute__((packed)) {
            uint32_t result[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_next[328];
            uint32_t result_next[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left[656];
            int left[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_previous[1968];
            uint32_t result_previous[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right[1640];
            int right[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_candidate[984];
            int result_candidate[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_limit[1312];
            int result_limit[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_part[2296];
            uint32_t result_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_saved[2304];
            uint32_t result_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high[2300];
            uint32_t left_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_high[2308];
            uint32_t right_high;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), result) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_next) == 328, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left) == 656, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_previous) == 1968, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right) == 1640, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_candidate) == 984, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_limit) == 1312, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_part) == 2296, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_saved) == 2304, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high) == 2300, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_high) == 2308, "local record offset");
    uint64_t math_function_term;
    uint32_t precision_next;
    uint32_t *math_function_value;
    int math_function_index;

    math_function_index = 0;
    math_function_value = &k_runtime_math_functions_data_152;
    do {
        precision_next = *precision;
        mp_from_f64_words(base_low, base_high, locals.result, precision_next);
        mp_from_f64_words(exponent_low, exponent_high, locals.result_next, precision_next);
        mp_log_ratio((int)locals.result_next, (int)locals.result, (uint32_t)locals.left,
                     precision_next);
        mp_from_f64_words(*math_function_value, math_function_value[1], locals.result_previous,
                          precision_next);
        mp_multiply(locals.left, (int *)locals.result_previous, locals.right, precision_next);
        mp_add((int)locals.left, (int)locals.right, (int)locals.result_candidate, precision_next);
        mp_subtract((int)locals.left, (int)locals.right, (int)locals.result_limit, precision_next);
        mp_to_f64_words(locals.result_candidate, &locals.result_part, precision_next);
        mp_to_f64_words(locals.result_limit, &locals.result_saved, precision_next);
        math_function_term = CONCAT44(locals.left_high, locals.result_part);
        precision_next = soft_f64_compare_equal(locals.result_part, locals.left_high,
                                                locals.result_saved, locals.right_high);
        math_function_index = math_function_index + 1;
        precision = precision + 1;
        math_function_value = math_function_value + 2;
        if (precision_next == 0) {
            return math_function_term;
        }
    } while (math_function_index < 5);
    return math_function_term;
}

/**
 * 通过查表、迭代和指数缩放计算双精度平方根。
 */
static uint64_t math_sqrt_kernel(int value_low, uint32_t value_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low[8];
            uint32_t right_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_high[12];
            uint32_t right_high;
        };
        struct __attribute__((packed)) {
            uint32_t left_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high[4];
            uint32_t left_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_next[32];
            uint32_t left_low_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high_next[36];
            uint32_t left_high_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), right_low) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_high) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_next) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high_next) == 36, "local record offset");
    uint32_t left_low;
    uint32_t left_high;
    uint32_t left_high_next;
    uint32_t left_high_previous;
    uint32_t left_high_candidate;
    uint32_t right_high;
    uint32_t right_high_next;
    int masked_value;
    uint32_t right_high_previous;
    uint32_t left_low_next;
    uint32_t right_high_candidate;
    uint64_t right_low;
    uint64_t left_low_previous;
    uint64_t right_low_next;
    uint64_t right_low_previous;
    uint64_t left_low_candidate;
    uint64_t left_low_limit;
    uint64_t right_low_candidate;

    right_high_previous = value_high & 0x1fffff | 0x3fe00000;
    masked_value = ((int)(value_high & 0x1fffff) >> 0xe) * 8;
    left_low_next = *(uint32_t *)(&k_runtime_math_functions_data_165 + masked_value);
    right_high_candidate = *(uint32_t *)(&k_runtime_math_functions_data_166 + masked_value);
    if (0x7fdfffff < value_high - 0x100000) {
        if ((int)value_high < 0x7ff00001) {
            if (0xfffff < (int)value_high) {
                if (value_low == 0) {
                    return CONCAT44(value_high, value_low);
                }
                return CONCAT44(k_runtime_math_functions_data_200,
                                k_runtime_math_functions_data_199);
            }
            right_high_previous = soft_f64_compare_equal(value_low, value_high, 0, 0);
            if (right_high_previous == 0) {
                return CONCAT44(value_high, value_low);
            }
            if (-1 < (int)value_high) {
                right_low =
                    soft_f64_multiply(value_low, value_high, k_runtime_math_functions_data_167,
                                      k_runtime_math_functions_data_168);
                right_low = math_sqrt_kernel((int)right_low, (uint32_t)(right_low >> 0x20));
                left_low_previous =
                    CONCAT44(k_runtime_math_functions_data_170, k_runtime_math_functions_data_169);
                goto continue_math_functions;
            }
        }
        return CONCAT44(k_runtime_math_functions_data_200, k_runtime_math_functions_data_199);
    }
    right_low =
        soft_f64_multiply(left_low_next, right_high_candidate, value_low, right_high_previous);
    right_low = soft_f64_multiply(left_low_next, right_high_candidate, (uint32_t)right_low,
                                  (uint32_t)(right_low >> 0x20));
    right_low =
        soft_f64_subtract(k_runtime_math_functions_data_181, k_runtime_math_functions_data_182,
                          (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
    left_high = (uint32_t)(right_low >> 0x20);
    left_low = (uint32_t)right_low;
    right_low = soft_f64_multiply(left_low, left_high, k_runtime_math_functions_data_185,
                                  k_runtime_math_functions_data_186);
    right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             k_runtime_math_functions_data_187, k_runtime_math_functions_data_188);
    right_low =
        soft_f64_multiply(left_low, left_high, (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
    right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             k_runtime_math_functions_data_189, k_runtime_math_functions_data_190);
    right_low =
        soft_f64_multiply(left_low, left_high, (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
    right_low = soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                             k_runtime_math_functions_data_191, k_runtime_math_functions_data_192);
    right_low = soft_f64_multiply(left_low_next, right_high_candidate, (uint32_t)right_low,
                                  (uint32_t)(right_low >> 0x20));
    left_high_next = (uint32_t)(right_low >> 0x20);
    left_low = ((int)(value_high & 0x7fe00000) >> 1) + 0x20000000;
    left_low_previous =
        soft_f64_multiply((uint32_t)right_low, left_high_next, value_low, right_high_previous);
    right_high_candidate = k_runtime_math_functions_data_194;
    left_low_next = k_runtime_math_functions_data_193;
    left_high_previous = (uint32_t)(left_low_previous >> 0x20);
    left_high = (uint32_t)left_low_previous;
    left_low_previous =
        soft_f64_add(left_high, left_high_previous, k_runtime_math_functions_data_193,
                     k_runtime_math_functions_data_194);
    left_low_previous =
        soft_f64_subtract((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                          left_low_next, right_high_candidate);
    right_low = soft_f64_multiply((uint32_t)right_low, left_high_next, k_world_player_target_data,
                                  k_world_player_target_data_next);
    locals.right_low = (uint32_t)left_low_previous;
    locals.right_high = (uint32_t)(left_low_previous >> 0x20);
    left_low_previous =
        soft_f64_multiply(locals.right_low, locals.right_high, locals.right_low, locals.right_high);
    left_low_previous =
        soft_f64_subtract(value_low, right_high_previous, (uint32_t)left_low_previous,
                          (uint32_t)(left_low_previous >> 0x20));
    right_low_next =
        soft_f64_subtract(left_high, left_high_previous, locals.right_low, locals.right_high);
    right_low_previous =
        soft_f64_add(left_high, left_high_previous, locals.right_low, locals.right_high);
    right_low_next =
        soft_f64_multiply((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                          (uint32_t)right_low_previous, (uint32_t)(right_low_previous >> 0x20));
    left_low_previous =
        soft_f64_subtract((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                          (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
    right_low =
        soft_f64_multiply((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                          (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20));
    right_high_candidate = (uint32_t)(right_low >> 0x20);
    left_low_previous =
        soft_f64_add(left_high, left_high_previous, (uint32_t)right_low, right_high_candidate);
    left_high_next = (uint32_t)(left_low_previous >> 0x20);
    left_low_next = (uint32_t)left_low_previous;
    right_low_next =
        soft_f64_subtract(left_high, left_high_previous, left_low_next, left_high_next);
    right_low = soft_f64_add((uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20),
                             (uint32_t)right_low, right_high_candidate);
    left_high = (uint32_t)(right_low >> 0x20);
    right_low_next =
        soft_f64_multiply((uint32_t)right_low, left_high, k_runtime_math_functions_data_195,
                          k_runtime_math_functions_data_196);
    right_low_next = soft_f64_add(left_low_next, left_high_next, (uint32_t)right_low_next,
                                  (uint32_t)(right_low_next >> 0x20));
    right_high_candidate =
        soft_f64_compare_equal(left_low_next, left_high_next, (uint32_t)right_low_next,
                               (uint32_t)(right_low_next >> 0x20));
    if (right_high_candidate == 0) {
        right_low = (uint64_t)left_low << 0x20;
    } else {
        right_low =
            soft_f64_multiply((uint32_t)right_low, left_high, k_runtime_math_functions_data_197,
                              k_runtime_math_functions_data_198);
        right_low_next = soft_f64_add(left_low_next, left_high_next, (uint32_t)right_low,
                                      (uint32_t)(right_low >> 0x20));
        left_high = k_runtime_math_functions_data_184;
        right_high_candidate = k_runtime_math_functions_data_183;
        right_low =
            soft_f64_multiply(left_low_next, left_high_next, k_runtime_math_functions_data_183,
                              k_runtime_math_functions_data_184);
        left_high_previous = (uint32_t)(right_low >> 0x20);
        right_low_previous = soft_f64_subtract(left_low_next, left_high_next, (uint32_t)right_low,
                                               left_high_previous);
        right_low =
            soft_f64_add((uint32_t)right_low_previous, (uint32_t)(right_low_previous >> 0x20),
                         (uint32_t)right_low, left_high_previous);
        left_high_candidate = (uint32_t)(right_low >> 0x20);
        left_high_previous = (uint32_t)right_low;
        right_low = soft_f64_subtract(left_low_next, left_high_next, left_high_previous,
                                      left_high_candidate);
        locals.left_low = (uint32_t)right_low_next;
        locals.left_high = (uint32_t)(right_low_next >> 0x20);
        right_low_previous =
            soft_f64_multiply(locals.left_low, locals.left_high, right_high_candidate, left_high);
        right_high_candidate = (uint32_t)(right_low_previous >> 0x20);
        left_low_candidate = soft_f64_subtract(locals.left_low, locals.left_high,
                                               (uint32_t)right_low_previous, right_high_candidate);
        right_low_previous =
            soft_f64_add((uint32_t)left_low_candidate, (uint32_t)(left_low_candidate >> 0x20),
                         (uint32_t)right_low_previous, right_high_candidate);
        left_high = (uint32_t)(right_low_previous >> 0x20);
        right_high_candidate = (uint32_t)right_low_previous;
        right_low_previous =
            soft_f64_subtract(locals.left_low, locals.left_high, right_high_candidate, left_high);
        right_high = (uint32_t)(right_low_previous >> 0x20);
        left_low_candidate =
            soft_f64_multiply(left_low_next, left_high_next, locals.left_low, locals.left_high);
        right_high_next = (uint32_t)(left_low_candidate >> 0x20);
        left_low_limit = soft_f64_multiply(left_high_previous, left_high_candidate,
                                           right_high_candidate, left_high);
        left_low_limit =
            soft_f64_subtract((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                              (uint32_t)left_low_candidate, right_high_next);
        right_low_candidate = soft_f64_multiply(left_high_previous, left_high_candidate,
                                                (uint32_t)right_low_previous, right_high);
        left_low_limit =
            soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                         (uint32_t)right_low_candidate, (uint32_t)(right_low_candidate >> 0x20));
        locals.left_low_next = (uint32_t)right_low;
        locals.left_high_next = (uint32_t)(right_low >> 0x20);
        right_low = soft_f64_multiply(locals.left_low_next, locals.left_high_next,
                                      right_high_candidate, left_high);
        right_low = soft_f64_add((uint32_t)left_low_limit, (uint32_t)(left_low_limit >> 0x20),
                                 (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
        right_low_previous = soft_f64_multiply(locals.left_low_next, locals.left_high_next,
                                               (uint32_t)right_low_previous, right_high);
        right_low =
            soft_f64_add((uint32_t)right_low, (uint32_t)(right_low >> 0x20),
                         (uint32_t)right_low_previous, (uint32_t)(right_low_previous >> 0x20));
        right_low_previous = soft_f64_subtract((uint32_t)left_low_candidate, right_high_next,
                                               value_low, right_high_previous);
        right_low =
            soft_f64_add((uint32_t)right_low_previous, (uint32_t)(right_low_previous >> 0x20),
                         (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
        right_high_previous =
            soft_f64_compare_less((uint32_t)right_low, (uint32_t)(right_low >> 0x20), 0, 0);
        right_low = (uint64_t)left_low << 0x20;
        if ((int)right_high_previous < 0) {
            right_high_previous = soft_f64_compare_greater(locals.left_low, locals.left_high,
                                                           left_low_next, left_high_next);
            if ((int)right_high_previous < 1)
                goto continue_math_functions;
        } else {
            right_high_previous = soft_f64_compare_less(locals.left_low, locals.left_high,
                                                        left_low_next, left_high_next);
            if (-1 < (int)right_high_previous)
                goto continue_math_functions;
        }
        left_low_previous = right_low_next;
    }
continue_math_functions:
    right_low =
        soft_f64_multiply((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                          (uint32_t)right_low, (uint32_t)(right_low >> 0x20));
    return right_low;
}

/**
 * 根据指数屏蔽小数位，返回按原规则取整的双精度值。
 */
static uint64_t math_round_to_integer_word_pair(uint32_t value_low, uint32_t value_high)
{
    int math_function_value;
    uint32_t left_low;
    uint32_t left_low_next;
    uint32_t left_high;
    uint64_t left_low_previous;

    left_low_next = (int)value_high >> 0x14 & 0x7ff;
    left_low = left_low_next - 0x3ff;
    math_function_value = (int)value_high >> 0x1f;
    if ((int)left_low < 0x14) {
        if ((int)left_low < 0) {
            if ((value_high & 0x7fffffff) == 0 && value_low == 0) {
                return CONCAT44(value_high, value_low);
            }
            left_low_next = value_low | value_high & 0xfffff;
            left_low = *(uint32_t *)(&k_runtime_math_functions_data_171 + math_function_value * -8);
            left_high =
                *(uint32_t *)(&k_runtime_math_functions_data_172 + math_function_value * -8);
            left_low_previous = soft_f64_add(left_low, left_high, value_low,
                                             value_high & 0xfffe0000 |
                                                 (left_low_next | -left_low_next) >> 0xc & 0x80000);
            left_low_previous =
                soft_f64_subtract((uint32_t)left_low_previous,
                                  (uint32_t)(left_low_previous >> 0x20), left_low, left_high);
            return CONCAT44((uint32_t)(left_low_previous >> 0x20) & 0x7fffffff |
                                math_function_value * -0x80000000,
                            (int)left_low_previous);
        }
        left_low_next = 0xfffff >> (left_low & 0x1f);
        if ((value_high & left_low_next) == 0 && value_low == 0) {
            return CONCAT44(value_high, value_low);
        }
        left_low_next = left_low_next >> 1;
        if ((value_high & left_low_next) != 0 || value_low != 0) {
            if (left_low == 0x13) {
                value_low = 0x40000000;
            } else {
                value_high = value_high & ~left_low_next | 0x20000 >> (left_low & 0x1f);
            }
        }
    } else {
        left_low_next = left_low_next - 0x413;
        if (0x33 < (int)left_low) {
            if (left_low != 0x400) {
                return CONCAT44(value_high, value_low);
            }
            left_low_previous = soft_f64_add(value_low, value_high, value_low, value_high);
            return left_low_previous;
        }
        left_low = 0xffffffff >> (left_low_next & 0x1f);
        if ((value_low & left_low) == 0) {
            return CONCAT44(value_high, value_low);
        }
        left_low = left_low >> 1;
        if ((value_low & left_low) != 0) {
            value_low = value_low & ~left_low | 0x40000000 >> (left_low_next & 0x1f);
        }
    }
    left_low_next = *(uint32_t *)(&k_runtime_math_functions_data_171 + math_function_value * -8);
    left_low = *(uint32_t *)(&k_runtime_math_functions_data_172 + math_function_value * -8);
    left_low_previous = soft_f64_add(left_low_next, left_low, value_low, value_high);
    left_low_previous =
        soft_f64_subtract((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                          left_low_next, left_low);
    return left_low_previous;
}

/**
 * 复制第二个双精度参数的符号位到第一个参数。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
static uint64_t math_copy_sign_words(uint32_t value_low, uint32_t value_high, uint32_t reserved,
                                     uint32_t sign_high)
{
    return CONCAT44(value_high & 0x7fffffff | sign_high & 0x80000000, value_low);
}

/**
 * 计算高精度幂辅助流程使用的对数近似项。
 */
uint32_t math_log_polynomial(uint32_t value_low, uint32_t value_high)
{
    uint32_t left_low;
    uint32_t right_low;
    uint32_t left_high;
    uint32_t left_high_next;
    uint32_t left_high_previous;
    uint32_t right_high;
    uint64_t left_low_next;
    uint64_t left_low_previous;

    left_high_previous = value_high & 0x3fffffff | 0x3fe00000;
    left_low_next =
        soft_f64_subtract(value_low, left_high_previous, k_runtime_math_functions_data_181,
                          k_runtime_math_functions_data_182);
    left_high = (uint32_t)(left_low_next >> 0x20);
    left_low = (uint32_t)left_low_next;
    left_low_next = soft_f64_multiply(left_low, left_high, k_runtime_math_functions_data_201,
                                      k_runtime_math_functions_data_202);
    left_low_next =
        soft_f64_add((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                     k_runtime_math_functions_data_203, k_runtime_math_functions_data_204);
    left_low_next = soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                      left_low, left_high);
    left_low_next =
        soft_f64_add((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                     k_runtime_math_functions_data_205, k_runtime_math_functions_data_206);
    left_low_next = soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                      left_low, left_high);
    left_low_next =
        soft_f64_add((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                     k_runtime_math_functions_data_207, k_runtime_math_functions_data_208);
    right_high = (uint32_t)(left_low_next >> 0x20);
    right_low = (uint32_t)left_low_next;
    left_low_next = soft_f64_multiply(value_low, left_high_previous, k_world_player_target_data,
                                      k_world_player_target_data_next);
    left_high_next = (uint32_t)(left_low_next >> 0x20);
    left_low_previous =
        soft_f64_multiply((uint32_t)left_low_next, left_high_next, right_low, right_high);
    left_low_previous = soft_f64_multiply(
        (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20), right_low, right_high);
    left_high = k_runtime_math_functions_data_198;
    left_low = k_runtime_math_functions_data_197;
    left_low_previous =
        soft_f64_subtract(k_runtime_math_functions_data_197, k_runtime_math_functions_data_198,
                          (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20));
    left_low_previous = soft_f64_multiply(right_low, right_high, (uint32_t)left_low_previous,
                                          (uint32_t)(left_low_previous >> 0x20));
    right_high = (uint32_t)(left_low_previous >> 0x20);
    right_low = (uint32_t)left_low_previous;
    left_low_next =
        soft_f64_multiply((uint32_t)left_low_next, left_high_next, right_low, right_high);
    left_low_next = soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                      right_low, right_high);
    left_low_next = soft_f64_subtract(left_low, left_high, (uint32_t)left_low_next,
                                      (uint32_t)(left_low_next >> 0x20));
    left_low_next = soft_f64_multiply(right_low, right_high, (uint32_t)left_low_next,
                                      (uint32_t)(left_low_next >> 0x20));
    right_low = (uint32_t)left_low_next;
    right_high = (int)(left_low_next >> 0x20) - ((int)(value_high - left_high_previous) >> 1);
    left_low_next = soft_f64_multiply(value_low, value_high, right_low, right_high);
    left_low_previous = soft_f64_multiply(k_world_player_target_data,
                                          k_world_player_target_data_next, right_low, right_high);
    left_low_next =
        soft_f64_multiply((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                          (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
    left_low_next = soft_f64_subtract(left_low, left_high, (uint32_t)left_low_next,
                                      (uint32_t)(left_low_next >> 0x20));
    left_low_next = soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                      right_low, right_high);
    return (uint32_t)left_low_next;
}
