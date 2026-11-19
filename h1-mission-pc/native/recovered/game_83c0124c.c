#include "recovered.h"

uint game_83c0124c(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x42) + (uint)*(ushort *)(param_1 + 0x5a);
  *(short *)(param_1 + 0x62) = (short)uVar1;
  return uVar1;
}
