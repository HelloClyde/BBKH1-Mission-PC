#include "recovered.h"

uint game_83c4b200(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;

  uVar1 = 0;
  if ((param_2 & 0xffff) != 0) {
    do {
      uVar2 = uVar1 + 1 & 0xffff;
      if (*(short *)(uVar1 * 4 + param_1 + 2) == 0) {
        return uVar1;
      }
      uVar1 = uVar2;
    } while (uVar2 < (param_2 & 0xffff));
  }
  return 0xffff;
}
