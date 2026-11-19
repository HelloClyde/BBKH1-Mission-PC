#include "recovered.h"

uint game_83c3b8b0(uint param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;

  uVar2 = param_1 & 0xff;
  uVar3 = 0;
  if ((*DAT_83c79480 < uVar2) || (uVar2 == 0)) {
    DAT_83c793ea = 5;
  }
  else {
    iVar1 = game_83c15e74(DAT_83c79480 + uVar2 * 4 + -3);
    DAT_83c793b4 = (uint)*DAT_83c79480 * 4 + 1 + iVar1;
    DAT_83c79424 = 1;
    uVar2 = game_83c37c74(&DAT_83c79424,(int)DAT_83c79480,&DAT_83c793b4);
    uVar3 = (uint)(uVar2 != 0);
  }
  return uVar3;
}
