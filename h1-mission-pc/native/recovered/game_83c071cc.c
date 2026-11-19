#include "recovered.h"

uint game_83c071cc(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x24) + (uint)(*(ushort *)(param_1 + 0x38) >> 1) + 200;
  *(short *)(param_1 + 0x70) = (short)uVar1;
  return uVar1;
}
