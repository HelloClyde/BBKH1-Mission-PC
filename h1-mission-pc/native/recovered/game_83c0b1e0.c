#include "recovered.h"

uint game_83c0b1e0(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  H1GuiApi *pHVar1;
  uint uVar2;
  H1GuiApi_88c *pHVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;



  uVar7 = param_1 & 0xffff;
  iVar5 = uVar7 * 0x5c;
  if (((&DAT_83cdc934)[iVar5] == '\0') && ((&DAT_83cdc935)[iVar5] == '\0')) {
LAB_83c0b404:
    uVar4 = (*h1_gui->api_88c)();
    uVar2 = uVar4 + 7;
    if (-1 < (int)uVar4) {
      uVar2 = uVar4;
    }
    iVar6 = game_83c67de0(uVar4 + ((int)uVar2 >> 3) * -8);
    (&DAT_83cdc920)[iVar5] = (char)iVar6;
  }
  else {
    game_83c2c240(*(short *)(&DAT_83cdc92a + iVar5),*(short *)(&DAT_83cdc92c + iVar5),&(*(ushort *)(native_locals+0)),
                 (*(ushort (*)[3])(native_locals+2)));
    if (((int)((uint)*(ushort *)(&DAT_83cdc930 + iVar5) - (uint)(byte)(&DAT_83cdc934)[iVar5]) <=
         (int)(uint)(*(ushort *)(native_locals+0))) &&
       ((uint)(*(ushort *)(native_locals+0)) <=
        (uint)*(ushort *)(&DAT_83cdc930 + iVar5) + (uint)(byte)(&DAT_83cdc934)[iVar5])) {
      if (((int)((uint)*(ushort *)(&DAT_83cdc932 + iVar5) - (uint)(byte)(&DAT_83cdc935)[iVar5]) <=
           (int)(uint)(*(ushort (*)[3])(native_locals+2))[0]) &&
         ((uint)(*(ushort (*)[3])(native_locals+2))[0] <=
          (uint)*(ushort *)(&DAT_83cdc932 + iVar5) + (uint)(byte)(&DAT_83cdc935)[iVar5]))
      goto LAB_83c0b404;
    }
    iVar5 = uVar7 * 0x5c;
    uVar2 = game_83c10f90((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],*(short *)(&DAT_83cdc930 + iVar5),
                         *(short *)(&DAT_83cdc932 + iVar5));
    (&DAT_83cdc920)[iVar5] = (char)uVar2;
  }
  iVar6 = uVar7 * 0x5c;
  uVar7 = (*h1_gui->api_88c)();
  iVar5 = game_83c67de0((int)uVar7 % 400);
  pHVar1 = h1_gui;
  (&DAT_83cdc922)[iVar6] = ((&DAT_83cdc934)[iVar6] + (&DAT_83cdc935)[iVar6]) * '\x04';
  pHVar3 = pHVar1->api_88c;
  *(short *)(&DAT_83cdc926 + iVar6) = (short)iVar5 + 200;
  uVar7 = (*pHVar3)();
  iVar5 = game_83c67de0((int)uVar7 % 2);
  (&DAT_83cdc924)[iVar6] = (char)iVar5;
  return 1;
}
