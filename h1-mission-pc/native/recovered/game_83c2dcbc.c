#include "recovered.h"

uint game_83c2dcbc(void)

{
  uint in_v0;
  uint argument0;
  uint uVar1;
  uint uVar2;

  uVar1 = (uint)DAT_83c79484;
  uVar2 = 0;
  if (uVar1 != 0) {
    in_v0 = 0;
    do {
      argument0 = *(uint *)((int)&DAT_83c7ceb0 + in_v0);
      if (argument0 != 0) {
        (*h1_gui->api_864)(argument0);
        uVar1 = (uint)DAT_83c79484;
        *(uint *)((int)&DAT_83c7ceb0 + in_v0) = 0;
      }
      uVar2 = uVar2 + 1 & 0xffff;
      in_v0 = uVar2 << 3;
    } while (uVar2 < uVar1);
  }
  DAT_83c79484 = 0;
  return in_v0;
}
