#include "recovered.h"

short game_83c11bd8(short param_1,ushort *param_2)

{
  uint uVar1;
  short sVar2;

  sVar2 = 0;
  uVar1 = 0;
  do {
    if ((&DAT_83caa9b0)[uVar1 * 0xd4] == param_1) {
      *param_2 = (ushort)uVar1;
      sVar2 = sVar2 + 1;
    }
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0x32);
  return sVar2;
}
