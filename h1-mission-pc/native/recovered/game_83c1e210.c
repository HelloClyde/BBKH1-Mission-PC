#include "recovered.h"

uint game_83c1e210(uint param_1)

{
  uint argument0;
  uint uVar1;

  uVar1 = 0;
  if (((param_1 & 0xc000) != 0) && (argument0 = (&DAT_83cc5920)[param_1 & 0x3fff], argument0 != 0))
  {
    (*h1_gui->api_864)(argument0);
    (&DAT_83cc5920)[param_1 & 0x3fff] = 0;
    uVar1 = 1;
  }
  return uVar1;
}
