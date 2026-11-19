#include "recovered.h"

ulonglong game_83c51ad0(uint param_1,uint param_2)

{
  uint uVar1;
  ulonglong uVar2;

  uVar2 = game_83c62800(param_1,param_2);
  if (((DAT_83c79380 != -1) && (uVar1 = game_83c51ba0(param_1,param_2), uVar1 == 0)) &&
     (uVar1 = game_83c695c0(param_1,param_2,0,0), (int)uVar1 < 0)) {
    uVar2 = game_83c51bd0(param_1,param_2,param_1,param_2,0x1a);
  }
  return uVar2;
}
