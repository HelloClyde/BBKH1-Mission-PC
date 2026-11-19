#include "recovered.h"

uint game_83c0e550(uint param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;
  uint uVar7;

  uVar7 = 1;
  iVar1 = 4;
  do {
    if (*(short *)((int)&DAT_83c795a0 + iVar1) == 0) break;
    uVar7 = uVar7 + 1 & 0xff;
    iVar1 = uVar7 << 2;
  } while (uVar7 < 0x32);
  uVar7 = uVar7 - 1 & 0xff;
  if (uVar7 < 3) {
    uVar3 = (*h1_gui->api_88c)();
    iVar1 = (int)uVar3 % (int)(uVar7 + 1);
    if (uVar7 + 1 == 0) {
      trap(7);
    }
  }
  else {
    uVar2 = (*h1_gui->api_88c)();
    uVar3 = uVar2 + 3;
    if (-1 < (int)uVar2) {
      uVar3 = uVar2;
    }
    iVar1 = uVar2 + ((int)uVar3 >> 2) * -4;
  }
  uVar2 = 1;
  uVar3 = game_83c67de0(iVar1);
  iVar1 = 4;
  do {
    puVar6 = (ushort *)((int)&DAT_83c795a2 + iVar1);
    if (*(short *)((int)&DAT_83c795a0 + iVar1) == 0) break;
    if (*puVar6 == 0) {
      *puVar6 = 1;
    }
    else if (100 < *puVar6) {
      *puVar6 = 100;
    }
    uVar2 = uVar2 + 1 & 0xffff;
    iVar1 = uVar2 << 2;
  } while (uVar2 < 0x32);
  uVar2 = 0;
  if ((uVar3 & 0xff) != 0) {
    do {
      uVar4 = (*h1_gui->api_88c)();
      if (uVar7 == 0) {
        trap(7);
      }
      iVar1 = game_83c67de0((int)uVar4 % (int)uVar7);
      iVar5 = (param_1 & 0xffff) * 0xd4 + uVar2;
      uVar2 = uVar2 + 1 & 0xffff;
      *(ushort *)(&DAT_83caab20 + iVar5 * 2) = (&DAT_83c795a0)[(iVar1 + 1U & 0xff) * 2];
    } while (uVar2 < (uVar3 & 0xff));
  }
  uVar7 = (*h1_gui->api_88c)();
  if (DAT_83c795a0 + 1 == 0) {
    trap(7);
  }
  uVar7 = game_83c67de0((int)uVar7 % (int)(DAT_83c795a0 + 1));
  *(uint *)(&DAT_83caa9b4 + (param_1 & 0xffff) * 0x1a8) = uVar7;
  return uVar7;
}
