#include "recovered.h"

uint game_83c4b794(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;

  uVar1 = game_83c4b818(param_1,param_2);
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar1 = game_83c4b8e0(param_1,param_2);
    uVar2 = 0;
    if (uVar1 != 0) {
      uVar1 = game_83c4b93c(param_1,param_2);
      uVar2 = 0;
      if (uVar1 != 0) {
        uVar1 = game_83c4b994(param_1,param_2);
        uVar2 = (uint)(uVar1 != 0);
      }
    }
  }
  return uVar2;
}
