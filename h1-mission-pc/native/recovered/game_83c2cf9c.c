#include "recovered.h"

uint game_83c2cf9c(void)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;

  uVar1 = (*h1_gui->api_9d8)(0x67);
  uVar2 = (*h1_gui->api_9d8)(0x69);
  bVar3 = uVar1 != 0;
  if (uVar2 != 0) {
    bVar3 = uVar1 != 0 | 2;
  }
  uVar1 = (*h1_gui->api_9d8)(0x6c);
  if (uVar1 != 0) {
    bVar3 = bVar3 | 4;
  }
  uVar1 = (*h1_gui->api_9d8)(0x6a);
  if (uVar1 != 0) {
    bVar3 = bVar3 | 8;
  }
  uVar2 = 0xff;
  uVar1 = 0xff;
  switch(bVar3) {
  case 0:
  case 5:
  case 7:
  case 10:
  case 0xb:
    break;
  case 1:
    uVar1 = 4;
    break;
  case 2:
    uVar1 = 2;
    break;
  case 3:
    uVar1 = 3;
    break;
  case 4:
    uVar1 = 0;
    break;
  case 6:
    uVar1 = 1;
    break;
  case 8:
    uVar1 = 6;
    break;
  case 9:
    uVar1 = 5;
    break;
  case 0xc:
    uVar1 = 7;
    break;
  default:
    goto switchD_83c2d044_default;
  }
  uVar2 = uVar1;
switchD_83c2d044_default:
  return uVar2;
}
