#include "recovered.h"

uint game_83c1c53c(int param_1,short param_2)

{
  int iVar1;
  uint uVar2;

  uVar2 = 0;
  do {
    iVar1 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xff;
    if (*(short *)(iVar1 + param_1) == param_2) {
      return 0;
    }
  } while (uVar2 < 0x11);
  return 1;
}
