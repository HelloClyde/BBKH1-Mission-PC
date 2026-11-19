#include "recovered.h"

uint game_83c06d10(int param_1)

{
  uint uVar1;

  *(ushort *)(param_1 + 0x62) = *(ushort *)(param_1 + 0x1c) >> 2;
  uVar1 = *(ushort *)(param_1 + 0x1c) / 6;
  *(short *)(param_1 + 0x60) = (short)uVar1;
  return uVar1;
}
