#include "recovered.h"

uint game_83c163bc(short param_1)

{
  uint uVar1;
  uint uVar2;

  uVar2 = 0;
  uVar1 = 0;
  do {
    if (*(short *)((int)&DAT_83cc56a0 + uVar1) == param_1) {
      if ((&DAT_83cc56a3)[uVar1] == '\x03') {
        return 3;
      }
      (&DAT_83cc56a2)[uVar1] = 1;
      game_83c0735c(-0x7c3399e0,(&DAT_83cc56a3)[uVar1]);
    }
    uVar2 = uVar2 + 1 & 0xff;
    uVar1 = uVar2 << 4;
  } while (uVar2 < 0x28);
  return uVar1;
}
