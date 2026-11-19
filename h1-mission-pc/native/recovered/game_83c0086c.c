#include "recovered.h"

uint game_83c0086c(uint param_1,int param_2)

{
  byte bVar1;
  uint uVar2;

  game_83c00bfc(param_2);
  bVar1 = *(byte *)(param_2 + 5);
  uVar2 = 0;
  if (bVar1 < 0xb) {
    uVar2 = (uint)bVar1 * 4;
    switch(bVar1) {
    case 1:
      uVar2 = game_83c00954(param_2);
    case 0:
      break;
    case 2:
      uVar2 = game_83c009a0(param_2);
      break;
    case 3:
      uVar2 = game_83c009e4(param_2);
      break;
    case 4:
      uVar2 = game_83c00a20(param_2);
      break;
    case 5:
      uVar2 = game_83c00a5c(param_2);
      break;
    case 6:
      uVar2 = game_83c00aa8(param_2);
      break;
    case 7:
      uVar2 = game_83c00b1c(param_2);
      break;
    case 8:
      uVar2 = game_83c00b60(param_2);
      break;
    case 9:
      uVar2 = game_83c00b94(param_2);
      break;
    case 10:
      uVar2 = game_83c00bc8(param_2);
    }
  }
  return uVar2;
}
