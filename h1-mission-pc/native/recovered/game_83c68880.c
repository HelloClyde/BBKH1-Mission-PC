#include "recovered.h"

uint game_83c68880(uint param_1)

{
  _Alignas(16) byte native_locals[48];






  (*(uint (*)[2])(native_locals+16))[0] = param_1;
  game_83c69b30((*(uint (*)[2])(native_locals+16)),&(*(uint *)(native_locals+0)));
  if ((*(uint *)(native_locals+0)) == 2) {
    return 0;
  }
  if ((*(uint *)(native_locals+0)) < 2) {
    return 0;
  }
  if ((*(uint *)(native_locals+0)) != 4) {
    if ((*(int *)(native_locals+8)) < 0) {
      return 0;
    }
    if ((*(int *)(native_locals+8)) < 0x1f) {
      (*(uint *)(native_locals+12)) = (*(uint *)(native_locals+12)) >> (0x1eU - (*(int *)(native_locals+8)) & 0x1f);
      if ((*(int *)(native_locals+4)) == 0) {
        return (*(uint *)(native_locals+12));
      }
      return -(*(uint *)(native_locals+12));
    }
  }
  return 0x80000000 - ((*(int *)(native_locals+4)) == 0);
}
