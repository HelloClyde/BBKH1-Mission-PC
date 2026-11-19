#include "recovered.h"

uint game_83c165a4(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  uVar1 = game_83c16cd0();
  uVar3 = 0;
  if ((uVar1 & 1) != 0) {
    uVar2 = game_83c16dd8();
    uVar2 = uVar1 & 1 & uVar2;
    uVar3 = 0;
    if (uVar2 != 0) {
      uVar3 = game_83c165fc();
      uVar3 = uVar2 & uVar3;
    }
  }
  return uVar3;
}
