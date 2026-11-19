#include "recovered.h"

uint game_83c69b30(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;

  uVar1 = *param_1;
  uVar3 = uVar1 >> 0x17 & 0xff;
  param_2[1] = uVar1 >> 0x1f;
  uVar4 = uVar1 & 0x7fffff;
  if (uVar3 == 0) {
    uVar2 = 2;
    if (uVar4 != 0) {
      uVar4 = uVar4 << 7;
      uVar1 = 0xffffff82;
      uVar3 = (uint)(0x3fffffff < uVar4);
      param_2[2] = 0xffffff82;
      *param_2 = 3;
      if (uVar3 == 0) {
        do {
          uVar4 = uVar4 << 1;
          uVar3 = (uint)(0x3fffffff < uVar4);
          uVar1 = uVar1 - 1;
        } while (uVar3 == 0);
        param_2[2] = uVar1;
      }
LAB_83c69b9c:
      param_2[3] = uVar4;
      return uVar3;
    }
  }
  else if (uVar3 == 0xff) {
    uVar2 = 4;
    if (uVar4 != 0) {
      uVar3 = 1;
      if ((uVar1 & 0x100000) == 0) {
        *param_2 = 0;
      }
      else {
        *param_2 = 1;
      }
      goto LAB_83c69b9c;
    }
  }
  else {
    param_2[3] = uVar4 << 7 | 0x40000000;
    uVar2 = 3;
    param_2[2] = uVar3 - 0x7f;
  }
  *param_2 = uVar2;
  return uVar2;
}
