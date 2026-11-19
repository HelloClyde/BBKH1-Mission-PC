#include "recovered.h"

uint game_83c22344(short param_1)

{
  int iVar1;
  uint uVar2;
  uchar *puVar3;
  uint uVar4;

  uVar4 = (uint)DAT_83c79446;
  uVar2 = 0;
  if (uVar4 != 0) {
    iVar1 = 0;
    do {
      if (*(short *)(iVar1 + DAT_83c79418) == param_1) break;
      uVar2 = uVar2 + 1 & 0xffff;
      iVar1 = uVar2 << 1;
    } while (uVar2 < uVar4);
  }
  if (uVar2 < uVar4) {
    puVar3 = (uchar *)(DAT_83c79418 + uVar2 * 2);
    game_83c510d4(puVar3,puVar3 + 2,(uVar4 - uVar2) * 2 + -2);
    uVar4 = (uint)DAT_83c79446;
  }
  uVar4 = uVar4 * 2 + DAT_83c79418;
  *(undefined2 *)(uVar4 - 2) = 0xffff;
  DAT_83c79446 = DAT_83c79446 - 1;
  return uVar4;
}
