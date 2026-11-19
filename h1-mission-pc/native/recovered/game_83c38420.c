#include "recovered.h"

uint game_83c38420(uint *param_1,uint param_2,int *param_3)

{
  int iVar1;

  iVar1 = *param_3;
  *param_3 = iVar1 + 1U;
  *param_1 = 0;
  return iVar1 + 1U;
}
