#include "recovered.h"

uint game_83c64e5c(int param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  ulonglong uVar9;

  uVar4 = DAT_83c7889c;
  uVar3 = DAT_83c78898;
  uVar7 = *(uint *)(param_1 + 8);
  uVar8 = *(uint *)(param_1 + 0xc);
  uVar1 = game_83c69380(uVar7,uVar8,DAT_83c78898,DAT_83c7889c);
  if (uVar1 == 0) {
    game_83c6343c((uint *)param_2,(uint *)param_3,param_4);
    uVar3 = *(uint *)(param_3 + 8);
    uVar4 = *(uint *)(param_3 + 0xc);
LAB_83c64f8c:
    uVar9 = game_83c698b0(uVar3,uVar4);
  }
  else {
    uVar5 = *(uint *)(param_2 + 8);
    uVar6 = *(uint *)(param_2 + 0xc);
    uVar1 = game_83c69380(uVar5,uVar6,uVar3,uVar4);
    if (uVar1 == 0) {
      uVar3 = game_83c6343c((uint *)param_1,(uint *)param_3,param_4);
      return uVar3;
    }
    uVar1 = game_83c69410(uVar7,uVar8,uVar5,uVar6);
    if (uVar1 == 0) {
      iVar2 = game_83c63258((int *)param_1,(int *)param_2,param_4);
      if (iVar2 != 1) {
        if (iVar2 != -1) {
          *(uint *)(param_3 + 8) = uVar3;
          *(uint *)(param_3 + 0xc) = uVar4;
          return param_3;
        }
        game_83c64820((int *)param_2,(int *)param_1,(int *)param_3,param_4);
        goto LAB_83c64f84;
      }
      game_83c64820((int *)param_1,(int *)param_2,(int *)param_3,param_4);
    }
    else {
      iVar2 = game_83c63258((int *)param_1,(int *)param_2,param_4);
      if (iVar2 < 1) {
        game_83c644e8((int *)param_2,(int *)param_1,(int *)param_3,param_4);
LAB_83c64f84:
        uVar3 = *(uint *)(param_2 + 8);
        uVar4 = *(uint *)(param_2 + 0xc);
        goto LAB_83c64f8c;
      }
      game_83c644e8((int *)param_1,(int *)param_2,(int *)param_3,param_4);
    }
    uVar9 = *(ulonglong *)(param_1 + 8);
  }
  *(ulonglong *)(param_3 + 8) = uVar9;
  return (uint)uVar9;
}
