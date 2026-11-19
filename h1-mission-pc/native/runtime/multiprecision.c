/** @file multiprecision.c
 * runtime/multiprecision：按职责组织的原生 C 实现。
 */
#include "runtime/multiprecision.h"
#include "compat/data_layout.h"
#include "runtime/float64.h"
#include "runtime/math_functions.h"
#include "runtime/strings.h"

static uint32_t mp_compare_digits(int left, int right, int precision);
static int mp_compare(int *left, int *right, uint32_t precision);
static uint32_t mp_copy(uint32_t *source, uint32_t *destination, int precision);
static uint32_t mp_round_normal(int *source, uint64_t *result, int precision);
static uint32_t mp_round_subnormal(int *source, uint64_t *result, int precision);
static uint32_t mp_add_magnitudes(int *left, int *right, int *result, int precision);
static uint32_t mp_subtract_magnitudes(int *left, int *right, int *result, int precision);
static uint32_t mp_reciprocal(int *source, int *result, int precision);
static uint32_t mp_log_series(int *source, uint32_t result, int precision);
static uint32_t mp_sqrt(int *source, int *result, int precision);

/**
 * 逐段比较两个多精度数的数字部分。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_compare_digits(int left, int right, int precision)
{
    int multiprecision_term;
    uint32_t digit_word;
    uint32_t left_low;
    uint32_t left_high;
    uint32_t right_low;
    uint32_t right_high;
    int multiprecision_index;

    multiprecision_index = 1;
    if (0 < precision) {
        multiprecision_term = 8;
        do {
            right_low = *(uint32_t *)(multiprecision_term + right + 8);
            right_high = *(uint32_t *)(multiprecision_term + right + 0xc);
            left_low = *(uint32_t *)(multiprecision_term + left + 8);
            left_high = *(uint32_t *)(multiprecision_term + left + 0xc);
            multiprecision_index = multiprecision_index + 1;
            digit_word = soft_f64_compare_equal(left_low, left_high, right_low, right_high);
            if (digit_word != 0) {
                digit_word = soft_f64_compare_greater(left_low, left_high, right_low, right_high);
                if (0 < (int)digit_word) {
                    return 1;
                }
                return 0xffffffff;
            }
            multiprecision_term = multiprecision_index * 8;
        } while (multiprecision_index <= precision);
    }
    return 0;
}

/**
 * 比较多精度数的零值、符号、指数和数字。
 * @param precision 多精度数字段的有效长度。
 */
static int mp_compare(int *left, int *right, uint32_t precision)
{
    uint32_t digit_word;
    uint32_t right_low;
    uint32_t right_high;

    right_high = k_runtime_multiprecision_data_scaled;
    right_low = k_runtime_multiprecision_data_saved;
    digit_word = soft_f64_compare_equal(left[2], left[3], k_runtime_multiprecision_data_saved,
                                        k_runtime_multiprecision_data_scaled);
    if (digit_word == 0) {
        right_low = soft_f64_compare_equal(right[2], right[3], right_low, right_high);
        right_low = -(uint32_t)(right_low != 0);
    } else {
        right_high = soft_f64_compare_equal(right[2], right[3], right_low, right_high);
        right_low = 1;
        if (((right_high != 0) && (*left <= *right)) && (right_low = 0xffffffff, *right <= *left)) {
            right_low = mp_compare_digits((int)left, (int)right, precision);
        }
    }
    return right_low;
}

/**
 * 按当前精度复制多精度数的指数和数字。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_copy(uint32_t *source, uint32_t *destination, int precision)
{
    uint32_t multiprecision_term;
    int multiprecision_term_next;
    uint32_t multiprecision_term_previous;
    int multiprecision_index;

    multiprecision_term = *source;
    *destination = multiprecision_term;
    multiprecision_index = 0;
    if (-1 < precision) {
        multiprecision_term_next = 0;
        do {
            multiprecision_term_previous =
                *(uint32_t *)((int)source + multiprecision_term_next + 0xc);
            multiprecision_index = multiprecision_index + 1;
            multiprecision_term = (uint32_t)(precision < multiprecision_index);
            *(uint32_t *)((int)destination + multiprecision_term_next + 8) =
                *(uint32_t *)((int)source + multiprecision_term_next + 8);
            *(uint32_t *)((int)destination + multiprecision_term_next + 0xc) =
                multiprecision_term_previous;
            multiprecision_term_next = multiprecision_index * 8;
        } while (multiprecision_term == 0);
    }
    return multiprecision_term;
}

/**
 * 把常规范围多精度数舍入到双精度字对。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_round_normal(int *source, uint64_t *result, int precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[136];
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[56];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low[16];
            uint64_t left_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_next[48];
            uint64_t left_low_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low[72];
            uint32_t right_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_high[76];
            uint32_t right_high;
        };
        struct __attribute__((packed)) {
            uint32_t left_low_previous[4];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_candidate[32];
            uint64_t left_low_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[64];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[68];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_limit[40];
            uint32_t left_low_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high[44];
            uint32_t left_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_part[24];
            uint32_t left_low_part[2];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_next) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_high) == 76, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_previous) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_candidate) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 68, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_limit) == 40, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high) == 44, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_part) == 24, "local record offset");
    uint32_t left_high;
    uint32_t left_low;
    uint32_t right_high;
    uint32_t right_low;
    uint32_t left_high_next;
    uint32_t right_high_next;
    uint32_t inherited_result;
    uint32_t inherited_result_next;
    uint32_t *multiprecision_term;
    int multiprecision_index;
    int multiprecision_index_next;
    uint64_t left_low_next;
    uint64_t left_low_previous;
    uint64_t right_low_next;

    right_high = k_runtime_multiprecision_data_15;
    left_low = k_runtime_multiprecision_data_14;
    right_high_next = k_runtime_multiprecision_data_5;
    right_low = k_runtime_multiprecision_data_4;
    left_low_next = CONCAT44(inherited_result_next, inherited_result);
    locals.saved_value = (uint32_t)(precision < 5);
    if (locals.saved_value == 0) {
        locals.left_low = *(uint64_t *)(source + 4);
        left_low_next = *(uint64_t *)(source + 4);
        locals.left_low_next = CONCAT44(k_runtime_multiprecision_data_remaining,
                                        k_runtime_multiprecision_data_converted);
        locals.right_low = k_runtime_multiprecision_data_converted;
        locals.right_high = k_runtime_multiprecision_data_remaining;
        while (true) {
            left_high_next = (uint32_t)(left_low_next >> 0x20);
            left_high = soft_f64_compare_less((uint32_t)left_low_next, left_high_next, left_low,
                                              right_high);
            if (-1 < (int)left_high)
                break;
            locals.left_low_next =
                soft_f64_multiply((uint32_t)locals.left_low_next, FIELD4(locals.left_low_next, 4),
                                  right_low, right_high_next);
            left_low_next = soft_f64_multiply((uint32_t)left_low_next, left_high_next, right_low,
                                              right_high_next);
        }
        multiprecision_index_next = 2;
        multiprecision_index = 0x10;
        locals.left_low = left_low_next;
        do {
            multiprecision_term =
                (uint32_t *)((int)locals.left_low_previous + multiprecision_index + 8);
            left_low_next =
                soft_f64_multiply(*(uint32_t *)((int)source + multiprecision_index + 8),
                                  *(uint32_t *)((int)source + multiprecision_index + 0xc),
                                  (uint32_t)locals.left_low_next, FIELD4(locals.left_low_next, 4));
            left_high = (uint32_t)(left_low_next >> 0x20);
            left_low = (uint32_t)left_low_next;
            *multiprecision_term = left_low;
            *(uint32_t *)((int)locals.left_low_previous + multiprecision_index + 0xc) = left_high;
            left_low_next = soft_f64_add(left_low, left_high, k_runtime_multiprecision_data_limit,
                                         k_runtime_multiprecision_data_part);
            left_low_next = soft_f64_subtract(
                (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                k_runtime_multiprecision_data_limit, k_runtime_multiprecision_data_part);
            right_high_next = k_runtime_multiprecision_data_next;
            right_low = k_runtime_multiprecision_data;
            left_high_next = (uint32_t)(left_low_next >> 0x20);
            right_high = soft_f64_compare_greater((uint32_t)left_low_next, left_high_next, left_low,
                                                  left_high);
            multiprecision_index_next = multiprecision_index_next + 1;
            if (0 < (int)right_high) {
                left_low_next = soft_f64_subtract((uint32_t)left_low_next, left_high_next,
                                                  right_low, right_high_next);
            }
            right_low = (uint32_t)(left_low_next >> 0x20);
            left_low_previous =
                soft_f64_subtract(left_low, left_high, (uint32_t)left_low_next, right_low);
            *multiprecision_term = (uint32_t)left_low_previous;
            *(int *)((int)locals.left_low_previous + multiprecision_index + 0xc) =
                (int)(left_low_previous >> 0x20);
            left_low_next = soft_f64_multiply((uint32_t)left_low_next, right_low,
                                              k_runtime_multiprecision_data_previous,
                                              k_runtime_multiprecision_data_candidate);
            left_low_next = soft_f64_add(
                *(uint32_t *)((int)locals.left_low_previous + multiprecision_index),
                *(uint32_t *)((int)locals.left_low_previous + multiprecision_index + 4),
                (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
            right_high_next = k_runtime_multiprecision_data_21;
            right_low = k_runtime_multiprecision_data_20;
            *(int *)((int)locals.left_low_previous + multiprecision_index) = (int)left_low_next;
            *(int *)((int)locals.left_low_previous + multiprecision_index + 4) =
                (int)(left_low_next >> 0x20);
            left_low_next = locals.left_low_candidate;
            multiprecision_index = multiprecision_index_next * 8;
        } while (multiprecision_index_next < 5);
        left_low = (uint32_t)locals.left_low_candidate;
        right_high = FIELD4(locals.left_low_candidate, 4);
        left_low_previous =
            soft_f64_add((uint32_t)locals.left_low_candidate, FIELD4(locals.left_low_candidate, 4),
                         k_runtime_multiprecision_data_20, k_runtime_multiprecision_data_21);
        left_low_previous =
            soft_f64_subtract((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                              right_low, right_high_next);
        right_high_next = (uint32_t)(left_low_previous >> 0x20);
        right_low = soft_f64_compare_greater((uint32_t)left_low_previous, right_high_next, left_low,
                                             right_high);
        locals.saved_value_next = left_low;
        locals.saved_value_previous = right_high;
        multiprecision_index = 5;
        if (0 < (int)right_low) {
            left_low_previous = soft_f64_subtract((uint32_t)left_low_previous, right_high_next,
                                                  k_runtime_multiprecision_data_12,
                                                  k_runtime_multiprecision_data_13);
        }
        left_low_previous = soft_f64_subtract(left_low, right_high, (uint32_t)left_low_previous,
                                              (uint32_t)(left_low_previous >> 0x20));
        left_high = soft_f64_compare_equal(
            (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
            k_runtime_multiprecision_data_10, k_runtime_multiprecision_data_11);
        right_high_next = k_runtime_multiprecision_data_scaled;
        right_low = k_runtime_multiprecision_data_saved;
        if (left_high == 0) {
            left_high = soft_f64_compare_equal(locals.left_low_limit, locals.left_high,
                                               k_runtime_multiprecision_data_saved,
                                               k_runtime_multiprecision_data_scaled);
            if (left_high == 0) {
                if (locals.saved_value == 0) {
                    multiprecision_term = (uint32_t *)(source + 0xc);
                    do {
                        left_high =
                            soft_f64_compare_equal(*multiprecision_term, multiprecision_term[1],
                                                   right_low, right_high_next);
                        multiprecision_index = multiprecision_index + 1;
                        multiprecision_term = multiprecision_term + 2;
                        left_low = locals.saved_value_next;
                        right_high = locals.saved_value_previous;
                        if (left_high != 0)
                            goto continue_multiprecision;
                    } while (multiprecision_index <= precision);
                }
            } else {
            continue_multiprecision:
                left_low_next =
                    soft_f64_add(left_low, right_high, locals.right_low, locals.right_high);
                locals.left_low_candidate = left_low_next;
            }
        }
        left_low_next = soft_f64_multiply(
            k_runtime_multiprecision_data_previous, k_runtime_multiprecision_data_candidate,
            (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
        left_low_next = soft_f64_add(locals.left_low_part[0], locals.left_low_part[1],
                                     (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
        left_low_next = soft_f64_multiply(
            k_runtime_multiprecision_data_previous, k_runtime_multiprecision_data_candidate,
            (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
        left_low_next = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                                     (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
        left_low_next =
            soft_f64_divide((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                            (uint32_t)locals.left_low_next, FIELD4(locals.left_low_next, 4));
        goto continue_multiprecision_previous;
    }
    if (precision == 1) {
        left_low_next = *(uint64_t *)(source + 4);
        goto continue_multiprecision_previous;
    }
    if (precision == 2) {
        left_low_next = *(uint64_t *)(source + 6);
    continue_multiprecision_next:
        left_low_previous = soft_f64_multiply(
            k_runtime_multiprecision_data_previous, k_runtime_multiprecision_data_candidate,
            (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
        left_low_next = *(uint64_t *)(source + 4);
    } else {
        if (precision == 3) {
            left_low_next =
                soft_f64_multiply(k_runtime_multiprecision_data_previous,
                                  k_runtime_multiprecision_data_candidate, source[8], source[9]);
            left_low_next = soft_f64_add(source[6], source[7], (uint32_t)left_low_next,
                                         (uint32_t)(left_low_next >> 0x20));
            goto continue_multiprecision_next;
        }
        if (precision != 4)
            goto continue_multiprecision_previous;
        left_low_next =
            soft_f64_multiply(k_runtime_multiprecision_data_previous,
                              k_runtime_multiprecision_data_candidate, source[6], source[7]);
        left_low_next = soft_f64_add(source[4], source[5], (uint32_t)left_low_next,
                                     (uint32_t)(left_low_next >> 0x20));
        left_low_previous = soft_f64_multiply(
            k_runtime_multiprecision_data_previous, k_runtime_multiprecision_data_candidate,
            k_runtime_multiprecision_data_previous, k_runtime_multiprecision_data_candidate);
        right_low_next =
            soft_f64_multiply(k_runtime_multiprecision_data_previous,
                              k_runtime_multiprecision_data_candidate, source[10], source[0xb]);
        right_low_next = soft_f64_add(source[8], source[9], (uint32_t)right_low_next,
                                      (uint32_t)(right_low_next >> 0x20));
        left_low_previous =
            soft_f64_multiply((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                              (uint32_t)right_low_next, (uint32_t)(right_low_next >> 0x20));
    }
    left_low_next =
        soft_f64_add((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                     (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20));
continue_multiprecision_previous:
    left_low_next = soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                      source[2], source[3]);
    left_low = k_runtime_multiprecision_data_next;
    right_high_next = k_runtime_multiprecision_data;
    multiprecision_index = *source;
    right_low = 0;
    if (1 < multiprecision_index) {
        multiprecision_index_next = multiprecision_index + -1;
        do {
            left_low_next =
                soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                  right_high_next, left_low);
            right_low = (uint32_t)left_low_next;
            multiprecision_index_next = multiprecision_index_next + -1;
        } while (multiprecision_index_next != 0);
    }
    multiprecision_index_next = 1;
    if (multiprecision_index < 1) {
        do {
            left_low_next = soft_f64_multiply(
                (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                k_runtime_multiprecision_data_previous, k_runtime_multiprecision_data_candidate);
            multiprecision_index_next = multiprecision_index_next + -1;
        } while (multiprecision_index < multiprecision_index_next);
        right_low = 0;
    }
    *result = left_low_next;
    return right_low;
}

/**
 * 把很小的多精度数转换成非规格化双精度结果。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_round_subnormal(int *source, uint64_t *result, int precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[96];
        struct __attribute__((packed)) {
            uint64_t left_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low_next[8];
            uint32_t left_low_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high[12];
            uint32_t left_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right_low[16];
            uint64_t right_low;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left_low) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right_low) == 16, "local record offset");
    uint32_t *multiprecision_term;
    uint32_t right_low;
    uint32_t high_word;
    int multiprecision_index;
    uint32_t left_high;
    uint64_t left_low;

    multiprecision_index = *source;
    if ((multiprecision_index < -0x2c) ||
        ((multiprecision_index == -0x2c &&
          (right_low = soft_f64_compare_less(source[4], source[5], k_runtime_multiprecision_data_6,
                                             k_runtime_multiprecision_data_7),
           (int)right_low < 0)))) {
        left_low =
            CONCAT44(k_runtime_multiprecision_data_scaled, k_runtime_multiprecision_data_saved);
        goto continue_multiprecision_candidate;
    }
    if (precision == 1) {
        if (multiprecision_index == -0x2a) {
            multiprecision_index = 3;
            locals.left_low = soft_f64_add(source[4], source[5], k_runtime_multiprecision_data_8,
                                           k_runtime_multiprecision_data_9);
            locals.left_low_next = k_runtime_multiprecision_data_saved;
            locals.left_high = k_runtime_multiprecision_data_scaled;
            locals.right_low =
                CONCAT44(k_runtime_multiprecision_data_scaled, k_runtime_multiprecision_data_saved);
        } else {
            if (multiprecision_index != -0x2b)
                goto continue_multiprecision_previous;
            locals.left_low_next = source[4];
            locals.left_high = source[5];
            right_low = k_runtime_multiprecision_data_saved;
            left_high = k_runtime_multiprecision_data_scaled;
        continue_multiprecision:
            multiprecision_index = 2;
        continue_multiprecision_next:
            locals.right_low = CONCAT44(left_high, right_low);
            locals.left_low =
                CONCAT44(k_runtime_multiprecision_data_9, k_runtime_multiprecision_data_8);
        }
    } else {
        if (precision == 2) {
            if (multiprecision_index != -0x2a) {
                if (multiprecision_index == -0x2b) {
                    locals.left_low_next = source[4];
                    locals.left_high = source[5];
                    right_low = source[6];
                    left_high = source[7];
                    goto continue_multiprecision;
                }
            continue_multiprecision_previous:
                right_low = source[4];
                left_high = source[5];
                multiprecision_index = 1;
                locals.left_low_next = k_runtime_multiprecision_data_saved;
                locals.left_high = k_runtime_multiprecision_data_scaled;
                goto continue_multiprecision_next;
            }
            multiprecision_index = 3;
            locals.left_low = soft_f64_add(source[4], source[5], k_runtime_multiprecision_data_8,
                                           k_runtime_multiprecision_data_9);
            locals.left_low_next = source[6];
            locals.left_high = source[7];
            right_low = k_runtime_multiprecision_data_saved;
            left_high = k_runtime_multiprecision_data_scaled;
        } else {
            if (multiprecision_index == -0x2a) {
                multiprecision_index = 3;
                locals.left_low =
                    soft_f64_add(source[4], source[5], k_runtime_multiprecision_data_8,
                                 k_runtime_multiprecision_data_9);
                locals.left_low_next = source[6];
                locals.left_high = source[7];
            } else {
                if (multiprecision_index == -0x2b) {
                    locals.left_low_next = source[4];
                    locals.left_high = source[5];
                    multiprecision_index = 2;
                } else {
                    locals.left_low_next = k_runtime_multiprecision_data_saved;
                    locals.left_high = k_runtime_multiprecision_data_scaled;
                    multiprecision_index = 1;
                }
                locals.left_low =
                    CONCAT44(k_runtime_multiprecision_data_9, k_runtime_multiprecision_data_8);
            }
            right_low = source[multiprecision_index * 2 + 2];
            left_high = source[multiprecision_index * 2 + 3];
        }
        locals.right_low = CONCAT44(left_high, right_low);
    }
    left_high = k_runtime_multiprecision_data_19;
    right_low = k_runtime_multiprecision_data_18;
    left_low = soft_f64_add((uint32_t)locals.right_low, FIELD4(locals.right_low, 4),
                            k_runtime_multiprecision_data_18, k_runtime_multiprecision_data_19);
    left_low =
        soft_f64_subtract((uint32_t)left_low, (uint32_t)(left_low >> 0x20), right_low, left_high);
    left_high = (uint32_t)(left_low >> 0x20);
    right_low = soft_f64_compare_greater((uint32_t)left_low, left_high, (uint32_t)locals.right_low,
                                         FIELD4(locals.right_low, 4));
    if (0 < (int)right_low) {
        left_low = soft_f64_subtract((uint32_t)left_low, left_high, k_runtime_multiprecision_data_6,
                                     k_runtime_multiprecision_data_7);
    }
    high_word = soft_f64_compare_equal((uint32_t)left_low, (uint32_t)(left_low >> 0x20),
                                       (uint32_t)locals.right_low, FIELD4(locals.right_low, 4));
    left_high = k_runtime_multiprecision_data_scaled;
    right_low = k_runtime_multiprecision_data_saved;
    multiprecision_index = multiprecision_index + 1;
    if ((high_word == 0) && (multiprecision_index <= precision)) {
        multiprecision_term = (uint32_t *)(source + multiprecision_index * 2);
        do {
            multiprecision_index = multiprecision_index + 1;
            high_word = soft_f64_compare_equal(multiprecision_term[2], multiprecision_term[3],
                                               right_low, left_high);
            if (high_word != 0) {
                locals.right_low =
                    soft_f64_add((uint32_t)locals.right_low, FIELD4(locals.right_low, 4),
                                 k_runtime_multiprecision_data_converted,
                                 k_runtime_multiprecision_data_remaining);
                break;
            }
            multiprecision_term = multiprecision_term + 2;
        } while (multiprecision_index <= precision);
    }
    left_high = k_runtime_multiprecision_data_candidate;
    right_low = k_runtime_multiprecision_data_previous;
    left_low = soft_f64_multiply(k_runtime_multiprecision_data_previous,
                                 k_runtime_multiprecision_data_candidate,
                                 (uint32_t)locals.right_low, (uint32_t)(locals.right_low >> 0x20));
    left_low = soft_f64_add(locals.left_low_next, locals.left_high, (uint32_t)left_low,
                            (uint32_t)(left_low >> 0x20));
    left_low =
        soft_f64_multiply(right_low, left_high, (uint32_t)left_low, (uint32_t)(left_low >> 0x20));
    left_low = soft_f64_add((uint32_t)locals.left_low, FIELD4(locals.left_low, 4),
                            (uint32_t)left_low, (uint32_t)(left_low >> 0x20));
    left_low = soft_f64_subtract((uint32_t)left_low, (uint32_t)(left_low >> 0x20),
                                 k_runtime_multiprecision_data_8, k_runtime_multiprecision_data_9);
    left_low =
        soft_f64_multiply(source[2], source[3], (uint32_t)left_low, (uint32_t)(left_low >> 0x20));
    left_low =
        soft_f64_multiply((uint32_t)left_low, (uint32_t)(left_low >> 0x20),
                          k_runtime_multiprecision_data_22, k_runtime_multiprecision_data_23);
continue_multiprecision_candidate:
    *result = left_low;
    return (uint32_t)left_low;
}

/**
 * 根据指数范围选择多精度数的双精度转换方法。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_to_f64_words(int *source, uint32_t *result, uint32_t precision)
{
    uint32_t digit_word;
    uint32_t digit_word_next;
    uint32_t multiprecision_term;

    digit_word = k_runtime_multiprecision_data_scaled;
    multiprecision_term = k_runtime_multiprecision_data_saved;
    digit_word_next =
        soft_f64_compare_equal(source[2], source[3], k_runtime_multiprecision_data_saved,
                               k_runtime_multiprecision_data_scaled);
    if (digit_word_next == 0) {
        *result = multiprecision_term;
        result[1] = digit_word;
        multiprecision_term = 0;
    } else if ((*source < -0x29) &&
               ((*source != -0x2a || (multiprecision_term = soft_f64_compare_greater_equal(
                                          source[4], source[5], k_runtime_multiprecision_data_8,
                                          k_runtime_multiprecision_data_9),
                                      (int)multiprecision_term < 0)))) {
        multiprecision_term = mp_round_subnormal(source, (uint64_t *)result, precision);
    } else {
        multiprecision_term = mp_round_normal(source, (uint64_t *)result, precision);
    }
    return multiprecision_term;
}

/**
 * 把双精度字对展开成指定精度的数字序列。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_from_f64_words(uint32_t value_low, uint32_t value_high, uint32_t *result, int precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[64];
        struct __attribute__((packed)) {
            int saved_value;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 0, "local record offset");
    uint32_t *multiprecision_term;
    uint32_t right_high;
    uint32_t right_low;
    uint32_t left_low;
    uint32_t right_low_next;
    uint32_t left_high;
    uint32_t left_high_next;
    uint64_t *multiprecision_index;
    int multiprecision_index_next;
    uint64_t left_low_next;
    uint64_t left_low_previous;

    left_low_next = CONCAT44(value_high, value_low);
    right_low = soft_f64_compare_equal(value_low, value_high, k_runtime_multiprecision_data_saved,
                                       k_runtime_multiprecision_data_scaled);
    right_high = k_runtime_multiprecision_data_scaled;
    right_low_next = k_runtime_multiprecision_data_saved;
    if (right_low == 0) {
        result[2] = k_runtime_multiprecision_data_saved;
        result[3] = right_high;
    } else {
        right_low =
            soft_f64_compare_greater(value_low, value_high, k_runtime_multiprecision_data_saved,
                                     k_runtime_multiprecision_data_scaled);
        right_high = k_runtime_multiprecision_data_3;
        right_low_next = k_runtime_multiprecision_data_remaining;
        if ((int)right_low < 1) {
            result[2] = k_runtime_multiprecision_data_2;
            result[3] = right_high;
            left_low_next = soft_f64_negate(value_low, value_high);
        } else {
            result[2] = k_runtime_multiprecision_data_converted;
            result[3] = right_low_next;
        }
        left_low = soft_f64_to_i32(k_runtime_multiprecision_data_converted,
                                   k_runtime_multiprecision_data_remaining);
        left_high = k_runtime_multiprecision_data_candidate;
        right_low = k_runtime_multiprecision_data_previous;
        right_high = k_runtime_multiprecision_data_next;
        right_low_next = k_runtime_multiprecision_data;
        while (true) {
            left_high_next = (uint32_t)(left_low_next >> 0x20);
            *result = left_low;
            left_low = soft_f64_compare_greater_equal((uint32_t)left_low_next, left_high_next,
                                                      right_low_next, right_high);
            if ((int)left_low < 0)
                break;
            left_low_next =
                soft_f64_multiply((uint32_t)left_low_next, left_high_next, right_low, left_high);
            left_low_previous = soft_i32_to_f64(*result);
            left_low_previous = soft_f64_add(
                (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                k_runtime_multiprecision_data_converted, k_runtime_multiprecision_data_remaining);
            left_low =
                soft_f64_to_i32((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20));
        }
        while (true) {
            left_high = (uint32_t)(left_low_next >> 0x20);
            right_low = soft_f64_compare_less((uint32_t)left_low_next, left_high,
                                              k_runtime_multiprecision_data_converted,
                                              k_runtime_multiprecision_data_remaining);
            if (-1 < (int)right_low)
                break;
            left_low_next =
                soft_f64_multiply((uint32_t)left_low_next, left_high, right_low_next, right_high);
            left_low_previous = soft_i32_to_f64(*result);
            left_low_previous = soft_f64_subtract(
                (uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20),
                k_runtime_multiprecision_data_converted, k_runtime_multiprecision_data_remaining);
            right_low =
                soft_f64_to_i32((uint32_t)left_low_previous, (uint32_t)(left_low_previous >> 0x20));
            *result = right_low;
        }
        locals.saved_value = precision;
        if (4 < precision) {
            locals.saved_value = 4;
        }
        multiprecision_index_next = 1;
        if (0 < locals.saved_value) {
            multiprecision_index = (uint64_t *)(result + 4);
            multiprecision_index_next = locals.saved_value;
            do {
                left_high_next = (uint32_t)(left_low_next >> 0x20);
                left_low = (uint32_t)left_low_next;
                left_low_next =
                    soft_f64_add(left_low, left_high_next, k_runtime_multiprecision_data_16,
                                 k_runtime_multiprecision_data_17);
                left_low_next = soft_f64_subtract(
                    (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                    k_runtime_multiprecision_data_16, k_runtime_multiprecision_data_17);
                left_high = (uint32_t)(left_low_next >> 0x20);
                right_low = soft_f64_compare_greater((uint32_t)left_low_next, left_high, left_low,
                                                     left_high_next);
                multiprecision_index_next = multiprecision_index_next + -1;
                if (0 < (int)right_low) {
                    left_low_next = soft_f64_subtract((uint32_t)left_low_next, left_high,
                                                      k_runtime_multiprecision_data_converted,
                                                      k_runtime_multiprecision_data_remaining);
                }
                *multiprecision_index = left_low_next;
                left_low_next = soft_f64_subtract(left_low, left_high_next, (uint32_t)left_low_next,
                                                  (uint32_t)(left_low_next >> 0x20));
                left_low_next =
                    soft_f64_multiply((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                      right_low_next, right_high);
                multiprecision_index = multiprecision_index + 1;
            } while (multiprecision_index_next != 0);
            multiprecision_index_next = locals.saved_value + 1;
        }
        right_low_next = multiprecision_index_next * 8;
        if (multiprecision_index_next <= precision) {
            multiprecision_term = result + multiprecision_index_next * 2;
            do {
                right_high = k_runtime_multiprecision_data_scaled;
                multiprecision_index_next = multiprecision_index_next + 1;
                right_low_next = (uint32_t)(precision < multiprecision_index_next);
                multiprecision_term[2] = k_runtime_multiprecision_data_saved;
                multiprecision_term[3] = right_high;
                multiprecision_term = multiprecision_term + 2;
            } while (right_low_next == 0);
        }
    }
    return right_low_next;
}

/**
 * 对齐指数后相加两个多精度数的绝对值部分。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_add_magnitudes(int *left, int *right, int *result, int precision)
{
    uint32_t right_high;
    uint32_t right_high_next;
    uint32_t right_low;
    uint32_t left_high;
    uint32_t left_high_next;
    int multiprecision_term;
    int digit_position;
    int digit_position_next;
    uint32_t *multiprecision_term_next;
    uint32_t *multiprecision_term_previous;
    int multiprecision_term_candidate;
    uint64_t left_low;

    *result = *left;
    right_low = k_runtime_multiprecision_data_scaled;
    multiprecision_term_candidate = (precision + *right) - *left;
    digit_position_next = precision + 1;
    if (multiprecision_term_candidate < 1) {
        right_low = mp_copy((uint32_t *)left, (uint32_t *)result, precision);
    } else {
        multiprecision_term = digit_position_next * 8;
        result[digit_position_next * 2 + 2] = k_runtime_multiprecision_data_saved;
        result[digit_position_next * 2 + 3] = right_low;
        multiprecision_term_previous = (uint32_t *)(right + multiprecision_term_candidate * 2 + 2);
        multiprecision_term_next = (uint32_t *)(left + precision * 2 + 2);
        digit_position = precision;
        do {
            left_low = soft_f64_add(*multiprecision_term_next, multiprecision_term_next[1],
                                    *multiprecision_term_previous, multiprecision_term_previous[1]);
            left_low = soft_f64_add(*(uint32_t *)((int)result + multiprecision_term + 8),
                                    *(uint32_t *)((int)result + multiprecision_term + 0xc),
                                    (uint32_t)left_low, (uint32_t)(left_low >> 0x20));
            right_high = k_runtime_multiprecision_data_next;
            right_low = k_runtime_multiprecision_data;
            left_high = (uint32_t)(left_low >> 0x20);
            *(uint64_t *)((int)result + multiprecision_term + 8) = left_low;
            right_high = soft_f64_compare_greater_equal((uint32_t)left_low, left_high, right_low,
                                                        right_high);
            right_low = k_runtime_multiprecision_data_scaled;
            if ((int)right_high < 0) {
                result[(digit_position_next + -1) * 2 + 2] = k_runtime_multiprecision_data_saved;
                result[(digit_position_next + -1) * 2 + 3] = right_low;
            } else {
                left_low =
                    soft_f64_subtract((uint32_t)left_low, left_high, k_runtime_multiprecision_data,
                                      k_runtime_multiprecision_data_next);
                *(uint64_t *)((int)result + multiprecision_term + 8) = left_low;
                right_low = k_runtime_multiprecision_data_remaining;
                result[(digit_position_next + -1) * 2 + 2] =
                    k_runtime_multiprecision_data_converted;
                result[(digit_position_next + -1) * 2 + 3] = right_low;
            }
            right_high = k_runtime_multiprecision_data_remaining;
            right_low = k_runtime_multiprecision_data_converted;
            multiprecision_term_candidate = multiprecision_term_candidate + -1;
            digit_position_next = digit_position_next + -1;
            multiprecision_term = digit_position_next * 8;
            digit_position = digit_position + -1;
            multiprecision_term_next = multiprecision_term_next + -2;
            multiprecision_term_previous = multiprecision_term_previous + -2;
        } while (0 < multiprecision_term_candidate);
        if (0 < digit_position) {
            multiprecision_term_next = (uint32_t *)(left + digit_position * 2 + 2);
            do {
                left_low = soft_f64_add(*(uint32_t *)((int)result + multiprecision_term + 8),
                                        *(uint32_t *)((int)result + multiprecision_term + 0xc),
                                        *multiprecision_term_next, multiprecision_term_next[1]);
                right_high_next = k_runtime_multiprecision_data_next;
                left_high = k_runtime_multiprecision_data;
                left_high_next = (uint32_t)(left_low >> 0x20);
                *(uint64_t *)((int)result + multiprecision_term + 8) = left_low;
                right_high_next = soft_f64_compare_greater_equal((uint32_t)left_low, left_high_next,
                                                                 left_high, right_high_next);
                left_high = k_runtime_multiprecision_data_scaled;
                if ((int)right_high_next < 0) {
                    result[(digit_position_next + -1) * 2 + 2] =
                        k_runtime_multiprecision_data_saved;
                    result[(digit_position_next + -1) * 2 + 3] = left_high;
                } else {
                    left_low = soft_f64_subtract((uint32_t)left_low, left_high_next,
                                                 k_runtime_multiprecision_data,
                                                 k_runtime_multiprecision_data_next);
                    *(uint64_t *)((int)result + multiprecision_term + 8) = left_low;
                    result[(digit_position_next + -1) * 2 + 2] = right_low;
                    result[(digit_position_next + -1) * 2 + 3] = right_high;
                }
                digit_position_next = digit_position_next + -1;
                multiprecision_term = digit_position_next * 8;
                digit_position = digit_position + -1;
                multiprecision_term_next = multiprecision_term_next + -2;
            } while (0 < digit_position);
        }
        right_low =
            soft_f64_compare_equal(result[4], result[5], k_runtime_multiprecision_data_saved,
                                   k_runtime_multiprecision_data_scaled);
        if (right_low == 0) {
            right_low = 0;
            if (0 < precision) {
                do {
                    right_low = result[6];
                    precision = precision + -1;
                    result[4] = right_low;
                    result[5] = result[7];
                    result = result + 2;
                } while (precision != 0);
            }
        } else {
            left_low = soft_i32_to_f64(*result);
            left_low = soft_f64_add((uint32_t)left_low, (uint32_t)(left_low >> 0x20),
                                    k_runtime_multiprecision_data_converted,
                                    k_runtime_multiprecision_data_remaining);
            right_low = soft_f64_to_i32((uint32_t)left_low, (uint32_t)(left_low >> 0x20));
            *result = right_low;
        }
    }
    return right_low;
}

/**
 * 对齐指数后相减两个多精度数的绝对值部分。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_subtract_magnitudes(int *left, int *right, int *result, int precision)
{
    int digit_position;
    uint32_t left_high;
    uint32_t right_high;
    uint32_t right_low;
    int multiprecision_term;
    int *multiprecision_term_next;
    int shifted_value;
    uint32_t *multiprecision_term_previous;
    int multiprecision_index;
    int multiprecision_index_next;
    uint32_t left_low;
    uint32_t left_high_next;
    uint32_t *multiprecision_term_candidate;
    uint64_t left_low_next;

    *result = *left;
    right_high = k_runtime_multiprecision_data_scaled;
    right_low = k_runtime_multiprecision_data_saved;
    if (*left == *right) {
        result[precision * 2 + 2] = k_runtime_multiprecision_data_saved;
        result[precision * 2 + 3] = right_high;
        result[precision * 2 + 4] = right_low;
        result[precision * 2 + 5] = right_high;
        multiprecision_index_next = precision;
    } else {
        multiprecision_index_next = *left - *right;
        if (precision < multiprecision_index_next) {
            right_low = mp_copy((uint32_t *)left, (uint32_t *)result, precision);
            return right_low;
        }
        multiprecision_index_next = precision - multiprecision_index_next;
        left_low = right[(multiprecision_index_next + 1) * 2 + 2];
        left_high_next = right[(multiprecision_index_next + 1) * 2 + 3];
        left_high =
            soft_f64_compare_greater(left_low, left_high_next, k_runtime_multiprecision_data_saved,
                                     k_runtime_multiprecision_data_scaled);
        right_high = k_runtime_multiprecision_data_scaled;
        right_low = k_runtime_multiprecision_data_saved;
        if ((int)left_high < 1) {
            result[precision * 2 + 2] = k_runtime_multiprecision_data_saved;
            result[precision * 2 + 3] = right_high;
            result[precision * 2 + 4] = right_low;
            result[precision * 2 + 5] = right_high;
        } else {
            left_low_next =
                soft_f64_subtract(k_runtime_multiprecision_data, k_runtime_multiprecision_data_next,
                                  left_low, left_high_next);
            multiprecision_index = k_runtime_multiprecision_data_3;
            result[precision * 2 + 2] = k_runtime_multiprecision_data_2;
            result[precision * 2 + 3] = multiprecision_index;
            *(uint64_t *)(result + precision * 2 + 4) = left_low_next;
        }
    }
    multiprecision_index = precision;
    multiprecision_term = precision;
    if (0 < multiprecision_index_next) {
        multiprecision_term_candidate = (uint32_t *)(right + multiprecision_index_next * 2 + 2);
        multiprecision_term_previous = (uint32_t *)(left + precision * 2 + 2);
        shifted_value = precision << 3;
        do {
            left_low_next =
                soft_f64_subtract(*multiprecision_term_previous, multiprecision_term_previous[1],
                                  *multiprecision_term_candidate, multiprecision_term_candidate[1]);
            left_low_next =
                soft_f64_add(*(uint32_t *)((int)result + shifted_value + 8),
                             *(uint32_t *)((int)result + shifted_value + 0xc),
                             (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
            right_high = k_runtime_multiprecision_data_scaled;
            right_low = k_runtime_multiprecision_data_saved;
            left_high = (uint32_t)(left_low_next >> 0x20);
            *(uint64_t *)((int)result + shifted_value + 8) = left_low_next;
            right_high =
                soft_f64_compare_less((uint32_t)left_low_next, left_high, right_low, right_high);
            right_low = k_runtime_multiprecision_data_scaled;
            if ((int)right_high < 0) {
                left_low_next =
                    soft_f64_add((uint32_t)left_low_next, left_high, k_runtime_multiprecision_data,
                                 k_runtime_multiprecision_data_next);
                *(uint64_t *)((int)result + shifted_value + 8) = left_low_next;
                shifted_value = k_runtime_multiprecision_data_3;
                result[(multiprecision_term + -1) * 2 + 2] = k_runtime_multiprecision_data_2;
                result[(multiprecision_term + -1) * 2 + 3] = shifted_value;
            } else {
                result[(multiprecision_term + -1) * 2 + 2] = k_runtime_multiprecision_data_saved;
                result[(multiprecision_term + -1) * 2 + 3] = right_low;
            }
            multiprecision_index_next = multiprecision_index_next + -1;
            multiprecision_term = multiprecision_term + -1;
            shifted_value = multiprecision_term * 8;
            multiprecision_index = multiprecision_index + -1;
            multiprecision_term_previous = multiprecision_term_previous + -2;
            multiprecision_term_candidate = multiprecision_term_candidate + -2;
        } while (0 < multiprecision_index_next);
    }
    right_high = k_runtime_multiprecision_data_next;
    right_low = k_runtime_multiprecision_data;
    if (0 < multiprecision_index) {
        multiprecision_term_previous = (uint32_t *)(left + multiprecision_index * 2 + 2);
        multiprecision_index_next = multiprecision_term << 3;
        do {
            left_low_next =
                soft_f64_add(*(uint32_t *)((int)result + multiprecision_index_next + 8),
                             *(uint32_t *)((int)result + multiprecision_index_next + 0xc),
                             *multiprecision_term_previous, multiprecision_term_previous[1]);
            left_low = k_runtime_multiprecision_data_scaled;
            left_high = k_runtime_multiprecision_data_saved;
            left_high_next = (uint32_t)(left_low_next >> 0x20);
            *(uint64_t *)((int)result + multiprecision_index_next + 8) = left_low_next;
            left_low =
                soft_f64_compare_less((uint32_t)left_low_next, left_high_next, left_high, left_low);
            left_high = k_runtime_multiprecision_data_scaled;
            if ((int)left_low < 0) {
                left_low_next =
                    soft_f64_add((uint32_t)left_low_next, left_high_next, right_low, right_high);
                digit_position = k_runtime_multiprecision_data_3;
                shifted_value = k_runtime_multiprecision_data_2;
                *(uint64_t *)((int)result + multiprecision_index_next + 8) = left_low_next;
                result[(multiprecision_term + -1) * 2 + 2] = shifted_value;
                result[(multiprecision_term + -1) * 2 + 3] = digit_position;
            } else {
                result[(multiprecision_term + -1) * 2 + 2] = k_runtime_multiprecision_data_saved;
                result[(multiprecision_term + -1) * 2 + 3] = left_high;
            }
            multiprecision_term = multiprecision_term + -1;
            multiprecision_index_next = multiprecision_term * 8;
            multiprecision_index = multiprecision_index + -1;
            multiprecision_term_previous = multiprecision_term_previous + -2;
        } while (0 < multiprecision_index);
    }
    multiprecision_index_next = 1;
    multiprecision_term_previous = (uint32_t *)(result + 4);
    while (right_low = soft_f64_compare_equal(
               *multiprecision_term_previous, multiprecision_term_previous[1],
               k_runtime_multiprecision_data_saved, k_runtime_multiprecision_data_scaled),
           right_low == 0) {
        multiprecision_index_next = multiprecision_index_next + 1;
        multiprecision_term_previous = multiprecision_term_previous + 2;
    }
    *result = (*result - multiprecision_index_next) + 1;
    multiprecision_index = 1;
    multiprecision_term_next = result + 4;
    for (; multiprecision_index_next <= precision + 1;
         multiprecision_index_next = multiprecision_index_next + 1) {
        multiprecision_term = result[multiprecision_index_next * 2 + 3];
        *multiprecision_term_next = result[multiprecision_index_next * 2 + 2];
        multiprecision_term_next[1] = multiprecision_term;
        multiprecision_index = multiprecision_index + 1;
        multiprecision_term_next = multiprecision_term_next + 2;
    }
    right_low = multiprecision_index * 8;
    if (multiprecision_index <= precision) {
        multiprecision_term_previous = (uint32_t *)(result + multiprecision_index * 2);
        do {
            right_high = k_runtime_multiprecision_data_scaled;
            multiprecision_index = multiprecision_index + 1;
            right_low = (uint32_t)(precision < multiprecision_index);
            multiprecision_term_previous[2] = k_runtime_multiprecision_data_saved;
            multiprecision_term_previous[3] = right_high;
            multiprecision_term_previous = multiprecision_term_previous + 2;
        } while (right_low == 0);
    }
    return right_low;
}

/**
 * 按符号选择多精度绝对值加减并规范化结果。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_add(int left, int right, int result, uint32_t precision)
{
    uint32_t right_high;
    uint32_t digit_word;
    int multiprecision_term;
    uint32_t right_low;
    uint32_t multiprecision_term_next;
    uint32_t *multiprecision_term_previous;
    uint32_t left_low;
    uint32_t left_high;
    uint32_t left_low_next;
    uint32_t left_high_next;

    right_high = k_runtime_multiprecision_data_scaled;
    right_low = k_runtime_multiprecision_data_saved;
    left_low_next = *(uint32_t *)(left + 8);
    left_high_next = *(uint32_t *)(left + 0xc);
    digit_word =
        soft_f64_compare_equal(left_low_next, left_high_next, k_runtime_multiprecision_data_saved,
                               k_runtime_multiprecision_data_scaled);
    multiprecision_term_previous = (uint32_t *)right;
    if (digit_word == 0) {
    continue_multiprecision:
        right_low = mp_copy(multiprecision_term_previous, (uint32_t *)result, precision);
        return right_low;
    }
    left_low = *(uint32_t *)(right + 8);
    left_high = *(uint32_t *)(right + 0xc);
    digit_word = soft_f64_compare_equal(left_low, left_high, right_low, right_high);
    multiprecision_term_previous = (uint32_t *)left;
    if (digit_word == 0)
        goto continue_multiprecision;
    digit_word = soft_f64_compare_equal(left_low_next, left_high_next, left_low, left_high);
    if (digit_word == 0) {
        multiprecision_term = mp_compare((int *)left, (int *)right, precision);
        if (multiprecision_term < 1) {
            mp_add_magnitudes((int *)right, (int *)left, (int *)result, precision);
        continue_multiprecision_next:
            right_low = *(uint32_t *)(right + 8);
            multiprecision_term_next = *(uint32_t *)(right + 0xc);
            goto continue_multiprecision_previous;
        }
        mp_add_magnitudes((int *)left, (int *)right, (int *)result, precision);
    } else {
        multiprecision_term = mp_compare((int *)left, (int *)right, precision);
        if (multiprecision_term != 1) {
            if (multiprecision_term != -1) {
                *(uint32_t *)(result + 8) = right_low;
                *(uint32_t *)(result + 0xc) = right_high;
                return result;
            }
            mp_subtract_magnitudes((int *)right, (int *)left, (int *)result, precision);
            goto continue_multiprecision_next;
        }
        mp_subtract_magnitudes((int *)left, (int *)right, (int *)result, precision);
    }
    right_low = *(uint32_t *)(left + 8);
    multiprecision_term_next = *(uint32_t *)(left + 0xc);
continue_multiprecision_previous:
    *(uint32_t *)(result + 8) = right_low;
    *(uint32_t *)(result + 0xc) = multiprecision_term_next;
    return right_low;
}

/**
 * 计算两个多精度数之差并保留结果符号。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_subtract(int left, int right, int result, uint32_t precision)
{
    uint32_t digit_word;
    int multiprecision_term;
    uint32_t value_low;
    uint32_t value_high;
    uint32_t left_low;
    uint32_t left_high;
    uint32_t left_low_next;
    uint32_t left_high_next;
    uint64_t multiprecision_term_next;

    value_high = k_runtime_multiprecision_data_scaled;
    value_low = k_runtime_multiprecision_data_saved;
    left_low_next = *(uint32_t *)(left + 8);
    left_high_next = *(uint32_t *)(left + 0xc);
    digit_word =
        soft_f64_compare_equal(left_low_next, left_high_next, k_runtime_multiprecision_data_saved,
                               k_runtime_multiprecision_data_scaled);
    if (digit_word == 0) {
        mp_copy((uint32_t *)right, (uint32_t *)result, precision);
        value_low = *(uint32_t *)(result + 8);
        value_high = *(uint32_t *)(result + 0xc);
    continue_multiprecision:
        multiprecision_term_next = soft_f64_negate(value_low, value_high);
    } else {
        left_low = *(uint32_t *)(right + 8);
        left_high = *(uint32_t *)(right + 0xc);
        digit_word = soft_f64_compare_equal(left_low, left_high, value_low, value_high);
        if (digit_word == 0) {
            value_low = mp_copy((uint32_t *)left, (uint32_t *)result, precision);
            return value_low;
        }
        digit_word = soft_f64_compare_not_equal(left_low_next, left_high_next, left_low, left_high);
        if (digit_word == 0) {
            multiprecision_term = mp_compare((int *)left, (int *)right, precision);
            if (multiprecision_term != 1) {
                if (multiprecision_term != -1) {
                    *(uint32_t *)(result + 8) = value_low;
                    *(uint32_t *)(result + 0xc) = value_high;
                    return result;
                }
                mp_subtract_magnitudes((int *)right, (int *)left, (int *)result, precision);
                goto continue_multiprecision_next;
            }
            mp_subtract_magnitudes((int *)left, (int *)right, (int *)result, precision);
        } else {
            multiprecision_term = mp_compare((int *)left, (int *)right, precision);
            if (multiprecision_term < 1) {
                mp_add_magnitudes((int *)right, (int *)left, (int *)result, precision);
            continue_multiprecision_next:
                value_low = *(uint32_t *)(right + 8);
                value_high = *(uint32_t *)(right + 0xc);
                goto continue_multiprecision;
            }
            mp_add_magnitudes((int *)left, (int *)right, (int *)result, precision);
        }
        multiprecision_term_next = *(uint64_t *)(left + 8);
    }
    *(uint64_t *)(result + 8) = multiprecision_term_next;
    return (uint32_t)multiprecision_term_next;
}

/**
 * 逐段卷积两个多精度数字序列并规范化乘积。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_multiply(int *left, int *right, int *result, int precision)
{
    uint32_t *multiprecision_term;
    int *digit_position;
    uint32_t left_high;
    int digit_position_next;
    uint32_t right_low;
    int shifted_value;
    int digit_position_previous;
    uint32_t right_high;
    uint32_t *multiprecision_term_next;
    uint32_t left_low;
    uint32_t left_high_next;
    uint64_t left_low_next;
    uint64_t digit_position_candidate;

    left_low_next = soft_f64_multiply(left[2], left[3], right[2], right[3]);
    left_high = soft_f64_compare_equal((uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                                       k_runtime_multiprecision_data_saved,
                                       k_runtime_multiprecision_data_scaled);
    right_low = k_runtime_multiprecision_data_scaled;
    if (left_high == 0) {
        left_low_next =
            CONCAT44(k_runtime_multiprecision_data_scaled, k_runtime_multiprecision_data_saved);
    } else {
        shifted_value = precision << 1;
        if (2 < precision) {
            shifted_value = precision + 3;
        }
        result[shifted_value * 2 + 2] = k_runtime_multiprecision_data_saved;
        result[shifted_value * 2 + 3] = right_low;
        while (1 < shifted_value) {
            digit_position_next = 1;
            digit_position_previous = shifted_value;
            if (precision < shifted_value) {
                digit_position_next = shifted_value - precision;
                digit_position_previous = precision + 1;
            }
            if (digit_position_next < digit_position_previous) {
                multiprecision_term_next =
                    (uint32_t *)(right + (digit_position_previous + -1) * 2 + 2);
                digit_position_previous = digit_position_previous - digit_position_next;
                multiprecision_term = (uint32_t *)(left + digit_position_next * 2);
                do {
                    digit_position_previous = digit_position_previous + -1;
                    left_low_next =
                        soft_f64_multiply(multiprecision_term[2], multiprecision_term[3],
                                          *multiprecision_term_next, multiprecision_term_next[1]);
                    left_low_next =
                        soft_f64_add(result[shifted_value * 2 + 2], result[shifted_value * 2 + 3],
                                     (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20));
                    *(uint64_t *)(result + shifted_value * 2 + 2) = left_low_next;
                    multiprecision_term_next = multiprecision_term_next + -2;
                    multiprecision_term = multiprecision_term + 2;
                } while (digit_position_previous != 0);
            }
            left_low = result[shifted_value * 2 + 2];
            left_high_next = result[shifted_value * 2 + 3];
            left_low_next =
                soft_f64_add(left_low, left_high_next, k_runtime_multiprecision_data_limit,
                             k_runtime_multiprecision_data_part);
            left_low_next = soft_f64_subtract(
                (uint32_t)left_low_next, (uint32_t)(left_low_next >> 0x20),
                k_runtime_multiprecision_data_limit, k_runtime_multiprecision_data_part);
            left_high = (uint32_t)(left_low_next >> 0x20);
            right_low = soft_f64_compare_greater((uint32_t)left_low_next, left_high, left_low,
                                                 left_high_next);
            if (0 < (int)right_low) {
                left_low_next = soft_f64_subtract((uint32_t)left_low_next, left_high,
                                                  k_runtime_multiprecision_data,
                                                  k_runtime_multiprecision_data_next);
            }
            right_high = (uint32_t)(left_low_next >> 0x20);
            digit_position_candidate =
                soft_f64_subtract(left_low, left_high_next, (uint32_t)left_low_next, right_high);
            left_high = k_runtime_multiprecision_data_candidate;
            right_low = k_runtime_multiprecision_data_previous;
            *(uint64_t *)(result + shifted_value * 2 + 2) = digit_position_candidate;
            left_low_next =
                soft_f64_multiply((uint32_t)left_low_next, right_high, right_low, left_high);
            *(uint64_t *)(result + (shifted_value + -1) * 2 + 2) = left_low_next;
            shifted_value = shifted_value + -1;
        }
        right_low =
            soft_f64_compare_equal(result[4], result[5], k_runtime_multiprecision_data_saved,
                                   k_runtime_multiprecision_data_scaled);
        if (right_low == 0) {
            digit_position = result;
            if (0 < precision) {
                do {
                    precision = precision + -1;
                    digit_position[4] = digit_position[6];
                    digit_position[5] = digit_position[7];
                    digit_position = digit_position + 2;
                } while (precision != 0);
            }
            shifted_value = *left + *right + -1;
        } else {
            shifted_value = *left + *right;
        }
        right_low = left[2];
        left_high = left[3];
        left_low = right[2];
        left_high_next = right[3];
        *result = shifted_value;
        left_low_next = soft_f64_multiply(right_low, left_high, left_low, left_high_next);
    }
    *(uint64_t *)(result + 2) = left_low_next;
    return (uint32_t)left_low_next;
}

/**
 * 通过迭代求多精度数的倒数。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_reciprocal(int *source, int *result, int precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[1040];
        struct __attribute__((packed)) {
            uint8_t padding_before_left[656];
            uint32_t left[82];
        };
        struct __attribute__((packed)) {
            uint32_t result[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_next[984];
            uint64_t result_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_right[328];
            uint32_t right[82];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 656, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_next) == 984, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), right) == 328, "local record offset");
    uint32_t *multiprecision_term;
    uint32_t *digit_word;
    uint32_t *multiprecision_term_next;
    uint32_t multiprecision_term_previous;
    uint32_t *digit_word_next;
    uint32_t digit_position;
    uint32_t digit_position_next;
    uint32_t digit_position_previous;
    uint32_t digit_word_previous;

    multiprecision_term = locals.left;
    digit_word = &k_runtime_multiprecision_data_25;
    do {
        digit_word_next = digit_word;
        multiprecision_term_next = multiprecision_term;
        digit_position = digit_word_next[1];
        digit_position_next = digit_word_next[2];
        digit_position_previous = digit_word_next[3];
        *multiprecision_term_next = *digit_word_next;
        multiprecision_term_next[1] = digit_position;
        multiprecision_term_next[2] = digit_position_next;
        multiprecision_term_next[3] = digit_position_previous;
        multiprecision_term = multiprecision_term_next + 4;
        digit_word = digit_word_next + 4;
    } while (digit_word_next + 4 != (uint32_t *)0x83c78ac8);
    digit_position = digit_word_next[5];
    multiprecision_term_next[4] = k_runtime_multiprecision_data_38;
    multiprecision_term_next[5] = digit_position;
    mp_copy((uint32_t *)source, locals.result, precision);
    locals.result[0] = 0;
    mp_to_f64_words((int *)locals.result, (uint32_t *)&locals.result_next, precision);
    locals.result_next = soft_f64_divide(
        k_runtime_multiprecision_data_converted, k_runtime_multiprecision_data_remaining,
        (uint32_t)locals.result_next, FIELD4(locals.result_next, 4));
    mp_from_f64_words((uint32_t)locals.result_next, (uint32_t)(locals.result_next >> 0x20),
                      (uint32_t *)result, precision);
    multiprecision_term_previous = *(uint32_t *)(&k_runtime_multiprecision_data_24 + precision * 4);
    *result = *result - *source;
    if (0 < (int)multiprecision_term_previous) {
        digit_word_previous = multiprecision_term_previous;
        do {
            mp_copy((uint32_t *)result, locals.right, precision);
            mp_multiply(source, (int *)locals.right, result, precision);
            mp_subtract((int)locals.left, (int)result, (int)locals.result, precision);
            digit_word_previous = digit_word_previous - 1;
            multiprecision_term_previous =
                mp_multiply((int *)locals.right, (int *)locals.result, result, precision);
        } while (digit_word_previous != 0);
    }
    return multiprecision_term_previous;
}

/**
 * 用多精度倒数与乘法求商。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_divide(int numerator, uint32_t denominator, int result, uint32_t precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[376];
        struct __attribute__((packed)) {
            int result[82];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), result) == 0, "local record offset");
    uint32_t digit_word;
    uint32_t multiprecision_term;
    uint32_t multiprecision_term_next;

    digit_word = k_runtime_multiprecision_data_scaled;
    multiprecision_term_next = k_runtime_multiprecision_data_saved;
    multiprecision_term = soft_f64_compare_equal(
        *(uint32_t *)(numerator + 8), *(uint32_t *)(numerator + 0xc),
        k_runtime_multiprecision_data_saved, k_runtime_multiprecision_data_scaled);
    if (multiprecision_term == 0) {
        *(uint32_t *)(result + 8) = multiprecision_term_next;
        *(uint32_t *)(result + 0xc) = digit_word;
        multiprecision_term_next = 0;
    } else {
        mp_reciprocal((int *)denominator, locals.result, precision);
        multiprecision_term_next =
            mp_multiply((int *)numerator, locals.result, (int *)result, precision);
    }
    return multiprecision_term_next;
}

/**
 * 对多精度参数比值进行对数辅助计算。
 * @param precision 多精度数字段的有效长度。
 */
uint32_t mp_log_ratio(int numerator, int denominator, uint32_t result, uint32_t precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[1368];
        struct __attribute__((packed)) {
            uint8_t right[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[16];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[20];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[8];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[12];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result[328];
            int result[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_next[656];
            int result_next[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_low[336];
            uint32_t left_low;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_high[340];
            uint32_t left_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_previous[984];
            int result_previous[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[992];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[996];
            uint32_t saved_value_part;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), right) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 12,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result) == 328, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_next) == 656, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_low) == 336, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_high) == 340, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_previous) == 984, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 992, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 996, "local record offset");
    uint32_t digit_word;
    uint32_t multiprecision_term;
    uint32_t multiprecision_term_next;

    bytes_fill(locals.right, '\0', 0x148);
    multiprecision_term = soft_f64_compare_less_equal(*(uint32_t *)(denominator + 8),
                                                      *(uint32_t *)(denominator + 0xc), 0, 0);
    digit_word = k_runtime_math_functions_data_182;
    multiprecision_term_next = k_runtime_math_functions_data_181;
    if ((int)multiprecision_term < 1) {
        locals.right[0] = '\x01';
        locals.right[1] = '\0';
        locals.right[2] = '\0';
        locals.right[3] = '\0';
        locals.saved_value = k_runtime_math_functions_data_181;
        locals.saved_value_next = k_runtime_math_functions_data_182;
        locals.saved_value_previous = k_runtime_math_functions_data_181;
        locals.saved_value_candidate = k_runtime_math_functions_data_182;
        mp_divide(denominator, numerator, (int)locals.result, precision);
        mp_multiply(locals.result, locals.result, locals.result_next, precision);
        multiprecision_term = soft_f64_compare_not_equal(locals.left_low, locals.left_high, 0, 0);
        if (multiprecision_term != 0) {
            locals.left_low = multiprecision_term_next;
            locals.left_high = digit_word;
        }
        mp_add((int)locals.result_next, (int)locals.right, (int)locals.result_previous, precision);
        mp_sqrt(locals.result_previous, locals.result_next, precision);
        mp_add((int)locals.result, (int)locals.result_next, (int)locals.result_previous, precision);
        locals.saved_value_limit = *(uint32_t *)(numerator + 8);
        locals.saved_value_part = *(uint32_t *)(numerator + 0xc);
        mp_log_series(locals.result_previous, (uint32_t)locals.result, precision);
        multiprecision_term_next =
            mp_add((int)locals.result, (int)locals.result, result, precision);
    } else {
        mp_divide(numerator, denominator, (int)locals.result, precision);
        multiprecision_term_next = mp_log_series(locals.result, result, precision);
    }
    return multiprecision_term_next;
}

/**
 * 通过范围归约与级数计算多精度对数。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_log_series(int *source, uint32_t result, int precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[3024];
        struct __attribute__((packed)) {
            uint32_t left[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_next[328];
            uint32_t left_next[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_denominator[656];
            int denominator[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[2960];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result[2952];
            uint64_t result;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[12];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[344];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[348];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[664];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[668];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[336];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[340];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[16];
            uint32_t saved_value_remaining;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_2[20];
            uint32_t saved_value_2;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_numerator[1312];
            uint32_t numerator[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_previous[984];
            uint32_t left_previous[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_next[1968];
            uint32_t result_next[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_previous[2296];
            int result_previous[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_candidate[2624];
            uint8_t result_candidate[328];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_3[992];
            int saved_value_3;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_4[996];
            int saved_value_4;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_5[672];
            uint64_t saved_value_5;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_limit[1640];
            int result_limit[82];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), left) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_next) == 328, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), denominator) == 656, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 2960, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result) == 2952, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 344,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 348, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 664, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 668, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 336, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 340,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 16,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_2) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), numerator) == 1312, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_previous) == 984, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_next) == 1968, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_previous) == 2296, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_candidate) == 2624, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_3) == 992, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_4) == 996, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_5) == 672, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_limit) == 1640, "local record offset");
    uint64_t left_high;
    uint32_t left_high_next;
    uint32_t left_low;
    uint32_t left_low_next;
    uint32_t right_high;
    int multiprecision_index;
    uint32_t *digit_word;
    int multiprecision_term;

    bytes_fill((uint8_t *)locals.left, '\0', 0x148);
    bytes_fill((uint8_t *)locals.left_next, '\0', 0x148);
    bytes_fill((uint8_t *)locals.denominator, '\0', 0x148);
    multiprecision_term = 7;
    if (*source < 1) {
        if (*source < 0) {
            multiprecision_term = 0;
            locals.saved_value = 0;
        } else {
            mp_to_f64_words(source, (uint32_t *)&locals.result, precision);
            left_low_next =
                soft_f64_compare_less((uint32_t)locals.result, FIELD4(locals.result, 4), 0, 0);
            if ((int)left_low_next < 0) {
                locals.result = soft_f64_negate((uint32_t)locals.result, FIELD4(locals.result, 4));
            }
            left_high = locals.result >> 0x20;
            left_low_next = (uint32_t)locals.result;
            multiprecision_term = 6;
            digit_word = &k_runtime_multiprecision_data_26;
            multiprecision_index = locals.saved_value;
            do {
                locals.saved_value = multiprecision_index;
                right_high = soft_f64_compare_greater(left_low_next, (uint32_t)left_high,
                                                      *digit_word, digit_word[1]);
                multiprecision_index = multiprecision_term << 3;
                digit_word = digit_word + -2;
                locals.saved_value = multiprecision_index;
                if (0 < (int)right_high)
                    break;
                multiprecision_term = multiprecision_term + -1;
                locals.saved_value = multiprecision_term * 8;
            } while (0 < multiprecision_term);
        }
    } else {
        locals.saved_value = 0x38;
    }
    locals.left[0] = 1;
    locals.saved_value_next = k_runtime_multiprecision_data_28;
    locals.saved_value_previous = k_runtime_multiprecision_data_29;
    locals.saved_value_candidate = k_runtime_multiprecision_data_30;
    locals.saved_value_limit = k_runtime_multiprecision_data_31;
    locals.denominator[0] = 1;
    locals.left_next[0] = 1;
    locals.saved_value_part = k_runtime_multiprecision_data_28;
    locals.saved_value_saved = k_runtime_multiprecision_data_29;
    locals.saved_value_scaled = k_runtime_multiprecision_data_28;
    locals.saved_value_converted = k_runtime_multiprecision_data_29;
    locals.saved_value_remaining = k_runtime_multiprecision_data_28;
    locals.saved_value_2 = k_runtime_multiprecision_data_29;
    mp_multiply(source, source, (int *)locals.numerator, precision);
    multiprecision_index = 0;
    if (multiprecision_term == 0) {
        mp_copy((uint32_t *)source, locals.left_previous, precision);
    } else {
        if (0 < multiprecision_term) {
            do {
                mp_add((int)locals.left, (int)locals.numerator, (int)locals.result_next, precision);
                mp_sqrt((int *)locals.result_next, locals.result_previous, precision);
                mp_add((int)locals.result_previous, (int)locals.result_previous,
                       (int)locals.result_next, precision);
                mp_add((int)locals.left_next, (int)locals.numerator, (int)locals.result_previous,
                       precision);
                mp_add((int)locals.result_next, (int)locals.result_previous,
                       (int)locals.result_candidate, precision);
                mp_divide((int)locals.numerator, (uint32_t)locals.result_candidate,
                          (int)locals.result_next, precision);
                multiprecision_index = multiprecision_index + 1;
                mp_copy(locals.result_next, locals.numerator, precision);
            } while (multiprecision_index < multiprecision_term);
        }
        mp_sqrt((int *)locals.numerator, (int *)locals.left_previous, precision);
        locals.saved_value_3 = source[2];
        locals.saved_value_4 = source[3];
    }
    multiprecision_term = *(int *)(&k_runtime_multiprecision_data_32 + precision * 4);
    locals.saved_value_5 = *(uint64_t *)(&k_runtime_multiprecision_data_27 + precision * 8);
    mp_divide((int)locals.numerator, (uint32_t)locals.denominator, (int)locals.result_limit,
              precision);
    right_high = k_runtime_multiprecision_data_31;
    left_low_next = k_runtime_multiprecision_data_30;
    while (multiprecision_term = multiprecision_term + -1, 1 < multiprecision_term) {
        FIELD4(locals.saved_value_5, 4) = (uint32_t)(locals.saved_value_5 >> 0x20);
        left_high_next = FIELD4(locals.saved_value_5, 4);
        left_low = (uint32_t)locals.saved_value_5;
        locals.saved_value_5 =
            soft_f64_subtract(left_low, left_high_next, left_low_next, right_high);
        mp_divide((int)locals.numerator, (uint32_t)locals.denominator, (int)locals.result_next,
                  precision);
        mp_multiply((int *)locals.numerator, locals.result_limit, locals.result_previous,
                    precision);
        mp_subtract((int)locals.result_next, (int)locals.result_previous, (int)locals.result_limit,
                    precision);
    }
    mp_multiply((int *)locals.left_previous, locals.result_limit, (int *)locals.result_next,
                precision);
    mp_subtract((int)locals.left_previous, (int)locals.result_next, (int)locals.result_limit,
                precision);
    locals.saved_value_5 = *(uint64_t *)(locals.saved_value + -0x7c3873d8);
    left_low_next = mp_multiply(locals.denominator, locals.result_limit, (int *)result, precision);
    return left_low_next;
}

/**
 * 通过初值估计和迭代计算多精度平方根。
 * @param precision 多精度数字段的有效长度。
 */
static uint32_t mp_sqrt(int *source, int *result, int precision)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[2360];
        struct __attribute__((packed)) {
            int right[2];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left[328];
            uint8_t left[8];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[344];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[348];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[352];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[356];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[8];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[12];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[16];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[20];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[336];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[340];
            uint32_t saved_value_remaining;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_next[656];
            uint32_t left_next[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result[2296];
            uint32_t result;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_value_high[2300];
            uint32_t value_high;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_left_previous[1312];
            uint32_t left_previous[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_next[984];
            int result_next[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_previous[1640];
            int result_previous[82];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_result_candidate[1968];
            uint32_t result_candidate[82];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), right) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left) == 328, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 344, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 348, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 352,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 356,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 336,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 340,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_next) == 656, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result) == 2296, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), value_high) == 2300, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), left_previous) == 1312, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_next) == 984, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_previous) == 1640, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), result_candidate) == 1968, "local record offset");
    uint32_t value_low;
    int multiprecision_term;
    int multiprecision_term_next;
    uint32_t inherited_high_word;

    bytes_fill((uint8_t *)locals.right, '\0', 0x148);
    bytes_fill(locals.left, '\0', 0x148);
    multiprecision_term_next = *source;
    locals.saved_value = k_runtime_multiprecision_data_33;
    locals.saved_value_next = k_runtime_multiprecision_data_34;
    locals.saved_value_previous = k_runtime_multiprecision_data_35;
    locals.saved_value_candidate = k_runtime_multiprecision_data_36;
    locals.saved_value_limit = k_runtime_multiprecision_data_33;
    locals.saved_value_part = k_runtime_multiprecision_data_34;
    locals.saved_value_saved = k_runtime_multiprecision_data_35;
    locals.saved_value_scaled = k_runtime_multiprecision_data_36;
    locals.saved_value_converted = k_runtime_multiprecision_data_33;
    locals.saved_value_remaining = k_runtime_multiprecision_data_34;
    locals.left[0] = '\x01';
    locals.left[1] = '\0';
    locals.left[2] = '\0';
    locals.left[3] = '\0';
    locals.right[0] = 0;
    mp_copy((uint32_t *)source, locals.left_next, precision);
    locals.left_next[0] = locals.left_next[0] + (multiprecision_term_next / 2) * -2;
    mp_to_f64_words((int *)locals.left_next, &locals.result, precision);
    value_low = math_log_polynomial(locals.result, locals.value_high);
    mp_from_f64_words(value_low, inherited_high_word, locals.left_previous, precision);
    mp_multiply((int *)locals.left_next, locals.right, locals.result_next, precision);
    multiprecision_term = *(int *)(&k_runtime_multiprecision_data_37 + precision * 4);
    if (0 < multiprecision_term) {
        do {
            mp_multiply((int *)locals.left_previous, (int *)locals.left_previous,
                        locals.result_previous, precision);
            mp_multiply(locals.result_previous, locals.result_next, (int *)locals.result_candidate,
                        precision);
            mp_subtract((int)locals.left, (int)locals.result_candidate, (int)locals.result_previous,
                        precision);
            mp_multiply((int *)locals.left_previous, locals.result_previous,
                        (int *)locals.result_candidate, precision);
            multiprecision_term = multiprecision_term + -1;
            mp_copy(locals.result_candidate, locals.left_previous, precision);
        } while (multiprecision_term != 0);
    }
    mp_multiply((int *)locals.left_next, (int *)locals.left_previous, result, precision);
    value_low = *result + multiprecision_term_next / 2;
    *result = value_low;
    return value_low;
}
