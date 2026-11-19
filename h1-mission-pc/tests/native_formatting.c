#include "runtime/formatting.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;

/** 测试中的运行库异常直接终止，禁止把部分输出当作成功。 */
void native_trap(unsigned reason)
{
    fprintf(stderr, "Formatting trap %u\n", reason);
    exit(1);
}

/** 验证两个独立参数字的顺序、符号、宽度和指针传递。 */
int main(void)
{
    void *data = VirtualAlloc((void *)0x83c00000u, 0xe0000,
        MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (data != (void *)0x83c00000u)
        return 1;
    memcpy((void *)0x83c6a2d0u, game_initial_data, game_initial_data_size);
    struct FormatCase {
        const char *format;
        uint32_t first, second;
        const char *expected;
    } cases[] = {
        {"%u + %u", 12, 345, "12 + 345"},
        {"%d/%d", (uint32_t)-7, 42, "-7/42"},
        {"%04x:%02u", 0x2a, 9, "002a:09"},
        {"%s=%u", (uint32_t)(uintptr_t)"health", 1234, "health=1234"},
    };
    for (unsigned index = 0; index < sizeof(cases) / sizeof(cases[0]); ++index) {
        char output[128];
        int written = format_to_buffer((uint8_t *)output,
            (uint32_t)(uintptr_t)cases[index].format, cases[index].first, cases[index].second);
        if (strcmp(output, cases[index].expected) || written != (int)strlen(output)) {
            fprintf(stderr, "format %s: got '%s' (%d), expected '%s'\n",
                cases[index].format, output, written, cases[index].expected);
            return 1;
        }
    }
    VirtualFree(data, 0, MEM_RELEASE);
    puts("PASS formatting argument order, signed values, padding and string pointers");
    return 0;
}
