#include "recovered.h"

uint * game_83c67fa0(uint *param_1,uint *param_2,uint *param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;

  uVar6 = *param_1;
  puVar5 = param_1;
  if ((1 < uVar6) && (uVar3 = *param_2, puVar5 = param_2, 1 < uVar3)) {
    if (uVar6 == 4) {
      puVar5 = param_1;
      if (((uVar3 ^ 4) == 0) && (puVar5 = (uint *)&DAT_83c79030, param_1[1] == param_2[1])) {
        puVar5 = param_1;
      }
    }
    else {
      puVar5 = param_2;
      if ((uVar3 ^ 4) != 0) {
        if (uVar3 == 2) {
          puVar5 = param_1;
          if ((uVar6 ^ 2) == 0) {
            *param_3 = uVar6;
            param_3[1] = param_1[1];
            param_3[2] = param_1[2];
            param_3[3] = param_1[3];
            param_3[1] = param_1[1] & param_2[1];
            puVar5 = param_3;
          }
        }
        else {
          puVar5 = param_2;
          if ((uVar6 ^ 2) != 0) {
            uVar7 = param_1[2];
            uVar6 = param_2[2];
            uVar3 = param_1[3];
            iVar2 = uVar7 - uVar6;
            if (iVar2 < 0) {
              iVar2 = -iVar2;
            }
            uVar8 = param_2[3];
            if (iVar2 < 0x20) {
              bVar1 = (int)uVar7 < (int)uVar6;
              uVar4 = uVar6;
              if ((int)uVar7 > (int)uVar6) {
                iVar2 = uVar7 - uVar6;
                do {
                  iVar2 = iVar2 + -1;
                  uVar8 = uVar8 & 1 | uVar8 >> 1;
                } while (iVar2 != 0);
                bVar1 = false;
                uVar4 = uVar7;
              }
              uVar6 = uVar7;
              if (bVar1) {
                iVar2 = uVar4 - uVar7;
                do {
                  iVar2 = iVar2 + -1;
                  uVar3 = uVar3 & 1 | uVar3 >> 1;
                  uVar6 = uVar4;
                } while (iVar2 != 0);
              }
            }
            else if ((int)uVar7 <= (int)uVar6) {
              uVar3 = 0;
            }
            else {
              uVar8 = 0;
              uVar6 = uVar7;
            }
            uVar7 = param_1[1];
            if (uVar7 == param_2[1]) {
              uVar3 = uVar3 + uVar8;
              param_3[1] = uVar7;
              param_3[2] = uVar6;
              param_3[3] = uVar3;
            }
            else {
              uVar4 = uVar8 - uVar3;
              if (uVar7 == 0) {
                uVar4 = uVar3 - uVar8;
              }
              if ((int)uVar4 < 0) {
                param_3[1] = 1;
                param_3[2] = uVar6;
                param_3[3] = -uVar4;
              }
              else {
                param_3[2] = uVar6;
                param_3[3] = uVar4;
                param_3[1] = 0;
              }
              uVar3 = param_3[3];
              if (uVar3 - 1 < 0x3fffffff) {
                uVar6 = param_3[2];
                do {
                  uVar3 = uVar3 * 2;
                  uVar6 = uVar6 - 1;
                } while (uVar3 - 1 < 0x3fffffff);
                param_3[2] = uVar6;
                param_3[3] = uVar3;
              }
            }
            *param_3 = 3;
            puVar5 = param_3;
            if ((int)uVar3 < 0) {
              param_3[3] = uVar3 & 1 | uVar3 >> 1;
              param_3[2] = param_3[2] + 1;
            }
          }
        }
      }
    }
  }
  return puVar5;
}
