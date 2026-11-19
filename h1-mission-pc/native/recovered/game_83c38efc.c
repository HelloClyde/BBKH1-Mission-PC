#include "recovered.h"

uint game_83c38efc(uchar *param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  uint uVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(int (*)[2])(native_locals+0)),param_1 + iVar1 + 1,4);
  *param_2 = 1;
  uVar2 = (uint)*param_1 * 4 + 1 + (*(int (*)[2])(native_locals+0))[0];
  *param_2 = uVar2;
  return uVar2;
}
