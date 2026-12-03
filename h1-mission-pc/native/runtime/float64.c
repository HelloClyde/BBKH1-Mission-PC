/** @file float64.c
 * runtime/float64：按职责组织的原生 C 实现。
 */
#include "runtime/float64.h"
#include "compat/data_layout.h"
#include "runtime/float32.h"

static uint32_t *soft_f64_add_parts(uint32_t *left_parts, uint32_t *right_parts,
                                    uint32_t *result_parts);
static uint64_t soft_f64_pack(uint32_t *parts);
static uint32_t soft_f64_unpack(uint32_t *value_words, uint32_t *parts);
static int soft_f64_compare_parts(uint32_t *left_parts, uint32_t *right_parts);

/**
 * 对齐并相加已展开的双精度符号、指数和尾数。
 */
static uint32_t *soft_f64_add_parts(uint32_t *left_parts, uint32_t *right_parts,
                                    uint32_t *result_parts)
{
    bool condition_met;
    int exponent_value;
    uint32_t float64_term;
    uint32_t shifted_value;
    uint32_t mantissa_word;
    uint32_t mantissa_word_next;
    uint32_t *float64_term_next;
    uint32_t mantissa_word_previous;
    uint32_t mantissa_word_candidate;
    uint32_t float64_term_previous;
    uint32_t masked_value;

    shifted_value = *left_parts;
    float64_term_next = left_parts;
    if ((1 < shifted_value) &&
        (float64_term = *right_parts, float64_term_next = right_parts, 1 < float64_term)) {
        if (shifted_value == 4) {
            float64_term_next = left_parts;
            if (((float64_term ^ 4) == 0) &&
                (float64_term_next = (uint32_t *)&k_runtime_float64_data,
                 left_parts[1] == right_parts[1])) {
                float64_term_next = left_parts;
            }
        } else {
            float64_term_next = right_parts;
            if ((float64_term ^ 4) != 0) {
                if (float64_term == 2) {
                    float64_term_next = left_parts;
                    if ((shifted_value ^ 2) == 0) {
                        *result_parts = shifted_value;
                        result_parts[1] = left_parts[1];
                        result_parts[2] = left_parts[2];
                        result_parts[3] = left_parts[3];
                        result_parts[4] = left_parts[4];
                        result_parts[5] = left_parts[5];
                        result_parts[1] = left_parts[1] & right_parts[1];
                        float64_term_next = result_parts;
                    }
                } else {
                    float64_term_next = right_parts;
                    if ((shifted_value ^ 2) != 0) {
                        masked_value = left_parts[2];
                        shifted_value = right_parts[2];
                        float64_term_previous = left_parts[4];
                        float64_term = left_parts[5];
                        exponent_value = masked_value - shifted_value;
                        if (exponent_value < 0) {
                            exponent_value = -exponent_value;
                        }
                        mantissa_word_previous = right_parts[4];
                        mantissa_word_candidate = right_parts[5];
                        if (exponent_value < 0x40) {
                            condition_met = (int)masked_value < (int)shifted_value;
                            mantissa_word = shifted_value;
                            if ((int)masked_value > (int)shifted_value) {
                                exponent_value = masked_value - shifted_value;
                                do {
                                    shifted_value = mantissa_word_candidate << 0x1f;
                                    mantissa_word_candidate = mantissa_word_candidate >> 1;
                                    exponent_value = exponent_value + -1;
                                    mantissa_word_previous = mantissa_word_previous & 1 |
                                                             mantissa_word_previous >> 1 |
                                                             shifted_value;
                                } while (exponent_value != 0);
                                condition_met = false;
                                mantissa_word = masked_value;
                            }
                            shifted_value = masked_value;
                            if (condition_met) {
                                exponent_value = mantissa_word - masked_value;
                                do {
                                    shifted_value = float64_term << 0x1f;
                                    float64_term = float64_term >> 1;
                                    exponent_value = exponent_value + -1;
                                    float64_term_previous = float64_term_previous & 1 |
                                                            float64_term_previous >> 1 |
                                                            shifted_value;
                                    shifted_value = mantissa_word;
                                } while (exponent_value != 0);
                            }
                        } else if ((int)masked_value <= (int)shifted_value) {
                            float64_term_previous = 0;
                            float64_term = 0;
                        } else {
                            mantissa_word_previous = 0;
                            mantissa_word_candidate = 0;
                            shifted_value = masked_value;
                        }
                        masked_value = left_parts[1];
                        if (masked_value == right_parts[1]) {
                            result_parts[1] = masked_value;
                            result_parts[2] = shifted_value;
                            result_parts[4] = float64_term_previous + mantissa_word_previous;
                            result_parts[5] =
                                float64_term + mantissa_word_candidate +
                                (uint32_t)(float64_term_previous + mantissa_word_previous <
                                           mantissa_word_previous);
                        } else {
                            mantissa_word = mantissa_word_previous - float64_term_previous;
                            mantissa_word_next =
                                (mantissa_word_candidate - float64_term) -
                                (uint32_t)(mantissa_word_previous < float64_term_previous);
                            if (masked_value == 0) {
                                mantissa_word = float64_term_previous - mantissa_word_previous;
                                mantissa_word_next =
                                    (float64_term - mantissa_word_candidate) -
                                    (uint32_t)(float64_term_previous < mantissa_word_previous);
                            }
                            if ((int)mantissa_word_next < 0) {
                                result_parts[1] = 1;
                                result_parts[2] = shifted_value;
                                result_parts[4] = -mantissa_word;
                                result_parts[5] =
                                    -(uint32_t)(-mantissa_word != 0) - mantissa_word_next;
                            } else {
                                result_parts[2] = shifted_value;
                                result_parts[4] = mantissa_word;
                                result_parts[5] = mantissa_word_next;
                                result_parts[1] = 0;
                            }
                            float64_term_previous = result_parts[4];
                            shifted_value = result_parts[5];
                            float64_term =
                                (shifted_value - 1) + (uint32_t)(float64_term_previous != 0);
                            if (float64_term < 0x10000000) {
                                if (float64_term != 0xfffffff)
                                    goto continue_float64;
                                masked_value = float64_term_previous >> 0x1f;
                                float64_term = float64_term_previous;
                                while (float64_term != 0) {
                                    while (true) {
                                        shifted_value = shifted_value << 1 | masked_value;
                                        float64_term_previous = float64_term * 2;
                                        masked_value = (shifted_value - 1) +
                                                       (uint32_t)(float64_term_previous != 0);
                                        result_parts[2] = result_parts[2] - 1;
                                        result_parts[4] = float64_term_previous;
                                        result_parts[5] = shifted_value;
                                        if (0xfffffff < masked_value)
                                            goto continue_float64_next;
                                        if (masked_value == 0xfffffff)
                                            break;
                                    continue_float64:
                                        masked_value = float64_term_previous >> 0x1f;
                                        float64_term = float64_term_previous;
                                    }
                                    masked_value = (float64_term & 0x7fffffff) >> 0x1e;
                                    float64_term = float64_term_previous;
                                }
                            }
                        }
                    continue_float64_next:
                        *result_parts = 3;
                        float64_term_next = result_parts;
                        if (0x1fffffff < result_parts[5]) {
                            result_parts[4] = result_parts[4] & 1 | result_parts[4] >> 1 |
                                              result_parts[5] << 0x1f;
                            result_parts[5] = result_parts[5] >> 1;
                            result_parts[2] = result_parts[2] + 1;
                        }
                    }
                }
            }
        }
    }
    return float64_term_next;
}

/**
 * 计算两个双精度字对的和，返回完整 64 位结果。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint64_t soft_f64_add(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                      uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[112];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[72];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[76];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[80];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[84];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_parts[48];
            uint32_t result_parts[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 76, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_parts) == 48, "local record offset");
    uint32_t *float64_term;
    uint64_t float64_result;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = soft_f64_add_parts(locals.parts, locals.parts_next, locals.result_parts);
    float64_result = soft_f64_pack(float64_term);
    return float64_result;
}

/**
 * 计算两个双精度字对的差。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint64_t soft_f64_subtract(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                           uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[112];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[72];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[76];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[80];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[84];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[28];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_parts[48];
            uint32_t result_parts[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 76, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_parts) == 48, "local record offset");
    uint32_t *float64_term;
    uint64_t float64_result;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, &locals.parts_next);
    locals.saved_value_previous = locals.saved_value_previous ^ 1;
    float64_term = soft_f64_add_parts(locals.parts, &locals.parts_next, locals.result_parts);
    float64_result = soft_f64_pack(float64_term);
    return float64_result;
}

/**
 * 计算两个双精度字对的乘积。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint64_t soft_f64_multiply(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                           uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[128];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[72];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[76];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[80];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[84];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[48];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[4];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[28];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[44];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[16];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[40];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[20];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[64];
            uint64_t saved_value_remaining;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_2[52];
            uint32_t saved_value_2;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_3[56];
            int saved_value_3;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_4[8];
            int saved_value_4;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_5[32];
            int saved_value_5;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 76, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 80, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 84, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 20,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 64,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_2) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_3) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_4) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_5) == 32, "local record offset");
    uint32_t high_word;
    int64_t float64_term;
    int64_t float64_term_next;
    uint64_t float64_term_previous;
    uint32_t *float64_term_candidate;
    uint32_t shifted_value;
    uint32_t high_word_next;
    uint32_t shifted_value_next;
    uint32_t high_word_previous;
    uint32_t exponent_value;
    uint64_t shifted_value_previous;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, &locals.parts);
    soft_f64_unpack(&locals.value_words_next, &locals.parts_next);
    float64_term_candidate = &locals.saved_value_previous;
    if (locals.parts < 2) {
    continue_float64:
        locals.saved_value_candidate =
            (uint32_t)(locals.saved_value_candidate != locals.saved_value_limit);
        float64_term_candidate = &locals.parts;
    } else {
        if (1 < locals.parts_next) {
            if (locals.parts == 4) {
                float64_term_candidate = (uint32_t *)&k_runtime_float64_data;
                if (locals.parts_next == 2)
                    goto continue_float64_next;
                goto continue_float64;
            }
            if (locals.parts_next == 4) {
                float64_term_candidate = (uint32_t *)&k_runtime_float64_data;
                if ((locals.parts ^ 2) == 0)
                    goto continue_float64_next;
            } else {
                if ((locals.parts ^ 2) == 0)
                    goto continue_float64;
                if (locals.parts_next != 2) {
                    exponent_value = 0;
                    float64_term =
                        (uint64_t)locals.saved_value_part * (uint64_t)locals.saved_value_saved;
                    high_word_next = (uint32_t)((uint64_t)float64_term >> 0x20);
                    float64_term_next = (uint64_t)locals.saved_value_scaled *
                                            (uint64_t)locals.saved_value_converted +
                                        float64_term;
                    shifted_value_next = (uint32_t)float64_term_next;
                    high_word_previous = (uint32_t)((uint64_t)float64_term_next >> 0x20);
                    shifted_value = (uint32_t)((uint64_t)locals.saved_value_scaled *
                                               (uint64_t)locals.saved_value_saved);
                    high_word = (uint32_t)((uint64_t)locals.saved_value_scaled *
                                               (uint64_t)locals.saved_value_saved >>
                                           0x20);
                    if ((high_word_previous < high_word_next) ||
                        ((high_word_next == high_word_previous &&
                          (shifted_value_next < (uint32_t)float64_term)))) {
                        exponent_value = 1;
                    }
                    shifted_value_next = high_word + shifted_value_next;
                    locals.saved_value_remaining =
                        (uint64_t)locals.saved_value_part * (uint64_t)locals.saved_value_converted +
                        CONCAT44(exponent_value, high_word_previous) +
                        (uint64_t)(shifted_value_next < high_word);
                    locals.saved_value_2 =
                        (uint32_t)(locals.saved_value_candidate != locals.saved_value_limit);
                    locals.saved_value_3 = locals.saved_value_4 + locals.saved_value_5 + 4;
                    shifted_value_previous = locals.saved_value_remaining;
                    if (0x1fffffffffffffff < locals.saved_value_remaining) {
                        do {
                            shifted_value_previous = locals.saved_value_remaining & 1;
                            float64_term_previous = locals.saved_value_remaining >> 0x21;
                            locals.saved_value_3 = locals.saved_value_3 + 1;
                            locals.saved_value_remaining = locals.saved_value_remaining >> 1;
                            if (shifted_value_previous != 0) {
                                shifted_value = shifted_value >> 1 | shifted_value_next << 0x1f;
                                shifted_value_next = shifted_value_next >> 1 | 0x80000000;
                            }
                            shifted_value_previous = locals.saved_value_remaining;
                        } while (0x1fffffff < (uint32_t)float64_term_previous);
                    }
                    while (shifted_value_previous < 0x1000000000000000) {
                        locals.saved_value_3 = locals.saved_value_3 + -1;
                        shifted_value_previous = locals.saved_value_remaining << 1;
                        high_word_next = (uint32_t)shifted_value_previous;
                        if ((int)shifted_value_next < 0) {
                            high_word_next = high_word_next | 1;
                        }
                        locals.saved_value_remaining =
                            CONCAT44((int)(shifted_value_previous >> 0x20), high_word_next);
                        shifted_value_next = shifted_value_next << 1 | shifted_value >> 0x1f;
                        shifted_value = shifted_value << 1;
                    }
                    if ((((uint32_t)locals.saved_value_remaining & 0xff) == 0x80) &&
                        (((locals.saved_value_remaining & 0x100) != 0 ||
                          (shifted_value != 0 || shifted_value_next != 0)))) {
                        locals.saved_value_remaining = locals.saved_value_remaining + 0x80;
                    }
                    locals.saved_value_previous = 3;
                    goto continue_float64_next;
                }
            }
        }
        locals.saved_value_limit =
            (uint32_t)(locals.saved_value_candidate != locals.saved_value_limit);
        float64_term_candidate = &locals.parts_next;
    }
continue_float64_next:
    shifted_value_previous = soft_f64_pack(float64_term_candidate);
    return shifted_value_previous;
}

/**
 * 计算两个双精度字对的商。
 */
uint64_t soft_f64_divide(uint32_t numerator_low, uint32_t numerator_high, uint32_t denominator_low,
                         uint32_t denominator_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[16];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[20];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[4];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[28];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[8];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[32];
            int saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[44];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[40];
            uint32_t saved_value_remaining;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 20,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 44,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 40,
                   "local record offset");
    bool float64_term;
    uint32_t *float64_term_next;
    uint32_t shifted_value;
    uint32_t mantissa_word;
    uint32_t mantissa_word_next;
    uint32_t float64_term_previous;
    uint64_t float64_result;

    locals.value_words = numerator_low;
    locals.saved_value = numerator_high;
    locals.value_words_next = denominator_low;
    locals.saved_value_next = denominator_high;
    soft_f64_unpack(&locals.value_words, &locals.parts);
    soft_f64_unpack(&locals.value_words_next, &locals.parts_next);
    float64_term_next = &locals.parts;
    shifted_value = locals.saved_value_previous;
    float64_term_previous = locals.saved_value_candidate;
    if ((locals.parts < 2) || (float64_term_next = &locals.parts_next, locals.parts_next < 2))
        goto continue_float64_next;
    locals.saved_value_limit = locals.saved_value_limit ^ locals.saved_value_part;
    if ((locals.parts == 4) || (locals.parts == 2)) {
        float64_term_next = (uint32_t *)&k_runtime_float64_data;
        if (locals.parts != locals.parts_next) {
            float64_term_next = &locals.parts;
        }
        goto continue_float64_next;
    }
    if (locals.parts_next == 4) {
        locals.saved_value_previous = 0;
        locals.saved_value_candidate = 0;
        locals.saved_value_saved = 0;
        float64_term_next = &locals.parts;
        shifted_value = locals.saved_value_previous;
        float64_term_previous = locals.saved_value_candidate;
        goto continue_float64_next;
    }
    if (locals.parts_next == 2) {
        locals.parts = 4;
        float64_term_next = &locals.parts;
        goto continue_float64_next;
    }
    locals.saved_value_saved = locals.saved_value_saved - locals.saved_value_scaled;
    if (locals.saved_value_candidate < locals.saved_value_converted) {
    continue_float64:
        locals.saved_value_saved = locals.saved_value_saved + -1;
        locals.saved_value_candidate =
            locals.saved_value_candidate << 1 | locals.saved_value_previous >> 0x1f;
        locals.saved_value_previous = locals.saved_value_previous << 1;
        float64_term = locals.saved_value_candidate < locals.saved_value_converted;
    } else {
        float64_term = false;
        if ((locals.saved_value_converted == locals.saved_value_candidate) &&
            (locals.saved_value_previous < locals.saved_value_remaining))
            goto continue_float64;
    }
    mantissa_word = 0x10000000;
    shifted_value = 0;
    mantissa_word_next = 0;
    float64_term_previous = 0;
    do {
        if ((!float64_term) && ((locals.saved_value_converted != locals.saved_value_candidate ||
                                 (locals.saved_value_remaining <= locals.saved_value_previous)))) {
            float64_term = locals.saved_value_previous < locals.saved_value_remaining;
            locals.saved_value_previous =
                locals.saved_value_previous - locals.saved_value_remaining;
            locals.saved_value_candidate =
                (locals.saved_value_candidate - locals.saved_value_converted) -
                (uint32_t)float64_term;
            mantissa_word_next = mantissa_word_next | shifted_value;
            float64_term_previous = float64_term_previous | mantissa_word;
        }
        shifted_value = shifted_value >> 1 | mantissa_word << 0x1f;
        mantissa_word = mantissa_word >> 1;
        locals.saved_value_candidate =
            locals.saved_value_candidate << 1 | locals.saved_value_previous >> 0x1f;
        locals.saved_value_previous = locals.saved_value_previous << 1;
        float64_term = locals.saved_value_candidate < locals.saved_value_converted;
    } while (shifted_value != 0 || mantissa_word != 0);
    float64_term_next = &locals.parts;
    shifted_value = mantissa_word_next;
    if (((mantissa_word_next & 0xff) == 0x80) &&
        (((mantissa_word_next & 0x100) != 0 ||
          (locals.saved_value_previous != 0 || locals.saved_value_candidate != 0)))) {
        shifted_value = mantissa_word_next + 0x80;
        float64_term_previous = float64_term_previous + (mantissa_word_next + 0x80 < 0x80);
    }
continue_float64_next:
    locals.saved_value_candidate = float64_term_previous;
    locals.saved_value_previous = shifted_value;
    float64_result = soft_f64_pack(float64_term_next);
    return float64_result;
}

/**
 * 比较双精度字对，保持原相等判定入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    uint32_t float64_term;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = 1;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float64_term = soft_f64_compare_parts(locals.parts, locals.parts_next);
    }
    return float64_term;
}

/**
 * 比较双精度字对，保持原不等判定入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_not_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                    uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    uint32_t float64_term;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = 1;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float64_term = soft_f64_compare_parts(locals.parts, locals.parts_next);
    }
    return float64_term;
}

/**
 * 比较双精度字对，无序时返回负值。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_greater(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                  uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    uint32_t float64_term;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = 0xffffffff;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float64_term = soft_f64_compare_parts(locals.parts, locals.parts_next);
    }
    return float64_term;
}

/**
 * 比较双精度字对，保持原大于等于入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_greater_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                        uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    uint32_t float64_term;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = 0xffffffff;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float64_term = soft_f64_compare_parts(locals.parts, locals.parts_next);
    }
    return float64_term;
}

/**
 * 比较双精度字对，无序时返回正值。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_less(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                               uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    uint32_t float64_term;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = 1;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float64_term = soft_f64_compare_parts(locals.parts, locals.parts_next);
    }
    return float64_term;
}

/**
 * 比较双精度字对，保持原小于等于入口的无序约定。
 * @param left_low 左操作数位模式的低 32 位。
 * @param left_high 左操作数位模式的高 32 位。
 * @param right_low 右操作数位模式的低 32 位。
 * @param right_high 右操作数位模式的高 32 位。
 */
uint32_t soft_f64_compare_less_equal(uint32_t left_low, uint32_t left_high, uint32_t right_low,
                                     uint32_t right_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[48];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[52];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words_next[56];
            uint32_t value_words_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[60];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[6];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[24];
            uint32_t parts_next[6];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_words_next) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 24, "local record offset");
    uint32_t float64_term;

    locals.value_words = left_low;
    locals.saved_value = left_high;
    locals.value_words_next = right_low;
    locals.saved_value_next = right_high;
    soft_f64_unpack(&locals.value_words, locals.parts);
    soft_f64_unpack(&locals.value_words_next, locals.parts_next);
    float64_term = 1;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float64_term = soft_f64_compare_parts(locals.parts, locals.parts_next);
    }
    return float64_term;
}

/**
 * 将有符号整数转换为双精度字对。
 */
uint64_t soft_i32_to_f64(uint32_t value)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[20];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[16];
            uint32_t saved_value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 16,
                   "local record offset");
    uint64_t float64_term;

    locals.saved_value = -((int)value >> 0x1f);
    locals.parts = 3;
    if (value == 0) {
        locals.parts = 2;
        locals.saved_value_next = 0;
        locals.saved_value_candidate = 0;
        locals.saved_value_previous = 0;
    } else {
        locals.saved_value_next = 0x3c;
        if (locals.saved_value != 0) {
            if (value == 0x80000000) {
                return CONCAT44(k_runtime_float64_data_previous, k_runtime_float64_data_next);
            }
            value = -value;
        }
        locals.saved_value_previous = (int)value >> 0x1f;
        locals.saved_value_candidate = value;
        if (locals.saved_value_previous < 0x10000000) {
            locals.saved_value_next = 0x3c;
            do {
                locals.saved_value_previous =
                    locals.saved_value_previous << 1 | locals.saved_value_candidate >> 0x1f;
                locals.saved_value_candidate = locals.saved_value_candidate << 1;
                locals.saved_value_next = locals.saved_value_next + -1;
            } while (locals.saved_value_previous < 0x10000000);
        }
    }
    float64_term = soft_f64_pack(&locals.parts);
    return float64_term;
}

/**
 * 将双精度字对转换为有符号整数。
 */
uint32_t soft_f64_to_i32(uint32_t value_low, uint32_t value_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[24];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[28];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[16];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[20];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[4];
            int saved_value_limit;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 20,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 4, "local record offset");
    uint32_t float64_term;

    locals.value_words = value_low;
    locals.saved_value = value_high;
    soft_f64_unpack(&locals.value_words, &locals.parts);
    if (locals.parts == 2) {
        return 0;
    }
    if (locals.parts < 2) {
        return 0;
    }
    if (locals.parts != 4) {
        if (locals.saved_value_next < 0) {
            return 0;
        }
        if (locals.saved_value_next < 0x1f) {
            float64_term = 0x3c - locals.saved_value_next;
            if ((int)(float64_term * 0x4000000) < 0) {
                locals.saved_value_previous = locals.saved_value_candidate >> (float64_term & 0x1f);
            } else {
                locals.saved_value_previous = locals.saved_value_previous >> (float64_term & 0x1f);
                if (float64_term * 0x4000000 != 0) {
                    locals.saved_value_previous =
                        locals.saved_value_previous | locals.saved_value_candidate
                                                          << (-float64_term & 0x1f);
                }
            }
            if (locals.saved_value_limit == 0) {
                return locals.saved_value_previous;
            }
            return -locals.saved_value_previous;
        }
    }
    return 0x80000000 - (locals.saved_value_limit == 0);
}

/**
 * 反转双精度数的符号，保留特殊值约定。
 */
uint64_t soft_f64_negate(uint32_t value_low, uint32_t value_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[24];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[28];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[4];
            uint32_t saved_value_next;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 4, "local record offset");
    uint64_t float64_term;

    locals.value_words = value_low;
    locals.saved_value = value_high;
    soft_f64_unpack(&locals.value_words, &locals.parts);
    locals.saved_value_next = (uint32_t)(locals.saved_value_next == 0);
    float64_term = soft_f64_pack(&locals.parts);
    return float64_term;
}

/**
 * 按独立字段构造展开格式，再打包成双精度字对。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint64_t soft_f64_pack_components(uint32_t classification, uint32_t sign, uint32_t exponent,
                                  uint32_t reserved, uint32_t mantissa_high, uint32_t guard_bits)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[16];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[20];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[4];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[8];
            uint32_t saved_value_candidate;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 8, "local record offset");
    uint64_t float64_term;

    locals.saved_value = mantissa_high;
    locals.saved_value_next = guard_bits;
    locals.parts = classification;
    locals.saved_value_previous = sign;
    locals.saved_value_candidate = exponent;
    float64_term = soft_f64_pack(&locals.parts);
    return float64_term;
}

/**
 * 将双精度字对舍入为单精度位模式。
 */
uint32_t soft_f64_to_f32(uint32_t value_low, uint32_t value_high)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_words[24];
            uint32_t value_words;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[28];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[16];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[20];
            int saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sign[4];
            uint32_t sign;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_exponent[8];
            uint32_t exponent;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_words) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sign) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), exponent) == 8, "local record offset");
    uint32_t mantissa;

    locals.value_words = value_low;
    locals.saved_value = value_high;
    soft_f64_unpack(&locals.value_words, &locals.parts);
    mantissa = locals.saved_value_next >> 0x1e | locals.saved_value_previous << 2;
    if ((locals.saved_value_next & 0x3fffffff) != 0) {
        mantissa = mantissa | 1;
    }
    mantissa = soft_f32_pack_components(locals.parts, locals.sign, locals.exponent, mantissa);
    return mantissa;
}

/**
 * 把展开的双精度数规范化、舍入并打包。
 */
static uint64_t soft_f64_pack(uint32_t *parts)
{
    bool condition_met;
    uint32_t masked_value;
    int masked_value_next;
    uint32_t float64_term;
    uint32_t masked_value_previous;
    uint32_t shifted_value;
    uint32_t masked_value_candidate;
    uint32_t mantissa_word;

    float64_term = *parts;
    shifted_value = parts[4];
    masked_value_candidate = parts[5];
    mantissa_word = 0;
    if (float64_term < 2) {
        masked_value_candidate = masked_value_candidate | 0x80000;
        mantissa_word = 0x7ff;
        goto continue_float64_limit;
    }
    if (float64_term == 4) {
    continue_float64:
        mantissa_word = 0x7ff;
    } else if (float64_term != 2) {
        if (shifted_value == 0 && masked_value_candidate == 0)
            goto continue_float64_limit;
        float64_term = parts[2];
        if ((int)float64_term < -0x3fe) {
            float64_term = -float64_term - 0x3fe;
            if ((int)float64_term < 0x39) {
                if ((int)(float64_term * 0x4000000) < 0) {
                    masked_value = 1 << (float64_term & 0x1f);
                    masked_value_next = 0;
                } else {
                    masked_value = 0 << (float64_term & 0x1f);
                    if (float64_term * 0x4000000 != 0) {
                        masked_value = masked_value | 1U >> (-float64_term & 0x1f);
                    }
                    masked_value_next = 1 << (float64_term & 0x1f);
                }
                masked_value =
                    masked_value_candidate &
                    (masked_value - 1) + (uint32_t)(masked_value_next - 1U != 0xffffffff);
                if ((int)(float64_term * 0x4000000) < 0) {
                    masked_value_previous = masked_value_candidate >> (float64_term & 0x1f);
                    masked_value_candidate = 0;
                } else {
                    masked_value_previous = shifted_value >> (float64_term & 0x1f);
                    if (float64_term * 0x4000000 != 0) {
                        masked_value_previous = masked_value_previous |
                                                masked_value_candidate << (-float64_term & 0x1f);
                    }
                    masked_value_candidate = masked_value_candidate >> (float64_term & 0x1f);
                }
                shifted_value =
                    masked_value_previous |
                    ((shifted_value & masked_value_next - 1U) != 0 || masked_value != 0);
            } else {
                shifted_value = 0;
                masked_value_candidate = 0;
            }
            if ((shifted_value & 0xff) == 0x80) {
                if ((shifted_value & 0x100) != 0) {
                    shifted_value = shifted_value + 0x80;
                    condition_met = shifted_value < 0x80;
                    goto continue_float64_next;
                }
            } else {
                shifted_value = shifted_value + 0x7f;
                condition_met = shifted_value < 0x7f;
            continue_float64_next:
                masked_value_candidate = masked_value_candidate + condition_met;
            }
            masked_value = masked_value_candidate << 0x18;
            if (0xfffffff < masked_value_candidate) {
                mantissa_word = 1;
            continue_float64_previous:
                masked_value = masked_value_candidate << 0x18;
            }
        } else {
            if (0x3ff < (int)float64_term)
                goto continue_float64;
            mantissa_word = float64_term + 0x3ff;
            if ((shifted_value & 0xff) == 0x80) {
                if ((shifted_value & 0x100) != 0) {
                    shifted_value = shifted_value + 0x80;
                    condition_met = shifted_value < 0x80;
                    goto continue_float64_candidate;
                }
            } else {
                shifted_value = shifted_value + 0x7f;
                condition_met = shifted_value < 0x7f;
            continue_float64_candidate:
                masked_value_candidate = masked_value_candidate + condition_met;
            }
            masked_value = masked_value_candidate << 0x18;
            if (0x1fffffff < masked_value_candidate) {
                shifted_value = shifted_value >> 1 | masked_value_candidate << 0x1f;
                masked_value_candidate = masked_value_candidate >> 1;
                mantissa_word = float64_term + 0x400;
                goto continue_float64_previous;
            }
        }
        shifted_value = shifted_value >> 8 | masked_value;
        masked_value_candidate = masked_value_candidate >> 8;
        goto continue_float64_limit;
    }
    shifted_value = 0;
    masked_value_candidate = 0;
continue_float64_limit:
    return CONCAT44(masked_value_candidate & 0xfffff | (mantissa_word & 0x7ff) << 0x14 |
                        parts[1] << 0x1f,
                    shifted_value);
}

/**
 * 把双精度字对拆解为分类、符号、指数和尾数。
 */
static uint32_t soft_f64_unpack(uint32_t *value_words, uint32_t *parts)
{
    uint32_t mantissa_word;
    uint32_t float64_result;
    uint32_t masked_value;
    uint32_t shifted_value;
    uint32_t masked_value_next;

    mantissa_word = value_words[1];
    masked_value = mantissa_word >> 0x14 & 0x7ff;
    shifted_value = *value_words;
    masked_value_next = mantissa_word & 0xfffff;
    parts[1] = mantissa_word >> 0x1f;
    /* Zero and infinity have no significand/exponent to unpack. Define those
     * fields too: callers read the whole record before packing it. Leaving them
     * indeterminate let Clang remove the zero branch and normalize zero forever. */
    parts[2] = 0;
    parts[4] = 0;
    parts[5] = 0;
    if (masked_value == 0) {
        if (shifted_value != 0 || masked_value_next != 0) {
            masked_value_next = masked_value_next << 8 | shifted_value >> 0x18;
            masked_value = 0xfffffc02;
            shifted_value = shifted_value << 8;
            parts[2] = 0xfffffc02;
            *parts = 3;
            if (masked_value_next < 0x10000000) {
                mantissa_word = 0xfffffc02;
                do {
                    masked_value_next = masked_value_next << 1 | shifted_value >> 0x1f;
                    masked_value = (uint32_t)(0xfffffff < masked_value_next);
                    shifted_value = shifted_value << 1;
                    mantissa_word = mantissa_word - 1;
                } while (masked_value == 0);
                parts[2] = mantissa_word;
            }
        continue_float64:
            parts[4] = shifted_value;
            parts[5] = masked_value_next;
            return masked_value;
        }
        float64_result = 2;
    } else if (masked_value == 0x7ff) {
        float64_result = 4;
        if (shifted_value != 0 || masked_value_next != 0) {
            masked_value = 1;
            if ((mantissa_word & 0x80000) == 0) {
                *parts = 0;
            } else {
                *parts = 1;
            }
            goto continue_float64;
        }
    } else {
        parts[4] = shifted_value << 8;
        parts[5] = masked_value_next << 8 | shifted_value >> 0x18 | 0x10000000;
        float64_result = 3;
        parts[2] = masked_value - 0x3ff;
    }
    *parts = float64_result;
    return float64_result;
}

/**
 * 比较两个已经展开的双精度数。
 */
static int soft_f64_compare_parts(uint32_t *left_parts, uint32_t *right_parts)
{
    int float64_result;
    uint32_t float64_term;
    uint32_t float64_term_next;
    uint32_t mantissa_word;

    float64_term = *left_parts;
    if (float64_term < 2) {
        return 1;
    }
    float64_term_next = *right_parts;
    if (float64_term_next < 2) {
        return 1;
    }
    if ((float64_term == 4) && (float64_term_next == 4)) {
        return right_parts[1] - left_parts[1];
    }
    if (float64_term == 4) {
    continue_float64:
        if (left_parts[1] != 0) {
            return -1;
        }
        return 1;
    }
    if (float64_term_next != 4) {
        if (float64_term != 2) {
            if (float64_term_next == 2)
                goto continue_float64;
            float64_term = left_parts[1];
            if (float64_term == right_parts[1]) {
                if ((int)left_parts[2] <= (int)right_parts[2]) {
                    if ((int)right_parts[2] <= (int)left_parts[2]) {
                        mantissa_word = left_parts[5];
                        float64_term_next = right_parts[5];
                        if ((float64_term_next < mantissa_word) ||
                            ((mantissa_word == float64_term_next &&
                              (right_parts[4] < left_parts[4]))))
                            goto continue_float64_next;
                        if (float64_term_next <= mantissa_word) {
                            if (float64_term_next != mantissa_word) {
                                return 0;
                            }
                            if (right_parts[4] <= left_parts[4]) {
                                return 0;
                            }
                        }
                    }
                    if (float64_term != 0) {
                        return 1;
                    }
                    return -1;
                }
            }
        continue_float64_next:
            if (float64_term != 0) {
                return -1;
            }
            return 1;
        }
        if (float64_term_next == 2) {
            return 0;
        }
    }
    float64_result = 1;
    if (right_parts[1] == 0) {
        float64_result = -1;
    }
    return float64_result;
}
