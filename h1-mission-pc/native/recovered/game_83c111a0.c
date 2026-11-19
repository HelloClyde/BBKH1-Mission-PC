#include "recovered.h"

uint game_83c111a0(uint param_1)

{
  uint uVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;

  uVar3 = param_1 & 0xffff;
  iVar4 = uVar3 * 0x1a8;
  if (((&DAT_83caa9b0)[uVar3 * 0xd4] != 0) &&
     (iVar5 = uVar3 * 4, (&DAT_83caa9c8)[uVar3 * 0xd4] != 0)) {
    iVar6 = 0x32;
    if (4 < uVar3) {
      iVar6 = 0xfa;
    }
    if (((byte)(&DAT_83cc0ef3)[iVar5] < 6) && ((byte)(&DAT_83cc0ef1)[iVar5] < 6)) {
      if ((byte)(&DAT_83caa9e2)[iVar4] < (byte)(&DAT_83cc0ef0)[iVar5]) {
        pbVar2 = &DAT_83cc0ef2 + iVar5;
        uVar1 = *pbVar2 - 1;
        if (*pbVar2 != 0) {
          *pbVar2 = (byte)uVar1;
          return uVar1;
        }
        (&DAT_83caa9e2)[iVar4] = (&DAT_83caa9e2)[iVar4] + 1;
        *pbVar2 = 0;
      }
    }
    else {
      if ((&DAT_83caa9e2)[iVar4] != '\x01') {
        (&DAT_83caa9e2)[iVar4] = 1;
        (&DAT_83cc0ef2)[iVar5] = 0x78;
      }
      (&DAT_83cc0ef1)[iVar5] = 0;
      (&DAT_83cc0ef3)[iVar5] = 0;
    }
    uVar3 = iVar6 * (0xb - *(ushort *)(&DAT_83caa9c2 + uVar3 * 0x1a8) / 10);
    if (uVar3 == 0) {
      trap(7);
    }
    if ((int)(uint)DAT_83c79454 % (int)uVar3 == 0) {
      (&DAT_83cc0ef3)[iVar5] = 0;
      (&DAT_83cc0ef1)[iVar5] = 0;
    }
    return uVar3;
  }
  uVar3 = uVar3 * 4;
  (&DAT_83cc0ef3)[uVar3] = 0;
  (&DAT_83cc0ef1)[uVar3] = 0;
  return uVar3;
}
