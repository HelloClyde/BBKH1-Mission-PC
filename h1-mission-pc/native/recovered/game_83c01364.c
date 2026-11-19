#include "recovered.h"

uint game_83c01364(int param_1)

{
  uint uVar1;

  uVar1 = ((uint)*(ushort *)(param_1 + 0x26) + (uint)*(ushort *)(param_1 + 0x44)) * 3;
  *(short *)(param_1 + 0x46) = (short)uVar1;
  return uVar1;
}
