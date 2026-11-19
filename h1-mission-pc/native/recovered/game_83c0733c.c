#include "recovered.h"

uint game_83c0733c(int param_1)

{
  uint uVar1;
  uint uVar2;

  uVar2 = *(uint *)(param_1 + 0x40) >> 1;
  uVar1 = *(int *)(param_1 + 0x3c) - uVar2;
  *(uint *)(param_1 + 0x3c) = uVar1;
  *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) - uVar2;
  return uVar1;
}
