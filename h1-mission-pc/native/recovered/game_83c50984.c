#include "recovered.h"

uint game_83c50984(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;

  uVar2 = param_2 & 0xff;
  uVar1 = 0x20;
  if (uVar2 != 2) {
    if (uVar2 < 3) {
      if (uVar2 == 1) {
        return 0x33;
      }
    }
    else if (uVar2 - 0xb < 5) {
      return 0x1e;
    }
    uVar1 = 0;
  }
  return uVar1;
}
