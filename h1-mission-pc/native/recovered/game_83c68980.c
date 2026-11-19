#include "recovered.h"

uint * game_83c68980(uint *param_1,uint *param_2,uint *param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;

  uVar4 = *param_1;
  puVar7 = param_1;
  if ((1 < uVar4) && (uVar3 = *param_2, puVar7 = param_2, 1 < uVar3)) {
    if (uVar4 == 4) {
      puVar7 = param_1;
      if (((uVar3 ^ 4) == 0) && (puVar7 = (uint *)&DAT_83c79040, param_1[1] == param_2[1])) {
        puVar7 = param_1;
      }
    }
    else {
      puVar7 = param_2;
      if ((uVar3 ^ 4) != 0) {
        if (uVar3 == 2) {
          puVar7 = param_1;
          if ((uVar4 ^ 2) == 0) {
            *param_3 = uVar4;
            param_3[1] = param_1[1];
            param_3[2] = param_1[2];
            param_3[3] = param_1[3];
            param_3[4] = param_1[4];
            param_3[5] = param_1[5];
            param_3[1] = param_1[1] & param_2[1];
            puVar7 = param_3;
          }
        }
        else {
          puVar7 = param_2;
          if ((uVar4 ^ 2) != 0) {
            uVar11 = param_1[2];
            uVar4 = param_2[2];
            uVar10 = param_1[4];
            uVar3 = param_1[5];
            iVar2 = uVar11 - uVar4;
            if (iVar2 < 0) {
              iVar2 = -iVar2;
            }
            uVar8 = param_2[4];
            uVar9 = param_2[5];
            if (iVar2 < 0x40) {
              bVar1 = (int)uVar11 < (int)uVar4;
              uVar5 = uVar4;
              if ((int)uVar11 > (int)uVar4) {
                iVar2 = uVar11 - uVar4;
                do {
                  uVar4 = uVar9 << 0x1f;
                  uVar9 = uVar9 >> 1;
                  iVar2 = iVar2 + -1;
                  uVar8 = uVar8 & 1 | uVar8 >> 1 | uVar4;
                } while (iVar2 != 0);
                bVar1 = false;
                uVar5 = uVar11;
              }
              uVar4 = uVar11;
              if (bVar1) {
                iVar2 = uVar5 - uVar11;
                do {
                  uVar4 = uVar3 << 0x1f;
                  uVar3 = uVar3 >> 1;
                  iVar2 = iVar2 + -1;
                  uVar10 = uVar10 & 1 | uVar10 >> 1 | uVar4;
                  uVar4 = uVar5;
                } while (iVar2 != 0);
              }
            }
            else if ((int)uVar11 <= (int)uVar4) {
              uVar10 = 0;
              uVar3 = 0;
            }
            else {
              uVar8 = 0;
              uVar9 = 0;
              uVar4 = uVar11;
            }
            uVar11 = param_1[1];
            if (uVar11 == param_2[1]) {
              param_3[1] = uVar11;
              param_3[2] = uVar4;
              param_3[4] = uVar10 + uVar8;
              param_3[5] = uVar3 + uVar9 + (uint)(uVar10 + uVar8 < uVar8);
            }
            else {
              uVar5 = uVar8 - uVar10;
              uVar6 = (uVar9 - uVar3) - (uint)(uVar8 < uVar10);
              if (uVar11 == 0) {
                uVar5 = uVar10 - uVar8;
                uVar6 = (uVar3 - uVar9) - (uint)(uVar10 < uVar8);
              }
              if ((int)uVar6 < 0) {
                param_3[1] = 1;
                param_3[2] = uVar4;
                param_3[4] = -uVar5;
                param_3[5] = -(uint)(-uVar5 != 0) - uVar6;
              }
              else {
                param_3[2] = uVar4;
                param_3[4] = uVar5;
                param_3[5] = uVar6;
                param_3[1] = 0;
              }
              uVar10 = param_3[4];
              uVar4 = param_3[5];
              uVar3 = (uVar4 - 1) + (uint)(uVar10 != 0);
              if (uVar3 < 0x10000000) {
                if (uVar3 != 0xfffffff) goto LAB_83c68ba0;
                uVar11 = uVar10 >> 0x1f;
                uVar3 = uVar10;
                while (uVar3 != 0) {
                  while( true ) {
                    uVar4 = uVar4 << 1 | uVar11;
                    uVar10 = uVar3 * 2;
                    uVar11 = (uVar4 - 1) + (uint)(uVar10 != 0);
                    param_3[2] = param_3[2] - 1;
                    param_3[4] = uVar10;
                    param_3[5] = uVar4;
                    if (0xfffffff < uVar11) goto LAB_83c68bfc;
                    if (uVar11 == 0xfffffff) break;
LAB_83c68ba0:
                    uVar11 = uVar10 >> 0x1f;
                    uVar3 = uVar10;
                  }
                  uVar11 = (uVar3 & 0x7fffffff) >> 0x1e;
                  uVar3 = uVar10;
                }
              }
            }
LAB_83c68bfc:
            *param_3 = 3;
            puVar7 = param_3;
            if (0x1fffffff < param_3[5]) {
              param_3[4] = param_3[4] & 1 | param_3[4] >> 1 | param_3[5] << 0x1f;
              param_3[5] = param_3[5] >> 1;
              param_3[2] = param_3[2] + 1;
            }
          }
        }
      }
    }
  }
  return puVar7;
}
