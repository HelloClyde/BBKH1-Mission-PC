/** @file strings.c
 * runtime/strings：按职责组织的原生 C 实现。
 */
#include "runtime/strings.h"
#include "compat/data_layout.h"

static int string_to_integer_base(char *text, uint32_t *end_pointer, int base);
static int ascii_space_value(char character);
static int ascii_uppercase(char character);
static int bytes_compare_unaligned_left(int *left, int *right, uint32_t byte_count);
static int bytes_compare_unaligned_right(uint32_t left, uint32_t *right, uint32_t byte_count);

/**
 * 返回零结尾字符串的字节数，空指针返回零。
 */
int string_length(char *text)
{
    char character;
    int byte_length;

    byte_length = 0;
    if (text != (char *)0x0) {
        character = *text;
        byte_length = 0;
        while (character != '\0') {
            text = text + 1;
            byte_length = byte_length + 1;
            character = *text;
        }
    }
    return byte_length;
}

/**
 * 解析带符号与进制前缀的整数，并更新结束指针。
 * 修改状态：g_runtime_strings_state。
 */
static int string_to_integer_base(char *text, uint32_t *end_pointer, int base)
{
    bool condition_met;
    int string_term;
    char character;
    char *string_index;
    int string_value;
    int string_term_next;
    int string_value_next;

    string_term_next = 0;
    string_value_next = 1;
    while (string_term = ascii_space_value(*text), string_term != 0) {
        text = text + 1;
    }
    character = *text;
    if (*text == '+') {
        text = text + 1;
        character = *text;
    } else if (*text == '-') {
        text = text + 1;
        character = *text;
        string_value_next = -1;
    }
    string_index = text;
    if (character == '0') {
        string_index = text + 1;
        string_term = ascii_uppercase(*string_index);
        if (string_term != 0x58) {
            if (base == 0) {
                character = *string_index;
                base = 8;
                goto continue_strings;
            }
            character = *string_index;
            goto continue_strings_next;
        }
        string_index = text + 2;
        character = *string_index;
        base = 0x10;
    joined_r0x83c50f18:
        while (character != 0) {
            string_term = ascii_digit_value(character);
            string_value = character + -0x30;
            if (string_term == 0) {
                string_term = ascii_uppercase(character);
                if ((string_term < 0x41) ||
                    (string_value = string_term + -0x37, base + 0x37 <= string_term))
                    break;
            }
            string_index = string_index + 1;
            if (base == 0) {
                trap(7);
            }
            condition_met = 0x7fffffff / base + -1 <= string_term_next;
            string_term_next = string_term_next * base + string_value;
            if (condition_met) {
                string_term_next = 0x7fffffff;
                g_runtime_strings_state = 0x22;
            }
            character = *string_index;
        }
    } else {
    continue_strings:
        if (base == 0) {
            base = 10;
        } else {
        continue_strings_next:
            if (10 < base)
                goto joined_r0x83c50f18;
        }
        while (string_term = ascii_digit_value(character), string_term != 0) {
            if (base == 0) {
                trap(7);
            }
            if (string_term_next < 0x7fffffff / base + -1) {
                string_term_next = string_term_next * base + (int)*string_index + -0x30;
            } else {
                g_runtime_strings_state = 0x22;
                string_term_next = 0x7fffffff;
            }
            string_index = string_index + 1;
            character = *string_index;
        }
    }
    if (end_pointer != (uint32_t *)0x0) {
        *end_pointer = (uint32_t)string_index;
    }
    if (string_value_next == -1) {
        string_term_next = -string_term_next;
    }
    return string_term_next;
}

/**
 * 按十进制解析字符串中的整数。
 */
uint32_t string_to_decimal(uint32_t text)
{
    uint32_t string_term;

    string_term = string_to_integer_base((char *)text, (uint32_t *)0x0, 10);
    return string_term;
}

/**
 * 复制字符串及其末尾零字节，返回目标地址。
 */
char *string_copy(char *destination, char *source)
{
    char copied_byte;
    char *write_cursor;

    write_cursor = destination;
    do {
        copied_byte = *source;
        source = source + 1;
        *write_cursor = copied_byte;
        write_cursor = write_cursor + 1;
    } while (copied_byte != '\0');
    return destination;
}

/**
 * 将指定字节重复写入目标缓冲区。
 */
uint8_t *bytes_fill(uint8_t *destination, uint8_t value, int byte_count)
{
    uint8_t *write_cursor;

    write_cursor = destination;
    while (byte_count = byte_count + -1, byte_count != -1) {
        *write_cursor = value;
        write_cursor = write_cursor + 1;
    }
    return destination;
}

/**
 * 按地址递增顺序复制字节；保持原版重叠复制规则。
 */
uint8_t *bytes_copy_forward(uint8_t *destination, uint8_t *source, int byte_count)
{
    uint8_t copied_byte;
    uint8_t *write_cursor;

    write_cursor = destination;
    while (byte_count = byte_count + -1, byte_count != -1) {
        copied_byte = *source;
        source = source + 1;
        *write_cursor = copied_byte;
        write_cursor = write_cursor + 1;
    }
    return destination;
}

/**
 * 判断字符是否为十进制数字，保留原返回约定。
 */
int ascii_digit_value(char character)
{
    int string_result;

    string_result = (int)character;
    if (9 < string_result - 0x30U) {
        string_result = 0;
    }
    return string_result;
}

/**
 * 判断字符是否为原运行库认可的空白。
 */
static int ascii_space_value(char character)
{
    int string_result;
    int string_value;

    string_value = (int)character;
    string_result = string_value;
    if ((4 < string_value - 9U) && (string_result = 0, string_value == 0x20)) {
        string_result = string_value;
    }
    return string_result;
}

/**
 * 把 ASCII 小写字母转换为大写。
 */
static int ascii_uppercase(char character)
{
    int string_result;
    int string_value;

    string_value = (int)character;
    string_result = string_value + -0x20;
    if (0x19 < string_value - 0x61U) {
        string_result = string_value;
    }
    return string_result;
}

/**
 * 把源字符串追加到目标字符串末尾。
 */
char *string_append(char *destination, char *source)
{
    char copied_byte;
    char *end_cursor;
    char *write_cursor;

    end_cursor = destination;
    do {
        write_cursor = end_cursor;
        end_cursor = write_cursor + 1;
    } while (*write_cursor != '\0');
    write_cursor = write_cursor + -1;
    do {
        copied_byte = *source;
        source = source + 1;
        write_cursor = write_cursor + 1;
        *write_cursor = copied_byte;
    } while (copied_byte != '\0');
    return destination;
}

/**
 * 按无符号字节比较两个零结尾字符串。
 */
int string_compare(uint8_t *left, uint8_t *right)
{
    uint32_t right_byte;
    uint32_t left_byte;

    do {
        left_byte = (uint32_t)*left;
        left = left + 1;
        right_byte = (uint32_t)*right;
        right = right + 1;
        if (left_byte == 0) {
            return -right_byte;
        }
    } while (left_byte == right_byte);
    return left_byte - right_byte;
}

/**
 * 比较固定长度的两个字节区间。
 */
int bytes_compare(uint8_t *left, uint8_t *right, uint32_t byte_count)
{
    uint8_t string_term;
    uint8_t string_term_next;
    uint32_t string_term_previous;
    int string_term_candidate;

    if (0xf < (int)byte_count) {
        while (((uint32_t)right & 3) != 0) {
            string_term = *left;
            string_term_previous = *(uint32_t *)right;
            left = left + 1;
            right = (uint8_t *)((int)right + 1);
            string_term_candidate = (uint32_t)string_term - (uint32_t)(uint8_t)string_term_previous;
            if (string_term_candidate != 0) {
                return string_term_candidate;
            }
            byte_count = byte_count - 1;
        }
        if (((uint32_t)left & 3) == 0) {
            string_term_candidate =
                bytes_compare_unaligned_left((int *)left, (int *)right, byte_count >> 2);
        } else {
            string_term_candidate =
                bytes_compare_unaligned_right((uint32_t)left, (uint32_t *)right, byte_count >> 2);
        }
        if (string_term_candidate != 0) {
            return string_term_candidate;
        }
        left = left + (byte_count & 0xfffffffc);
        right = (uint8_t *)((int)right + (byte_count & 0xfffffffc));
        byte_count = byte_count & 3;
    }
    while (true) {
        if (byte_count == 0) {
            return 0;
        }
        string_term = *left;
        string_term_next = *right;
        left = left + 1;
        right = right + 1;
        if ((uint32_t)string_term - (uint32_t)string_term_next != 0)
            break;
        byte_count = byte_count - 1;
    }
    return (uint32_t)string_term - (uint32_t)string_term_next;
}

/**
 * 比较未对齐左缓冲区与右缓冲区的字节序列。
 */
static int bytes_compare_unaligned_left(int *left, int *right, uint32_t byte_count)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[32];
            int saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[36];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[8];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[12];
            int saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[16];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[20];
            int saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[24];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[28];
            int saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[4];
            int saved_value_converted;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 12,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 16, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 4, "local record offset");
    uint8_t string_term;
    uint8_t string_term_next;
    uint32_t string_value;
    uint8_t *string_index;
    uint8_t *string_index_next;

    string_value = byte_count & 3;
    string_index = &locals.saved_byte;
    if (string_value == 1) {
        locals.saved_value = *left;
        locals.saved_value_next = *right;
        left = left + 1;
        right = right + 1;
        byte_count = byte_count - 1;
        goto continue_strings;
    }
    if (string_value == 0) {
        locals.saved_value_previous = *left;
        locals.saved_value_candidate = *right;
        goto continue_strings_next;
    }
    if ((string_value != 2) && (string_value == 3)) {
        locals.saved_value_limit = *left;
        locals.saved_value_part = *right;
        left = left + -1;
        right = right + -1;
        byte_count = byte_count + 1;
        goto continue_strings_previous;
    }
    locals.saved_value_saved = *left;
    locals.saved_value_scaled = *right;
    left = left + -2;
    right = right + -2;
    byte_count = byte_count + 2;
    while (true) {
        locals.saved_value = left[3];
        locals.saved_value_next = right[3];
        if (locals.saved_value_saved != locals.saved_value_scaled) {
            string_index_next = (uint8_t *)&locals.saved_value_saved;
            string_index = (uint8_t *)&locals.saved_value_scaled;
            while (true) {
                string_term = *string_index;
                string_index_next = string_index_next + 1;
                string_index = string_index + 1;
                if ((uint32_t)(uint8_t)locals.saved_value_saved != (uint32_t)string_term)
                    break;
                FIELD1(locals.saved_value_saved, 0) = *string_index_next;
            }
            return (uint32_t)(uint8_t)locals.saved_value_saved - (uint32_t)string_term;
        }
        left = left + 4;
        byte_count = byte_count - 4;
        right = right + 4;
        if (byte_count == 0) {
            if (locals.saved_value == locals.saved_value_next) {
                return 0;
            }
            string_index_next = (uint8_t *)&locals.saved_value;
            string_index = (uint8_t *)&locals.saved_value_next;
            do {
                string_term = *string_index_next;
                string_term_next = *string_index;
                string_index_next = string_index_next + 1;
                string_index = string_index + 1;
            } while ((uint32_t)string_term == (uint32_t)string_term_next);
            return (uint32_t)string_term - (uint32_t)string_term_next;
        }
    continue_strings:
        locals.saved_value_previous = *left;
        locals.saved_value_candidate = *right;
        if (locals.saved_value != locals.saved_value_next) {
            locals.saved_value_converted = locals.saved_value_next;
            string_index_next = (uint8_t *)&locals.saved_value_converted;
            locals.saved_byte = (uint8_t)locals.saved_value;
            while (true) {
                string_term = *string_index_next;
                string_index = string_index + 1;
                string_index_next = string_index_next + 1;
                if ((uint32_t)locals.saved_byte != (uint32_t)string_term)
                    break;
                locals.saved_byte = *string_index;
            }
            return (uint32_t)locals.saved_byte - (uint32_t)string_term;
        }
    continue_strings_next:
        locals.saved_value_limit = left[1];
        locals.saved_value_part = right[1];
        if (locals.saved_value_previous != locals.saved_value_candidate)
            break;
    continue_strings_previous:
        locals.saved_value_saved = left[2];
        locals.saved_value_scaled = right[2];
        if (locals.saved_value_limit != locals.saved_value_part) {
            string_index_next = (uint8_t *)&locals.saved_value_limit;
            string_index = (uint8_t *)&locals.saved_value_part;
            while (true) {
                string_term = *string_index;
                string_index_next = string_index_next + 1;
                string_index = string_index + 1;
                if ((uint32_t)(uint8_t)locals.saved_value_limit != (uint32_t)string_term)
                    break;
                FIELD1(locals.saved_value_limit, 0) = *string_index_next;
            }
            return (uint32_t)(uint8_t)locals.saved_value_limit - (uint32_t)string_term;
        }
    }
    string_index_next = (uint8_t *)&locals.saved_value_previous;
    string_index = (uint8_t *)&locals.saved_value_candidate;
    while (true) {
        string_term = *string_index;
        string_index_next = string_index_next + 1;
        string_index = string_index + 1;
        if ((uint32_t)(uint8_t)locals.saved_value_previous != (uint32_t)string_term)
            break;
        FIELD1(locals.saved_value_previous, 0) = *string_index_next;
    }
    return (uint32_t)(uint8_t)locals.saved_value_previous - (uint32_t)string_term;
}

/**
 * 比较不同对齐方式的两个字节区间。
 */
static int bytes_compare_unaligned_right(uint32_t left, uint32_t *right, uint32_t byte_count)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[56];
        struct __attribute__((packed)) {
            uint8_t saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[36];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[12];
            uint32_t saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[20];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[28];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[24];
            uint32_t saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[32];
            uint32_t saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[4];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[8];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[16];
            uint32_t saved_value_converted;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 28,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 16,
                   "local record offset");
    uint32_t masked_value;
    uint32_t *string_index;
    uint8_t *string_index_next;
    uint32_t *string_term;
    uint32_t string_term_next;
    uint32_t string_term_previous;
    int string_term_candidate;
    uint32_t string_term_limit;
    uint32_t string_term_part;

    string_term_candidate = (left & 3) * 8;
    string_term_part = (left & 3) * -8 + 0x20;
    string_index = (uint32_t *)(left & 0xfffffffc);
    masked_value = byte_count & 3;
    string_index_next = &locals.saved_byte;
    if (masked_value == 1) {
        masked_value = *string_index;
        string_term_next = string_index[1];
        locals.saved_value = *right;
        string_index = string_index + 2;
        right = right + 1;
        byte_count = byte_count - 1;
        goto continue_strings;
    }
    if (masked_value == 0) {
        string_term_next = *string_index;
        string_term_limit = string_index[1];
        locals.saved_value_next = *right;
        string_index = string_index + 1;
        goto continue_strings_next;
    }
    if ((masked_value != 2) && (masked_value == 3)) {
        string_term_limit = *string_index;
        string_term_previous = string_index[1];
        locals.saved_value_previous = *right;
        right = right + -1;
        byte_count = byte_count + 1;
        goto continue_strings_previous;
    }
    string_term_previous = *string_index;
    masked_value = string_index[1];
    locals.saved_value_candidate = *right;
    string_index = string_index + -1;
    right = right + -2;
    byte_count = byte_count + 2;
    while (true) {
        string_term_next = string_index[3];
        locals.saved_value_limit = string_term_previous >> string_term_candidate |
                                   masked_value << (string_term_part & 0x1f);
        locals.saved_value = right[3];
        if (locals.saved_value_limit != locals.saved_value_candidate) {
            string_index_next = (uint8_t *)&locals.saved_value_limit;
            string_index = &locals.saved_value_candidate;
            while (true) {
                masked_value = *string_index;
                string_index_next = string_index_next + 1;
                string_index = (uint32_t *)((int)string_index + 1);
                if ((uint32_t)(uint8_t)locals.saved_value_limit != (uint32_t)(uint8_t)masked_value)
                    break;
                FIELD1(locals.saved_value_limit, 0) = *string_index_next;
            }
            return (uint32_t)(uint8_t)locals.saved_value_limit - (uint32_t)(uint8_t)masked_value;
        }
        string_index = string_index + 4;
        byte_count = byte_count - 4;
        right = right + 4;
        if (byte_count == 0) {
            locals.saved_value_part = masked_value >> string_term_candidate |
                                      string_term_next << (string_term_part & 0x1f);
            if (locals.saved_value_part == locals.saved_value) {
                return 0;
            }
            string_term = &locals.saved_value_part;
            string_index = &locals.saved_value;
            do {
                masked_value = *string_term;
                string_term_part = *string_index;
                string_term = (uint32_t *)((int)string_term + 1);
                string_index = (uint32_t *)((int)string_index + 1);
            } while ((uint32_t)(uint8_t)masked_value == (uint32_t)(uint8_t)string_term_part);
            return (uint32_t)(uint8_t)masked_value - (uint32_t)(uint8_t)string_term_part;
        }
    continue_strings:
        string_term_limit = *string_index;
        masked_value = masked_value >> string_term_candidate | string_term_next
                                                                   << (string_term_part & 0x1f);
        locals.saved_value_next = *right;
        if (masked_value != locals.saved_value) {
            locals.saved_value_saved = locals.saved_value;
            string_index = &locals.saved_value_saved;
            locals.saved_byte = (uint8_t)masked_value;
            while (true) {
                masked_value = *string_index;
                string_index_next = string_index_next + 1;
                string_index = (uint32_t *)((int)string_index + 1);
                if ((uint32_t)locals.saved_byte != (uint32_t)(uint8_t)masked_value)
                    break;
                locals.saved_byte = *string_index_next;
            }
            return (uint32_t)locals.saved_byte - (uint32_t)(uint8_t)masked_value;
        }
    continue_strings_next:
        string_term_previous = string_index[1];
        locals.saved_value_scaled = string_term_next >> string_term_candidate |
                                    string_term_limit << (string_term_part & 0x1f);
        locals.saved_value_previous = right[1];
        if (locals.saved_value_scaled != locals.saved_value_next)
            break;
    continue_strings_previous:
        masked_value = string_index[2];
        locals.saved_value_converted = string_term_limit >> string_term_candidate |
                                       string_term_previous << (string_term_part & 0x1f);
        locals.saved_value_candidate = right[2];
        if (locals.saved_value_converted != locals.saved_value_previous) {
            string_index_next = (uint8_t *)&locals.saved_value_converted;
            string_index = &locals.saved_value_previous;
            while (true) {
                masked_value = *string_index;
                string_index_next = string_index_next + 1;
                string_index = (uint32_t *)((int)string_index + 1);
                if ((uint32_t)(uint8_t)locals.saved_value_converted !=
                    (uint32_t)(uint8_t)masked_value)
                    break;
                FIELD1(locals.saved_value_converted, 0) = *string_index_next;
            }
            return (uint32_t)(uint8_t)locals.saved_value_converted -
                   (uint32_t)(uint8_t)masked_value;
        }
    }
    string_index_next = (uint8_t *)&locals.saved_value_scaled;
    string_index = &locals.saved_value_next;
    while (true) {
        masked_value = *string_index;
        string_index_next = string_index_next + 1;
        string_index = (uint32_t *)((int)string_index + 1);
        if ((uint32_t)(uint8_t)locals.saved_value_scaled != (uint32_t)(uint8_t)masked_value)
            break;
        FIELD1(locals.saved_value_scaled, 0) = *string_index_next;
    }
    return (uint32_t)(uint8_t)locals.saved_value_scaled - (uint32_t)(uint8_t)masked_value;
}

/**
 * 返回原运行库的整数绝对值。
 */
int integer_absolute(int value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}

/**
 * 推进原运行库随机状态并返回伪随机数。
 * 修改状态：g_runtime_strings_state_next。
 */
uint32_t runtime_random(void)
{
    g_runtime_strings_state_next = g_runtime_strings_state_next * 0x41c64e6d + 0x3039;
    return g_runtime_strings_state_next / 0xffff & 0x7fff;
}
