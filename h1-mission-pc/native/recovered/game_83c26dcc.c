#include "recovered.h"

uint game_83c26dcc(int param_1)

{
  byte bVar1;
  uint uVar2;

  bVar1 = *(byte *)(*(int *)(param_1 + 0x1c) + 0x2c);
  uVar2 = 0;
  if (bVar1 == 2) {
    uVar2 = game_83c29304((short *)param_1);
  }
  else if (bVar1 < 3) {
    if (bVar1 == 1) {
      game_83c288dc((short *)param_1);
      uVar2 = 0;
    }
  }
  else if (bVar1 == 3) {
    game_83c29cb4(param_1);
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    if (bVar1 == 4) {
      uVar2 = game_83c2a638((short *)param_1);
    }
  }
  return uVar2;
}
