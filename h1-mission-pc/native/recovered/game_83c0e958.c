#include "recovered.h"

uint game_83c0e958(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  H1GuiApi *pHVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;



  uVar5 = (uint)FIELD2(DAT_83c79af4,2);
  if ((uint)DAT_83c79af8 < (uint)FIELD2(DAT_83c79af4,2)) {
    uVar5 = (uint)DAT_83c79af8;
  }
  uVar6 = param_1 & 0xffff;
  uVar2 = (*h1_gui->api_88c)();
  iVar4 = (uVar5 >> 1) + 1;
  if (iVar4 == 0) {
    trap(7);
  }
  iVar4 = game_83c67de0((int)uVar2 % iVar4);
  pHVar1 = h1_gui;
  iVar7 = uVar6 * 0x1a8;
  if (((&DAT_83caa9fa)[iVar7] == '\0') && ((&DAT_83caa9fb)[iVar7] == '\0')) {
    (&DAT_83caab2b)[iVar7] = 0;
    uVar2 = (*pHVar1->api_88c)();
    uVar5 = uVar2 + 7;
    if (-1 < (int)uVar2) {
      uVar5 = uVar2;
    }
    iVar3 = game_83c67de0(uVar2 + ((int)uVar5 >> 3) * -8);
    (&DAT_83caa9dc)[iVar7] = (char)iVar3;
  }
  else {
    game_83c2c240((&DAT_83caa9f0)[uVar6 * 0xd4],(&DAT_83caa9f2)[uVar6 * 0xd4],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
    pHVar1 = h1_gui;
    if (((int)((uint)*(ushort *)(&DAT_83caa9f6 + iVar7) - (uint)(byte)(&DAT_83caa9fa)[iVar7]) <=
         (int)(uint)(*(ushort *)(native_locals+0))) &&
       ((uint)(*(ushort *)(native_locals+0)) <=
        (uint)*(ushort *)(&DAT_83caa9f6 + iVar7) + (uint)(byte)(&DAT_83caa9fa)[iVar7])) {
      if (((int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar7) - (uint)(byte)(&DAT_83caa9fb)[iVar7]) <=
           (int)(uint)(*(ushort (*)[3])(native_locals+2))[0]) &&
         ((uint)(*(ushort (*)[3])(native_locals+2))[0] <=
          (uint)*(ushort *)(&DAT_83caa9f8 + iVar7) + (uint)(byte)(&DAT_83caa9fb)[iVar7])) {
        (&DAT_83caab2b)[iVar7] = 0;
        uVar2 = (*pHVar1->api_88c)();
        uVar5 = uVar2 + 7;
        if (-1 < (int)uVar2) {
          uVar5 = uVar2;
        }
        iVar3 = game_83c67de0(uVar2 + ((int)uVar5 >> 3) * -8);
        (&DAT_83caa9e1)[iVar7] = 2;
        (&DAT_83caa9dc)[iVar7] = (char)iVar3;
        goto LAB_83c0eaac;
      }
    }
    (&DAT_83caa9e1)[uVar6 * 0x1a8] = 7;
  }
LAB_83c0eaac:
  (&DAT_83caa9de)[uVar6 * 0x1a8] = (char)iVar4;
  return 1;
}
