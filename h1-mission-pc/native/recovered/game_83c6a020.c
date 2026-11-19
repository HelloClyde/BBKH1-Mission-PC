#include "recovered.h"

uint game_83c6a020(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;

  uVar1 = param_1[1];
  uVar3 = uVar1 >> 0x14 & 0x7ff;
  uVar4 = *param_1;
  uVar5 = uVar1 & 0xfffff;
  param_2[1] = uVar1 >> 0x1f;
  if (uVar3 == 0) {
    if (uVar4 != 0 || uVar5 != 0) {
      uVar5 = uVar5 << 8 | uVar4 >> 0x18;
      uVar3 = 0xfffffc02;
      uVar4 = uVar4 << 8;
      param_2[2] = 0xfffffc02;
      *param_2 = 3;
      if (uVar5 < 0x10000000) {
        uVar1 = 0xfffffc02;
        do {
          uVar5 = uVar5 << 1 | uVar4 >> 0x1f;
          uVar3 = (uint)(0xfffffff < uVar5);
          uVar4 = uVar4 << 1;
          uVar1 = uVar1 - 1;
        } while (uVar3 == 0);
        param_2[2] = uVar1;
      }
LAB_83c6a0bc:
      param_2[4] = uVar4;
      param_2[5] = uVar5;
      return uVar3;
    }
    uVar2 = 2;
  }
  else if (uVar3 == 0x7ff) {
    uVar2 = 4;
    if (uVar4 != 0 || uVar5 != 0) {
      uVar3 = 1;
      if ((uVar1 & 0x80000) == 0) {
        *param_2 = 0;
      }
      else {
        *param_2 = 1;
      }
      goto LAB_83c6a0bc;
    }
  }
  else {
    param_2[4] = uVar4 << 8;
    param_2[5] = uVar5 << 8 | uVar4 >> 0x18 | 0x10000000;
    uVar2 = 3;
    param_2[2] = uVar3 - 0x3ff;
  }
  *param_2 = uVar2;
  return uVar2;
}
