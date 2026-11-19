#include "recovered.h"

uint game_83c00e28(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x4e) * 2;
  *(short *)(param_1 + 0x50) = *(short *)(param_1 + 0x30) + (short)uVar1;
  return uVar1;
}
