#include "recovered.h"

uint game_83c38f64(uchar *param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  int iVar2;



  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  iVar2 = game_83c50d94((char *)(param_1 + iVar1 + 1));
  iVar2 = *param_2 + iVar2 + 1;
  *param_2 = iVar2;
  game_83c510d4((uchar *)&(*(int *)(native_locals+0)),param_1 + iVar2,4);
  game_83c510d4((uchar *)&(*(int *)(native_locals+4)),param_1 + *param_2 + 4,4);
  *param_2 = 1;
  *param_2 = (uint)*param_1 * 4 + 1;
  iVar1 = game_83c11cf0((uint)(param_1 + iVar1 + 1));
  if (iVar1 == 0) {
    iVar1 = *param_2;
    (*(int *)(native_locals+0)) = (*(int *)(native_locals+4));
  }
  else {
    iVar1 = *param_2;
  }
  *param_2 = iVar1 + (*(int *)(native_locals+0));
  return iVar1 + (*(int *)(native_locals+0));
}
