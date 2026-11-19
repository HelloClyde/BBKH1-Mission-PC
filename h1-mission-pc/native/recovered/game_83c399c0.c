#include "recovered.h"

uint game_83c399c0(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  int iVar1;
  uchar *puVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  puVar2 = game_83c510d4((*(uchar (*)[8])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),4);
  *param_2 = *param_2 + 4;
  return (uint)puVar2;
}
