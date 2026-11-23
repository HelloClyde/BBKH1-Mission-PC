#include "platform/text_encoding.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t gbk_unicode[126 * 190];
static int map_checked;

/** Load the same portable table as the font renderer, without a system codec dependency. */
static void load_map(void)
{
    if (map_checked) return;
    map_checked = 1;
    FILE *file = fopen("data/fonts/gbk-unicode.bin", "rb");
    unsigned char header[8];
    if (file) {
        if (fread(header, 1, 8, file) != 8 || memcmp(header, "H1GM\1\0\0\0", 8) ||
            fread(gbk_unicode, 2, 126 * 190, file) != 126 * 190 || fgetc(file) != EOF)
            memset(gbk_unicode, 0, sizeof(gbk_unicode));
        fclose(file);
    }
}

char *mission_gbk_to_utf8(const char *text)
{
    load_map();
    size_t length = strlen(text);
    if (length > (SIZE_MAX - 1) / 3) return NULL;
    char *result = malloc(length * 3 + 1);
    if (!result) return NULL;
    char *out = result;
    const unsigned char *input = (const unsigned char *)text;
    while (*input) {
        unsigned code = *input++;
        if (code >= 128) {
            unsigned trail = *input;
            if (code >= 0x81 && code <= 0xfe && trail >= 0x40 && trail <= 0xfe && trail != 0x7f) {
                code = gbk_unicode[(code - 0x81) * 190 + trail - (trail < 0x7f ? 0x40 : 0x41)];
                ++input;
                if (!code) code = '?';
            } else code = '?';
        }
        if (code >= 0x800) { *out++ = 0xe0 | (code >> 12); *out++ = 0x80 | ((code >> 6) & 63); }
        else if (code >= 128) *out++ = 0xc0 | (code >> 6);
        *out++ = code < 128 ? code : 0x80 | (code & 63);
    }
    *out = 0;
    return result;
}

/** Reject overlong, surrogate and truncated sequences without reading past the terminator. */
static unsigned read_utf8(const unsigned char **position)
{
    const unsigned char *input = *position;
    unsigned first = *input++, code, count, minimum;
    if (first < 128) { *position = input; return first; }
    if (first >= 0xc2 && first <= 0xdf) { code = first & 31; count = 1; minimum = 128; }
    else if (first >= 0xe0 && first <= 0xef) { code = first & 15; count = 2; minimum = 0x800; }
    else if (first >= 0xf0 && first <= 0xf4) { code = first & 7; count = 3; minimum = 0x10000; }
    else { *position = input; return '?'; }
    for (unsigned index = 0; index < count; ++index) {
        if ((input[index] & 0xc0) != 0x80) { *position = input; return '?'; }
        code = code * 64 + (input[index] & 63);
    }
    *position = input + count;
    return code < minimum || code > 0x10ffff || (code >= 0xd800 && code <= 0xdfff) ? '?' : code;
}

char *mission_utf8_to_gbk(const char *text)
{
    load_map();
    /* GBK never needs more bytes than its valid UTF-8 input; invalid bytes become ?. */
    char *result = malloc(strlen(text) + 1);
    if (!result) return NULL;
    char *out = result;
    const unsigned char *input = (const unsigned char *)text;
    while (*input) {
        unsigned code = read_utf8(&input), pair = 0;
        if (code < 128) { *out++ = code; continue; }
        for (unsigned index = 0; index < 126 * 190; ++index)
            if (gbk_unicode[index] == code) { pair = index + 1; break; }
        if (!pair) *out++ = '?';
        else {
            --pair;
            *out++ = pair / 190 + 0x81;
            unsigned column = pair % 190;
            *out++ = column + (column < 63 ? 0x40 : 0x41);
        }
    }
    *out = 0;
    return result;
}
