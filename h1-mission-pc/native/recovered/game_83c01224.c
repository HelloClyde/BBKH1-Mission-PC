#include "recovered.h"

uint game_83c01224(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x3e) + (uint)*(ushort *)(param_1 + 0x5a);
  *(short *)(param_1 + 0x5e) = (short)uVar1;
  return uVar1;
}
