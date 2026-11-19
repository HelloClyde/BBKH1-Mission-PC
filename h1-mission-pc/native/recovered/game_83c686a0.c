#include "recovered.h"

uint game_83c686a0(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[64];
  uint uVar1;





  (*(uint *)(native_locals+32)) = param_1;
  (*(uint *)(native_locals+36)) = param_2;
  game_83c69b30(&(*(uint *)(native_locals+32)),(*(uint (*)[4])(native_locals+0)));
  game_83c69b30(&(*(uint *)(native_locals+36)),(*(uint (*)[4])(native_locals+16)));
  uVar1 = 0xffffffff;
  if ((1 < (*(uint (*)[4])(native_locals+0))[0]) && (1 < (*(uint (*)[4])(native_locals+16))[0])) {
    uVar1 = game_83c69c00((*(uint (*)[4])(native_locals+0)),(*(uint (*)[4])(native_locals+16)));
  }
  return uVar1;
}
