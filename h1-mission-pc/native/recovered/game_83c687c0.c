#include "recovered.h"

uint game_83c687c0(uint param_1)

{
  _Alignas(16) byte native_locals[40];
  uint uVar1;





  (*(int *)(native_locals+4)) = -((int)param_1 >> 0x1f);
  (*(uint *)(native_locals+0)) = 3;
  if (param_1 == 0) {
    (*(uint *)(native_locals+0)) = 2;
  }
  else {
    (*(int *)(native_locals+8)) = 0x1e;
    (*(uint *)(native_locals+12)) = param_1;
    if ((*(int *)(native_locals+4)) != 0) {
      if (param_1 == 0x80000000) {
        return DAT_83c7914c;
      }
      (*(uint *)(native_locals+12)) = -param_1;
    }
    if ((*(uint *)(native_locals+12)) < 0x40000000) {
      (*(int *)(native_locals+8)) = 0x1e;
      do {
        (*(uint *)(native_locals+12)) = (*(uint *)(native_locals+12)) << 1;
        (*(int *)(native_locals+8)) = (*(int *)(native_locals+8)) + -1;
      } while ((*(uint *)(native_locals+12)) < 0x40000000);
    }
  }
  uVar1 = game_83c699c0(&(*(uint *)(native_locals+0)));
  return uVar1;
}
