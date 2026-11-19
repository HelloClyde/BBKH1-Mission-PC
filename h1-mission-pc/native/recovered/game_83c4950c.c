#include "recovered.h"

uint game_83c4950c(short param_1)

{
  uint uVar1;
  uint uVar2;

  uVar1 = 0;
  while( true ) {
    uVar2 = uVar1 + 1 & 0xff;
    if ((&DAT_83caa792)[uVar1 * 2] == 0) {
      return 0xff;
    }
    if ((&DAT_83caa792)[uVar1 * 2] == param_1) break;
    uVar1 = uVar2;
    if (0x13 < uVar2) {
      return 0xff;
    }
  }
  return uVar1;
}
