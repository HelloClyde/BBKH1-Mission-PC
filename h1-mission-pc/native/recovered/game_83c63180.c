#include "recovered.h"

uint game_83c63180(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;

  iVar7 = 1;
  if (0 < param_3) {
    iVar1 = 8;
    do {
      uVar5 = *(uint *)(iVar1 + param_2 + 8);
      uVar6 = *(uint *)(iVar1 + param_2 + 0xc);
      uVar3 = *(uint *)(iVar1 + param_1 + 8);
      uVar4 = *(uint *)(iVar1 + param_1 + 0xc);
      iVar7 = iVar7 + 1;
      uVar2 = game_83c69380(uVar3,uVar4,uVar5,uVar6);
      if (uVar2 != 0) {
        uVar2 = game_83c694a0(uVar3,uVar4,uVar5,uVar6);
        if (0 < (int)uVar2) {
          return 1;
        }
        return 0xffffffff;
      }
      iVar1 = iVar7 * 8;
    } while (iVar7 <= param_3);
  }
  return 0;
}
