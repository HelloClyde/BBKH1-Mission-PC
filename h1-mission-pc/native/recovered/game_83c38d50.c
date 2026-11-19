#include "recovered.h"

uint game_83c38d50(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[48];
  uchar uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;





  iVar2 = *param_2;
  *param_2 = iVar2 + 1;
  game_83c510d4((uchar *)&(*(short *)(native_locals+0)),(uchar *)(param_1 + iVar2 + 1),2);
  iVar2 = *param_2 + 3;
  iVar4 = *param_2 + 2;
  *param_2 = iVar4;
  uVar1 = *(uchar *)(param_1 + iVar4);
  *param_2 = iVar2;
  game_83c510d4((uchar *)&(*(short *)(native_locals+2)),(uchar *)(param_1 + iVar2),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((uchar *)(*(short (*)[2])(native_locals+4)),(uchar *)(param_1 + iVar2 + 2),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((uchar *)(*(uint (*)[2])(native_locals+8)),(uchar *)(param_1 + iVar2 + 2),4);
  *param_2 = *param_2 + 4;
  uVar3 = game_83c35730((*(short *)(native_locals+0)),uVar1,(*(short *)(native_locals+2)),(*(short (*)[2])(native_locals+4))[0],(*(uint (*)[2])(native_locals+8))[0]);
  return uVar3;
}
