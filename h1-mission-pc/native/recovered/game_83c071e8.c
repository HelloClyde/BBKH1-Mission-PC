#include "recovered.h"

uint game_83c071e8(int param_1,int param_2)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x4c) + (uint)*(ushort *)(param_2 + 0x16);
  if (uVar1 == 0) {
    trap(7);
  }
  return ((uint)*(ushort *)(param_1 + 0x4c) * 100) / uVar1 & 0xffff;
}
