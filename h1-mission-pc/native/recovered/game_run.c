#include "recovered.h"

uint game_run(void)

{
  uint uVar1;

  uVar1 = (*h1_gui->api_6e0)();
  if (uVar1 != 0) {
    uVar1 = game_83c16450();
    if (uVar1 == 0) {
      uVar1 = (*h1_gui->api_2b8)(0,0x83c6a894,0x83c6a8b4,0);
      return uVar1;
    }
    uVar1 = (*h1_gui->api_6a8)(1);
    if (uVar1 != 0) {
      uVar1 = (*h1_gui->api_aa4)(0x83c6a8c0,1);
      if (uVar1 == 0) {
        return 0;
      }
      uVar1 = (*h1_gui->api_84c)();
      if (uVar1 != 0) {
        game_session_loop();
        (*h1_gui->api_aa8)(0x83c6a8c0,1);
        uVar1 = (*h1_gui->api_850)();
        return uVar1;
      }
    }
  }
  return 0;
}
