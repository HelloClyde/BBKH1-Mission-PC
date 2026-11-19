#include "recovered.h"

uint game_83c11c88(void)

{
  int iVar1;
  uint uVar2;

  uVar2 = 0;
  iVar1 = 0;
  do {
    game_83c510ac((uchar *)(&DAT_83caa9b0 + uVar2 * 0x54 + iVar1 * 0x40),'\0',0x1a8);
    uVar2 = uVar2 + 1 & 0xffff;
    iVar1 = uVar2 << 1;
  } while (uVar2 < 0x32);
  return 0;
}
