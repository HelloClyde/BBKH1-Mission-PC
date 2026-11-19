#include "recovered.h"

uint game_83c3a348(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;



  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  game_83c510d4((uchar *)(*(ushort (*)[3])(native_locals+2)),(uchar *)(param_1 + iVar1 + 2),2);
  uVar3 = (uint)(*(ushort (*)[3])(native_locals+2))[0];
  uVar2 = (uint)(*(ushort *)(native_locals+0));
  *param_2 = *param_2 + 2;
  if (uVar3 != uVar2) {
    uVar2 = game_83c67de0(uVar3 - uVar2);
    uVar3 = game_83c67e00();
    iVar1 = (uVar2 & 0xffff) + 1;
    if (iVar1 == 0) {
      trap(7);
    }
    iVar1 = game_83c67de0((int)uVar3 % iVar1);
    uVar2 = iVar1 + (uint)(*(ushort *)(native_locals+0));
    uVar3 = uVar2 & 0xffff;
  }
  uVar4 = 0;
  if (uVar3 != 0) {
    do {
      game_83c11af0();
      uVar4 = uVar4 + 1 & 0xffff;
    } while (uVar4 < uVar3);
    uVar2 = 0;
  }
  return uVar2;
}
