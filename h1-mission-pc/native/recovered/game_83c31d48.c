#include "recovered.h"

uint game_83c31d48(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;

  uVar4 = (uint)*(ushort *)(param_1 + 10000);
  uVar3 = 0;
  uVar5 = 0xffff;
  if (uVar4 != 0) {
    iVar1 = 0;
    do {
      uVar5 = uVar3;
      if (*(char *)((iVar1 + uVar3) * 4 + param_1 + 0xe) != '\0') break;
      uVar3 = uVar3 + 1 & 0xffff;
      iVar1 = uVar3 << 2;
      uVar5 = 0xffff;
    } while (uVar3 < uVar4);
  }
  uVar2 = 0xffff;
  if (uVar5 != 0xffff) {
    for (; uVar2 = uVar5, uVar3 < uVar4; uVar3 = uVar3 + 1 & 0xffff) {
      iVar1 = uVar3 * 0x14 + param_1;
      if ((*(char *)(iVar1 + 0xe) != '\0') &&
         (*(short *)(iVar1 + 0xc) < *(short *)(uVar2 * 0x14 + param_1 + 0xc))) {
        uVar2 = uVar3;
      }
      uVar5 = uVar2;
    }
  }
  return uVar2;
}
