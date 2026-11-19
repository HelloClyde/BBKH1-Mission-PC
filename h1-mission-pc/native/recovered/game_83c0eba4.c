#include "recovered.h"

uint game_83c0eba4(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;



  uVar5 = param_1 & 0xffff;
  iVar4 = uVar5 * 0x1a8;
  if (*(ushort *)(&DAT_83caa9c2 + iVar4) / 10 < 0xc) {
    if ((int)(uint)(byte)(&DAT_83caa9df)[iVar4] <
        (int)(0xb - *(ushort *)(&DAT_83caa9c2 + iVar4) / 10)) {
      (&DAT_83caa9df)[iVar4] = (&DAT_83caa9df)[iVar4] + 1;
      return 1;
    }
    (&DAT_83caa9df)[iVar4] = 1;
  }
  iVar4 = uVar5 * 0x1a8;
  if ((&DAT_83caab2b)[iVar4] == '\0') {
    if ((&DAT_83caa9de)[iVar4] == '\0') {
      (&DAT_83caa9e1)[iVar4] = 6;
      return 1;
    }
    (&DAT_83caa9de)[iVar4] = (&DAT_83caa9de)[iVar4] + -1;
  }
  iVar4 = uVar5 * 0x1a8;
  game_83c2c240((&DAT_83caa9f0)[uVar5 * 0xd4],(&DAT_83caa9f2)[uVar5 * 0xd4],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  uVar1 = game_83c0ee28(uVar5);
  if (uVar1 == 0) {
    uVar2 = (*h1_gui->api_88c)();
    uVar1 = uVar2 + 7;
    if (-1 < (int)uVar2) {
      uVar1 = uVar2;
    }
    iVar3 = game_83c67de0(uVar2 + ((int)uVar1 >> 3) * -8);
    (&DAT_83caa9dc)[iVar4] = (char)iVar3;
    game_83c0ee28(uVar5);
  }
  uVar1 = (uint)(byte)(&DAT_83caa9fa)[iVar4];
  if ((uVar1 == 0) && ((&DAT_83caa9fb)[iVar4] == '\0')) {
LAB_83c0edac:
    game_83c10c70(uVar5,(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
  }
  else {
    if (((int)(*(ushort *)(&DAT_83caa9f6 + iVar4) - uVar1) <= (short)(*(ushort *)(native_locals+0)) + -1) &&
       ((short)(*(ushort *)(native_locals+0)) + 1 <= (int)(*(ushort *)(&DAT_83caa9f6 + iVar4) + uVar1))) {
      if (((int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar4) - (uint)(byte)(&DAT_83caa9fb)[iVar4]) <=
           (short)(*(ushort (*)[3])(native_locals+2))[0] + -1) &&
         ((short)(*(ushort (*)[3])(native_locals+2))[0] + 1 <=
          (int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar4) + (uint)(byte)(&DAT_83caa9fb)[iVar4])))
      goto LAB_83c0edac;
    }
    (&DAT_83caa9e1)[uVar5 * 0x1a8] = 7;
  }
  return 1;
}
