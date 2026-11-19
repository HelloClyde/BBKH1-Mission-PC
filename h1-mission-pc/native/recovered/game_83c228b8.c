#include "recovered.h"

uint game_83c228b8(short param_1)

{
  uint uVar1;
  undefined2 *puVar2;

  puVar2 = (undefined2 *)(param_1 * 4 + DAT_83cc106c);
  puVar2[1] = DAT_83c793de;
  *puVar2 = 0xffff;
  uVar1 = (uint)DAT_83cc1066;
  DAT_83c793de = param_1;
  DAT_83cc1066 = (short)(uVar1 - 1);
  return uVar1 - 1;
}
