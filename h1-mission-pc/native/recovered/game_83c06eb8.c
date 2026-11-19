#include "recovered.h"

uint game_83c06eb8(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x38) * 3;
  *(ushort *)(param_1 + 0x4c) =
       *(short *)(param_1 + 0x1e) + (short)uVar1 + (*(ushort *)(param_1 + 0x1c) >> 2);
  return uVar1;
}
