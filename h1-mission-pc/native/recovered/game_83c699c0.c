#include "recovered.h"

uint game_83c699c0(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  uVar1 = *param_1;
  uVar2 = param_1[3];
  uVar3 = 0;
  if (uVar1 < 2) {
    uVar1 = uVar2 | 0x100000;
    uVar3 = 0xff;
    goto LAB_83c699e8;
  }
  if (uVar1 == 4) {
LAB_83c69ae0:
    uVar3 = 0xff;
  }
  else if (uVar1 != 2) {
    uVar1 = 0;
    if (uVar2 == 0) goto LAB_83c699e8;
    uVar1 = param_1[2];
    if ((int)uVar1 < -0x7e) {
      uVar1 = -uVar1 - 0x7e;
      if ((int)uVar1 < 0x1a) {
        uVar2 = uVar2 >> (uVar1 & 0x1f) | (uint)((uVar2 & (1 << (uVar1 & 0x1f)) - 1U) != 0);
      }
      else {
        uVar2 = 0;
      }
      if ((uVar2 & 0x7f) == 0x40) {
        if ((uVar2 & 0x80) != 0) {
          uVar2 = uVar2 + 0x40;
        }
      }
      else {
        uVar2 = uVar2 + 0x3f;
      }
      if (0x3fffffff < uVar2) {
        uVar3 = 1;
      }
    }
    else {
      if (0x7f < (int)uVar1) goto LAB_83c69ae0;
      uVar3 = uVar1 + 0x7f;
      if ((uVar2 & 0x7f) == 0x40) {
        if ((uVar2 & 0x80) != 0) {
          uVar2 = uVar2 + 0x40;
        }
      }
      else {
        uVar2 = uVar2 + 0x3f;
      }
      if ((int)uVar2 < 0) {
        uVar2 = uVar2 >> 1;
        uVar3 = uVar1 + 0x80;
      }
    }
    uVar1 = uVar2 >> 7;
    goto LAB_83c699e8;
  }
  uVar1 = 0;
LAB_83c699e8:
  return uVar1 & 0x7fffff | (uVar3 & 0xff) << 0x17 | param_1[1] << 0x1f;
}
