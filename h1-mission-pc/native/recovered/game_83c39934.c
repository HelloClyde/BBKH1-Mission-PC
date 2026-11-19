#include "recovered.h"

uint game_83c39934(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  int iVar1;
  uint uVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(int (*)[2])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),4);
  *param_2 = *param_2 + 4;
  uVar2 = (uint)DAT_83c7943e * 0x7d8;
  iVar1 = *(int *)(&DAT_83cc6668 + uVar2);
  *(int *)(&DAT_83cc6668 + uVar2) = (*(int (*)[2])(native_locals+0))[0];
  *(int *)(&DAT_83cc6664 + uVar2) = (*(int (*)[2])(native_locals+0))[0] - iVar1;
  return uVar2;
}
