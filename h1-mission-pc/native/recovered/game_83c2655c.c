#include "recovered.h"

uint game_83c2655c(short param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;

  uVar1 = 0;
  if ((param_3 & 0xffff) != 0) {
    do {
      uVar2 = uVar1 + 1 & 0xffff;
      if (*(short *)(uVar1 * 0x48 + param_2) == param_1) {
        return uVar1;
      }
      uVar1 = uVar2;
    } while (uVar2 < (param_3 & 0xffff));
  }
  return 0xffff;
}
