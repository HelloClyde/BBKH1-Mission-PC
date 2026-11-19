#include "recovered.h"

uint game_83c1d568(uint param_1,uint param_2,uint param_3)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;

  uVar6 = param_3 & 0xff;
  uVar7 = param_1 & 0xffff;
  if (8 < uVar6 - 2) {
    return uVar7;
  }
  if ((param_2 & 0xffff) <= uVar7) {
    return uVar7;
  }
  uVar8 = ((param_2 & 0xffff) - uVar7) + 1 & 0xffff;
  if (uVar8 < uVar6) {
    return uVar7;
  }
  uVar3 = game_83c67e00();
  if (uVar8 == 0) {
    trap(7);
  }
  uVar4 = game_83c67de0((int)uVar3 % (int)uVar8);
  uVar5 = game_83c67e00();
  uVar3 = uVar5 + 0x3ff;
  if (-1 < (int)uVar5) {
    uVar3 = uVar5;
  }
  uVar3 = game_83c67de0(uVar5 + ((int)uVar3 >> 10) * -0x400);
  uVar3 = uVar3 & 0xffff;
  if (uVar6 == 0) {
    trap(7);
  }
  bVar2 = false;
  switch((uVar4 & 0xffff) / (uVar8 / uVar6) & 0xff) {
  case 0:
    bVar1 = uVar3 < 0x301;
    break;
  case 1:
    bVar1 = uVar3 - 0x301 < 0xc0;
    break;
  case 2:
    bVar1 = uVar3 - 0x3c1 < 0x20;
    break;
  case 3:
    bVar1 = uVar3 - 0x3e1 < 10;
    break;
  case 4:
    bVar1 = uVar3 - 0x3eb < 6;
    break;
  case 5:
    bVar1 = uVar3 - 0x3f1 < 5;
    break;
  case 6:
    bVar1 = uVar3 - 0x3f6 < 4;
    break;
  case 7:
    bVar1 = uVar3 - 0x3fa < 3;
    break;
  case 8:
    bVar1 = uVar3 - 0x3fd < 2;
    break;
  case 9:
    bVar2 = uVar3 == 0x3ff;
    goto LAB_83c1d694;
  default:
    goto switchD_83c1d67c_default;
  }
  if (bVar1) {
    bVar2 = true;
  }
LAB_83c1d694:
  if (bVar2) {
    uVar7 = (uVar4 & 0xffff) + uVar7 & 0xffff;
  }
switchD_83c1d67c_default:
  return uVar7;
}
