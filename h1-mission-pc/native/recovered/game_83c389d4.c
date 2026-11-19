#include "recovered.h"

uint game_83c389d4(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  uchar uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;


  iVar4 = *param_2 + 2;
  iVar2 = *param_2 + 1;
  *param_2 = iVar2;
  uVar1 = *(uchar *)(param_1 + iVar2);
  *param_2 = iVar4;
  game_83c510d4((uchar *)(*(short (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar4),2);
  pcVar5 = (char *)(param_1 + *param_2 + 2);
  *param_2 = *param_2 + 2;
  iVar2 = game_83c50d94(pcVar5);
  *param_2 = *param_2 + iVar2 + 1;
  uVar3 = game_83c34b50(uVar1,(*(short (*)[4])(native_locals+0))[0],(uint)pcVar5);
  return uVar3;
}
