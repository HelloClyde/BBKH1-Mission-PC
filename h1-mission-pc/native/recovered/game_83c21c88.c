#include "recovered.h"

uint game_83c21c88(int param_1,ushort param_2,int param_3)

{
  _Alignas(16) byte native_locals[40];
  uint uVar1;
  uint uVar2;


  uVar1 = 0;
  if ((param_3 != 0) && (uVar1 = game_83c1fc9c(param_2,param_3,(uint)(*(int (*)[2])(native_locals+0))), uVar1 == 0)) {
    game_83c4ac74(param_1,param_2,1,1);
    uVar1 = *(int *)(param_1 + 4) + (*(int (*)[2])(native_locals+0))[0];
    uVar2 = 999999999;
    if (uVar1 < 1000000000) {
      uVar2 = uVar1;
    }
    *(uint *)(param_1 + 4) = uVar2;
  }
  return uVar1;
}
