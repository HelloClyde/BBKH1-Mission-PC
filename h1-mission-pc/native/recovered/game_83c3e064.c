#include "recovered.h"

uint game_83c3e064(short param_1,short param_2,uint param_3,short param_4)

{
  _Alignas(16) byte native_locals[64];
  byte bVar1;
  int in_v0;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;






  iVar12 = (int)param_1;
  iVar13 = (int)param_2;
  uVar4 = 0;
  if (((in_v0 != 0) && (uVar4 = DAT_83c794ac, DAT_83c794ac != 0)) && (param_4 != 0)) {
    uVar2 = (*h1_gui->api_994)((uint)(*(undefined1 (*)[2])(native_locals+0)),param_3);
    uVar4 = 0;
    if (uVar2 != 0) {
      iVar16 = 0;
      if (iVar13 < 0) {
        iVar16 = (int)-param_2;
        iVar13 = 0;
      }
      iVar15 = 0;
      if (iVar12 < 0) {
        iVar15 = (int)-param_1;
        iVar12 = 0;
      }
      uVar4 = (uint)DAT_83cdf7f4;
      iVar14 = iVar16;
      iVar17 = iVar13;
      if (iVar13 < (short)DAT_83cdf7f4) {
        do {
          if ((*(short *)(native_locals+4)) - iVar16 <= iVar17 - iVar13) break;
          uVar9 = (uint)DAT_83cdf7fa;
          uVar10 = (uint)DAT_83cdf7f2;
          iVar6 = iVar17 * DAT_83cdf7f6 + ((int)(iVar12 * uVar9) >> 3);
          iVar8 = iVar14 * (*(short *)(native_locals+6)) + iVar15 * (uint)((*(ushort *)(native_locals+10)) >> 3);
          iVar7 = iVar12;
          if (iVar12 < (short)DAT_83cdf7f2) {
            do {
              iVar11 = (iVar7 + 1) * 0x10000;
              iVar3 = iVar7 - iVar12;
              pbVar5 = (byte *)(uVar2 + iVar8);
              iVar7 = iVar11 >> 0x10;
              if ((*(short *)(native_locals+2)) - iVar15 <= iVar3) break;
              if (((*pbVar5 != 0xff) && (pbVar5[1] != 0)) && (pbVar5[2] != 0xff)) {
                bVar1 = *(byte *)(DAT_83c794a4 + iVar6);
                *(byte *)(DAT_83c794a4 + iVar6) =
                     bVar1 + (char)(((uint)*(byte *)(DAT_83c794ac + iVar6) - (uint)bVar1 & 0xffff) *
                                    (uint)*pbVar5 >> 8);
                bVar1 = *(byte *)(DAT_83c794a4 + iVar6 + 1);
                *(byte *)(DAT_83c794a4 + iVar6 + 1) =
                     bVar1 + (char)(((uint)*(byte *)(DAT_83c794ac + iVar6 + 1) - (uint)bVar1 &
                                    0xffff) * (uint)pbVar5[1] >> 8);
                bVar1 = *(byte *)(DAT_83c794a4 + iVar6 + 2);
                *(byte *)(DAT_83c794a4 + iVar6 + 2) =
                     bVar1 + (char)(((uint)*(byte *)(DAT_83c794ac + iVar6 + 2) - (uint)bVar1 &
                                    0xffff) * (uint)pbVar5[2] >> 8);
                uVar9 = (uint)DAT_83cdf7fa;
                uVar10 = (uint)DAT_83cdf7f2;
              }
              iVar8 = iVar8 + (uint)((*(ushort *)(native_locals+10)) >> 3);
              iVar6 = iVar6 + (uVar9 >> 3);
            } while (iVar11 < (int)(uVar10 << 0x10));
            uVar4 = (uint)DAT_83cdf7f4;
          }
          iVar7 = (iVar17 + 1) * 0x10000;
          iVar14 = iVar14 + 1;
          iVar17 = iVar7 >> 0x10;
        } while (iVar7 < (int)(uVar4 << 0x10));
      }
      uVar4 = (*h1_gui->api_998)(uVar2,param_3);
    }
  }
  return uVar4;
}
