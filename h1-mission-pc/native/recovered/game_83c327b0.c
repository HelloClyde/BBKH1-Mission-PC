#include "recovered.h"

uint game_83c327b0(short param_1,short param_2)

{
  short *psVar1;
  int iVar2;
  int iVar3;
  uint uVar4;

  iVar2 = (int)param_1;
  uVar4 = 0;
  iVar3 = (int)param_2;
  if ((((-1 < iVar2) && (-1 < iVar3)) && (iVar2 <= (int)(FIELD2(DAT_83c79af4,2) - 1))) &&
     (iVar3 <= (int)(DAT_83c79af8 - 1))) {
    psVar1 = (short *)((iVar3 * (uint)FIELD2(DAT_83c79af4,2) + iVar2) * 4 + DAT_83c79b14);
    uVar4 = 1;
    if (((*psVar1 < 0) || (psVar1[1] < 0)) || ((psVar1[1] & 0x2000U) != 0)) {
      uVar4 = 0;
    }
  }
  return uVar4;
}
