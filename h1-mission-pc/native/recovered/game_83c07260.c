#include "recovered.h"

uint game_83c07260(int param_1,uint param_2)

{
  uint uVar1;

  uVar1 = (uint)((ulonglong)((longlong)(int)(param_2 & 0xffff) * 0x66666667) >> 0x21);
  *(uint *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + uVar1;
  *(uint *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + uVar1;
  uVar1 = game_83c00778(param_1);
  return uVar1;
}
