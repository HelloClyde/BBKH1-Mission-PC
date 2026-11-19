#include "recovered.h"

uint game_83c0e970(uint param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[48];
  H1GuiApi *pHVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int in_v1;
  int iVar5;
  uint uVar6;
  uint uVar7;



  if (param_4 < param_3) {
    param_3 = param_4;
  }
  uVar7 = param_1 & 0xffff;
  iVar2 = (**(code **)(in_v1 + 0x88c))();
  iVar5 = (param_3 >> 1 & 0xffff) + 1;
  if (iVar5 == 0) {
    trap(7);
  }
  iVar2 = game_83c67de0(iVar2 % iVar5);
  pHVar1 = h1_gui;
  iVar5 = uVar7 * 0x1a8;
  if (((&DAT_83caa9fa)[iVar5] == '\0') && ((&DAT_83caa9fb)[iVar5] == '\0')) {
    (&DAT_83caab2b)[iVar5] = 0;
    uVar3 = (*pHVar1->api_88c)();
    uVar6 = uVar3 + 7;
    if (-1 < (int)uVar3) {
      uVar6 = uVar3;
    }
    iVar4 = game_83c67de0(uVar3 + ((int)uVar6 >> 3) * -8);
    (&DAT_83caa9dc)[iVar5] = (char)iVar4;
  }
  else {
    game_83c2c240((&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
    pHVar1 = h1_gui;
    if (((int)((uint)*(ushort *)(&DAT_83caa9f6 + iVar5) - (uint)(byte)(&DAT_83caa9fa)[iVar5]) <=
         (int)(uint)(*(ushort *)(native_locals+0))) &&
       ((uint)(*(ushort *)(native_locals+0)) <=
        (uint)*(ushort *)(&DAT_83caa9f6 + iVar5) + (uint)(byte)(&DAT_83caa9fa)[iVar5])) {
      if (((int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar5) - (uint)(byte)(&DAT_83caa9fb)[iVar5]) <=
           (int)(uint)(*(ushort (*)[3])(native_locals+2))[0]) &&
         ((uint)(*(ushort (*)[3])(native_locals+2))[0] <=
          (uint)*(ushort *)(&DAT_83caa9f8 + iVar5) + (uint)(byte)(&DAT_83caa9fb)[iVar5])) {
        (&DAT_83caab2b)[iVar5] = 0;
        uVar3 = (*pHVar1->api_88c)();
        uVar6 = uVar3 + 7;
        if (-1 < (int)uVar3) {
          uVar6 = uVar3;
        }
        iVar4 = game_83c67de0(uVar3 + ((int)uVar6 >> 3) * -8);
        (&DAT_83caa9e1)[iVar5] = 2;
        (&DAT_83caa9dc)[iVar5] = (char)iVar4;
        goto LAB_83c0eaac;
      }
    }
    (&DAT_83caa9e1)[uVar7 * 0x1a8] = 7;
  }
LAB_83c0eaac:
  (&DAT_83caa9de)[uVar7 * 0x1a8] = (char)iVar2;
  return 1;
}
