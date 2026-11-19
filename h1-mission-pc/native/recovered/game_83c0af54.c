#include "recovered.h"

uint game_83c0af54(uint param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;

  uVar2 = param_1 & 0xffff;
  bVar1 = (&DAT_83cdc924)[uVar2 * 0x5c];
  uVar3 = 0;
  if (bVar1 == 1) {
    uVar3 = game_83c0aff8(uVar2);
  }
  else if (bVar1 < 2) {
    if (bVar1 == 0) {
      game_83c0b458(uVar2);
      uVar3 = 0;
    }
  }
  else if ((bVar1 != 3) && (bVar1 == 5)) {
    uVar3 = game_83c0b1e0(uVar2);
  }
  return uVar3;
}
