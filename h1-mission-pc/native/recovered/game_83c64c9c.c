#include "recovered.h"

uint game_83c64c9c(int param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  uint *puVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;

  uVar1 = DAT_83c7889c;
  uVar4 = DAT_83c78898;
  uVar9 = *(uint *)(param_1 + 8);
  uVar10 = *(uint *)(param_1 + 0xc);
  uVar2 = game_83c69380(uVar9,uVar10,DAT_83c78898,DAT_83c7889c);
  puVar6 = (uint *)param_2;
  if (uVar2 == 0) {
LAB_83c64e48:
    uVar4 = game_83c6343c(puVar6,(uint *)param_3,param_4);
    return uVar4;
  }
  uVar7 = *(uint *)(param_2 + 8);
  uVar8 = *(uint *)(param_2 + 0xc);
  uVar2 = game_83c69380(uVar7,uVar8,uVar4,uVar1);
  puVar6 = (uint *)param_1;
  if (uVar2 == 0) goto LAB_83c64e48;
  uVar2 = game_83c69380(uVar9,uVar10,uVar7,uVar8);
  if (uVar2 == 0) {
    iVar3 = game_83c63258((int *)param_1,(int *)param_2,param_4);
    if (iVar3 < 1) {
      game_83c644e8((int *)param_2,(int *)param_1,(int *)param_3,param_4);
LAB_83c64dc8:
      uVar4 = *(uint *)(param_2 + 8);
      uVar5 = *(undefined4 *)(param_2 + 0xc);
      goto LAB_83c64d74;
    }
    game_83c644e8((int *)param_1,(int *)param_2,(int *)param_3,param_4);
  }
  else {
    iVar3 = game_83c63258((int *)param_1,(int *)param_2,param_4);
    if (iVar3 != 1) {
      if (iVar3 != -1) {
        *(uint *)(param_3 + 8) = uVar4;
        *(uint *)(param_3 + 0xc) = uVar1;
        return param_3;
      }
      game_83c64820((int *)param_2,(int *)param_1,(int *)param_3,param_4);
      goto LAB_83c64dc8;
    }
    game_83c64820((int *)param_1,(int *)param_2,(int *)param_3,param_4);
  }
  uVar4 = *(uint *)(param_1 + 8);
  uVar5 = *(undefined4 *)(param_1 + 0xc);
LAB_83c64d74:
  *(uint *)(param_3 + 8) = uVar4;
  *(undefined4 *)(param_3 + 0xc) = uVar5;
  return uVar4;
}
