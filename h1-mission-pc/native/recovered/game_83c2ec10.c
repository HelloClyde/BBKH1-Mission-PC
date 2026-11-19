#include "recovered.h"

uint game_83c2ec10(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;

  iVar3 = (uint)DAT_83c7943e * 0x7d8;
  if (((&DAT_83cc66ca)[iVar3] & 0x10) != 0) {
    if ('\0' < (char)(&DAT_83cc66cb)[iVar3]) {
      (&DAT_83cc66cb)[iVar3] = (&DAT_83cc66cb)[iVar3] + -1;
      return 0;
    }
    (&DAT_83cc66cb)[iVar3] = 10;
    (&DAT_83cc66ca)[iVar3] = 1;
    (&DAT_83cc66a9)[iVar3] = 0;
  }
  uVar1 = game_83c2cf9c();
  uVar1 = game_83c2c5e0(0,(char)uVar1);
  if ((&DAT_83cc66a0)[(uint)DAT_83c7943e * 0x7d8] != '\0') {
    uVar2 = game_83c0d8c8((uint)DAT_83c7943e);
    uVar1 = uVar1 | uVar2;
  }
  return uVar1;
}
