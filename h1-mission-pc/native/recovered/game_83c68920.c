#include "recovered.h"

ulonglong game_83c68920(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  ulonglong uVar1;






  (*(uint (*)[2])(native_locals+16))[0] = param_1;
  game_83c69b30((*(uint (*)[2])(native_locals+16)),&(*(uint *)(native_locals+0)));
  uVar1 = game_83c69900((*(uint *)(native_locals+0)),(*(uint *)(native_locals+4)),(*(uint *)(native_locals+8)),(*(uint *)(native_locals+12)) >> 2,(*(uint *)(native_locals+12)) << 0x1e,(*(uint *)(native_locals+12)) >> 2);
  return uVar1;
}
