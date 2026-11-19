#include "recovered.h"

uint game_83c0bac0(void)

{
  int iVar1;
  uint uVar2;

  uVar2 = 1;
  iVar1 = 0x40;
  do {
    iVar1 = iVar1 * 4 + uVar2 * -5;
    if (((&DAT_83cc6620)[iVar1 * 4] != 0) && ((&DAT_83cc6623)[iVar1 * 8] == '\x02')) {
      game_83c09d58(uVar2);
    }
    uVar2 = uVar2 + 1 & 0xff;
    iVar1 = uVar2 << 6;
  } while (uVar2 < 5);
  return 1;
}
