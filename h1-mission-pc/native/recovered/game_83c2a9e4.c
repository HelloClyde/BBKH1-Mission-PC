#include "recovered.h"

uint game_83c2a9e4(int param_1,ushort param_2)

{
  byte bVar1;

  bVar1 = *(byte *)(*(int *)(param_1 + 0x1c) + 0xe);
  if (((bVar1 != 0) && (3 < bVar1)) && (bVar1 == 4)) {
    game_83c2aaa0(param_1,(uint)param_2);
  }
  return 1;
}
