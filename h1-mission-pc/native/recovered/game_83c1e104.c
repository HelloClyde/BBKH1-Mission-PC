#include "recovered.h"

uint game_83c1e104(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint argument0;

  uVar1 = param_1 & 0xffff;
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = uVar1 * 4;
    if ((param_1 & 0xc000) == 0) {
      argument0 = (&DAT_83cafd40)[uVar1];
      uVar2 = 0;
      if (argument0 != 0) {
        uVar2 = (*h1_gui->api_864)(argument0);
        (&DAT_83cafd40)[uVar1] = 0;
      }
    }
  }
  return uVar2;
}
