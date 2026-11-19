#include "recovered.h"

ulonglong game_83c519d0(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  ulonglong uVar2;

  uVar2 = game_83c545a0(param_1,param_2,param_3,param_4);
  if ((((DAT_83c79380 == 0) && (uVar1 = game_83c51ba0(param_3,param_4), uVar1 == 0)) &&
      (uVar1 = game_83c51ba0(param_1,param_2), uVar1 == 0)) &&
     ((uVar1 = game_83c69380(param_3,param_4,0,0), uVar1 == 0 &&
      (uVar1 = game_83c69380(param_1,param_2,0,0), uVar1 == 0)))) {
    uVar2 = game_83c51bd0(param_1,param_2,param_3,param_4,3);
  }
  return uVar2;
}
