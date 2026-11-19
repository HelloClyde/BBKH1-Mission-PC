#include "recovered.h"

uint game_83c6416c(uint param_1,uint param_2,uint *param_3,int param_4)

{
  _Alignas(16) byte native_locals[64];
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  ulonglong *puVar8;
  int iVar9;
  ulonglong uVar10;
  ulonglong uVar11;


  uVar10 = CONCAT44(param_2,param_1);
  uVar3 = game_83c69380(param_1,param_2,DAT_83c78898,DAT_83c7889c);
  uVar2 = DAT_83c7889c;
  uVar5 = DAT_83c78898;
  if (uVar3 == 0) {
    param_3[2] = DAT_83c78898;
    param_3[3] = uVar2;
  }
  else {
    uVar3 = game_83c694a0(param_1,param_2,DAT_83c78898,DAT_83c7889c);
    uVar2 = DAT_83c788ac;
    uVar5 = DAT_83c788a4;
    if ((int)uVar3 < 1) {
      param_3[2] = DAT_83c788a8;
      param_3[3] = uVar2;
      uVar10 = game_83c698b0(param_1,param_2);
    }
    else {
      param_3[2] = DAT_83c788a0;
      param_3[3] = uVar5;
    }
    uVar4 = game_83c697d0(DAT_83c788a0,DAT_83c788a4);
    uVar6 = DAT_83c7888c;
    uVar3 = DAT_83c78888;
    uVar2 = DAT_83c78884;
    uVar5 = DAT_83c78880;
    while( true ) {
      uVar7 = (uint)(uVar10 >> 0x20);
      *param_3 = uVar4;
      uVar4 = game_83c69530((uint)uVar10,uVar7,uVar5,uVar2);
      if ((int)uVar4 < 0) break;
      uVar10 = game_83c68dc0((uint)uVar10,uVar7,uVar3,uVar6);
      uVar11 = game_83c696e0(*param_3);
      uVar11 = game_83c68ce0((uint)uVar11,(uint)(uVar11 >> 0x20),DAT_83c788a0,DAT_83c788a4);
      uVar4 = game_83c697d0((uint)uVar11,(uint)(uVar11 >> 0x20));
    }
    while( true ) {
      uVar6 = (uint)(uVar10 >> 0x20);
      uVar3 = game_83c695c0((uint)uVar10,uVar6,DAT_83c788a0,DAT_83c788a4);
      if (-1 < (int)uVar3) break;
      uVar10 = game_83c68dc0((uint)uVar10,uVar6,uVar5,uVar2);
      uVar11 = game_83c696e0(*param_3);
      uVar11 = game_83c68d48((uint)uVar11,(uint)(uVar11 >> 0x20),DAT_83c788a0,DAT_83c788a4);
      uVar3 = game_83c697d0((uint)uVar11,(uint)(uVar11 >> 0x20));
      *param_3 = uVar3;
    }
    (*(int *)(native_locals+0)) = param_4;
    if (4 < param_4) {
      (*(int *)(native_locals+0)) = 4;
    }
    iVar9 = 1;
    if (0 < (*(int *)(native_locals+0))) {
      puVar8 = (ulonglong *)(param_3 + 4);
      iVar9 = (*(int *)(native_locals+0));
      do {
        uVar7 = (uint)(uVar10 >> 0x20);
        uVar4 = (uint)uVar10;
        uVar10 = game_83c68ce0(uVar4,uVar7,DAT_83c788e0,DAT_83c788e4);
        uVar10 = game_83c68d48((uint)uVar10,(uint)(uVar10 >> 0x20),DAT_83c788e0,DAT_83c788e4);
        uVar6 = (uint)(uVar10 >> 0x20);
        uVar3 = game_83c694a0((uint)uVar10,uVar6,uVar4,uVar7);
        iVar9 = iVar9 + -1;
        if (0 < (int)uVar3) {
          uVar10 = game_83c68d48((uint)uVar10,uVar6,DAT_83c788a0,DAT_83c788a4);
        }
        *puVar8 = uVar10;
        uVar10 = game_83c68d48(uVar4,uVar7,(uint)uVar10,(uint)(uVar10 >> 0x20));
        uVar10 = game_83c68dc0((uint)uVar10,(uint)(uVar10 >> 0x20),uVar5,uVar2);
        puVar8 = puVar8 + 1;
      } while (iVar9 != 0);
      iVar9 = (*(int *)(native_locals+0)) + 1;
    }
    uVar5 = iVar9 * 8;
    if (iVar9 <= param_4) {
      puVar1 = param_3 + iVar9 * 2;
      do {
        uVar2 = DAT_83c7889c;
        iVar9 = iVar9 + 1;
        uVar5 = (uint)(param_4 < iVar9);
        puVar1[2] = DAT_83c78898;
        puVar1[3] = uVar2;
        puVar1 = puVar1 + 2;
      } while (uVar5 == 0);
    }
  }
  return uVar5;
}
