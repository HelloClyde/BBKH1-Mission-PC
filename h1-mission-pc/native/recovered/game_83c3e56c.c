#include "recovered.h"

uint game_83c3e56c(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;

  if (param_4 == 0) {
    DAT_83c794a8 = (*h1_gui->api_860)(0x3c0);
    (*h1_gui->api_87c)(DAT_83c794a8,0,0x3c0);
    param_4 = DAT_83c794a8;
  }
  uVar5 = 0;
  iVar6 = 0;
  iVar2 = 0;
  do {
    (*h1_gui->api_8a8)(uVar5,(int)*(short *)((undefined1 *)(iVar2 + param_4) + 2),
                       (uint)*(undefined1 *)(iVar2 + param_4),0x110,uVar5,0,param_1,param_1);
    iVar6 = (iVar6 + 1) * 0x10000 >> 0x10;
    uVar5 = (int)((uVar5 + *(byte *)(iVar2 + DAT_83c794a8)) * 0x10000) >> 0x10;
    iVar2 = iVar6 << 2;
    param_4 = DAT_83c794a8;
  } while ((int)uVar5 < 0x1e0);
  uVar5 = DAT_83c79564 - 1;
  DAT_83c79564 = (ushort)uVar5;
  if ((int)(uVar5 * 0x10000) < 1) {
    iVar2 = 0;
    iVar6 = 0;
    uVar5 = DAT_83c794a8;
    do {
      iVar3 = iVar6 * 4;
      *(undefined1 *)(iVar3 + uVar5) = 2;
      iVar4 = iVar3 + DAT_83c794a8;
      uVar1 = game_83c67e00();
      uVar5 = DAT_83c794a8;
      iVar2 = (int)((iVar2 + (uint)*(byte *)(iVar3 + DAT_83c794a8)) * 0x10000) >> 0x10;
      iVar6 = (iVar6 + 1) * 0x10000 >> 0x10;
      *(short *)(iVar4 + 2) =
           (short)uVar1 +
           ((short)((ulonglong)((longlong)(int)uVar1 * 0x55555556) >> 0x20) -
           (short)((int)uVar1 >> 0x1f)) * -3;
    } while (iVar2 < 0x1e0);
    uVar5 = 5;
    DAT_83c79564 = 5;
  }
  return uVar5;
}
