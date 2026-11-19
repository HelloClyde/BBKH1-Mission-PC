#include "recovered.h"

uint game_83c38374(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  uint uVar2;




  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  game_83c510d4((uchar *)&(*(short *)(native_locals+2)),(uchar *)(param_1 + iVar1 + 2),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  game_83c510d4((uchar *)(*(short (*)[2])(native_locals+4)),(uchar *)(param_1 + iVar1 + 2),2);
  *param_2 = *param_2 + 2;
  DAT_83c793da = (*(ushort *)(native_locals+0));
  uVar2 = game_83c2afb0((*(ushort *)(native_locals+0)),(*(short *)(native_locals+2)),(*(short (*)[2])(native_locals+4))[0]);
  return uVar2;
}
