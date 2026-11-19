#include "recovered.h"

ulonglong game_83c68d48(uint param_1,uint param_2,uint param_3,uint param_4)

{
  _Alignas(16) byte native_locals[112];
  uint *puVar1;
  ulonglong uVar2;









  (*(uint *)(native_locals+72)) = param_1;
  (*(uint *)(native_locals+76)) = param_2;
  (*(uint *)(native_locals+80)) = param_3;
  (*(uint *)(native_locals+84)) = param_4;
  game_83c6a020(&(*(uint *)(native_locals+72)),(*(uint (*)[6])(native_locals+0)));
  game_83c6a020(&(*(uint *)(native_locals+80)),&(*(uint *)(native_locals+24)));
  (*(uint *)(native_locals+28)) = (*(uint *)(native_locals+28)) ^ 1;
  puVar1 = game_83c68980((*(uint (*)[6])(native_locals+0)),&(*(uint *)(native_locals+24)),(*(uint (*)[6])(native_locals+48)));
  uVar2 = game_83c69d80(puVar1);
  return uVar2;
}
