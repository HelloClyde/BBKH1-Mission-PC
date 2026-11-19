#include "recovered.h"

uint game_83c01274(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x2a) + (uint)*(ushort *)(param_1 + 0x44);
  *(short *)(param_1 + 0x4a) = (short)uVar1;
  return uVar1;
}
