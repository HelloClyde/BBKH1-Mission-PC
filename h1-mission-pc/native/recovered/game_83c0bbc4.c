#include "recovered.h"

uint game_83c0bbc4(void)

{
  int iVar1;
  uint uVar2;

  uVar2 = 0;
  iVar1 = 0;
  do {
    game_83c510ac((uchar *)(&DAT_83cdc910 + uVar2 * 0xe + iVar1 * 0x10),'\0',0x5c);
    uVar2 = uVar2 + 1 & 0xff;
    iVar1 = uVar2 << 1;
  } while (uVar2 < 0x14);
  return 0;
}
