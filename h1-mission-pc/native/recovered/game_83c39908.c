#include "recovered.h"

uint game_83c39908(int param_1,int *param_2)

{
  int iVar1;

  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  DAT_83c793eb = *(undefined1 *)(param_1 + iVar1 + 1);
  iVar1 = *param_2;
  *param_2 = iVar1 + 1U;
  return iVar1 + 1U;
}
