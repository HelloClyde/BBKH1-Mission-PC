#include "recovered.h"

uint game_entry(void)

{
  uint uVar1;

  game_initialize();
  uVar1 = game_run();
  return uVar1;
}
