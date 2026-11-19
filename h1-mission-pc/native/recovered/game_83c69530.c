#include "recovered.h"

uint game_83c69530(uint param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[88];
  uint uVar1;







  (*(uint *)(native_locals+48)) = param_1;
  (*(uint *)(native_locals+52)) = param_2;
  (*(uint *)(native_locals+56)) = param_3;
  (*(uint *)(native_locals+60)) = param_4;
  game_83c6a020(&(*(uint *)(native_locals+48)),(*(uint (*)[6])(native_locals+0)));
  game_83c6a020(&(*(uint *)(native_locals+56)),(*(uint (*)[6])(native_locals+24)));
  uVar1 = 0xffffffff;
  if ((1 < (*(uint (*)[6])(native_locals+0))[0]) && (1 < (*(uint (*)[6])(native_locals+24))[0])) {
    uVar1 = game_83c6a140((*(uint (*)[6])(native_locals+0)),(*(uint (*)[6])(native_locals+24)));
  }
  return uVar1;
}
