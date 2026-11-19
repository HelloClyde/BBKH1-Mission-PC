#include "recovered.h"

int game_83c187a8(void)

{
  uint uVar1;

  uVar1 = game_83c18844();
  if (uVar1 == 2) {
    uVar1 = 0xfe;
  }
  else if ((int)uVar1 < 3) {
    if (uVar1 == 0) {
      game_83c1ad88();
    }
    else if (uVar1 == 1) {
      game_83c34aa4(DAT_83c79438);
      uVar1 = 0xfe;
    }
  }
  else if ((uVar1 == 3) || (uVar1 == 0xfe)) {
    uVar1 = 0;
  }
  return uVar1;
}
