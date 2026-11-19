#include "recovered.h"

uint game_83c356a4(short param_1,uchar param_2)

{
  uint uVar1;
  uint uVar2;

  uVar2 = 0;
  uVar1 = 0;
  do {
    if ((&DAT_83cdc910)[uVar2 * 0xe + uVar1 * 0x10] == param_1) {
      if (0x13 < uVar2) {
        return uVar2 * 2;
      }
      (&DAT_83cdc920)[uVar2 * 0x5c] = param_2;
      uVar1 = game_83c2e9f0();
      return uVar1;
    }
    uVar2 = uVar2 + 1 & 0xff;
    uVar1 = uVar2 << 1;
  } while (uVar2 < 0x14);
  return uVar1;
}
