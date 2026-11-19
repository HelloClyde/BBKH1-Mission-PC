#include "recovered.h"

uint game_83c32e7c(uint param_1,int param_2)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_2 + 10000);
  if (uVar1 < 500) {
    game_83c510d4((uchar *)(param_2 + uVar1 * 0x14),(uchar *)param_1,0x14);
    *(undefined1 *)((uint)*(ushort *)(param_2 + 10000) * 0x14 + param_2 + 0xe) = 1;
    *(short *)(param_2 + 10000) = *(short *)(param_2 + 10000) + 1;
  }
  return (uint)(uVar1 < 500);
}
