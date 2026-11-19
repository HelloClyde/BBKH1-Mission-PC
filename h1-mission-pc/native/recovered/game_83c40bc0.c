#include "recovered.h"

uint game_83c40bc0(char *param_1)

{
  uint uVar1;

  if ((param_1[3] == '\0') || (uVar1 = 1, *param_1 != '\x01')) {
    game_83c13910(0x83c6c254,200,0);
    uVar1 = 0;
  }
  return uVar1;
}
