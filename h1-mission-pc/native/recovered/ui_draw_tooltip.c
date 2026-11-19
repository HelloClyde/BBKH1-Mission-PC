#include "recovered.h"

uint ui_draw_tooltip(int param_1,int param_2,int param_3,int param_4,uint param_5,uint param_6)

{
  uint uVar1;
  int iVar2;
  int iVar3;

  iVar2 = param_1 * 0x10000 >> 0x10;
  resource_draw_blended((uint)DAT_83c79460,(short)((uint)(param_1 * 0x10000 + -0x10000) >> 0x10),
               (short)((uint)(param_2 * 0x10000 + -0x10000) >> 0x10),
               (short)((uint)(param_3 * 0x10000 + 0x20000) >> 0x10),
               (short)((uint)(param_4 * 0x10000 + 0x20000) >> 0x10),0,0,param_6,0,0x28);
  iVar3 = param_2 * 0x10000 >> 0x10;
  (*h1_gui->api_8e4)((iVar2 + 2) * 0x10000 >> 0x10,(iVar3 + 2) * 0x10000 >> 0x10,
                     (iVar2 + (param_3 * 0x10000 >> 0x10) + -3) * 0x10000 >> 0x10,
                     (iVar3 + 0x1d) * 0x10000 >> 0x10,0,param_6);
  uVar1 = (*h1_gui->api_910)((iVar2 + 8) * 0x10000 >> 0x10,(iVar3 + 10) * 0x10000 >> 0x10,param_5,
                             param_6);
  return uVar1;
}
