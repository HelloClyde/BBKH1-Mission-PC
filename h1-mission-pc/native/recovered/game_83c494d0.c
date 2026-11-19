#include "recovered.h"

uint game_83c494d0(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;

  iVar1 = 0;
  uVar2 = 0;
  do {
    uVar3 = uVar2 + 1 & 0xff;
    if (*(short *)((int)&DAT_83caa792 + iVar1) == 0) {
      return uVar2;
    }
    iVar1 = uVar3 << 2;
    uVar2 = uVar3;
  } while (uVar3 < 0x14);
  return 0xff;
}
