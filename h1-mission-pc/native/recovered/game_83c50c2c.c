#include "recovered.h"

uint game_83c50c2c(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ushort *puVar5;
  uint uVar6;
  uint uVar7;

  uVar7 = (uint)DAT_83c79454;
  uVar6 = 0;
  do {
    uVar3 = 0;
    iVar2 = 0;
    do {
      iVar2 = uVar6 * 0xb6 + iVar2;
      iVar4 = uVar6 * 0xb6 + uVar3;
      uVar3 = uVar3 + 1 & 0xff;
      puVar5 = (ushort *)((int)&DAT_83cc5310 + iVar2);
      if (*(short *)((int)&DAT_83cc5312 + iVar2) == 0) break;
      uVar1 = *puVar5;
      if (uVar1 < (byte)(&DAT_83cc5388)[iVar4]) {
        if ((byte)(&DAT_83cc53a6)[iVar4] == 0) {
          trap(7);
        }
        if (uVar7 % ((uint)(byte)(&DAT_83cc53a6)[iVar4] << 0xc) == 0) {
          *puVar5 = uVar1 + 1;
        }
      }
      iVar2 = uVar3 << 2;
    } while (uVar3 < 0x1e);
    uVar3 = uVar6 + 1;
    uVar6 = uVar3 & 0xff;
    if (4 < uVar6) {
      return uVar3;
    }
  } while( true );
}
