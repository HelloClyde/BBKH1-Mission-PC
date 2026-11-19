#include "recovered.h"

uint game_83c2a84c(int param_1,ushort param_2)

{
  if (*(char *)(param_1 + 0x1a) == '\x01') {
    if (*(char *)(*(int *)(param_1 + 0x1c) + 0xd) == '\x01') {
      game_83c2a92c(param_1,(uint)param_2);
    }
    else {
      game_83c2a994(param_1,param_2);
    }
  }
  else if (*(char *)(*(int *)(param_1 + 0x1c) + 0xd) == '\x01') {
    game_83c2a8cc(param_1,(uint)param_2);
  }
  else {
    game_83c2a9e4(param_1,param_2);
  }
  return 0;
}
