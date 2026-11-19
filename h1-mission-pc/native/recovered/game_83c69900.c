#include "recovered.h"

ulonglong game_83c69900(uint param_1,uint param_2,uint param_3,uint param_4,uint param_5,uint param_6
                      )

{
  _Alignas(16) byte native_locals[48];
  ulonglong uVar1;






  (*(uint *)(native_locals+16)) = param_5;
  (*(uint *)(native_locals+20)) = param_6;
  (*(uint *)(native_locals+0)) = param_1;
  (*(uint *)(native_locals+4)) = param_2;
  (*(uint *)(native_locals+8)) = param_3;
  uVar1 = game_83c69d80(&(*(uint *)(native_locals+0)));
  return uVar1;
}
