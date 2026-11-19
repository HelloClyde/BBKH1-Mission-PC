#include "recovered.h"

uint game_83c3a7c0(int param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;

  pcVar3 = (char *)(param_1 + *param_2 + 1);
  *param_2 = *param_2 + 1;
  iVar1 = game_83c50d94(pcVar3);
  *param_2 = *param_2 + iVar1 + 1;
  uVar2 = game_83c131e8((uint)pcVar3);
  return uVar2;
}
