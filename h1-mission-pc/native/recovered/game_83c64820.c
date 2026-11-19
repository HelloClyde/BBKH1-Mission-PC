#include "recovered.h"

uint game_83c64820(int *param_1,int *param_2,int *param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  uint *puVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint *puVar13;
  ulonglong uVar14;

  *param_3 = *param_1;
  uVar3 = DAT_83c7889c;
  uVar4 = DAT_83c78898;
  if (*param_1 == *param_2) {
    param_3[param_4 * 2 + 2] = DAT_83c78898;
    param_3[param_4 * 2 + 3] = uVar3;
    param_3[param_4 * 2 + 4] = uVar4;
    param_3[param_4 * 2 + 5] = uVar3;
    iVar10 = param_4;
  }
  else {
    iVar10 = *param_1 - *param_2;
    if (param_4 < iVar10) {
      uVar4 = game_83c6343c((uint *)param_1,(uint *)param_3,param_4);
      return uVar4;
    }
    iVar10 = param_4 - iVar10;
    uVar11 = param_2[(iVar10 + 1) * 2 + 2];
    uVar12 = param_2[(iVar10 + 1) * 2 + 3];
    uVar2 = game_83c694a0(uVar11,uVar12,DAT_83c78898,DAT_83c7889c);
    uVar3 = DAT_83c7889c;
    uVar4 = DAT_83c78898;
    if ((int)uVar2 < 1) {
      param_3[param_4 * 2 + 2] = DAT_83c78898;
      param_3[param_4 * 2 + 3] = uVar3;
      param_3[param_4 * 2 + 4] = uVar4;
      param_3[param_4 * 2 + 5] = uVar3;
    }
    else {
      uVar14 = game_83c68d48(DAT_83c78880,DAT_83c78884,uVar11,uVar12);
      iVar9 = DAT_83c788ac;
      param_3[param_4 * 2 + 2] = DAT_83c788a8;
      param_3[param_4 * 2 + 3] = iVar9;
      *(ulonglong *)(param_3 + param_4 * 2 + 4) = uVar14;
    }
  }
  iVar9 = param_4;
  iVar5 = param_4;
  if (0 < iVar10) {
    puVar13 = (uint *)(param_2 + iVar10 * 2 + 2);
    puVar8 = (uint *)(param_1 + param_4 * 2 + 2);
    iVar7 = param_4 << 3;
    do {
      uVar14 = game_83c68d48(*puVar8,puVar8[1],*puVar13,puVar13[1]);
      uVar14 = game_83c68ce0(*(uint *)((int)param_3 + iVar7 + 8),
                            *(uint *)((int)param_3 + iVar7 + 0xc),(uint)uVar14,
                            (uint)(uVar14 >> 0x20));
      uVar3 = DAT_83c7889c;
      uVar4 = DAT_83c78898;
      uVar2 = (uint)(uVar14 >> 0x20);
      *(ulonglong *)((int)param_3 + iVar7 + 8) = uVar14;
      uVar3 = game_83c695c0((uint)uVar14,uVar2,uVar4,uVar3);
      uVar4 = DAT_83c7889c;
      if ((int)uVar3 < 0) {
        uVar14 = game_83c68ce0((uint)uVar14,uVar2,DAT_83c78880,DAT_83c78884);
        *(ulonglong *)((int)param_3 + iVar7 + 8) = uVar14;
        iVar7 = DAT_83c788ac;
        param_3[(iVar5 + -1) * 2 + 2] = DAT_83c788a8;
        param_3[(iVar5 + -1) * 2 + 3] = iVar7;
      }
      else {
        param_3[(iVar5 + -1) * 2 + 2] = DAT_83c78898;
        param_3[(iVar5 + -1) * 2 + 3] = uVar4;
      }
      iVar10 = iVar10 + -1;
      iVar5 = iVar5 + -1;
      iVar7 = iVar5 * 8;
      iVar9 = iVar9 + -1;
      puVar8 = puVar8 + -2;
      puVar13 = puVar13 + -2;
    } while (0 < iVar10);
  }
  uVar3 = DAT_83c78884;
  uVar4 = DAT_83c78880;
  if (0 < iVar9) {
    puVar8 = (uint *)(param_1 + iVar9 * 2 + 2);
    iVar10 = iVar5 << 3;
    do {
      uVar14 = game_83c68ce0(*(uint *)((int)param_3 + iVar10 + 8),
                            *(uint *)((int)param_3 + iVar10 + 0xc),*puVar8,puVar8[1]);
      uVar11 = DAT_83c7889c;
      uVar2 = DAT_83c78898;
      uVar12 = (uint)(uVar14 >> 0x20);
      *(ulonglong *)((int)param_3 + iVar10 + 8) = uVar14;
      uVar11 = game_83c695c0((uint)uVar14,uVar12,uVar2,uVar11);
      uVar2 = DAT_83c7889c;
      if ((int)uVar11 < 0) {
        uVar14 = game_83c68ce0((uint)uVar14,uVar12,uVar4,uVar3);
        iVar1 = DAT_83c788ac;
        iVar7 = DAT_83c788a8;
        *(ulonglong *)((int)param_3 + iVar10 + 8) = uVar14;
        param_3[(iVar5 + -1) * 2 + 2] = iVar7;
        param_3[(iVar5 + -1) * 2 + 3] = iVar1;
      }
      else {
        param_3[(iVar5 + -1) * 2 + 2] = DAT_83c78898;
        param_3[(iVar5 + -1) * 2 + 3] = uVar2;
      }
      iVar5 = iVar5 + -1;
      iVar10 = iVar5 * 8;
      iVar9 = iVar9 + -1;
      puVar8 = puVar8 + -2;
    } while (0 < iVar9);
  }
  iVar10 = 1;
  puVar8 = (uint *)(param_3 + 4);
  while (uVar4 = game_83c69380(*puVar8,puVar8[1],DAT_83c78898,DAT_83c7889c), uVar4 == 0) {
    iVar10 = iVar10 + 1;
    puVar8 = puVar8 + 2;
  }
  *param_3 = (*param_3 - iVar10) + 1;
  iVar9 = 1;
  piVar6 = param_3 + 4;
  for (; iVar10 <= param_4 + 1; iVar10 = iVar10 + 1) {
    iVar5 = param_3[iVar10 * 2 + 3];
    *piVar6 = param_3[iVar10 * 2 + 2];
    piVar6[1] = iVar5;
    iVar9 = iVar9 + 1;
    piVar6 = piVar6 + 2;
  }
  uVar4 = iVar9 * 8;
  if (iVar9 <= param_4) {
    puVar8 = (uint *)(param_3 + iVar9 * 2);
    do {
      uVar3 = DAT_83c7889c;
      iVar9 = iVar9 + 1;
      uVar4 = (uint)(param_4 < iVar9);
      puVar8[2] = DAT_83c78898;
      puVar8[3] = uVar3;
      puVar8 = puVar8 + 2;
    } while (uVar4 == 0);
  }
  return uVar4;
}
