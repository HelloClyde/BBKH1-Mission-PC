#include "recovered.h"

uint game_83c1e174(uint param_1)

{
  int in_v0;
  uint uVar1;
  uint uVar2;

  if ((param_1 & 0xc000) == 0) {
    uVar1 = (&DAT_83cafd40)[param_1];
    uVar2 = 0;
    if (uVar1 != 0) {
      uVar2 = (*h1_gui->api_864)(uVar1);
      (&DAT_83cafd40)[param_1] = 0;
    }
  }
  else {
    uVar1 = (&DAT_83cc5920)[in_v0];
    uVar2 = 0;
    if (uVar1 != 0) {
      uVar2 = (*h1_gui->api_864)(uVar1);
      (&DAT_83cc5920)[in_v0] = 0;
    }
  }
  return uVar2;
}
