#include "recovered.h"

uint game_83c19220(void)

{
  uint uVar1;

  if (DAT_83c79440 == 0) {
    uVar1 = game_83c2e194();
    DAT_83c79440 = DAT_83c79440 | uVar1;
    if (DAT_83c79440 == 0) {
      uVar1 = game_83c2e3c0();
      DAT_83c79440 = DAT_83c79440 | uVar1;
    }
  }
  return 1;
}
