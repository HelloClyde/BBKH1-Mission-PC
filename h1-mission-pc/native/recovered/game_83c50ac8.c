#include "recovered.h"

uint game_83c50ac8(void)

{
  uint uVar1;
  uint uVar2;

  resource_draw_blended((uint)DAT_83c7943c,DAT_83c6abbc,DAT_83c6abbe,DAT_83c6abc0,DAT_83c6abc2,0,0,
               DAT_83c7949c,1,0x3c);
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
