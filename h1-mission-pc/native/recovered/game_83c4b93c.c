#include "recovered.h"

uint game_83c4b93c(int param_1,int param_2)

{
  uint uVar1;

  if ((*(char *)(param_2 + 5) == '\x05') &&
     (*(ushort *)(param_1 + 0x22) < *(ushort *)(param_2 + 0x1c))) {
    game_83c13910(0x83c6c640,100,0);
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
