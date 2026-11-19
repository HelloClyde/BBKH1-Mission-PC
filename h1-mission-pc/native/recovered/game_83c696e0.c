#include "recovered.h"

ulonglong game_83c696e0(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  ulonglong uVar1;






  (*(int *)(native_locals+4)) = -((int)param_1 >> 0x1f);
  (*(uint *)(native_locals+0)) = 3;
  if (param_1 == 0) {
    (*(uint *)(native_locals+0)) = 2;
  }
  else {
    (*(int *)(native_locals+8)) = 0x3c;
    if ((*(int *)(native_locals+4)) != 0) {
      if (param_1 == 0x80000000) {
        return CONCAT44(DAT_83c7920c,DAT_83c79208);
      }
      param_1 = -param_1;
    }
    (*(uint *)(native_locals+20)) = (int)param_1 >> 0x1f;
    (*(uint *)(native_locals+16)) = param_1;
    if ((*(uint *)(native_locals+20)) < 0x10000000) {
      (*(int *)(native_locals+8)) = 0x3c;
      do {
        (*(uint *)(native_locals+20)) = (*(uint *)(native_locals+20)) << 1 | (*(uint *)(native_locals+16)) >> 0x1f;
        (*(uint *)(native_locals+16)) = (*(uint *)(native_locals+16)) << 1;
        (*(int *)(native_locals+8)) = (*(int *)(native_locals+8)) + -1;
      } while ((*(uint *)(native_locals+20)) < 0x10000000);
    }
  }
  uVar1 = game_83c69d80(&(*(uint *)(native_locals+0)));
  return uVar1;
}
