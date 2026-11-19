#include "recovered.h"

uint game_83c697d0(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[56];
  uint uVar1;








  (*(uint *)(native_locals+24)) = param_1;
  (*(uint *)(native_locals+28)) = param_2;
  game_83c6a020(&(*(uint *)(native_locals+24)),&(*(uint *)(native_locals+0)));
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
      uVar1 = 0x3c - (*(int *)(native_locals+8));
      if ((int)(uVar1 * 0x4000000) < 0) {
        (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+20)) >> (uVar1 & 0x1f);
      }
      else {
        (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+16)) >> (uVar1 & 0x1f);
        if (uVar1 * 0x4000000 != 0) {
          (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+16)) | (*(uint *)(native_locals+20)) << (-uVar1 & 0x1f);
        }
      }
      if ((*(int *)(native_locals+4)) == 0) {
        return (*(uint *)(native_locals+16));
      }
      return -(*(uint *)(native_locals+16));
    }
  }
  return 0x80000000 - ((*(int *)(native_locals+4)) == 0);
}
