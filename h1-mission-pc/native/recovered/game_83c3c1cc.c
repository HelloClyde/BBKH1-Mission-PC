#include "recovered.h"

uint game_83c3c1cc(ushort param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  uint uVar1;


  uVar1 = resource_load((uint)param_1,(*(int (*)[2])(native_locals+0)));
  *param_2 = uVar1;
  if (uVar1 != 0) {
    param_2[1] = (*(int (*)[2])(native_locals+0))[0];
  }
  else {
    param_2[1] = 0;
  }
  return (uint)(uVar1 != 0);
}
