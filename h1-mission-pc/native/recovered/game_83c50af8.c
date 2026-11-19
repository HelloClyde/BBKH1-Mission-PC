#include "recovered.h"

uint game_83c50af8(void)

{
  uint in_v0;
  uint uVar1;
  short in_v1;
  uint in_a0;
  short in_a1;
  short in_a2;
  short in_a3;
  uint uVar2;

  resource_draw_blended(in_a0,in_a1,in_a2,in_a3,in_v1,0,0,in_v0,1,0x3c);
  uVar2 = (uint)DAT_83c793f5;
  uVar1 = uVar2 << 2;
  do {
    if (*(short *)((int)&DAT_83caa792 + uVar1) == 0) {
      return uVar1;
    }
    uVar1 = game_83c484f4(*(short *)((int)&DAT_83caa792 + uVar1));
    if (uVar1 != 0) {
      (*h1_gui->api_914)((int)((DAT_83c6abbc + 5) * 0x10000) >> 0x10,
                         (int)(((uint)DAT_83c6abbe + (uVar2 - DAT_83c793f5) * 0xf + 5) * 0x10000) >>
                         0x10,uVar1,DAT_83c7949c,1);
    }
    uVar2 = uVar2 + 1 & 0xff;
    uVar1 = uVar2 << 2;
  } while (uVar2 < DAT_83c793f5 + 5);
  return uVar1;
}
