#include "recovered.h"

uint game_83c00d8c(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x5a) * 7;
  *(short *)(param_1 + 0x5e) = *(short *)(param_1 + 0x3e) + (short)uVar1;
  return uVar1;
}
