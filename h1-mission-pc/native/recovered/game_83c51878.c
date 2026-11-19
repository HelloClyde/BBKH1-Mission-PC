#include "recovered.h"

uint game_83c51878(void)

{
  undefined2 *in_v1;

  DAT_83c794b4 = in_v1 + 4;
  DAT_83c794c8 = in_v1 + 8;
  *(undefined4 *)(in_v1 + 6) = 1;
  in_v1[8] = 0x45;
  *(undefined4 *)(in_v1 + 10) = 2;
  DAT_83c794b8 = in_v1;
  *in_v1 = 0x45;
  *(undefined1 *)(in_v1 + 1) = 0;
  *(undefined4 *)(in_v1 + 2) = 0;
  in_v1[4] = 0x45;
  *(undefined1 *)(in_v1 + 5) = 0;
  *(undefined1 *)(in_v1 + 9) = 0;
  DAT_83c794b0 = 0;
  game_83c67d68(-0x7e400000,-0x7c400000);
  DAT_83c794c4 = 1;
  DAT_83c794c0 = 0xffffffff;
  return 0xffffffff;
}
