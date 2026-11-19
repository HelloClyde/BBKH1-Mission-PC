#include "recovered.h"

uint game_83c011a0(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x4e) * 5;
  *(short *)(param_1 + 0x52) = *(short *)(param_1 + 0x32) + (short)uVar1;
  return uVar1;
}
