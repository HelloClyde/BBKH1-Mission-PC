#include "recovered.h"

uint game_83c3c5f0(void)

{
  uint uVar1;
  uint uVar2;

  uVar2 = 0;
  do {
    uVar1 = (&DAT_83cc8d70)[uVar2 * 2];
    if (uVar1 != 0) {
      (*h1_gui->api_864)(uVar1);
      (&DAT_83cc8d74)[uVar2 * 8] = 0;
      (&DAT_83cc8d70)[uVar2 * 2] = 0;
    }
    uVar1 = uVar2 + 1;
    uVar2 = uVar1 & 0xffff;
  } while (uVar2 < 10000);
  return uVar1;
}
