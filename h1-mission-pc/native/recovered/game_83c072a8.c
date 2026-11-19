#include "recovered.h"

uint game_83c072a8(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;

  uVar1 = game_83c67e00();
  if (*(ushort *)(param_1 + 0x38) == 0) {
    trap(7);
  }
  iVar2 = game_83c67de0((int)uVar1 %
                       (int)(((uint)*(ushort *)(param_2 + 10) * 10) /
                             (uint)*(ushort *)(param_1 + 0x38) + 1));
  uVar1 = iVar2 + 5U & 0xffff;
  *(uint *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + uVar1;
  *(uint *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + uVar1;
  uVar1 = game_83c00778(param_1);
  return uVar1;
}
