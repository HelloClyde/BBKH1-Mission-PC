#include "recovered.h"

uint game_83c011bc(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x4e) * 5;
  *(short *)(param_1 + 0x54) = *(short *)(param_1 + 0x34) + (short)uVar1;
  return uVar1;
}
