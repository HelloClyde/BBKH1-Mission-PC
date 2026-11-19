#include "recovered.h"

uint game_83c67e00(void)

{
  DAT_83c794c4 = DAT_83c794c4 * 0x41c64e6d + 0x3039;
  return DAT_83c794c4 / 0xffff & 0x7fff;
}
