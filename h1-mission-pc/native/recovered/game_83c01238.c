#include "recovered.h"

uint game_83c01238(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x40) + (uint)*(ushort *)(param_1 + 0x5a);
  *(short *)(param_1 + 0x60) = (short)uVar1;
  return uVar1;
}
