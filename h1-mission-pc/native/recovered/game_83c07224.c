#include "recovered.h"

uint game_83c07224(int param_1,int param_2)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_2 + 0xe) + (uint)*(ushort *)(param_1 + 0x58);
  if (uVar1 == 0) {
    trap(7);
  }
  return ((uint)*(ushort *)(param_2 + 0xe) * 100) / uVar1 & 0xffff;
}
