#include "recovered.h"

uint game_83c655b0(int param_1,int param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[1368];
  uint uVar1;
  uint uVar2;
  uint uVar3;













  game_83c510ac((*(uchar (*)[8])(native_locals+0)),'\0',0x148);
  uVar2 = game_83c69650(*(uint *)(param_2 + 8),*(uint *)(param_2 + 0xc),0,0);
  uVar1 = DAT_83c7918c;
  uVar3 = DAT_83c79188;
  if ((int)uVar2 < 1) {
    (*(uchar (*)[8])(native_locals+0))[0] = '\x01';
    (*(uchar (*)[8])(native_locals+0))[1] = '\0';
    (*(uchar (*)[8])(native_locals+0))[2] = '\0';
    (*(uchar (*)[8])(native_locals+0))[3] = '\0';
    (*(uint *)(native_locals+16)) = DAT_83c79188;
    (*(uint *)(native_locals+20)) = DAT_83c7918c;
    (*(uint *)(native_locals+8)) = DAT_83c79188;
    (*(uint *)(native_locals+12)) = DAT_83c7918c;
    game_83c654e8(param_2,param_1,(int)(*(int (*)[2])(native_locals+328)),param_4);
    game_83c65048((*(int (*)[2])(native_locals+328)),(*(int (*)[2])(native_locals+328)),(*(int (*)[82])(native_locals+656)),param_4);
    uVar2 = game_83c69410((*(uint *)(native_locals+336)),(*(uint *)(native_locals+340)),0,0);
    if (uVar2 != 0) {
      (*(uint *)(native_locals+336)) = uVar3;
      (*(uint *)(native_locals+340)) = uVar1;
    }
    game_83c64c9c((int)(*(int (*)[82])(native_locals+656)),(int)(*(uchar (*)[8])(native_locals+0)),(int)(*(int (*)[2])(native_locals+984)),param_4);
    game_83c65b50((*(int (*)[2])(native_locals+984)),(*(int (*)[82])(native_locals+656)),param_4);
    game_83c64c9c((int)(*(int (*)[2])(native_locals+328)),(int)(*(int (*)[82])(native_locals+656)),(int)(*(int (*)[2])(native_locals+984)),param_4);
    (*(undefined4 *)(native_locals+992)) = *(undefined4 *)(param_1 + 8);
    (*(undefined4 *)(native_locals+996)) = *(undefined4 *)(param_1 + 0xc);
    game_83c65770((*(int (*)[2])(native_locals+984)),(uint)(*(int (*)[2])(native_locals+328)),param_4);
    uVar3 = game_83c64c9c((int)(*(int (*)[2])(native_locals+328)),(int)(*(int (*)[2])(native_locals+328)),param_3,param_4);
  }
  else {
    game_83c654e8(param_1,param_2,(int)(*(int (*)[2])(native_locals+328)),param_4);
    uVar3 = game_83c65770((*(int (*)[2])(native_locals+328)),param_3,param_4);
  }
  return uVar3;
}
