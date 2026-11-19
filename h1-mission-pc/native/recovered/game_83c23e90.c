#include "recovered.h"

uint game_83c23e90(short param_1)

{
  int in_v0;
  uint uVar1;
  int in_v1;

  uVar1 = 0;
  if (in_v0 <= in_v1 + -1) {
    if (1 < *(byte *)(*(int *)(param_1 * 0x14 + DAT_83cc1068 + 0xc) + 0x11)) {
      game_83c22420(param_1);
    }
    game_83c22628(param_1);
    uVar1 = 1;
  }
  return uVar1;
}
