#include "recovered.h"

uint game_83c37aac(short param_1,uchar param_2)

{
  uint uVar1;

  uVar1 = 0;
  do {
    if ((&DAT_83cc6620)[uVar1 * 0x3ec] == param_1) {
      if (4 < uVar1) {
        return uVar1 * 0x40;
      }
      (&DAT_83cc66a8)[uVar1 * 0x7d8] = param_2;
      DAT_83c79440 = 1;
      return uVar1 * 0x7d8;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 5);
  return 0;
}
