#include "recovered.h"

uint game_83c0ad44(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;

  uVar6 = 0;
  uVar5 = 0;
  iVar1 = 0;
  do {
    iVar1 = iVar1 * 0x10 + uVar5 * 0x15;
    if (((((&DAT_83caa9b0)[iVar1 * 4] != 0) && ((&DAT_83caa9c8)[iVar1 * 4] != 0)) &&
        (iVar3 = game_83c67de0((int)DAT_83cc66ce - (int)(short)(&DAT_83caa9f0)[iVar1 * 4]),
        iVar3 < 0x2bd)) &&
       (iVar1 = game_83c67de0((int)DAT_83cc66d0 - (int)(short)(&DAT_83caa9f2)[iVar1 * 4]),
       iVar1 < 0x191)) {
      uVar4 = game_83c0e870(uVar5);
      uVar6 = uVar6 | uVar4;
    }
    uVar5 = uVar5 + 1 & 0xffff;
    iVar1 = uVar5 << 1;
  } while (uVar5 < 5);
  uVar4 = ((uint)DAT_83c79454 * 10) % 0x32;
  uVar5 = uVar4 + 5;
  do {
    if (0x31 < uVar5) {
      return uVar6;
    }
    if ((((&DAT_83caa9b0)[uVar5 * 0xd4] != 0) && ((&DAT_83caa9c8)[uVar5 * 0xd4] != 0)) &&
       ((iVar1 = game_83c67de0((int)DAT_83cc66ce - (int)(short)(&DAT_83caa9f0)[uVar5 * 0xd4]),
        iVar1 < 0x2bd &&
        (iVar1 = game_83c67de0((int)DAT_83cc66d0 - (int)(short)(&DAT_83caa9f2)[uVar5 * 0xd4]),
        iVar1 < 0x191)))) {
      uVar2 = game_83c0e870(uVar5);
      uVar6 = uVar6 | uVar2;
    }
    uVar5 = uVar5 + 1 & 0xffff;
  } while (uVar5 < uVar4 + 0xf);
  return uVar6;
}
