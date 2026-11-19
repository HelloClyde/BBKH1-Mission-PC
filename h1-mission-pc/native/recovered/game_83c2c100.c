#include "recovered.h"

uint game_83c2c100(short param_1,short param_2)

{
  short sVar1;
  uint uVar2;
  short sVar3;
  int iVar4;

  iVar4 = (int)param_1;
  if ((iVar4 < 0) || ((int)(uint)FIELD2(DAT_83c79af4,2) < iVar4)) {
    iVar4 = 9;
    if (FIELD2(DAT_83c79af4,2) < 0x12) {
      iVar4 = (int)((FIELD2(DAT_83c79af4,2) - 0x12) * 0x8000) >> 0x10;
    }
  }
  if ((param_2 < 0) || ((int)(uint)DAT_83c79af8 < (int)param_2)) {
    param_2 = 0x15;
    if (DAT_83c79af8 < 0x2a) {
      param_2 = (short)((DAT_83c79af8 - 0x2a) * 0x8000 >> 0x10);
    }
  }
  game_83c2c598(iVar4,param_2,&DAT_83c7941c,&DAT_83c7946a);
  uVar2 = (uint)DAT_83c7943e;
  sVar3 = DAT_83c7941c - DAT_83c793e0;
  sVar1 = DAT_83c7946a - DAT_83c7943a;
  (&DAT_83cc66d0)[uVar2 * 0x3ec] = DAT_83c7946a;
  (&DAT_83cc66ce)[uVar2 * 0x3ec] = DAT_83c7941c;
  DAT_83c7941c = sVar3;
  DAT_83c7946a = sVar1;
  return 1;
}
