#include "recovered.h"

uint game_83c3c21c(uint *param_1,uint param_2)

{
  uint uVar1;

  uVar1 = 0;
  if (param_1 != (uint *)0x0) {
    uVar1 = 1;
    if (*param_1 == 0) {
      *(undefined1 *)((int)param_1 + 0x21) = 0;
      param_1[1] = 0;
      *(undefined1 *)(param_1 + 8) = 0;
    }
    else {
      (*h1_gui->api_864)(*param_1);
      *(undefined1 *)((int)param_1 + 0x21) = 0;
      *(undefined1 *)(param_1 + 8) = 0;
      *param_1 = 0;
      (&DAT_83cafd40)[param_2 & 0xffff] = 0;
      param_1[1] = 0;
      uVar1 = 1;
    }
  }
  return uVar1;
}
