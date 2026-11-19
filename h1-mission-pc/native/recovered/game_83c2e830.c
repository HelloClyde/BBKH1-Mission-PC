#include "recovered.h"

uint game_83c2e830(void)

{
  uchar *puVar1;
  int iVar2;
  uint uVar3;

  uVar3 = 0;
  iVar2 = 0;
  do {
    game_83c510ac((uchar *)(&DAT_83cdc910 + uVar3 * 0xe + iVar2 * 0x10),'\0',0x5c);
    uVar3 = uVar3 + 1 & 0xffff;
    iVar2 = uVar3 << 1;
  } while (uVar3 < 0x14);
  uVar3 = 0;
  iVar2 = 0;
  do {
    game_83c510ac((uchar *)(&DAT_83caa9b0 + uVar3 * 0x54 + iVar2 * 0x40),'\0',0x1a8);
    uVar3 = uVar3 + 1 & 0xffff;
    iVar2 = uVar3 << 1;
  } while (uVar3 < 0x32);
  puVar1 = game_83c510ac(&DAT_83c79fd0,'\0',12000);
  return (uint)puVar1;
}
