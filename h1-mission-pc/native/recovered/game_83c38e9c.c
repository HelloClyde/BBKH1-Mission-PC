#include "recovered.h"

uint game_83c38e9c(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  int iVar1;
  uint uVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  *param_2 = *param_2 + 2;
  uVar2 = game_83c1d154((uint)(*(ushort (*)[4])(native_locals+0))[0]);
  (*(ushort (*)[4])(native_locals+0))[0] = (ushort)uVar2;
  uVar2 = game_83c493a0((*(ushort (*)[4])(native_locals+0))[0]);
  return uVar2;
}
