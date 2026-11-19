#include "recovered.h"

uint game_83c2355c(short param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;

  iVar3 = param_1 * 0x14 + DAT_83cc1068;
  uVar2 = 0;
  if (*(char *)(DAT_83c793d4 + param_1) == *(char *)(iVar3 + 0xb)) {
    sVar1 = *(short *)(iVar3 + 4);
    while( true ) {
      uVar2 = 1;
      if (sVar1 == -1) break;
      iVar4 = sVar1 * 4;
      iVar3 = (int)*(short *)(iVar4 + DAT_83cc106c);
      *(char *)(DAT_83c793d4 + iVar3) = *(char *)(DAT_83c793d4 + iVar3) + '\x01';
      iVar4 = iVar4 + DAT_83cc106c;
      if (*(char *)(DAT_83c793d4 + iVar3) == *(char *)(iVar3 * 0x14 + DAT_83cc1068 + 0xb)) {
        DAT_83c793d8 = DAT_83c793d8 + '\x01';
        sVar1 = *(short *)(iVar4 + 2);
      }
      else {
        sVar1 = *(short *)(iVar4 + 2);
      }
    }
  }
  return uVar2;
}
