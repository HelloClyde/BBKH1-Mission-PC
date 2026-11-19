#include "recovered.h"

uint game_83c01064(int param_1)

{
  uint uVar1;

  uVar1 = (uint)*(ushort *)(param_1 + 0x44);
  if (uVar1 < 7) {
    *(short *)(param_1 + 0x46) = *(short *)(param_1 + 0x26) + (short)(uVar1 * 3);
    return uVar1 * 3;
  }
  if (uVar1 == 7) {
    uVar1 = *(ushort *)(param_1 + 0x26) + 0x16;
  }
  else if (uVar1 == 8) {
    uVar1 = *(ushort *)(param_1 + 0x26) + 0x1b;
  }
  else {
    if (uVar1 != 9) {
      if (uVar1 != 10) {
        return 10;
      }
      uVar1 = *(ushort *)(param_1 + 0x26) + 0x22;
      *(short *)(param_1 + 0x46) = (short)uVar1;
      return uVar1;
    }
    uVar1 = *(ushort *)(param_1 + 0x26) + 0x21;
  }
  *(short *)(param_1 + 0x46) = (short)uVar1;
  return uVar1;
}
