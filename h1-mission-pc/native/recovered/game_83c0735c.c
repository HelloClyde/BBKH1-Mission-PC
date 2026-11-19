#include "recovered.h"

uint game_83c0735c(int param_1,char param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;

  uVar1 = (int)((uint)*(ushort *)(param_1 + 0x38) + (uint)*(ushort *)(param_1 + 0x3a)) >> 1;
  if (uVar1 == 0) {
    trap(7);
  }
  iVar2 = game_83c67de0((uint)*(ushort *)(param_1 + 0x38) - (uint)*(ushort *)(param_1 + 0x3a));
  if (iVar2 + 1 == 0) {
    trap(7);
  }
  uVar3 = (int)(1 / uVar1) / (iVar2 + 1) & 0xffff;
  uVar1 = uVar3 >> 1;
  if (param_2 == '\x02') {
    *(uint *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + uVar1;
    *(uint *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + uVar1;
  }
  else if (param_2 == '\x03') {
    uVar1 = (uVar3 << 3) / 10;
    *(uint *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + uVar1;
    *(uint *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + uVar1;
  }
  uVar1 = game_83c00778(param_1);
  return uVar1;
}
