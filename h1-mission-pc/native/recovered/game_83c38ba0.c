#include "recovered.h"

uint game_83c38ba0(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  uchar uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;


  iVar2 = *param_2;
  *param_2 = iVar2 + 1;
  game_83c510d4((uchar *)(*(short (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar2 + 1),2);
  iVar4 = *param_2;
  iVar2 = iVar4 + 2;
  *param_2 = iVar2;
  uVar1 = *(uchar *)(param_1 + iVar2);
  *param_2 = iVar4 + 3;
  uVar3 = game_83c356a4((*(short (*)[4])(native_locals+0))[0],uVar1);
  return uVar3;
}
