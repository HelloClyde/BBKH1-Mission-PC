#include "recovered.h"

uint game_83c170b4(uint param_1)

{
  uint uVar1;

  uVar1 = (*h1_gui->api_934)(param_1,0x83c6a72c);
  if (uVar1 == 0) {
    uVar1 = (*h1_gui->api_934)(param_1,0x83c6a730);
    if (uVar1 == 0) {
      return 0;
    }
    (*h1_gui->api_94c)(0x83c6b7c0,4,1,uVar1);
    (*h1_gui->api_94c)(0x83c6b7c4,1,1,uVar1);
    (*h1_gui->api_94c)(0x83c6a734,1,1,uVar1);
    (*h1_gui->api_94c)(0x83c6b7c8,4,1,uVar1);
    (*h1_gui->api_94c)(0x83c6a734,1,1,uVar1);
    (*h1_gui->api_94c)(0x83c6b7cc,2,0x11,uVar1);
    (*h1_gui->api_94c)(0x83c6a734,1,1,uVar1);
    (*h1_gui->api_924)(uVar1);
    uVar1 = (*h1_gui->api_934)(param_1,0x83c6a72c);
  }
  game_83c1c41c(uVar1);
  game_83c1c4dc(uVar1);
  game_83c1c57c(uVar1);
  (*h1_gui->api_924)(uVar1);
  return 1;
}
