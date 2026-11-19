#include "recovered.h"

uint game_83c15564(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;

  uVar3 = 0;
  iVar4 = 0;
  do {
    if (*(ushort *)((int)&DAT_83cc56a0 + iVar4) != 0) {
      uVar1 = game_83c1d918((uint)*(ushort *)((int)&DAT_83cc56a0 + iVar4));
      if (uVar1 == 0) {
        return 0xd;
      }
      *(char **)((int)&DAT_83cc56a8 + iVar4) = (char *)(uVar1 + 0xd);
      iVar2 = game_83c50d94((char *)(uVar1 + 0xd));
      *(uint *)((int)&DAT_83cc56ac + iVar4) = uVar1 + (iVar2 + 0xeU & 0xffff);
    }
    uVar1 = uVar3 + 1;
    uVar3 = uVar1 & 0xff;
    iVar4 = uVar3 << 4;
  } while (uVar3 < 0x28);
  return uVar1;
}
