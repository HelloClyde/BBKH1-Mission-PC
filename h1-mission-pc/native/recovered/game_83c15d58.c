#include "recovered.h"

uint game_83c15d58(int *param_1)

{
  uint uVar1;

  uVar1 = 0x10;
  if ((*param_1 == 0x10) && (uVar1 = (uint)DAT_83cc1050, uVar1 == *(ushort *)(param_1 + 1))) {
    uVar1 = game_83c15970();
  }
  return uVar1;
}
