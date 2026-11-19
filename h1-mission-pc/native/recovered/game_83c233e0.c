#include "recovered.h"

int game_83c233e0(short *param_1)

{
  short sVar1;
  uint uVar2;
  uchar *puVar3;
  int iVar4;
  int iVar5;

  if (DAT_83c793d8 != '\0') {
    DAT_83c793d8 = DAT_83c793d8 + -1;
    iVar4 = 0;
    if (DAT_83c7944e != 0) {
      do {
        sVar1 = *(short *)(iVar4 * 2 + DAT_83c79410);
        uVar2 = game_83c2355c(sVar1);
        if (uVar2 != 0) {
          puVar3 = (uchar *)(DAT_83c79410 + iVar4 * 2);
          game_83c510d4(puVar3,puVar3 + 2,((uint)DAT_83c7944e - iVar4) * 2 + -2);
          DAT_83c7944e = DAT_83c7944e - 1;
          return (int)sVar1;
        }
        iVar4 = (iVar4 + 1) * 0x10000 >> 0x10;
      } while (iVar4 < (int)(uint)DAT_83c7944e);
    }
  }
  iVar5 = (int)*param_1;
  iVar4 = iVar5;
  if (iVar5 < (int)(uint)DAT_83c79446) {
    do {
      iVar4 = iVar4 + 1;
      sVar1 = *(short *)(iVar5 * 2 + DAT_83c79418);
      uVar2 = game_83c2355c(sVar1);
      iVar5 = iVar4 * 0x10000 >> 0x10;
      if (uVar2 != 0) {
        *param_1 = (short)iVar4;
        return (int)sVar1;
      }
      *(short *)((uint)DAT_83c7944e * 2 + DAT_83c79410) = sVar1;
      DAT_83c7944e = DAT_83c7944e + 1;
    } while (iVar5 < (int)(uint)DAT_83c79446);
  }
  return -1;
}
