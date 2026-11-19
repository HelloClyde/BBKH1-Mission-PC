#include "recovered.h"

uint game_83c6823c(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[80];
  uint *puVar1;
  uint uVar2;







  (*(uint *)(native_locals+48)) = param_1;
  (*(uint *)(native_locals+52)) = param_2;
  game_83c69b30(&(*(uint *)(native_locals+48)),(*(uint (*)[4])(native_locals+0)));
  game_83c69b30(&(*(uint *)(native_locals+52)),&(*(uint *)(native_locals+16)));
  (*(uint *)(native_locals+20)) = (*(uint *)(native_locals+20)) ^ 1;
  puVar1 = game_83c67fa0((*(uint (*)[4])(native_locals+0)),&(*(uint *)(native_locals+16)),(*(uint (*)[4])(native_locals+32)));
  uVar2 = game_83c699c0(puVar1);
  return uVar2;
}
