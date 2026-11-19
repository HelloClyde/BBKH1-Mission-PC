#include "recovered.h"

uint game_83c4b8e0(int param_1,int param_2)

{
  uint uVar1;

  uVar1 = 1;
  if ((*(byte *)(param_2 + 5) - 1 < 4) &&
     (*(ushort *)(param_1 + 0x1c) < *(ushort *)(param_2 + 0x1a))) {
    game_83c13910(0x83c6c62c,100,0);
    uVar1 = 0;
  }
  return uVar1;
}
