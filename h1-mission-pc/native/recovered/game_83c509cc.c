#include "recovered.h"

uint game_83c509cc(int param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;

  game_83c37b40(99,'\x01',0x10);
  uVar3 = (uint)DAT_83c793a8;
  iVar2 = 9;
  do {
    uVar1 = resource_draw(uVar3,(short)((iVar2 * (uint)DAT_83c6aa80 + (uint)DAT_83c6aa7c) * 0x10000
                                      >> 0x10),DAT_83c6aa7e,DAT_83c6aa80,DAT_83c6aa82,0,
                         ((short)param_1 + (short)(param_1 / 10) * -10 & 0xffU) * DAT_83c6aa82,
                         param_2,0);
    iVar2 = (iVar2 + -1) * 0x10000 >> 0x10;
    param_1 = param_1 / 10;
  } while (-1 < iVar2);
  return uVar1;
}
