#include "recovered.h"

uint game_83c011f4(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x4e) * 5;
  *(short *)(param_1 + 0x58) = *(short *)(param_1 + 0x38) + (short)uVar1;
  return uVar1;
}
