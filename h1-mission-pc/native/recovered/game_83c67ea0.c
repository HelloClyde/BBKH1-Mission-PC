#include "recovered.h"

uint game_83c67ea0(uint *param_1,int param_2)

{
  uint in_v0;
  int iVar1;

  iVar1 = 0;
  if (0 < param_2) {
    do {
      param_1[-2] = *param_1;
      param_1[-1] = param_1[1];
      iVar1 = iVar1 + 1;
      param_1 = param_1 + 2;
      in_v0 = 0;
    } while (iVar1 < param_2);
  }
  return in_v0;
}
