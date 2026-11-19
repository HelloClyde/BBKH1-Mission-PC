#include "recovered.h"

uint game_83c0af78(void)

{
  int in_v1;
  uint in_a0;
  uint uVar1;

  uVar1 = 0;
  if (in_v1 == 1) {
    uVar1 = game_83c0aff8(in_a0);
  }
  else if (in_v1 < 2) {
    if (in_v1 == 0) {
      game_83c0b458(in_a0);
      uVar1 = 0;
    }
  }
  else if ((in_v1 != 3) && (in_v1 == 5)) {
    uVar1 = game_83c0b1e0(in_a0);
  }
  return uVar1;
}
