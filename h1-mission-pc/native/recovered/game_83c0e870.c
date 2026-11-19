#include "recovered.h"

uint game_83c0e870(uint param_1)

{
  uint uVar1;
  uint uVar2;

  uVar2 = param_1 & 0xffff;
  game_83c111a0(uVar2);
  uVar1 = 0;
  switch((&DAT_83caa9e1)[uVar2 * 0x1a8]) {
  case 2:
    uVar1 = game_83c0eba4(uVar2);
    break;
  case 3:
    uVar1 = game_83c0fbf4(uVar2);
    break;
  case 4:
    uVar1 = game_83c108b4(uVar2);
    break;
  case 5:
    uVar1 = game_83c0d93c(uVar2);
    break;
  case 6:
    uVar1 = game_83c0e958(uVar2);
    break;
  case 7:
    uVar1 = game_83c1021c(uVar2);
    break;
  case 8:
    uVar1 = game_83c0cce8(uVar2,'\a');
  }
  return uVar1;
}
