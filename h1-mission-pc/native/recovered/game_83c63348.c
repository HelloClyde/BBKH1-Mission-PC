#include "recovered.h"

uint game_83c63348(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;

  uVar4 = *(uint *)(param_2 + 8);
  uVar5 = *(uint *)(param_2 + 0xc);
  uVar6 = *(uint *)(param_1 + 8);
  uVar7 = *(uint *)(param_1 + 0xc);
  uVar1 = game_83c694a0(uVar6,uVar7,uVar4,uVar5);
  uVar2 = 1;
  if ((int)uVar1 < 1) {
    uVar1 = game_83c695c0(uVar6,uVar7,uVar4,uVar5);
    uVar2 = 0xffffffff;
    if (-1 < (int)uVar1) {
      uVar1 = game_83c695c0(uVar6,uVar7,DAT_83c78898,DAT_83c7889c);
      piVar3 = (int *)param_2;
      if (-1 < (int)uVar1) {
        piVar3 = (int *)param_1;
        param_1 = param_2;
      }
      uVar2 = game_83c63258(piVar3,(int *)param_1,param_3);
    }
  }
  return uVar2;
}
