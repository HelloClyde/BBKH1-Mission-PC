#include "recovered.h"

uint game_83c32f00(uint param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;

  uVar2 = param_1 & 0xffff;
  uVar3 = *(ushort *)(param_2 + 10000) - 1;
  bVar1 = uVar2 < *(ushort *)(param_2 + 10000);
  if (bVar1) {
    *(ushort *)(param_2 + 10000) = uVar3;
    game_83c510d4((uchar *)(param_2 + uVar2 * 0x14),(uchar *)(param_2 + (uint)uVar3 * 0x14),0x14);
    game_83c510ac((uchar *)(param_2 + (uint)*(ushort *)(param_2 + 10000) * 0x14),'\0',0x14);
    *(undefined1 *)((uint)*(ushort *)(param_2 + 10000) * 0x14 + param_2 + 0xe) = 0;
  }
  return (uint)bVar1;
}
