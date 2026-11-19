#include "recovered.h"

uint game_83c3b16c(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[72];
  int iVar1;
  int iVar2;
  uint uVar3;
  byte bVar4;
  uint unaff_s1;
  uint uVar5;




  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[4])(native_locals+24)),(uchar *)(param_1 + iVar1 + 1),2);
  *param_2 = *param_2 + 2;
  if (DAT_83cc6656 == '\0') {
    uVar5 = (uint)((*(ushort (*)[4])(native_locals+24))[0] >> 1);
    uVar3 = game_83c67e00();
    if (uVar5 == 0) {
      trap(7);
    }
    iVar1 = game_83c67de0((int)uVar3 % (int)uVar5);
    unaff_s1 = iVar1 + uVar5 & 0xffff;
    iVar1 = DAT_83cc6624 + unaff_s1;
    DAT_83cc6624 = 999999999;
    if (iVar1 < 1000000000) {
      DAT_83cc6624 = iVar1;
    }
  }
  iVar1 = *param_2;
  iVar2 = game_83c50d94((char *)(param_1 + iVar1));
  *param_2 = *param_2 + iVar2 + 1;
  if (DAT_83cc6656 == '\x01') {
    game_83c510ac((uchar *)(*(int (*)[4])(native_locals+0)),'\0',0x14);
    game_83c13578((char *)(param_1 + iVar1),(int)(*(int (*)[4])(native_locals+0)));
    if (((((*(int (*)[4])(native_locals+0))[0] == 0) && ((*(int (*)[4])(native_locals+0))[1] == 0)) && ((*(int (*)[4])(native_locals+0))[2] == 0)) &&
       (((*(int (*)[4])(native_locals+0))[3] == 0 && ((*(int *)(native_locals+16)) == 0)))) {
      iVar1 = unaff_s1 << 2;
    }
    else {
      do {
        uVar3 = game_83c67e00();
        uVar3 = game_83c67de0((int)uVar3 % 5);
        unaff_s1 = uVar3 & 0xffff;
        iVar1 = unaff_s1 * 4;
      } while ((*(int (*)[4])(native_locals+0))[unaff_s1] == 0);
    }
    game_83c493a0(*(ushort *)((int)(*(int (*)[4])(native_locals+0)) + iVar1));
    iVar1 = *param_2;
  }
  else {
    iVar1 = *param_2;
  }
  iVar2 = game_83c50d94((char *)(param_1 + iVar1));
  *param_2 = *param_2 + iVar2 + 1;
  if (DAT_83cc6656 == '\x02') {
    game_83c510ac((uchar *)(*(int (*)[4])(native_locals+0)),'\0',0x14);
    game_83c13578((char *)(param_1 + iVar1),(int)(*(int (*)[4])(native_locals+0)));
    if ((((*(int (*)[4])(native_locals+0))[0] == 0) && ((*(int (*)[4])(native_locals+0))[1] == 0)) &&
       (((*(int (*)[4])(native_locals+0))[2] == 0 && (((*(int (*)[4])(native_locals+0))[3] == 0 && ((*(int *)(native_locals+16)) == 0)))))) {
      iVar1 = unaff_s1 << 2;
    }
    else {
      do {
        uVar3 = game_83c67e00();
        uVar3 = game_83c67de0((int)uVar3 % 5);
        iVar1 = (uVar3 & 0xffff) * 4;
      } while ((*(int (*)[4])(native_locals+0))[uVar3 & 0xffff] == 0);
    }
    game_83c493a0(*(ushort *)((int)(*(int (*)[4])(native_locals+0)) + iVar1));
    iVar1 = *param_2;
  }
  else {
    iVar1 = *param_2;
  }
  iVar2 = game_83c50d94((char *)(param_1 + iVar1));
  *param_2 = *param_2 + iVar2 + 1;
  uVar3 = 3;
  if (DAT_83cc6656 == '\x03') {
    game_83c510ac((uchar *)(*(int (*)[4])(native_locals+0)),'\0',0x14);
    game_83c13578((char *)(param_1 + iVar1),(int)(*(int (*)[4])(native_locals+0)));
    if (((((*(int (*)[4])(native_locals+0))[0] != 0) || ((*(int (*)[4])(native_locals+0))[1] != 0)) || ((*(int (*)[4])(native_locals+0))[2] != 0)) ||
       (((*(int (*)[4])(native_locals+0))[3] != 0 || (uVar3 = 0, (*(int *)(native_locals+16)) != 0)))) {
      bVar4 = 0;
      do {
        do {
          uVar3 = game_83c67e00();
          uVar3 = game_83c67de0((int)uVar3 % 5);
        } while ((*(int (*)[4])(native_locals+0))[uVar3 & 0xffff] == 0);
        game_83c493a0(*(ushort *)((*(int (*)[4])(native_locals+0)) + (uVar3 & 0xffff)));
        bVar4 = bVar4 + 1;
      } while (bVar4 < 3);
      uVar3 = 0;
    }
  }
  return uVar3;
}
