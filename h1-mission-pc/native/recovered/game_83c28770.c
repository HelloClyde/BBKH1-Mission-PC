#include "recovered.h"

uchar game_83c28770(short param_1,short param_2,short param_3,short param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;

  iVar3 = (int)param_4 - (int)param_2;
  iVar2 = (int)param_3 - (int)param_1;
  uVar1 = game_83c67de0(iVar3);
  uVar4 = game_83c696e0(uVar1);
  uVar1 = game_83c67de0(iVar2);
  uVar5 = game_83c696e0(uVar1);
  uVar4 = game_83c519d0((uint)uVar4,(uint)(uVar4 >> 0x20),(uint)uVar5,(uint)(uVar5 >> 0x20));
  uVar1 = game_83c69940((uint)uVar4,(uint)(uVar4 >> 0x20));
  uVar4 = game_83c68920(uVar1);
  uVar4 = game_83c68dc0((uint)uVar4,(uint)(uVar4 >> 0x20),DAT_83c79158,DAT_83c7915c);
  uVar1 = game_83c697d0((uint)uVar4,(uint)(uVar4 >> 0x20));
  uVar1 = game_83c687c0((int)(short)uVar1);
  if ((iVar2 < 0) && (iVar3 < 1)) {
    uVar1 = game_83c6823c(DAT_83c79140,uVar1);
  }
  if (iVar2 < 1) {
    if (0 < iVar3) {
      uVar1 = game_83c681dc(uVar1,DAT_83c79140);
    }
  }
  else if (-1 < iVar3) {
    uVar1 = game_83c6823c(DAT_83c79144,uVar1);
  }
  uVar1 = game_83c67f30(uVar1);
  return (&DAT_83c6b144)[(uVar1 & 0xffff) / 5];
}
