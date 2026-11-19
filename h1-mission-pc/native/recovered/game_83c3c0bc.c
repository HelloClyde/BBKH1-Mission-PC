#include "recovered.h"

uint game_83c3c0bc(int *param_1)

{
  uint uVar1;

  uVar1 = 0;
  if (((param_1 != (int *)0x0) && (*param_1 != 0)) && (param_1[1] != 0)) {
    (*h1_system->api_50)((uint)param_1);
    uVar1 = 1;
  }
  return uVar1;
}
