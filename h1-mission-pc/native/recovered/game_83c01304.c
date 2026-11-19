#include "recovered.h"

uint game_83c01304(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x3c) + (uint)*(ushort *)(param_1 + 0x5a);
  *(short *)(param_1 + 0x5c) = (short)uVar1;
  return uVar1;
}
