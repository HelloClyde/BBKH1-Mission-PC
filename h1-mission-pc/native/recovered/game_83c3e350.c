#include "recovered.h"

uint game_83c3e350(void)

{
  uint uVar1;
  H1GuiApi_88c *pHVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;

  uVar1 = DAT_83c79560;
  if (DAT_83c79560 == 0) {
    iVar7 = 0;
    DAT_83c79560 = (*h1_gui->api_860)(400);
    (*h1_gui->api_87c)(DAT_83c79560,0,400);
    do {
      iVar6 = iVar7 * 8;
      psVar3 = (short *)(iVar6 + DAT_83c79560);
      uVar1 = (*h1_gui->api_88c)();
      pHVar2 = h1_gui->api_88c;
      iVar5 = iVar6 + DAT_83c79560;
      *psVar3 = (short)uVar1 + (short)((int)uVar1 / 0x370) * -0x370 + -200;
      uVar1 = (*pHVar2)();
      pHVar2 = h1_gui->api_88c;
      iVar4 = iVar6 + DAT_83c79560;
      *(short *)(iVar5 + 2) = (short)uVar1 + (short)((int)uVar1 / 0x110) * -0x110;
      uVar1 = (*pHVar2)();
      *(char *)(iVar4 + 7) = (char)uVar1 + (char)((int)uVar1 / 2) * -2;
      iVar4 = iVar6 + DAT_83c79560;
      uVar1 = (*h1_gui->api_88c)();
      pHVar2 = h1_gui->api_88c;
      iVar6 = iVar6 + DAT_83c79560;
      *(short *)(iVar4 + 4) = (short)uVar1 + (short)((int)uVar1 / 3) * -3 + 1;
      uVar1 = (*pHVar2)();
      iVar7 = (iVar7 + 1) * 0x10000 >> 0x10;
      uVar1 = (int)uVar1 % 0x96 + 10;
      *(char *)(iVar6 + 6) = (char)uVar1;
    } while (iVar7 < 0x32);
  }
  return uVar1;
}
