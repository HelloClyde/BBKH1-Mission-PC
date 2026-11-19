#include "recovered.h"

uint game_83c39a60(uchar *param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  byte *pbVar2;
  int iVar3;



  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+0)),param_1 + iVar1 + 1,2);
  iVar3 = *param_2;
  iVar1 = iVar3 + 2;
  pbVar2 = (byte *)(DAT_83c793c0 + (uint)((*(ushort (*)[2])(native_locals+0))[0] >> 3));
  *param_2 = iVar1;
  if (((int)(uint)*pbVar2 >> ((*(ushort (*)[2])(native_locals+0))[0] & 7) & 1U) == 0) {
    game_83c510d4((uchar *)&(*(int *)(native_locals+4)),param_1 + iVar1,4);
    *param_2 = 1;
    pbVar2 = (byte *)((uint)*param_1 * 4 + 1 + (*(int *)(native_locals+4)));
    *param_2 = (int)pbVar2;
  }
  else {
    *param_2 = iVar3 + 6;
  }
  return (uint)pbVar2;
}
