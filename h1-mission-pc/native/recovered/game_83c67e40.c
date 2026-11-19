#include "recovered.h"

uint game_83c67e40(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;

  if ((param_2 == DAT_83c794b4) || (uVar2 = 0xffffffff, param_2 == DAT_83c794c8)) {
    uVar1 = game_83c519c4();
    uVar2 = 0xffffffff;
    if (0 < (int)uVar1) {
      uVar2 = param_1;
    }
  }
  return uVar2;
}
