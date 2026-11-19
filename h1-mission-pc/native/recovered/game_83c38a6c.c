#include "recovered.h"

uint game_83c38a6c(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  int iVar1;
  uint uVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(int (*)[2])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),4);
  *param_2 = *param_2 + 4;
  uVar2 = game_83c37a80((*(int (*)[2])(native_locals+0))[0]);
  return uVar2;
}
