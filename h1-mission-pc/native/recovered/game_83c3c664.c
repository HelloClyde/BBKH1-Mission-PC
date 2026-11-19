#include "recovered.h"

uint game_83c3c664(uint param_1)

{
  uint uVar1;

  if ((param_1 & 0xff) < 100) {
    uVar1 = (*h1_system->api_40)(param_1 & 0xff);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
