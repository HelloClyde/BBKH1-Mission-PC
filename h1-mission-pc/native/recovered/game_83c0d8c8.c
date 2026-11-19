#include "recovered.h"

uint game_83c0d8c8(uint param_1)

{
  uint uVar1;

  uVar1 = param_1 & 0xff;
  if ((&DAT_83cc66a0)[uVar1 * 0x7d8] == '\x01') {
    game_83c0bc80(uVar1);
  }
  else if ((&DAT_83cc66a0)[uVar1 * 0x7d8] == '\x02') {
    game_83c0c4c4(uVar1);
  }
  return 1;
}
