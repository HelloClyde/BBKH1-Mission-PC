#include "recovered.h"

uint game_83c1c41c(uint param_1)

{
  uint uVar1;

  uVar1 = (*h1_system->api_44)();
  DAT_83c79430 = (undefined2)uVar1;
  (*h1_gui->api_944)(param_1,0,0);
  (*h1_gui->api_940)(0x83c793e4,4,1,param_1);
  (*h1_gui->api_940)(0x83c79428,1,1,param_1);
  uVar1 = 0;
  if (DAT_83c793e4 != 0) {
    uVar1 = (uint)DAT_83c79428;
  }
  game_83c3c664(uVar1);
  return 1;
}
