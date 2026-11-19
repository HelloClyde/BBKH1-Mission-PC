#include "recovered.h"

uint game_83c2ed10(ushort param_1,short param_2,short param_3,ushort param_4,uint param_5)

{
  _Alignas(16) byte native_locals[72];
  uchar *puVar1;
  uint uVar2;
  uchar *argument0;
  int *piVar3;
  ushort uVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  short sVar10;
  short sVar11;
  ushort *puVar12;
  ushort *puVar13;
  uint uVar14;






  puVar1 = (uchar *)game_83c1d918((uint)param_1);
  uVar2 = 0;
  if (puVar1 != (uchar *)0x0) {
    game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),puVar1,0xc);
    uVar2 = 0;
    if ((*(ushort *)(native_locals+8)) < 0x65) {
      uVar2 = 0;
      if ((*(ushort *)(native_locals+10)) < 0x65) {
        puVar12 = (ushort *)(puVar1 + 0xc);
        uVar4 = 0;
        puVar13 = puVar12;
        if (param_4 != 0) {
          do {
            uVar4 = uVar4 + 1;
            puVar12 = puVar12 + (uint)*puVar12 * 10 + 1;
            puVar13 = puVar12;
          } while (uVar4 < param_4);
        }
        for (; uVar4 < (*(ushort *)(native_locals+8)); uVar4 = uVar4 + 1) {
          puVar12 = puVar12 + (uint)*puVar12 * 10 + 1;
        }
        puVar1 = (uchar *)(*h1_gui->api_860)((uint)(*(ushort *)(native_locals+10)) << 1);
        uVar2 = 0;
        if (puVar1 != (uchar *)0x0) {
          game_83c510d4(puVar1,(uchar *)puVar12,(uint)(*(ushort *)(native_locals+10)) << 1);
          uVar2 = (uint)*puVar13;
          argument0 = puVar1;
          if (uVar2 != 0) {
            argument0 = (uchar *)(*h1_gui->api_860)(uVar2 * 0x14);
            if (argument0 == (uchar *)0x0) {
LAB_83c2f0b8:
              (*h1_gui->api_864)((uint)puVar1);
              return 0;
            }
            game_83c510d4(argument0,(uchar *)(puVar13 + 1),uVar2 * 0x14);
            uVar14 = 1;
            if (uVar2 != 0) {
              iVar7 = -1;
              do {
                iVar7 = uVar2 + iVar7;
                piVar3 = (int *)(argument0 + iVar7 * 0x14);
                uVar8 = (uint)(*(ushort *)(native_locals+0));
                iVar6 = *piVar3 + -100;
                if ((((iVar6 <= (int)uVar8) &&
                     (uVar9 = (uint)(*(ushort *)(native_locals+2)), -1 < *piVar3 + piVar3[2] + -100)) &&
                    (piVar3[1] + -100 <= (int)uVar9)) && (-1 < piVar3[1] + piVar3[3] + -100)) {
                  sVar11 = 0;
                  if (iVar6 < 0) {
                    sVar11 = 100 - (short)*piVar3;
                  }
                  sVar10 = 0;
                  if (*(int *)(argument0 + iVar7 * 0x14 + 4) + -100 < 0) {
                    sVar10 = 100 - *(short *)(argument0 + iVar7 * 0x14 + 4);
                  }
                  puVar12 = (ushort *)(argument0 + iVar7 * 0x14);
                  if ((int)uVar8 < *(int *)puVar12 + *(int *)(puVar12 + 4) + -100) {
                    uVar4 = (ushort)(((uVar8 - *puVar12) + 100) * 0x10000 >> 0x10);
                  }
                  else {
                    uVar4 = puVar12[4];
                  }
                  if ((int)uVar9 <
                      *(int *)(argument0 + iVar7 * 0x14 + 4) +
                      *(int *)(argument0 + iVar7 * 0x14 + 0xc) + -100) {
                    sVar5 = (short)(((uVar9 - *(ushort *)(argument0 + iVar7 * 0x14 + 4)) + 100) *
                                    0x10000 >> 0x10);
                  }
                  else {
                    sVar5 = *(short *)(argument0 + iVar7 * 0x14 + 0xc);
                  }
                  uVar8 = game_83c1c9b0((uint)*(ushort *)
                                              (puVar1 + *(int *)(argument0 + iVar7 * 0x14 + 0x10) *
                                                        2),uVar4 - sVar11,sVar5 - sVar10,0,param_2,
                                       param_3,param_5,1);
                  if (uVar8 == 0) {
                    (*h1_gui->api_864)((uint)puVar1);
                    puVar1 = argument0;
                    goto LAB_83c2f0b8;
                  }
                }
                uVar14 = uVar14 + 1 & 0xffff;
                iVar7 = -uVar14;
              } while (uVar14 <= uVar2);
            }
            (*h1_gui->api_864)((uint)puVar1);
          }
          (*h1_gui->api_864)((uint)argument0);
          uVar2 = (uint)(*(ushort *)(native_locals+8)) * ((*(ushort *)(native_locals+6)) / 100) & 0xffff;
        }
      }
    }
  }
  return uVar2;
}
