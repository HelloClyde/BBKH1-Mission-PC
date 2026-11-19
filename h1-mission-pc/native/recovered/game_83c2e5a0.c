#include "recovered.h"

uint game_83c2e5a0(uint param_1,uint param_2,short param_3,short param_4)

{
  short *psVar1;
  uint uVar2;
  int iVar3;
  int iVar4;

  iVar3 = (int)param_3;
  uVar2 = 0;
  iVar4 = (int)param_4;
  if ((((-1 < iVar3) && (-1 < iVar4)) && (iVar3 <= (int)(FIELD2(DAT_83c79af4,2) - 1))) &&
     (iVar4 <= (int)(DAT_83c79af8 - 1))) {
    psVar1 = (short *)((iVar4 * (uint)FIELD2(DAT_83c79af4,2) + iVar3) * 4 + DAT_83c79b14);
    uVar2 = 1;
    if (((*psVar1 < 0) || (psVar1[1] < 0)) || ((psVar1[1] & 0x6000U) != 0)) {
      uVar2 = 0;
    }
  }
  return uVar2;
}
