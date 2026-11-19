#include "recovered.h"

uint game_83c3deb0(uint param_1,uint param_2,short param_3)

{
  byte bVar1;
  uint in_v0;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;

  iVar8 = (int)param_3;
  if (iVar8 != 0) {
    DAT_83c794ac = (*h1_gui->api_8f4)(0x83cdf7e0,param_2);
    in_v0 = 0;
    if (DAT_83c794ac != 0) {
      DAT_83c794a4 = (*h1_gui->api_8f4)(0x83cdf7f0,param_1);
      iVar5 = 0;
      if (DAT_83c794a4 == 0) {
        in_v0 = (*h1_gui->api_8f8)(DAT_83c794ac,param_2);
      }
      else {
        in_v0 = (uint)(short)DAT_83cdf7f4;
        uVar2 = (uint)DAT_83cdf7f4;
        iVar7 = 0;
        if (0 < (int)in_v0) {
          uVar3 = (uint)DAT_83cdf7f2;
          do {
            iVar6 = 0;
            if (0 < (int)(uVar3 << 0x10)) {
              do {
                iVar4 = (iVar6 + 1) * 0x10000;
                bVar1 = *(byte *)(DAT_83c794a4 + iVar5);
                iVar6 = iVar4 >> 0x10;
                *(byte *)(DAT_83c794a4 + iVar5) = bVar1 - (char)((int)((uint)bVar1 * iVar8) >> 7);
                bVar1 = *(byte *)(DAT_83c794a4 + iVar5 + 1);
                *(byte *)(DAT_83c794a4 + iVar5 + 1) =
                     bVar1 - (char)((int)((uint)bVar1 * iVar8) >> 7);
                bVar1 = *(byte *)(DAT_83c794a4 + iVar5 + 2);
                *(byte *)(DAT_83c794a4 + iVar5 + 2) =
                     bVar1 - (char)((int)((uint)bVar1 * iVar8) >> 7);
                uVar3 = (uint)DAT_83cdf7f2;
                iVar5 = iVar5 + (uint)(DAT_83cdf7fa >> 3);
              } while (iVar4 < (int)(uVar3 << 0x10));
              uVar2 = (uint)DAT_83cdf7f4;
            }
            iVar6 = (iVar7 + 1) * 0x10000;
            iVar7 = iVar6 >> 0x10;
          } while (iVar6 < (int)(uVar2 << 0x10));
          in_v0 = 0;
        }
      }
    }
  }
  return in_v0;
}
