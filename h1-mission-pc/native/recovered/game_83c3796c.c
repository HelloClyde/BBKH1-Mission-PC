#include "recovered.h"

uint game_83c3796c(char param_1,uint param_2)

{
  uint uVar1;
  int iVar2;

  if (param_1 == '\a') {
    if (999999 < param_2 != 0) {
      return (uint)(999999 < param_2);
    }
    if ((int)DAT_83cc6dc4 < (int)param_2) {
      param_2 = DAT_83cc6dc4;
    }
    iVar2 = DAT_83cc6624 + param_2;
    if (999999999 < iVar2) {
      param_2 = 999999999 - DAT_83cc6624;
      iVar2 = DAT_83cc6624 + param_2;
    }
    DAT_83cc6dc4 = DAT_83cc6dc4 - param_2;
    DAT_83cc6624 = iVar2;
  }
  else {
    if (param_1 != '\b') {
      return 0xf0000;
    }
    if (999999 < param_2 != 0) {
      return (uint)(999999 < param_2);
    }
    if ((int)DAT_83cc6624 < (int)param_2) {
      param_2 = DAT_83cc6624;
    }
    iVar2 = DAT_83cc6dc4 + param_2;
    if (999999999 < iVar2) {
      param_2 = 999999999 - DAT_83cc6dc4;
      iVar2 = DAT_83cc6dc4 + param_2;
    }
    DAT_83cc6624 = DAT_83cc6624 - param_2;
    DAT_83cc6dc4 = iVar2;
  }
  uVar1 = game_83c3c3a8(0x2712);
  return uVar1;
}
