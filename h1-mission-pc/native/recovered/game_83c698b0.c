#include "recovered.h"

ulonglong game_83c698b0(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[56];
  ulonglong uVar1;





  (*(uint *)(native_locals+24)) = param_1;
  (*(uint *)(native_locals+28)) = param_2;
  game_83c6a020(&(*(uint *)(native_locals+24)),&(*(uint *)(native_locals+0)));
  (*(uint *)(native_locals+4)) = (uint)((*(uint *)(native_locals+4)) == 0);
  uVar1 = game_83c69d80(&(*(uint *)(native_locals+0)));
  return uVar1;
}
