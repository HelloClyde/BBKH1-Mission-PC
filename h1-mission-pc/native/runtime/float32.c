/** @file float32.c
 * runtime/float32：按职责组织的原生 C 实现。
 */
#include "runtime/float32.h"
#include "compat/data_layout.h"
#include "runtime/float64.h"

static uint32_t *soft_f32_add_parts(uint32_t *left_parts, uint32_t *right_parts,
                                    uint32_t *result_parts);
static uint32_t soft_f32_compare_unordered_negative(uint32_t left_word, uint32_t right_word);
static uint32_t soft_f32_pack(uint32_t *parts);
static uint32_t soft_f32_unpack(uint32_t *value_word, uint32_t *parts);
static int soft_f32_compare_parts(uint32_t *left_parts, uint32_t *right_parts);

/**
 * 把单精度位模式转换为原约定的无符号整数。
 * @param value_word IEEE 754 单精度位模式。
 */
int soft_f32_to_u32(uint32_t value_word)
{
    uint32_t value_word_next;

    value_word_next = soft_f32_compare_unordered_negative(value_word, k_runtime_float32_data_next);
    if ((int)value_word_next < 0) {
        value_word_next = soft_f32_to_i32(value_word);
    } else {
        value_word_next = soft_f32_add(value_word, k_runtime_float32_data_previous);
        value_word_next = soft_f32_to_i32(value_word_next);
        value_word_next = value_word_next + 0x80000000;
    }
    return value_word_next;
}

/**
 * 对齐并相加已展开的单精度符号、指数和尾数。
 */
static uint32_t *soft_f32_add_parts(uint32_t *left_parts, uint32_t *right_parts,
                                    uint32_t *result_parts)
{
    bool condition_met;
    int exponent_value;
    uint32_t float32_term;
    uint32_t mantissa_word;
    uint32_t *float32_term_next;
    uint32_t float32_term_previous;
    uint32_t mantissa_word_next;
    uint32_t mantissa_word_previous;

    float32_term_previous = *left_parts;
    float32_term_next = left_parts;
    if ((1 < float32_term_previous) &&
        (float32_term = *right_parts, float32_term_next = right_parts, 1 < float32_term)) {
        if (float32_term_previous == 4) {
            float32_term_next = left_parts;
            if (((float32_term ^ 4) == 0) &&
                (float32_term_next = (uint32_t *)&k_runtime_float32_data,
                 left_parts[1] == right_parts[1])) {
                float32_term_next = left_parts;
            }
        } else {
            float32_term_next = right_parts;
            if ((float32_term ^ 4) != 0) {
                if (float32_term == 2) {
                    float32_term_next = left_parts;
                    if ((float32_term_previous ^ 2) == 0) {
                        *result_parts = float32_term_previous;
                        result_parts[1] = left_parts[1];
                        result_parts[2] = left_parts[2];
                        result_parts[3] = left_parts[3];
                        result_parts[1] = left_parts[1] & right_parts[1];
                        float32_term_next = result_parts;
                    }
                } else {
                    float32_term_next = right_parts;
                    if ((float32_term_previous ^ 2) != 0) {
                        mantissa_word_next = left_parts[2];
                        float32_term_previous = right_parts[2];
                        float32_term = left_parts[3];
                        exponent_value = mantissa_word_next - float32_term_previous;
                        if (exponent_value < 0) {
                            exponent_value = -exponent_value;
                        }
                        mantissa_word_previous = right_parts[3];
                        if (exponent_value < 0x20) {
                            condition_met = (int)mantissa_word_next < (int)float32_term_previous;
                            mantissa_word = float32_term_previous;
                            if ((int)mantissa_word_next > (int)float32_term_previous) {
                                exponent_value = mantissa_word_next - float32_term_previous;
                                do {
                                    exponent_value = exponent_value + -1;
                                    mantissa_word_previous =
                                        mantissa_word_previous & 1 | mantissa_word_previous >> 1;
                                } while (exponent_value != 0);
                                condition_met = false;
                                mantissa_word = mantissa_word_next;
                            }
                            float32_term_previous = mantissa_word_next;
                            if (condition_met) {
                                exponent_value = mantissa_word - mantissa_word_next;
                                do {
                                    exponent_value = exponent_value + -1;
                                    float32_term = float32_term & 1 | float32_term >> 1;
                                    float32_term_previous = mantissa_word;
                                } while (exponent_value != 0);
                            }
                        } else if ((int)mantissa_word_next <= (int)float32_term_previous) {
                            float32_term = 0;
                        } else {
                            mantissa_word_previous = 0;
                            float32_term_previous = mantissa_word_next;
                        }
                        mantissa_word_next = left_parts[1];
                        if (mantissa_word_next == right_parts[1]) {
                            float32_term = float32_term + mantissa_word_previous;
                            result_parts[1] = mantissa_word_next;
                            result_parts[2] = float32_term_previous;
                            result_parts[3] = float32_term;
                        } else {
                            mantissa_word = mantissa_word_previous - float32_term;
                            if (mantissa_word_next == 0) {
                                mantissa_word = float32_term - mantissa_word_previous;
                            }
                            if ((int)mantissa_word < 0) {
                                result_parts[1] = 1;
                                result_parts[2] = float32_term_previous;
                                result_parts[3] = -mantissa_word;
                            } else {
                                result_parts[2] = float32_term_previous;
                                result_parts[3] = mantissa_word;
                                result_parts[1] = 0;
                            }
                            float32_term = result_parts[3];
                            if (float32_term - 1 < 0x3fffffff) {
                                float32_term_previous = result_parts[2];
                                do {
                                    float32_term = float32_term * 2;
                                    float32_term_previous = float32_term_previous - 1;
                                } while (float32_term - 1 < 0x3fffffff);
                                result_parts[2] = float32_term_previous;
                                result_parts[3] = float32_term;
                            }
                        }
                        *result_parts = 3;
                        float32_term_next = result_parts;
                        if ((int)float32_term < 0) {
                            result_parts[3] = float32_term & 1 | float32_term >> 1;
                            result_parts[2] = result_parts[2] + 1;
                        }
                    }
                }
            }
        }
    }
    return float32_term_next;
}

/**
 * 计算两个单精度位模式的和。
 */
uint32_t soft_f32_add(uint32_t left_word, uint32_t right_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[48];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[52];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_parts[32];
            uint32_t result_parts[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_parts) == 32, "local record offset");
    uint32_t *float32_term;
    uint32_t float32_result;

    locals.value_word = left_word;
    locals.value_word_next = right_word;
    soft_f32_unpack(&locals.value_word, locals.parts);
    soft_f32_unpack(&locals.value_word_next, locals.parts_next);
    float32_term = soft_f32_add_parts(locals.parts, locals.parts_next, locals.result_parts);
    float32_result = soft_f32_pack(float32_term);
    return float32_result;
}

/**
 * 计算两个单精度位模式的差。
 */
uint32_t soft_f32_subtract(uint32_t left_word, uint32_t right_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[48];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[52];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[20];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_parts[32];
            uint32_t result_parts[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_parts) == 32, "local record offset");
    uint32_t *float32_term;
    uint32_t float32_result;

    locals.value_word = left_word;
    locals.value_word_next = right_word;
    soft_f32_unpack(&locals.value_word, locals.parts);
    soft_f32_unpack(&locals.value_word_next, &locals.parts_next);
    locals.saved_value = locals.saved_value ^ 1;
    float32_term = soft_f32_add_parts(locals.parts, &locals.parts_next, locals.result_parts);
    float32_result = soft_f32_pack(float32_term);
    return float32_result;
}

/**
 * 计算两个单精度位模式的乘积。
 */
uint32_t soft_f32_multiply(uint32_t left_word, uint32_t right_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[80];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[48];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[52];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[32];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[4];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[20];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[12];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[28];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[40];
            int saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[8];
            int saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[24];
            int saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[36];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[44];
            uint32_t saved_value_remaining;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 52, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 12,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 36,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 44,
                   "local record offset");
    uint64_t shifted_value;
    uint32_t high_word;
    uint32_t *float32_term;

    locals.value_word = left_word;
    locals.value_word_next = right_word;
    soft_f32_unpack(&locals.value_word, &locals.parts);
    soft_f32_unpack(&locals.value_word_next, &locals.parts_next);
    float32_term = &locals.saved_value;
    if (locals.parts < 2) {
    continue_float32:
        locals.saved_value_next =
            (uint32_t)(locals.saved_value_next != locals.saved_value_previous);
        float32_term = &locals.parts;
    } else {
        if (1 < locals.parts_next) {
            if (locals.parts == 4) {
                float32_term = (uint32_t *)&k_runtime_float32_data;
                if (locals.parts_next == 2)
                    goto continue_float32_next;
                goto continue_float32;
            }
            if (locals.parts_next == 4) {
                float32_term = (uint32_t *)&k_runtime_float32_data;
                if ((locals.parts ^ 2) == 0)
                    goto continue_float32_next;
            } else {
                if ((locals.parts ^ 2) == 0)
                    goto continue_float32;
                if (locals.parts_next != 2) {
                    shifted_value =
                        (uint64_t)locals.saved_value_candidate * (uint64_t)locals.saved_value_limit;
                    locals.saved_value_part =
                        locals.saved_value_saved + locals.saved_value_scaled + 2;
                    locals.saved_value_converted =
                        (uint32_t)(locals.saved_value_next != locals.saved_value_previous);
                    if ((int64_t)shifted_value < 0) {
                        high_word = (uint32_t)shifted_value;
                        locals.saved_value_part =
                            locals.saved_value_saved + locals.saved_value_scaled + 3;
                        if ((shifted_value & 0x100000000) != 0) {
                            high_word = high_word >> 1 | 0x80000000;
                        }
                        shifted_value = CONCAT44((uint32_t)(shifted_value >> 0x21), high_word);
                    }
                    if (shifted_value < 0x4000000000000000) {
                        do {
                            high_word = (int)(shifted_value >> 0x20) << 1;
                            locals.saved_value_part = locals.saved_value_part + -1;
                            if ((int)shifted_value < 0) {
                                high_word = high_word | 1;
                            }
                            shifted_value = CONCAT44(high_word, (int)shifted_value << 1);
                        } while (high_word < 0x40000000);
                    }
                    locals.saved_value_remaining = (uint32_t)(shifted_value >> 0x20);
                    if (((locals.saved_value_remaining & 0x7f) == 0x40) &&
                        (((shifted_value & 0x8000000000) != 0 || ((int)shifted_value != 0)))) {
                        locals.saved_value_remaining = locals.saved_value_remaining + 0x40;
                    }
                    locals.saved_value = 3;
                    goto continue_float32_next;
                }
            }
        }
        locals.saved_value_previous =
            (uint32_t)(locals.saved_value_next != locals.saved_value_previous);
        float32_term = &locals.parts_next;
    }
continue_float32_next:
    high_word = soft_f32_pack(float32_term);
    return high_word;
}

/**
 * 计算两个单精度位模式的商。
 */
uint32_t soft_f32_divide(uint32_t numerator_word, uint32_t denominator_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[32];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[36];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[20];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[12];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[8];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[24];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[28];
            uint32_t saved_value_part;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 28, "local record offset");
    bool float32_term;
    uint32_t float32_term_next;
    uint32_t mantissa_word;
    uint32_t *float32_term_previous;

    locals.value_word = numerator_word;
    locals.value_word_next = denominator_word;
    soft_f32_unpack(&locals.value_word, &locals.parts);
    soft_f32_unpack(&locals.value_word_next, &locals.parts_next);
    float32_term_previous = &locals.parts;
    if ((locals.parts < 2) || (float32_term_previous = &locals.parts_next, locals.parts_next < 2))
        goto continue_float32;
    locals.saved_value = locals.saved_value ^ locals.saved_value_next;
    if ((locals.parts == 4) || (locals.parts == 2)) {
        float32_term_previous = (uint32_t *)&k_runtime_float32_data;
        float32_term_next = locals.saved_value_previous;
        if (locals.parts == locals.parts_next)
            goto continue_float32;
    } else {
        if (locals.parts_next == 4) {
            locals.saved_value_previous = 0;
            locals.saved_value_candidate = 0;
            float32_term_previous = &locals.parts;
            goto continue_float32;
        }
        if (locals.parts_next == 2) {
            locals.parts = 4;
            float32_term_previous = &locals.parts;
            goto continue_float32;
        }
        locals.saved_value_candidate = locals.saved_value_candidate - locals.saved_value_limit;
        float32_term = false;
        if (locals.saved_value_previous < locals.saved_value_part) {
            locals.saved_value_candidate = locals.saved_value_candidate + -1;
            locals.saved_value_previous = locals.saved_value_previous << 1;
            float32_term = locals.saved_value_previous < locals.saved_value_part;
        }
        mantissa_word = 0x40000000;
        float32_term_next = 0;
        do {
            if (!float32_term) {
                float32_term_next = float32_term_next | mantissa_word;
                locals.saved_value_previous = locals.saved_value_previous - locals.saved_value_part;
            }
            locals.saved_value_previous = locals.saved_value_previous << 1;
            mantissa_word = mantissa_word >> 1;
            float32_term = locals.saved_value_previous < locals.saved_value_part;
        } while (mantissa_word != 0);
        if (((float32_term_next & 0x7f) == 0x40) &&
            (((float32_term_next & 0x80) != 0 || (locals.saved_value_previous != 0)))) {
            float32_term_next = float32_term_next + 0x40;
        }
    }
    locals.saved_value_previous = float32_term_next;
    float32_term_previous = &locals.parts;
continue_float32:
    float32_term_next = soft_f32_pack(float32_term_previous);
    return float32_term_next;
}

/**
 * 比较单精度数；无序比较返回正值。
 */
uint32_t soft_f32_compare_unordered_positive(uint32_t left_word, uint32_t right_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[32];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[36];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    uint32_t float32_term;

    locals.value_word = left_word;
    locals.value_word_next = right_word;
    soft_f32_unpack(&locals.value_word, locals.parts);
    soft_f32_unpack(&locals.value_word_next, locals.parts_next);
    float32_term = 1;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float32_term = soft_f32_compare_parts(locals.parts, locals.parts_next);
    }
    return float32_term;
}

/**
 * 比较单精度数；无序比较返回负值。
 */
static uint32_t soft_f32_compare_unordered_negative(uint32_t left_word, uint32_t right_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[32];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[36];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    uint32_t float32_term;

    locals.value_word = left_word;
    locals.value_word_next = right_word;
    soft_f32_unpack(&locals.value_word, locals.parts);
    soft_f32_unpack(&locals.value_word_next, locals.parts_next);
    float32_term = 0xffffffff;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float32_term = soft_f32_compare_parts(locals.parts, locals.parts_next);
    }
    return float32_term;
}

/**
 * 比较单精度数，保持原小于等于辅助入口的无序约定。
 */
uint32_t soft_f32_compare_for_less_equal(uint32_t left_word, uint32_t right_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[32];
            uint32_t value_word;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word_next[36];
            uint32_t value_word_next;
        };
        struct __attribute__((packed)) {
            uint32_t parts[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_parts_next[16];
            uint32_t parts_next[4];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_word_next) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts_next) == 16, "local record offset");
    uint32_t float32_term;

    locals.value_word = left_word;
    locals.value_word_next = right_word;
    soft_f32_unpack(&locals.value_word, locals.parts);
    soft_f32_unpack(&locals.value_word_next, locals.parts_next);
    float32_term = 1;
    if ((1 < locals.parts[0]) && (1 < locals.parts_next[0])) {
        float32_term = soft_f32_compare_parts(locals.parts, locals.parts_next);
    }
    return float32_term;
}

/**
 * 将有符号整数转换为单精度位模式。
 */
uint32_t soft_i32_to_f32(uint32_t value)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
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
            uint8_t padding_before_saved_value_previous[12];
            uint32_t saved_value_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 12, "local record offset");
    uint32_t float32_term;

    locals.saved_value = -((int)value >> 0x1f);
    locals.parts = 3;
    if (value == 0) {
        locals.parts = 2;
        locals.saved_value_next = 0;
        locals.saved_value_previous = 0;
    } else {
        locals.saved_value_next = 0x1e;
        locals.saved_value_previous = value;
        if (locals.saved_value != 0) {
            if (value == 0x80000000) {
                return k_runtime_float32_data_previous;
            }
            locals.saved_value_previous = -value;
        }
        if (locals.saved_value_previous < 0x40000000) {
            locals.saved_value_next = 0x1e;
            do {
                locals.saved_value_previous = locals.saved_value_previous << 1;
                locals.saved_value_next = locals.saved_value_next + -1;
            } while (locals.saved_value_previous < 0x40000000);
        }
    }
    float32_term = soft_f32_pack(&locals.parts);
    return float32_term;
}

/**
 * 按原舍入约定将单精度位模式转换为有符号整数。
 * @param value_word IEEE 754 单精度位模式。
 */
uint32_t soft_f32_to_i32(uint32_t value_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[16];
            uint32_t value_word[2];
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[8];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[12];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[4];
            int saved_value_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 4, "local record offset");

    locals.value_word[0] = value_word;
    soft_f32_unpack(locals.value_word, &locals.parts);
    if (locals.parts == 2) {
        return 0;
    }
    if (locals.parts < 2) {
        return 0;
    }
    if (locals.parts != 4) {
        if (locals.saved_value < 0) {
            return 0;
        }
        if (locals.saved_value < 0x1f) {
            locals.saved_value_next =
                locals.saved_value_next >> (0x1eU - locals.saved_value & 0x1f);
            if (locals.saved_value_previous == 0) {
                return locals.saved_value_next;
            }
            return -locals.saved_value_next;
        }
    }
    return 0x80000000 - (locals.saved_value_previous == 0);
}

/**
 * 将单精度位模式扩展为双精度字对。
 * @param value_word IEEE 754 单精度位模式。
 */
uint64_t soft_f32_to_f64(uint32_t value_word)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[48];
        struct __attribute__((packed)) {
            uint8_t padding_before_value_word[16];
            uint32_t value_word[2];
        };
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_sign[4];
            uint32_t sign;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_exponent[8];
            uint32_t exponent;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_mantissa_low[12];
            uint32_t mantissa_low;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), value_word) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), sign) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), exponent) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), mantissa_low) == 12, "local record offset");
    uint64_t shifted_value;

    locals.value_word[0] = value_word;
    soft_f32_unpack(locals.value_word, &locals.parts);
    shifted_value = soft_f64_pack_components(locals.parts, locals.sign, locals.exponent,
                                             locals.mantissa_low >> 2, locals.mantissa_low << 0x1e,
                                             locals.mantissa_low >> 2);
    return shifted_value;
}

/**
 * 把展开的符号、指数和尾数舍入并打包为单精度。
 */
static uint32_t soft_f32_pack(uint32_t *parts)
{
    uint32_t float32_term;
    uint32_t masked_value;
    uint32_t mantissa_word;

    float32_term = *parts;
    masked_value = parts[3];
    mantissa_word = 0;
    if (float32_term < 2) {
        float32_term = masked_value | 0x100000;
        mantissa_word = 0xff;
        goto continue_float32_next;
    }
    if (float32_term == 4) {
    continue_float32:
        mantissa_word = 0xff;
    } else if (float32_term != 2) {
        float32_term = 0;
        if (masked_value == 0)
            goto continue_float32_next;
        float32_term = parts[2];
        if ((int)float32_term < -0x7e) {
            float32_term = -float32_term - 0x7e;
            if ((int)float32_term < 0x1a) {
                masked_value = masked_value >> (float32_term & 0x1f) |
                               (uint32_t)((masked_value & (1 << (float32_term & 0x1f)) - 1U) != 0);
            } else {
                masked_value = 0;
            }
            if ((masked_value & 0x7f) == 0x40) {
                if ((masked_value & 0x80) != 0) {
                    masked_value = masked_value + 0x40;
                }
            } else {
                masked_value = masked_value + 0x3f;
            }
            if (0x3fffffff < masked_value) {
                mantissa_word = 1;
            }
        } else {
            if (0x7f < (int)float32_term)
                goto continue_float32;
            mantissa_word = float32_term + 0x7f;
            if ((masked_value & 0x7f) == 0x40) {
                if ((masked_value & 0x80) != 0) {
                    masked_value = masked_value + 0x40;
                }
            } else {
                masked_value = masked_value + 0x3f;
            }
            if ((int)masked_value < 0) {
                masked_value = masked_value >> 1;
                mantissa_word = float32_term + 0x80;
            }
        }
        float32_term = masked_value >> 7;
        goto continue_float32_next;
    }
    float32_term = 0;
continue_float32_next:
    return float32_term & 0x7fffff | (mantissa_word & 0xff) << 0x17 | parts[1] << 0x1f;
}

/**
 * 把单精度位模式拆解为分类、符号、指数和尾数。
 * @param value_word IEEE 754 单精度位模式。
 */
static uint32_t soft_f32_unpack(uint32_t *value_word, uint32_t *parts)
{
    uint32_t float32_term;
    uint32_t float32_result;
    uint32_t masked_value;
    uint32_t masked_value_next;

    float32_term = *value_word;
    masked_value = float32_term >> 0x17 & 0xff;
    parts[1] = float32_term >> 0x1f;
    masked_value_next = float32_term & 0x7fffff;
    /* All classifications must initialize the record consumed by conversions,
     * including signed zero and infinity, whose significands are empty. */
    parts[2] = 0;
    parts[3] = 0;
    if (masked_value == 0) {
        float32_result = 2;
        if (masked_value_next != 0) {
            masked_value_next = masked_value_next << 7;
            float32_term = 0xffffff82;
            masked_value = (uint32_t)(0x3fffffff < masked_value_next);
            parts[2] = 0xffffff82;
            *parts = 3;
            if (masked_value == 0) {
                do {
                    masked_value_next = masked_value_next << 1;
                    masked_value = (uint32_t)(0x3fffffff < masked_value_next);
                    float32_term = float32_term - 1;
                } while (masked_value == 0);
                parts[2] = float32_term;
            }
        continue_float32:
            parts[3] = masked_value_next;
            return masked_value;
        }
    } else if (masked_value == 0xff) {
        float32_result = 4;
        if (masked_value_next != 0) {
            masked_value = 1;
            if ((float32_term & 0x100000) == 0) {
                *parts = 0;
            } else {
                *parts = 1;
            }
            goto continue_float32;
        }
    } else {
        parts[3] = masked_value_next << 7 | 0x40000000;
        float32_result = 3;
        parts[2] = masked_value - 0x7f;
    }
    *parts = float32_result;
    return float32_result;
}

/**
 * 比较两个已经展开的单精度数。
 */
static int soft_f32_compare_parts(uint32_t *left_parts, uint32_t *right_parts)
{
    int float32_result;
    uint32_t float32_term;
    uint32_t float32_term_next;

    float32_term = *left_parts;
    if (float32_term < 2) {
        return 1;
    }
    float32_term_next = *right_parts;
    if (float32_term_next < 2) {
        return 1;
    }
    if ((float32_term == 4) && (float32_term_next == 4)) {
        return right_parts[1] - left_parts[1];
    }
    if (float32_term == 4) {
    continue_float32:
        if (left_parts[1] != 0) {
            return -1;
        }
        return 1;
    }
    if (float32_term_next != 4) {
        if (float32_term != 2) {
            if (float32_term_next == 2)
                goto continue_float32;
            float32_term = left_parts[1];
            if (float32_term == right_parts[1]) {
                if ((int)left_parts[2] <= (int)right_parts[2]) {
                    if ((int)right_parts[2] <= (int)left_parts[2]) {
                        if (right_parts[3] < left_parts[3])
                            goto continue_float32_next;
                        if (right_parts[3] <= left_parts[3]) {
                            return 0;
                        }
                    }
                    if (float32_term != 0) {
                        return 1;
                    }
                    return -1;
                }
            }
        continue_float32_next:
            if (float32_term != 0) {
                return -1;
            }
            return 1;
        }
        if (float32_term_next == 2) {
            return 0;
        }
    }
    float32_result = 1;
    if (right_parts[1] == 0) {
        float32_result = -1;
    }
    return float32_result;
}

/**
 * 按独立参数提供的各字段构建单精度位模式。
 */
uint32_t soft_f32_pack_components(uint32_t classification, uint32_t sign, uint32_t exponent,
                                  uint32_t mantissa)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint32_t parts;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[12];
            uint32_t saved_value_previous;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), parts) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 12, "local record offset");
    uint32_t float32_term;

    locals.parts = classification;
    locals.saved_value = sign;
    locals.saved_value_next = exponent;
    locals.saved_value_previous = mantissa;
    float32_term = soft_f32_pack(&locals.parts);
    return float32_term;
}
