#include "recovered.h"

uint game_83c37a80(int param_1)

{
  uint uVar1;

  uVar1 = 999999999;
  if ((int)(DAT_83cc6624 + param_1) < 1000000000) {
    uVar1 = DAT_83cc6624 + param_1;
  }
  DAT_83cc6624 = uVar1;
  return uVar1;
}
