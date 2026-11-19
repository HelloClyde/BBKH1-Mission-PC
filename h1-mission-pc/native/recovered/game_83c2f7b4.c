#include "recovered.h"

uint game_83c2f7b4(void)

{
  char cVar1;

  if ((DAT_83cc66ca & 0x10) != 0) {
    if ('\0' < DAT_83cc66cb) {
      DAT_83cc66cb = DAT_83cc66cb + -1;
      return 0;
    }
    DAT_83cc66cb = '\n';
    DAT_83cc66ca = 1;
    DAT_83cc66a9 = 0;
  }
  if (DAT_83cc66bc == 2) {
    cVar1 = '\x03';
  }
  else {
    if (DAT_83cc66bc < 3) {
      if (DAT_83cc66bc == 1) {
        game_83c2f8b8();
      }
      goto LAB_83c2f844;
    }
    if (DAT_83cc66bc != 3) {
      if (DAT_83cc66bc == 4) {
        game_83c2ff08();
      }
      goto LAB_83c2f844;
    }
    cVar1 = '\x02';
  }
  game_83c302c8(cVar1);
LAB_83c2f844:
  if (DAT_83cc66a0 != '\0') {
    game_83c0d8c8(0);
  }
  return 1;
}
