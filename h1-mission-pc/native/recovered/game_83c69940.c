#include "recovered.h"

uint game_83c69940(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[56];
  uint uVar1;








  (*(uint *)(native_locals+24)) = param_1;
  (*(uint *)(native_locals+28)) = param_2;
  game_83c6a020(&(*(uint *)(native_locals+24)),&(*(uint *)(native_locals+0)));
  uVar1 = (*(uint *)(native_locals+16)) >> 0x1e | (*(int *)(native_locals+20)) << 2;
  if (((*(uint *)(native_locals+16)) & 0x3fffffff) != 0) {
    uVar1 = uVar1 | 1;
  }
  uVar1 = game_83c69d40((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),(*(uint *)(native_locals+8)),uVar1);
  return uVar1;
}
