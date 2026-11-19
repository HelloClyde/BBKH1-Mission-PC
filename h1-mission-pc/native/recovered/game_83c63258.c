#include "recovered.h"

int game_83c63258(int *param_1,int *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  uVar3 = DAT_83c7889c;
  uVar2 = DAT_83c78898;
  uVar1 = game_83c69380(param_1[2],param_1[3],DAT_83c78898,DAT_83c7889c);
  if (uVar1 == 0) {
    uVar2 = game_83c69380(param_2[2],param_2[3],uVar2,uVar3);
    uVar2 = -(uint)(uVar2 != 0);
  }
  else {
    uVar3 = game_83c69380(param_2[2],param_2[3],uVar2,uVar3);
    uVar2 = 1;
    if (((uVar3 != 0) && (*param_1 <= *param_2)) && (uVar2 = 0xffffffff, *param_2 <= *param_1)) {
      uVar2 = game_83c63180((int)param_1,(int)param_2,param_3);
    }
  }
  return uVar2;
}
