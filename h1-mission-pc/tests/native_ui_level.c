#include "game/ui/character_numbers.h"
#include "game/ui/hud.h"
#include "game/character/actor_record.h"
#include "compat/data_layout.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
static int captured_x, captured_y, calls;
static uint32_t captured_value;
static unsigned captured_width,captured_digits;
#define CHECK(test) do { if (!(test)) { fprintf(stderr,"FAIL level layout line %d: %s\n",__LINE__,#test); return 1; } } while(0)

/** 捕获生产绘制函数提交的真实数值和坐标；最终像素另由 Windows 游戏验收。 */
uint32_t hud_draw_number(short x, short y, uint32_t value, uint16_t resource, uint8_t width,
                         uint32_t reserved, uint8_t digits, uint8_t height, char fixed, uint32_t canvas)
{
    captured_x=x;captured_y=y;captured_value=value;captured_width=width;captured_digits=digits;++calls;
    return 0;
}

/** 用原生产常量表和真实角色记录检查等级落点，覆盖 256 被单字节截断的回归。 */
int main(void)
{
    void *data=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    CHECK(data==(void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);
    ActorRecord actor={0};
    for (unsigned level=1;level<=99;level+=49) {
        actor.level=level;
        character_draw_level_number((uint32_t)(uintptr_t)&actor,17,3);
        CHECK(captured_x==342 && captured_y==80 && captured_value==level);
        int last_digit_x=captured_x+(captured_digits-1)*captured_width;
        CHECK(last_digit_x==390 && last_digit_x>=86+250 && last_digit_x+captured_width<=86+326);
    }
    CHECK(calls==3);
    CHECK(k_ui_character_data_46==0 && (int16_t)k_ui_character_level_position==256);
    VirtualFree(data,0,MEM_RELEASE);
    puts("PASS real attribute level coordinates: x256 retained; levels1/50/99 remain inside right value field");
    return 0;
}
