#include "recovered.h"

uint game_83c39d88(int param_1,int *param_2)

{
  bool bVar1;
  int iVar2;

  iVar2 = *param_2;
  *param_2 = iVar2 + 1;
  bVar1 = *(char *)(param_1 + iVar2 + 1) != '\0';
  if (bVar1) {
    iVar2 = *param_2;
  }
  else {
    iVar2 = *param_2;
  }
  DAT_83c79434 = (uint)bVar1;
  *param_2 = iVar2 + 1U;
  return iVar2 + 1U;
}
