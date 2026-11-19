#include "recovered.h"

uint map_sync_viewport(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[48];
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  uint argument0;
  uint argument1;
  short unaff_s2;
  short unaff_s3;



  game_83c2c240((short)param_1,(short)param_2,&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  iVar4 = (((short)(*(ushort (*)[3])(native_locals+2))[0] + 4 >> 2) + -1) * 4;
  uVar3 = (*(ushort *)(native_locals+0)) - 1;
  iVar2 = iVar4 + -2;
  (*(ushort (*)[3])(native_locals+2))[0] = (ushort)iVar2;
  if (DAT_83c79440 != 0) {
    unaff_s2 = (*(ushort *)(native_locals+0)) + 0x11;
    unaff_s3 = (short)((uint)((iVar4 + 0x28) * 0x10000) >> 0x10);
    uVar1 = (ushort)((uint)(iVar2 * 0x10000) >> 0x10);
    (*(ushort *)(native_locals+0)) = uVar3;
    goto LAB_83c2be48;
  }
  argument1 = (int)(((uint)DAT_83c79450 - (uint)DAT_83c7946a) * 0x10000) >> 0x10;
  argument0 = (int)(((uint)DAT_83c79408 - (uint)DAT_83c7941c) * 0x10000) >> 0x10;
  (*(ushort *)(native_locals+0)) = uVar3;
  (*h1_gui->api_8a8)(argument0,argument1,0x1e0,0x110,0,0,DAT_83c7949c,DAT_83c79448);
  if (((int)argument1 < 1) || (argument0 != 0)) {
    if ((-1 < (int)argument1) || (argument0 != 0)) {
      if ((int)argument0 < 1) {
        uVar1 = (*(ushort (*)[3])(native_locals+2))[0];
        if (-1 < (int)argument0) goto LAB_83c2be48;
        iVar2 = game_83c67de0(argument0);
        iVar4 = ((*(ushort *)(native_locals+0)) + 0x12) * 0x10000;
        unaff_s2 = (short)((uint)iVar4 >> 0x10);
        unaff_s3 = (*(ushort (*)[3])(native_locals+2))[0] + 0x2a;
        iVar2 = ((iVar4 >> 0x10) - ((9 - (0x21f - iVar2 >> 6)) * 0x10000 >> 0xf)) + -2;
        (*(ushort *)(native_locals+0)) = (ushort)iVar2;
        uVar1 = (*(ushort (*)[3])(native_locals+2))[0];
        if (argument1 == 0) goto LAB_83c2be48;
        game_83c2c3a4((short)((uint)(iVar2 * 0x10000) >> 0x10),(*(ushort (*)[3])(native_locals+2))[0],unaff_s2,unaff_s3);
        (*(ushort *)(native_locals+0)) = uVar3;
      }
      else {
        iVar2 = game_83c67de0(argument0);
        unaff_s3 = (*(ushort (*)[3])(native_locals+2))[0] + 0x2a;
        unaff_s2 = (short)(((uint)(*(ushort *)(native_locals+0)) + ((iVar2 + 0x3f) * 0x400 >> 0x10) * 2 + 2) * 0x10000 >>
                          0x10);
        uVar1 = (*(ushort (*)[3])(native_locals+2))[0];
        if (argument1 == 0) goto LAB_83c2be48;
        game_83c2c3a4((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],unaff_s2,unaff_s3);
      }
      if (-1 < (int)argument1) goto LAB_83c2bfcc;
    }
    iVar2 = game_83c67de0(argument1);
    unaff_s3 = (*(ushort (*)[3])(native_locals+2))[0] + 0x2a;
    unaff_s2 = (*(ushort *)(native_locals+0)) + 0x12;
    (*(ushort (*)[3])(native_locals+2))[0] = unaff_s3 - ((short)((0xb - (0x12f - iVar2 >> 5)) * 0x10000 >> 0xe) + 4);
    uVar1 = (*(ushort (*)[3])(native_locals+2))[0];
  }
  else {
LAB_83c2bfcc:
    iVar2 = game_83c67de0(argument1);
    unaff_s2 = (*(ushort *)(native_locals+0)) + 0x12;
    unaff_s3 = (short)(((uint)(*(ushort (*)[3])(native_locals+2))[0] + ((iVar2 + 0x1f) * 0x800 >> 0x10) * 4 + 4) * 0x10000 >>
                      0x10);
    uVar1 = (*(ushort (*)[3])(native_locals+2))[0];
  }
LAB_83c2be48:
  game_83c2c3a4((*(ushort *)(native_locals+0)),uVar1,unaff_s2,unaff_s3);
  (*h1_gui->api_8a0)(DAT_83c79448,DAT_83c7949c);
  DAT_83c79408 = DAT_83c7941c;
  DAT_83c79450 = DAT_83c7946a;
  return (uint)DAT_83c7941c;
}
