#include "recovered.h"

uint game_83c3c16c(int *param_1)

{
  _Alignas(16) byte native_locals[32];
  uint uVar1;


  uVar1 = resource_load(0x2711,(*(int (*)[2])(native_locals+0)));
  *param_1 = uVar1;
  if (uVar1 != 0) {
    *(undefined1 *)(param_1 + 8) = 1;
    param_1[1] = (*(int (*)[2])(native_locals+0))[0];
  }
  else {
    *(undefined1 *)(param_1 + 8) = 0xff;
    param_1[1] = 0;
  }
  return (uint)(uVar1 != 0);
}
