#include "recovered.h"

int game_83c67f30(uint param_1)

{
  uint uVar1;

  uVar1 = game_83c686a0(param_1,DAT_83c79148);
  if ((int)uVar1 < 0) {
    uVar1 = game_83c68880(param_1);
  }
  else {
    uVar1 = game_83c681dc(param_1,DAT_83c7914c);
    uVar1 = game_83c68880(uVar1);
    uVar1 = uVar1 + 0x80000000;
  }
  return uVar1;
}
