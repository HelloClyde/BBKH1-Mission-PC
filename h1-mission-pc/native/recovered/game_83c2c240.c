#include "recovered.h"

uint game_83c2c240(short param_1,short param_2,ushort *param_3,ushort *param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  int iVar6;
  int iVar7;

  iVar7 = (int)param_1;
  iVar3 = iVar7 + 0x1f;
  if (-1 < iVar7) {
    iVar3 = iVar7;
  }
  iVar6 = (int)param_2;
  iVar2 = game_83c67de0((iVar7 + (iVar3 >> 5) * -0x20) * 0x10000 >> 0x10);
  iVar3 = iVar6 + 0xf;
  if (-1 < iVar6) {
    iVar3 = iVar6;
  }
  iVar3 = game_83c67de0((iVar6 + (iVar3 >> 4) * -0x10) * 0x10000 >> 0x10);
  if (iVar7 < 0) {
    iVar7 = (iVar7 + -0x1f) * 0x10000 >> 0x10;
  }
  iVar7 = iVar7 >> 5;
  if (iVar6 < 0) {
    iVar6 = (iVar6 + -0xf) * 0x10000 >> 0x10;
  }
  bVar1 = (&DAT_83c6bb94)[(short)iVar3 * 0x20 + (int)(short)iVar2];
  iVar6 = iVar6 >> 4;
  uVar5 = (ushort)iVar6;
  if (bVar1 == 2) {
    uVar4 = iVar6 * 0x20000 - 0x10000;
    uVar5 = (ushort)(uVar4 >> 0x10);
  }
  else if (bVar1 < 3) {
    uVar4 = iVar7 - 1;
    if (bVar1 == 1) {
      uVar4 = uVar4 * 0x10000;
      iVar7 = (int)uVar4 >> 0x10;
      uVar5 = (ushort)((uint)(iVar6 << 0x11) >> 0x10);
    }
  }
  else {
    uVar4 = iVar6 << 0x11;
    if (bVar1 != 3) {
      uVar4 = iVar6 * 0x20000;
      if (bVar1 != 4) goto LAB_83c2c310;
      uVar4 = uVar4 + 0x10000;
    }
    uVar5 = (ushort)(uVar4 >> 0x10);
  }
LAB_83c2c310:
  *param_3 = (ushort)iVar7;
  *param_4 = uVar5;
  return uVar4;
}
