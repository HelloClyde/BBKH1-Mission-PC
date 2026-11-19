#include "recovered.h"

uint game_83c65048(int *param_1,int *param_2,int *param_3,int param_4)

{
  uint *puVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint *puVar9;
  uint uVar10;
  uint uVar11;
  ulonglong uVar12;
  ulonglong uVar13;

  uVar12 = game_83c68dc0(param_1[2],param_1[3],param_2[2],param_2[3]);
  uVar3 = game_83c69380((uint)uVar12,(uint)(uVar12 >> 0x20),DAT_83c78898,DAT_83c7889c);
  uVar5 = DAT_83c7889c;
  if (uVar3 == 0) {
    uVar12 = CONCAT44(DAT_83c7889c,DAT_83c78898);
  }
  else {
    iVar6 = param_4 << 1;
    if (2 < param_4) {
      iVar6 = param_4 + 3;
    }
    param_3[iVar6 * 2 + 2] = DAT_83c78898;
    param_3[iVar6 * 2 + 3] = uVar5;
    while (1 < iVar6) {
      iVar4 = 1;
      iVar7 = iVar6;
      if (param_4 < iVar6) {
        iVar4 = iVar6 - param_4;
        iVar7 = param_4 + 1;
      }
      if (iVar4 < iVar7) {
        puVar9 = (uint *)(param_2 + (iVar7 + -1) * 2 + 2);
        iVar7 = iVar7 - iVar4;
        puVar1 = (uint *)(param_1 + iVar4 * 2);
        do {
          iVar7 = iVar7 + -1;
          uVar12 = game_83c68dc0(puVar1[2],puVar1[3],*puVar9,puVar9[1]);
          uVar12 = game_83c68ce0(param_3[iVar6 * 2 + 2],param_3[iVar6 * 2 + 3],(uint)uVar12,
                                (uint)(uVar12 >> 0x20));
          *(ulonglong *)(param_3 + iVar6 * 2 + 2) = uVar12;
          puVar9 = puVar9 + -2;
          puVar1 = puVar1 + 2;
        } while (iVar7 != 0);
      }
      uVar10 = param_3[iVar6 * 2 + 2];
      uVar11 = param_3[iVar6 * 2 + 3];
      uVar12 = game_83c68ce0(uVar10,uVar11,DAT_83c78890,DAT_83c78894);
      uVar12 = game_83c68d48((uint)uVar12,(uint)(uVar12 >> 0x20),DAT_83c78890,DAT_83c78894);
      uVar3 = (uint)(uVar12 >> 0x20);
      uVar5 = game_83c694a0((uint)uVar12,uVar3,uVar10,uVar11);
      if (0 < (int)uVar5) {
        uVar12 = game_83c68d48((uint)uVar12,uVar3,DAT_83c78880,DAT_83c78884);
      }
      uVar8 = (uint)(uVar12 >> 0x20);
      uVar13 = game_83c68d48(uVar10,uVar11,(uint)uVar12,uVar8);
      uVar3 = DAT_83c7888c;
      uVar5 = DAT_83c78888;
      *(ulonglong *)(param_3 + iVar6 * 2 + 2) = uVar13;
      uVar12 = game_83c68dc0((uint)uVar12,uVar8,uVar5,uVar3);
      *(ulonglong *)(param_3 + (iVar6 + -1) * 2 + 2) = uVar12;
      iVar6 = iVar6 + -1;
    }
    uVar5 = game_83c69380(param_3[4],param_3[5],DAT_83c78898,DAT_83c7889c);
    if (uVar5 == 0) {
      piVar2 = param_3;
      if (0 < param_4) {
        do {
          param_4 = param_4 + -1;
          piVar2[4] = piVar2[6];
          piVar2[5] = piVar2[7];
          piVar2 = piVar2 + 2;
        } while (param_4 != 0);
      }
      iVar6 = *param_1 + *param_2 + -1;
    }
    else {
      iVar6 = *param_1 + *param_2;
    }
    uVar5 = param_1[2];
    uVar3 = param_1[3];
    uVar10 = param_2[2];
    uVar11 = param_2[3];
    *param_3 = iVar6;
    uVar12 = game_83c68dc0(uVar5,uVar3,uVar10,uVar11);
  }
  *(ulonglong *)(param_3 + 2) = uVar12;
  return (uint)uVar12;
}
