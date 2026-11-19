#include "recovered.h"

uint game_83c3a458(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  int iVar1;
  uint uVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(short (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  *param_2 = *param_2 + 2;
  uVar2 = game_83c4ac74(-0x7c3399e0,(*(short (*)[4])(native_locals+0))[0],1,1);
  return uVar2;
}
