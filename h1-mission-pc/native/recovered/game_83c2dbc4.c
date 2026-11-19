#include "recovered.h"

uint game_83c2dbc4(short param_1,short param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;

  iVar1 = (int)param_1;
  uVar3 = 0;
  iVar2 = (int)param_2;
  if ((((-1 < iVar1) && (-1 < iVar2)) && (iVar1 <= (int)(FIELD2(DAT_83c79af4,2) - 1))) &&
     (iVar2 <= (int)(DAT_83c79af8 - 1))) {
    uVar3 = 1;
    iVar1 = (iVar2 * (uint)FIELD2(DAT_83c79af4,2) + iVar1) * 4 + DAT_83c79b14;
    *(ushort *)(iVar1 + 2) = *(ushort *)(iVar1 + 2) | 0x2000;
  }
  return uVar3;
}
