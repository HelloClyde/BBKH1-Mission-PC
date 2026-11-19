/** @file formatting.c
 * runtime/formatting：按职责组织的原生 C 实现。
 */
#include "runtime/formatting.h"
#include "compat/data_layout.h"
#include "runtime/float64.h"
#include "runtime/strings.h"

static uint32_t runtime_stream_write_hook(void);
static int format_words(int output_kind, int destination, uint8_t *format, int *arguments);
static char *format_emit_value(int *format_state, char *argument_cursor, char *end_pointer);
static uint32_t format_emit_integer(int value, uint32_t format_state, uint32_t output,
                                    char *end_pointer);
static uint32_t format_emit_float(int value_low, uint32_t reserved, int format_state, int output,
                                  char *end_pointer);
static int format_float_decimal_digits(uint32_t value_low, uint32_t value_high, int *digits,
                                       int exponent_out, uint8_t *end_pointer);
static uint32_t runtime_write_character(uint32_t character, int stream_handle);

/**
 * 返回原运行库错误码的存储地址。
 */
uint8_t *runtime_errno_address(void)
{
    return &g_runtime_errno;
}

/**
 * 保留原数学运行库的空消息钩子。
 */
uint32_t runtime_math_message_hook(void)
{
    uint32_t inherited_result;

    return inherited_result;
}

/**
 * 保留原流输出空钩子；游戏使用的内存格式化路径不走此分支。
 */
static uint32_t runtime_stream_write_hook(void)
{
    uint32_t inherited_result;

    return inherited_result;
}

/**
 * 向原运行库的标准流接口写出零结尾字符串。
 */
uint32_t runtime_write_text(char *text, int stream_handle)
{
    char formatting_term;
    char *formatting_value;
    uint32_t formatting_term_next;
    int formatting_index;

    if ((stream_handle == g_runtime_formatting_state) ||
        (formatting_term_next = 0xffffffff, stream_handle == g_runtime_formatting_state_next)) {
        formatting_index = 0;
        formatting_term = *text;
        formatting_value = text;
        while (formatting_term != '\0') {
            formatting_term_next = runtime_write_character((int)*formatting_value, stream_handle);
            if (formatting_term_next == 0xffffffff) {
                return 0xffffffff;
            }
            formatting_index = formatting_index + 1;
            formatting_value = text + formatting_index;
            formatting_term = text[formatting_index];
        }
        formatting_term_next = 0;
    }
    return formatting_term_next;
}

/**
 * 按格式串和原字参数序列向缓冲区写入文本。
 */
int format_to_buffer(uint8_t *destination, uint32_t format, uint32_t first_argument,
                     uint32_t second_argument)
{
    /* 所有游戏调用最多传入两个参数字；不依赖编译器排列局部变量。 */
    uint32_t argument_words[2] = {first_argument, second_argument};
    int written = format_words(0x4d, (int)destination, (uint8_t *)format, (int *)argument_words);
    if (written < 0) {
        *destination = '\0';
    } else {
        destination[written] = '\0';
    }
    return written;
}

/**
 * 执行原 printf 格式解析，将参数字序列输出到流或内存。
 */
static int format_words(int output_kind, int destination, uint8_t *format, int *arguments)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[160];
        struct __attribute__((packed)) {
            int *format_state;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value[4];
            uint32_t saved_value;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_next[8];
            int saved_value_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_previous[12];
            uint32_t saved_value_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_candidate[16];
            uint32_t saved_value_candidate;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_limit[24];
            int saved_value_limit;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_part[28];
            int saved_value_part;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_saved[20];
            uint32_t saved_value_saved;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_end_pointer[72];
            uint8_t end_pointer[32];
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_scaled[36];
            uint32_t saved_value_scaled;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count[56];
            uint32_t byte_count;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_converted[40];
            uint32_t saved_value_converted;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count_next[60];
            uint32_t byte_count_next;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_byte[32];
            uint8_t *saved_byte;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_remaining[44];
            uint32_t saved_value_remaining;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_byte_count_previous[64];
            uint32_t byte_count_previous;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_2[48];
            uint32_t saved_value_2;
        };
        struct __attribute__((packed)) {
            uint8_t padding_before_saved_value_3[52];
            uint32_t saved_value_3;
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), format_state) == 0, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value) == 4, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_next) == 8, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_previous) == 12, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_candidate) == 16,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_limit) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_part) == 28, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_saved) == 20, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), end_pointer) == 72, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_scaled) == 36, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count) == 56, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_converted) == 40,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count_next) == 60, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_byte) == 32, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_remaining) == 44,
                   "local record offset");
    _Static_assert(offsetof(__typeof__(locals), byte_count_previous) == 64, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_2) == 48, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), saved_value_3) == 52, "local record offset");
    uint8_t formatting_term;
    uint32_t formatting_value;
    int formatting_term_next;
    uint8_t *formatting_index;
    uint8_t *argument_cursor;
    uint32_t byte_count;
    int formatting_term_previous;

    formatting_term_previous = 0;
    locals.format_state = arguments;
    do {
        if (format == (uint8_t *)0x0) {
            return formatting_term_previous;
        }
        byte_count = 0;
        formatting_term = *format;
        formatting_index = format;
        while ((formatting_term != 0x25 && (formatting_term != 0))) {
            formatting_index = formatting_index + 1;
            byte_count = byte_count + 1;
            formatting_term = *formatting_index;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, format, byte_count);
            destination = destination + byte_count;
        }
        formatting_term_previous = formatting_term_previous + byte_count;
        if (*formatting_index != 0x25) {
            return formatting_term_previous;
        }
        locals.saved_value = 0x4c;
        locals.saved_value_next = 0x4c;
        locals.saved_value_previous = 0x4c;
        locals.saved_value_candidate = 0x4c;
        formatting_term_next = 0x4c;
        do {
            argument_cursor = formatting_index;
            formatting_index = argument_cursor + 1;
            switch (*formatting_index) {
            case 0x20:
                if (locals.saved_value_next == 0x4c) {
                    locals.saved_value_next = 0x20;
                }
                break;
            default:
                formatting_term_next = 0x48;
                break;
            case 0x23:
                locals.saved_value_candidate = 0x48;
                break;
            case 0x2b:
                locals.saved_value_next = 0x2b;
                break;
            case 0x2d:
                locals.saved_value = 0x48;
                break;
            case 0x30:
                locals.saved_value_previous = 0x48;
            }
        } while (formatting_term_next == 0x4c);
        if (*formatting_index == 0x2a) {
            locals.saved_value_limit = *locals.format_state;
            if (locals.saved_value_limit < 0) {
                locals.saved_value = 0x48;
                locals.saved_value_limit = -locals.saved_value_limit;
            }
            formatting_index = argument_cursor + 2;
            formatting_term = *formatting_index;
            locals.format_state = locals.format_state + 1;
        } else {
            locals.saved_value_limit = 0;
            while (formatting_term_next = ascii_digit_value(*formatting_index),
                   formatting_term_next != 0) {
                locals.saved_value_limit =
                    locals.saved_value_limit * 10 + (uint32_t)*formatting_index + -0x30;
                formatting_index = formatting_index + 1;
            }
            formatting_term = *formatting_index;
        }
        if (formatting_term == 0x2e) {
            argument_cursor = formatting_index + 1;
            if (*argument_cursor == 0x2a) {
                locals.saved_value_part = *locals.format_state;
                argument_cursor = formatting_index + 2;
                locals.format_state = locals.format_state + 1;
                goto continue_formatting;
            }
            locals.saved_value_part = 0;
            while (formatting_term_next = ascii_digit_value(*argument_cursor),
                   formatting_term_next != 0) {
                locals.saved_value_part =
                    locals.saved_value_part * 10 + (uint32_t)*argument_cursor + -0x30;
                argument_cursor = argument_cursor + 1;
            }
            formatting_term = *argument_cursor;
        } else {
            locals.saved_value_part = -1;
            argument_cursor = formatting_index;
        continue_formatting:
            formatting_term = *argument_cursor;
        }
        locals.saved_value_saved = (uint32_t)formatting_term;
        if ((locals.saved_value_saved == 0x68) ||
            (locals.saved_value_saved = (uint32_t)*argument_cursor,
             locals.saved_value_saved == 0x6c)) {
            argument_cursor = argument_cursor + 1;
        } else {
            locals.saved_value_saved = 0x4c;
        }
        format = (uint8_t *)format_emit_value((int *)&locals.format_state, (char *)argument_cursor,
                                              (char *)locals.end_pointer);
        for (byte_count = locals.saved_value_scaled; 0x14 < (int)byte_count;
             byte_count = byte_count - 0x14) {
            if (output_kind == 0x53) {
                formatting_value = runtime_stream_write_hook();
                if (formatting_value != 0x14) {
                    return -1;
                }
            } else {
                bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text, 0x14);
                destination = destination + 0x14;
            }
            formatting_term_previous = formatting_term_previous + 0x14;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text, byte_count);
            destination = destination + byte_count;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != locals.byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, locals.end_pointer, locals.byte_count);
            destination = destination + locals.byte_count;
        }
        formatting_term_previous = formatting_term_previous + byte_count + locals.byte_count;
        for (byte_count = locals.saved_value_converted; 0x14 < (int)byte_count;
             byte_count = byte_count - 0x14) {
            if (output_kind == 0x53) {
                formatting_value = runtime_stream_write_hook();
                if (formatting_value != 0x14) {
                    return -1;
                }
            } else {
                bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text_00000000000000000000,
                                   0x14);
                destination = destination + 0x14;
            }
            formatting_term_previous = formatting_term_previous + 0x14;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text_00000000000000000000,
                               byte_count);
            destination = destination + byte_count;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != locals.byte_count_next) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, locals.saved_byte, locals.byte_count_next);
            destination = destination + locals.byte_count_next;
        }
        formatting_term_previous = formatting_term_previous + byte_count + locals.byte_count_next;
        for (byte_count = locals.saved_value_remaining; 0x14 < (int)byte_count;
             byte_count = byte_count - 0x14) {
            if (output_kind == 0x53) {
                formatting_value = runtime_stream_write_hook();
                if (formatting_value != 0x14) {
                    return -1;
                }
            } else {
                bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text_00000000000000000000,
                                   0x14);
                destination = destination + 0x14;
            }
            formatting_term_previous = formatting_term_previous + 0x14;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text_00000000000000000000,
                               byte_count);
            destination = destination + byte_count;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != locals.byte_count_previous) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, locals.saved_byte + locals.byte_count_next,
                               locals.byte_count_previous);
            destination = destination + locals.byte_count_previous;
        }
        formatting_term_previous =
            formatting_term_previous + byte_count + locals.byte_count_previous;
        for (byte_count = locals.saved_value_2; 0x14 < (int)byte_count;
             byte_count = byte_count - 0x14) {
            if (output_kind == 0x53) {
                formatting_value = runtime_stream_write_hook();
                if (formatting_value != 0x14) {
                    return -1;
                }
            } else {
                bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text_00000000000000000000,
                                   0x14);
                destination = destination + 0x14;
            }
            formatting_term_previous = formatting_term_previous + 0x14;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text_00000000000000000000,
                               byte_count);
            destination = destination + byte_count;
        }
        formatting_term_previous = formatting_term_previous + byte_count;
        for (byte_count = locals.saved_value_3; 0x14 < (int)byte_count;
             byte_count = byte_count - 0x14) {
            if (output_kind == 0x53) {
                formatting_value = runtime_stream_write_hook();
                if (formatting_value != 0x14) {
                    return -1;
                }
            } else {
                bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text, 0x14);
                destination = destination + 0x14;
            }
            formatting_term_previous = formatting_term_previous + 0x14;
        }
        if (output_kind == 0x53) {
            formatting_value = runtime_stream_write_hook();
            if (formatting_value != byte_count) {
                return -1;
            }
        } else {
            bytes_copy_forward((uint8_t *)destination, (uint8_t *)k_text, byte_count);
            destination = destination + byte_count;
        }
        formatting_term_previous = formatting_term_previous + byte_count;
    } while (true);
}

/**
 * 按格式说明输出一个整数、字符串或浮点参数。
 */
static char *format_emit_value(int *format_state, char *argument_cursor, char *end_pointer)
{
    char remainder;
    uint32_t *formatting_term;
    short *formatting_term_next;
    uint32_t *formatting_term_previous;
    int *formatting_term_candidate;
    int format_state_next;
    int formatting_value;
    char *text;
    uint32_t output;
    uint32_t output_next;

    format_state[9] = 0;
    format_state[0xe] = 0;
    format_state[10] = 0;
    format_state[0xf] = 0;
    format_state[0xb] = 0;
    format_state[0x10] = 0;
    format_state[0xc] = 0;
    format_state[0xd] = 0;
    switch (*argument_cursor) {
    case '%':
        remainder = '%';
        goto continue_formatting_next;
    default:
        *end_pointer = *argument_cursor;
        format_state[0xe] = 1;
        format_state[6] = 0;
        break;
    case 'E':
    case 'G':
    case 'e':
    case 'f':
    case 'g':
        formatting_term_candidate = (int *)*format_state;
        *format_state = (int)(formatting_term_candidate + 2);
        format_state_next = *formatting_term_candidate;
        output = formatting_term_candidate[1];
        if ((int)output < 0) {
            *end_pointer = '-';
            format_state[0xe] = 1;
            output = output & 0x7fffffff;
        } else {
            if (format_state[2] == 0x20) {
                *end_pointer = ' ';
            } else {
                if (format_state[2] != 0x2b)
                    goto continue_formatting;
                *end_pointer = '+';
            }
            format_state[0xe] = 1;
        }
    continue_formatting:
        format_state[8] = (int)(end_pointer + format_state[0xe]);
        if (*argument_cursor == 'G') {
            *argument_cursor = 'E';
        } else if (*argument_cursor == 'g') {
            *argument_cursor = 'e';
        }
        if (format_state[7] < 0) {
            format_state[7] = 6;
        }
        format_emit_float((int)format_state, (uint32_t)argument_cursor, format_state_next, output,
                          argument_cursor);
        format_state_next = format_state[6];
        goto continue_formatting_limit;
    case 'X':
    case 'o':
    case 'u':
    case 'x':
        if (format_state[5] == 0x68) {
            formatting_term_next = (short *)*format_state;
            *format_state = (int)(formatting_term_next + 2);
            output = (uint32_t)*formatting_term_next;
        } else {
            formatting_term_previous = (uint32_t *)*format_state;
            *format_state = (int)(formatting_term_previous + 1);
            output = *formatting_term_previous;
        }
        if ((format_state[4] == 0x48) && (*argument_cursor != 'u')) {
            end_pointer[format_state[0xe]] = '0';
            format_state_next = format_state[0xe];
            format_state[0xe] = format_state_next + 1;
            if (*argument_cursor != 'o') {
                end_pointer[format_state_next + 1] = *argument_cursor;
                format_state[0xe] = format_state[0xe] + 1;
            }
        }
        format_state[8] = (int)(end_pointer + format_state[0xe]);
        output_next = 8;
        if ((*argument_cursor != 'o') && (output_next = 10, *argument_cursor != 'u')) {
            output_next = 0x10;
        }
        goto continue_formatting_candidate;
    case 'c':
        text = (char *)*format_state;
        *format_state = (int)(text + 4);
        remainder = *text;
    continue_formatting_next:
        *end_pointer = remainder;
        format_state[8] = (int)(end_pointer + 1);
        format_state[0xe] = 1;
        break;
    case 'd':
    case 'i':
        if (format_state[5] == 0x68) {
            formatting_term_next = (short *)*format_state;
            *format_state = (int)(formatting_term_next + 2);
            output = (uint32_t)*formatting_term_next;
        } else {
            formatting_term_previous = (uint32_t *)*format_state;
            *format_state = (int)(formatting_term_previous + 1);
            output = *formatting_term_previous;
        }
        if ((int)output < 0) {
            *end_pointer = '-';
            format_state[0xe] = 1;
            output = -output;
        } else {
            if (format_state[2] == 0x20) {
                *end_pointer = ' ';
            } else {
                if (format_state[2] != 0x2b)
                    goto continue_formatting_previous;
                *end_pointer = '+';
            }
            format_state[0xe] = 1;
        }
    continue_formatting_previous:
        format_state[8] = (int)(end_pointer + format_state[0xe]);
        output_next = 10;
    continue_formatting_candidate:
        format_emit_integer((int)format_state, output, output_next, argument_cursor);
        format_state_next = format_state[6];
        goto continue_formatting_limit;
    case 's':
        formatting_term = (uint32_t *)*format_state;
        *format_state = (int)(formatting_term + 1);
        text = (char *)*formatting_term;
        format_state[8] = (int)text;
        format_state_next = string_length(text);
        format_state[0xf] = format_state_next;
        formatting_value = format_state[7];
        if ((-1 < formatting_value) && (formatting_value < format_state_next)) {
            format_state[0xf] = formatting_value;
        }
    }
    format_state_next = format_state[6];
continue_formatting_limit:
    format_state_next =
        (((((format_state_next - format_state[0xe]) - format_state[10]) - format_state[0xf]) -
          format_state[0xb]) -
         format_state[0x10]) -
        format_state[0xc];
    format_state[6] = format_state_next;
    if (0 < format_state_next) {
        if (format_state[1] == 0x4c) {
            format_state[9] = format_state_next;
        } else {
            format_state[0xd] = format_state[6];
        }
    }
    return argument_cursor + 1;
}

/**
 * 按进制和宽度生成整数文本。
 */
static uint32_t format_emit_integer(int value, uint32_t format_state, uint32_t output,
                                    char *end_pointer)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[49];
        struct __attribute__((packed)) {
            uint8_t working_buffer[25];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), working_buffer) == 0, "local record offset");
    uint32_t formatting_term;
    char *formatting_value;
    int formatting_term_next;

    int formatting_value_next;

    formatting_value = k_text_0123456789abcdef;
    if (*end_pointer != 'X') {
        formatting_value = k_text_0123456789abcdef_next;
    }
    formatting_term_next = 0x18;
    do {
        formatting_value_next = formatting_term_next;
        formatting_term_next = formatting_value_next + -1;
        if (output == 0) {
            trap(7);
        }
        locals.working_buffer[formatting_value_next] = formatting_value[format_state % output];
        if (output == 0) {
            trap(7);
        }
    } while ((format_state / output != 0) &&
             (format_state = format_state / output, 0 < formatting_term_next));
    *(int *)(value + 0x3c) = 0x18 - formatting_term_next;
    bytes_copy_forward(*(uint8_t **)(value + 0x20), locals.working_buffer + formatting_value_next,
                       0x18 - formatting_term_next);
    formatting_term_next = *(int *)(value + 0x1c);
    if (formatting_term_next < 1) {
        if (*(int *)(value + 0x1c) == 0) {
            if (**(char **)(value + 0x20) != '0') {
                return 0x30;
            }
            *(uint32_t *)(value + 0x3c) = 0;
            return 0x30;
        }
        if (*(int *)(value + 0xc) != 0x48) {
            return 0x48;
        }
        if (*(int *)(value + 4) != 0x4c) {
            return 0x4c;
        }
        formatting_term = *(int *)(value + 0x18) - *(int *)(value + 0x3c);
        if (*(int *)(value + 0x18) <= *(int *)(value + 0x3c) + *(int *)(value + 0x38)) {
            return formatting_term;
        }
        formatting_term = formatting_term - *(int *)(value + 0x38);
    } else {
        if (formatting_term_next <= *(int *)(value + 0x3c)) {
            return 0;
        }
        formatting_term = formatting_term_next - *(int *)(value + 0x3c);
    }
    *(uint32_t *)(value + 0x28) = formatting_term;
    return formatting_term;
}

/**
 * 把浮点参数转换为带精度和指数的文本。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
static uint32_t format_emit_float(int value_low, uint32_t reserved, int format_state, int output,
                                  char *end_pointer)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[88];
        struct __attribute__((packed)) {
            uint8_t padding_before_digits[24];
            uint32_t digits[2];
        };
        struct __attribute__((packed)) {
            uint8_t end_pointer[24];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), digits) == 24, "local record offset");
    _Static_assert(offsetof(__typeof__(locals), end_pointer) == 0, "local record offset");
    char formatting_term;
    uint32_t value_low_next;
    int formatting_term_next;
    uint32_t value_high;
    uint32_t right_high;
    int exponent;
    uint32_t formatting_value;
    uint64_t left_low;
    uint64_t left_low_next;

    left_low = CONCAT44(output, format_state);
    if ((output == 0x7ff00000) && (format_state == 0)) {
        bytes_copy_forward(*(uint8_t **)(value_low + 0x20), &k_runtime_formatting_data_candidate,
                           3);
        *(uint32_t *)(value_low + 0x3c) = 3;
    continue_formatting:
        *(uint32_t *)(value_low + 0xc) = 0x4c;
        return 0x4c;
    }
    if (0x7fefffff < output) {
        bytes_copy_forward(*(uint8_t **)(value_low + 0x20), &k_runtime_formatting_data_limit, 3);
        *(uint32_t *)(value_low + 0x3c) = 3;
        *(uint32_t *)(value_low + 0x38) = 0;
        goto continue_formatting;
    }
    locals.digits[0] = 0;
    value_low_next = soft_f64_compare_greater_equal(
        format_state, output, k_runtime_formatting_data_part, k_runtime_formatting_data_saved);
    if ((int)value_low_next < 0) {
        value_high = soft_f64_compare_greater(format_state, output, 0, 0);
        left_low_next = CONCAT44(output, format_state);
        value_low_next = locals.digits[0];
        if (((0 < (int)value_high) && (value_high = soft_f64_compare_less(
                                           format_state, output, k_runtime_math_functions_data_181,
                                           k_runtime_math_functions_data_182),
                                       left_low_next = CONCAT44(output, format_state),
                                       value_low_next = locals.digits[0], (int)value_high < 0)) &&
            (exponent = 0, left_low_next = CONCAT44(output, format_state),
             0 < k_runtime_formatting_data_previous)) {
            formatting_term = *end_pointer;
            do {
                value_high = (uint32_t)(left_low >> 0x20);
                if ((formatting_term == 'e') || (formatting_term == 'E')) {
                    left_low_next = soft_f64_multiply(
                        (uint32_t)left_low, value_high, (&k_runtime_formatting_data)[exponent * 2],
                        (&k_runtime_formatting_data_next)[exponent * 2]);
                    value_high = k_runtime_formatting_data_part;
                    right_high = k_runtime_formatting_data_saved;
                } else {
                    left_low_next = soft_f64_multiply(
                        (uint32_t)left_low, value_high, (&k_runtime_formatting_data)[exponent * 2],
                        (&k_runtime_formatting_data_next)[exponent * 2]);
                    value_high = k_runtime_math_functions_data_181;
                    right_high = k_runtime_math_functions_data_182;
                }
                value_high = soft_f64_compare_less((uint32_t)left_low_next,
                                                   (uint32_t)(left_low_next >> 0x20), value_high,
                                                   right_high);
                if ((int)value_high < 0) {
                    value_low_next =
                        value_low_next - (&k_runtime_formatting_data_previous)[exponent];
                    left_low = left_low_next;
                }
                exponent = exponent + 1;
                left_low_next = left_low;
            } while (0 < (&k_runtime_formatting_data_previous)[exponent]);
        }
    } else {
        exponent = 0;
        left_low_next = left_low;
        value_low_next = locals.digits[0];
        if (0 < k_runtime_formatting_data_previous) {
            formatting_term_next = 0;
            do {
                right_high = (uint32_t)(left_low >> 0x20);
                value_high = soft_f64_compare_greater_equal(
                    (uint32_t)left_low, right_high,
                    *(uint32_t *)((int)&k_runtime_formatting_data + formatting_term_next),
                    *(uint32_t *)((int)&k_runtime_formatting_data_next + formatting_term_next));
                if (-1 < (int)value_high) {
                    left_low = soft_f64_divide(
                        (uint32_t)left_low, right_high,
                        *(uint32_t *)((int)&k_runtime_formatting_data + formatting_term_next),
                        *(uint32_t *)((int)&k_runtime_formatting_data_next + formatting_term_next));
                    value_low_next =
                        value_low_next + (&k_runtime_formatting_data_previous)[exponent];
                }
                exponent = exponent + 1;
                formatting_term_next = exponent * 8;
                left_low_next = left_low;
            } while (0 < (&k_runtime_formatting_data_previous)[exponent]);
        }
    }
    locals.digits[0] = value_low_next;
    value_high = (uint32_t)(left_low_next >> 0x20);
    value_low_next = (uint32_t)left_low_next;
    if ((*end_pointer == 'e') || (*end_pointer == 'E')) {
        exponent = 0x11;
        if (*(int *)(value_low + 0x1c) < 0x11) {
            exponent = *(int *)(value_low + 0x1c) + 1;
        }
        exponent = format_float_decimal_digits(value_low_next, value_high, (int *)locals.digits,
                                               exponent, locals.end_pointer);
        **(uint8_t **)(value_low + 0x20) = locals.end_pointer[0];
        formatting_term_next = 1;
        if (((1 < exponent) || (*(int *)(value_low + 0x10) == 0x48)) ||
            (0 < *(int *)(value_low + 0x1c))) {
            *(uint8_t *)(*(int *)(value_low + 0x20) + 1) = 0x2e;
            bytes_copy_forward((uint8_t *)(*(int *)(value_low + 0x20) + 2), locals.end_pointer + 1,
                               exponent + -1);
            formatting_term_next = exponent + 1;
        }
        *(int *)(value_low + 0x3c) = formatting_term_next;
        if (exponent + -1 < *(int *)(value_low + 0x1c)) {
            *(int *)(value_low + 0x2c) = (*(int *)(value_low + 0x1c) - exponent) + 1;
        }
        *(char *)(*(int *)(value_low + 0x20) + formatting_term_next) = *end_pointer;
        if ((int)locals.digits[0] < 0) {
            *(uint8_t *)(*(int *)(value_low + 0x20) + formatting_term_next + 1) = 0x2d;
            locals.digits[0] = -locals.digits[0];
        } else {
            *(uint8_t *)(*(int *)(value_low + 0x20) + formatting_term_next + 1) = 0x2b;
        }
        formatting_term_next = formatting_term_next + 2;
        if ((int)locals.digits[0] < 10) {
            *(uint8_t *)(*(int *)(value_low + 0x20) + formatting_term_next) = 0x30;
            *(char *)(formatting_term_next + *(int *)(value_low + 0x20) + 1) =
                (char)locals.digits[0] + '0';
            exponent = 4;
        } else {
            exponent = 10;
            for (; 0 < (int)locals.digits[0]; locals.digits[0] = (int)locals.digits[0] / 10) {
                locals.end_pointer[exponent] =
                    (char)locals.digits[0] + (char)((int)locals.digits[0] / 10) * -10 + '0';
                exponent = exponent + -1;
            }
            bytes_copy_forward((uint8_t *)(formatting_term_next + *(int *)(value_low + 0x20)),
                               locals.end_pointer + exponent + 1, 10 - exponent);
            exponent = 0xc - exponent;
        }
        *(int *)(value_low + 0x40) = exponent;
        goto continue_formatting_next;
    }
    if ((int)locals.digits[0] < 0) {
        exponent = 0;
        if ((int)~locals.digits[0] < *(int *)(value_low + 0x1c)) {
            formatting_term_next = *(int *)(value_low + 0x1c) + locals.digits[0] + 1;
            exponent = 0x11;
            if (formatting_term_next < 0x12) {
                exponent = formatting_term_next;
            }
        }
        exponent = format_float_decimal_digits(value_low_next, value_high, (int *)locals.digits,
                                               exponent, locals.end_pointer);
        **(uint8_t **)(value_low + 0x20) = 0x30;
        formatting_value = 1;
        if (((0 < exponent) || (*(int *)(value_low + 0x10) == 0x48)) ||
            (0 < *(int *)(value_low + 0x1c))) {
            *(uint8_t *)(*(int *)(value_low + 0x20) + 1) = 0x2e;
            formatting_value = 2;
            bytes_copy_forward((uint8_t *)(*(int *)(value_low + 0x20) + 2), locals.end_pointer,
                               exponent);
        }
        *(uint32_t *)(value_low + 0x3c) = formatting_value;
        *(int *)(value_low + 0x40) = exponent;
        if (*(int *)(value_low + 0x1c) < (int)~locals.digits[0]) {
            *(uint32_t *)(value_low + 0x2c) = *(uint32_t *)(value_low + 0x1c);
        } else {
            *(uint32_t *)(value_low + 0x2c) = ~locals.digits[0];
        }
        if (*(int *)(value_low + 0x1c) <= *(int *)(value_low + 0x40) + *(int *)(value_low + 0x2c))
            goto continue_formatting_next;
        exponent =
            (*(int *)(value_low + 0x1c) - *(int *)(value_low + 0x40)) - *(int *)(value_low + 0x2c);
    } else {
        exponent = 0x11;
        if (*(int *)(value_low + 0x1c) < (int)(0x10 - locals.digits[0])) {
            exponent = *(int *)(value_low + 0x1c) + locals.digits[0] + 1;
        }
        exponent = format_float_decimal_digits(value_low_next, value_high, (int *)locals.digits,
                                               exponent, locals.end_pointer);
        if (exponent <= (int)(locals.digits[0] + 1)) {
            bytes_copy_forward(*(uint8_t **)(value_low + 0x20), locals.end_pointer, exponent);
            *(int *)(value_low + 0x3c) = exponent;
            if ((*(int *)(value_low + 0x10) == 0x48) || (0 < *(int *)(value_low + 0x1c))) {
                *(uint8_t *)(*(int *)(value_low + 0x20) + exponent) = 0x2e;
                *(uint32_t *)(value_low + 0x40) = 1;
                *(uint32_t *)(value_low + 0x30) = *(uint32_t *)(value_low + 0x1c);
            }
            if (exponent < (int)(locals.digits[0] + 1)) {
                *(uint32_t *)(value_low + 0x2c) = (locals.digits[0] - exponent) + 1;
            }
            goto continue_formatting_next;
        }
        bytes_copy_forward(*(uint8_t **)(value_low + 0x20), locals.end_pointer,
                           locals.digits[0] + 1);
        *(uint8_t *)(*(int *)(value_low + 0x20) + locals.digits[0] + 1) = 0x2e;
        bytes_copy_forward((uint8_t *)(*(int *)(value_low + 0x20) + locals.digits[0] + 2),
                           locals.end_pointer + locals.digits[0] + 1,
                           (exponent - locals.digits[0]) + -1);
        *(uint32_t *)(value_low + 0x3c) = locals.digits[0] + 1;
        *(uint32_t *)(value_low + 0x40) = exponent - locals.digits[0];
        if (*(int *)(value_low + 0x1c) <= (int)((exponent - locals.digits[0]) + -1))
            goto continue_formatting_next;
        exponent = (*(int *)(value_low + 0x1c) - exponent) + locals.digits[0] + 1;
    }
    *(int *)(value_low + 0x30) = exponent;
continue_formatting_next:
    if (*(int *)(value_low + 0xc) != 0x48) {
        return 0x48;
    }
    if (*(int *)(value_low + 4) != 0x4c) {
        return 0x4c;
    }
    exponent = *(int *)(value_low + 0x38) + *(int *)(value_low + 0x3c) +
               *(int *)(value_low + 0x2c) + *(int *)(value_low + 0x40) + *(int *)(value_low + 0x30);
    if (*(int *)(value_low + 0x18) <= exponent) {
        return 0;
    }
    value_low_next = *(int *)(value_low + 0x18) - exponent;
    *(uint32_t *)(value_low + 0x28) = value_low_next;
    return value_low_next;
}

/**
 * 计算浮点格式化所需的十进制数字与指数。
 */
static int format_float_decimal_digits(uint32_t value_low, uint32_t value_high, int *digits,
                                       int exponent_out, uint8_t *end_pointer)
{
    uint32_t right_low;
    uint32_t right_high;
    uint8_t formatting_flag;
    uint32_t formatting_value;
    uint8_t *formatting_value_next;
    int formatting_result;
    uint32_t value_high_next;
    int formatting_index;
    uint64_t right_low_next;
    uint64_t left_low;

    left_low = CONCAT44(value_high, value_low);
    formatting_value = soft_f64_compare_not_equal(value_low, value_high, 0, 0);
    right_high = k_runtime_formatting_data_saved;
    right_low = k_runtime_formatting_data_part;
    if (formatting_value == 0) {
        *end_pointer = '0';
        return 1;
    }
    if (exponent_out == 0) {
        return 0;
    }
    formatting_index = 0;
    if (0 < exponent_out + 1) {
        do {
            value_high_next = (uint32_t)(left_low >> 0x20);
            formatting_value = soft_f64_to_i32((uint32_t)left_low, value_high_next);
            end_pointer[formatting_index] = (char)formatting_value + '0';
            right_low_next = soft_i32_to_f64(formatting_value);
            left_low =
                soft_f64_subtract((uint32_t)left_low, value_high_next, (uint32_t)right_low_next,
                                  (uint32_t)(right_low_next >> 0x20));
            left_low = soft_f64_multiply((uint32_t)left_low, (uint32_t)(left_low >> 0x20),
                                         right_low, right_high);
            formatting_index = formatting_index + 1;
        } while (formatting_index < exponent_out + 1);
    }
    formatting_index = formatting_index + -1;
    if ((exponent_out - *digits) + -1 < 0x10) {
        formatting_value_next = end_pointer + formatting_index;
        if ((0xf < *digits + 1) ||
            (formatting_value_next = end_pointer + formatting_index, formatting_index < 0x10))
            goto continue_formatting;
        formatting_index = 0xf;
    }
    formatting_value_next = end_pointer + formatting_index;
continue_formatting:
    if ((char)*formatting_value_next < '5') {
        end_pointer[formatting_index] = '0';
        do {
            formatting_result = formatting_index;
            formatting_index = formatting_result + -1;
        } while (end_pointer[formatting_result + -1] == '0');
    } else {
        do {
            formatting_result = formatting_index;
            if (formatting_result == 0) {
                *end_pointer = '1';
                *digits = *digits + 1;
                return 1;
            }
            end_pointer[formatting_result] = '0';
            formatting_flag = end_pointer[formatting_result + -1] + '\x01';
            end_pointer[formatting_result + -1] = formatting_flag;
            formatting_index = formatting_result + -1;
        } while ('9' < (char)formatting_flag);
    }
    return formatting_result;
}

/**
 * 向原标准流接口输出单个字符。
 */
static uint32_t runtime_write_character(uint32_t character, int stream_handle)
{
    uint32_t formatting_value;
    uint32_t formatting_result;

    if ((stream_handle == g_runtime_formatting_state) ||
        (formatting_result = 0xffffffff, stream_handle == g_runtime_formatting_state_next)) {
        formatting_value = runtime_stream_write_hook();
        formatting_result = 0xffffffff;
        if (0 < (int)formatting_value) {
            formatting_result = character;
        }
    }
    return formatting_result;
}
