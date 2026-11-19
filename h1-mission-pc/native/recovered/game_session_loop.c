#include "recovered.h"

char game_session_loop(void)

{
  char cVar1;
  uint uVar2;
  undefined3 extraout_var;

  do {
    uVar2 = game_83c165a4();
    if ((uVar2 == 0) || (DAT_83c793ea != '\0')) {
      game_83c16e00();
      return DAT_83c793ea;
    }
    do {
      uVar2 = title_menu_run();
      if (uVar2 == 0xfe) {
        game_83c16e00();
        return -2;
      }
      if ((uVar2 == 1) || (cVar1 = game_83c178f4(), CONCAT31(extraout_var,cVar1) == 0xfe)) {
        game_83c16e00();
        break;
      }
    } while (DAT_83c793ea == '\0');
  } while( true );
}
