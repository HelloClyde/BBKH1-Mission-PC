#include "recovered.h"

uint game_83c644e8(int *param_1,int *param_2,int *param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  uint *puVar10;
  int iVar11;
  ulonglong uVar12;

  *param_3 = *param_1;
  uVar3 = DAT_83c7889c;
  iVar11 = (param_4 + *param_2) - *param_1;
  iVar8 = param_4 + 1;
  if (iVar11 < 1) {
    uVar3 = game_83c6343c((uint *)param_1,(uint *)param_3,param_4);
  }
  else {
    iVar6 = iVar8 * 8;
    param_3[iVar8 * 2 + 2] = DAT_83c78898;
    param_3[iVar8 * 2 + 3] = uVar3;
    puVar10 = (uint *)(param_2 + iVar11 * 2 + 2);
    puVar9 = (uint *)(param_1 + param_4 * 2 + 2);
    iVar7 = param_4;
    do {
      uVar12 = game_83c68ce0(*puVar9,puVar9[1],*puVar10,puVar10[1]);
      uVar12 = game_83c68ce0(*(uint *)((int)param_3 + iVar6 + 8),
                            *(uint *)((int)param_3 + iVar6 + 0xc),(uint)uVar12,
                            (uint)(uVar12 >> 0x20));
      uVar1 = DAT_83c78884;
      uVar3 = DAT_83c78880;
      uVar4 = (uint)(uVar12 >> 0x20);
      *(ulonglong *)((int)param_3 + iVar6 + 8) = uVar12;
      uVar1 = game_83c69530((uint)uVar12,uVar4,uVar3,uVar1);
      uVar3 = DAT_83c7889c;
      if ((int)uVar1 < 0) {
        param_3[(iVar8 + -1) * 2 + 2] = DAT_83c78898;
        param_3[(iVar8 + -1) * 2 + 3] = uVar3;
      }
      else {
        uVar12 = game_83c68d48((uint)uVar12,uVar4,DAT_83c78880,DAT_83c78884);
        *(ulonglong *)((int)param_3 + iVar6 + 8) = uVar12;
        uVar3 = DAT_83c788a4;
        param_3[(iVar8 + -1) * 2 + 2] = DAT_83c788a0;
        param_3[(iVar8 + -1) * 2 + 3] = uVar3;
      }
      uVar1 = DAT_83c788a4;
      uVar3 = DAT_83c788a0;
      iVar11 = iVar11 + -1;
      iVar8 = iVar8 + -1;
      iVar6 = iVar8 * 8;
      iVar7 = iVar7 + -1;
      puVar9 = puVar9 + -2;
      puVar10 = puVar10 + -2;
    } while (0 < iVar11);
    if (0 < iVar7) {
      puVar9 = (uint *)(param_1 + iVar7 * 2 + 2);
      do {
        uVar12 = game_83c68ce0(*(uint *)((int)param_3 + iVar6 + 8),
                              *(uint *)((int)param_3 + iVar6 + 0xc),*puVar9,puVar9[1]);
        uVar2 = DAT_83c78884;
        uVar4 = DAT_83c78880;
        uVar5 = (uint)(uVar12 >> 0x20);
        *(ulonglong *)((int)param_3 + iVar6 + 8) = uVar12;
        uVar2 = game_83c69530((uint)uVar12,uVar5,uVar4,uVar2);
        uVar4 = DAT_83c7889c;
        if ((int)uVar2 < 0) {
          param_3[(iVar8 + -1) * 2 + 2] = DAT_83c78898;
          param_3[(iVar8 + -1) * 2 + 3] = uVar4;
        }
        else {
          uVar12 = game_83c68d48((uint)uVar12,uVar5,DAT_83c78880,DAT_83c78884);
          *(ulonglong *)((int)param_3 + iVar6 + 8) = uVar12;
          param_3[(iVar8 + -1) * 2 + 2] = uVar3;
          param_3[(iVar8 + -1) * 2 + 3] = uVar1;
        }
        iVar8 = iVar8 + -1;
        iVar6 = iVar8 * 8;
        iVar7 = iVar7 + -1;
        puVar9 = puVar9 + -2;
      } while (0 < iVar7);
    }
    uVar3 = game_83c69380(param_3[4],param_3[5],DAT_83c78898,DAT_83c7889c);
    if (uVar3 == 0) {
      uVar3 = 0;
      if (0 < param_4) {
        do {
          uVar3 = param_3[6];
          param_4 = param_4 + -1;
          param_3[4] = uVar3;
          param_3[5] = param_3[7];
          param_3 = param_3 + 2;
        } while (param_4 != 0);
      }
    }
    else {
      uVar12 = game_83c696e0(*param_3);
      uVar12 = game_83c68ce0((uint)uVar12,(uint)(uVar12 >> 0x20),DAT_83c788a0,DAT_83c788a4);
      uVar3 = game_83c697d0((uint)uVar12,(uint)(uVar12 >> 0x20));
      *param_3 = uVar3;
    }
  }
  return uVar3;
}
