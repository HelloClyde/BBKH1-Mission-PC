#include "recovered.h"

uint game_83c64070(int *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  uVar1 = DAT_83c7889c;
  uVar3 = DAT_83c78898;
  uVar2 = game_83c69380(param_1[2],param_1[3],DAT_83c78898,DAT_83c7889c);
  if (uVar2 == 0) {
    *param_2 = uVar3;
    param_2[1] = uVar1;
    uVar3 = 0;
  }
  else if ((*param_1 < -0x29) &&
          ((*param_1 != -0x2a ||
           (uVar3 = game_83c69530(param_1[4],param_1[5],DAT_83c788c0,DAT_83c788c4), (int)uVar3 < 0)))
          ) {
    uVar3 = game_83c63b98(param_1,(ulonglong *)param_2,param_3);
  }
  else {
    uVar3 = game_83c6351c(param_1,(ulonglong *)param_2,param_3);
  }
  return uVar3;
}
