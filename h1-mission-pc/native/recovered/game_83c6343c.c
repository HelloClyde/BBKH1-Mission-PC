#include "recovered.h"

uint game_83c6343c(uint *param_1,uint *param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;

  uVar1 = *param_1;
  *param_2 = uVar1;
  iVar4 = 0;
  if (-1 < param_3) {
    iVar2 = 0;
    do {
      uVar3 = *(undefined4 *)((int)param_1 + iVar2 + 0xc);
      iVar4 = iVar4 + 1;
      uVar1 = (uint)(param_3 < iVar4);
      *(undefined4 *)((int)param_2 + iVar2 + 8) = *(undefined4 *)((int)param_1 + iVar2 + 8);
      *(undefined4 *)((int)param_2 + iVar2 + 0xc) = uVar3;
      iVar2 = iVar4 * 8;
    } while (uVar1 == 0);
  }
  return uVar1;
}
