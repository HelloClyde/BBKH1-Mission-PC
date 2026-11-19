#include "recovered.h"

uint game_83c4bb58(int param_1,short param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;

  uVar1 = game_83c1dff4((uint)(ushort)param_2);
  uVar4 = 0;
  if ((uVar1 != 0) &&
     ((uint)*(ushort *)((param_3 & 0xff) * 4 + param_1 + 0xba) == (uint)(ushort)param_2)) {
    uVar2 = game_83c4ae8c(param_1 + 0xb8,0x33,param_3 & 0xff,param_2,1);
    uVar4 = 0;
    if (uVar2 != 0) {
      DAT_83c79488 = 1;
      iVar3 = DAT_83cc6624 + (uint)*(ushort *)(uVar1 + 0x1c) * 0x32;
      DAT_83cc6624 = 999999999;
      if (iVar3 < 1000000000) {
        DAT_83cc6624 = iVar3;
      }
      uVar4 = 1;
    }
  }
  return uVar4;
}
