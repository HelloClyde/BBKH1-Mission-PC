#include "recovered.h"

uint game_83c071a4(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x22) * 2 +
          ((int)((uint)*(ushort *)(param_1 + 0x38) * 3) >> 1) + 200;
  *(short *)(param_1 + 0x6e) = (short)uVar1;
  return uVar1;
}
