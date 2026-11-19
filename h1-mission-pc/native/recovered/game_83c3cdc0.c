#include "recovered.h"

uint game_83c3cdc0(void)

{
  uint uVar1;
  uint uVar2;
  H1GuiApi_88c *pHVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;

  uVar7 = 0;
  do {
    uVar2 = DAT_83cc65ac;
    iVar4 = uVar7 * 0xc;
    uVar1 = (*h1_gui->api_88c)();
    pHVar3 = h1_gui->api_88c;
    iVar6 = iVar4 + DAT_83cc65ac;
    *(short *)(iVar4 + uVar2) = (short)uVar1 + (short)((int)uVar1 / 0x2a8) * -0x2a8 + -100;
    uVar2 = (*pHVar3)();
    iVar5 = iVar4 + DAT_83cc65ac;
    *(short *)(iVar6 + 2) = (short)uVar2 + (short)((int)uVar2 / 0x110) * -0x110;
    uVar2 = game_83c67e00();
    *(char *)(iVar5 + 4) = (char)uVar2 + (char)((int)uVar2 / 7) * -7 + '\x03';
    iVar5 = iVar4 + DAT_83cc65ac;
    uVar2 = game_83c67e00();
    *(char *)(iVar5 + 5) = (char)uVar2 + (char)((int)uVar2 / 0x14) * -0x14 + '\n';
    *(undefined1 *)(iVar4 + DAT_83cc65ac + 6) = DAT_83cc65a1;
    *(char *)(iVar4 + DAT_83cc65ac + 7) =
         (char)((int)((uint)*(byte *)(iVar4 + DAT_83cc65ac + 4) * (int)DAT_83cc65a6) >> 7);
    iVar5 = iVar4 + DAT_83cc65ac;
    uVar2 = game_83c67e00();
    uVar7 = uVar7 + 1 & 0xff;
    *(char *)(iVar5 + 8) =
         (char)uVar2 +
         ((char)((ulonglong)((longlong)(int)uVar2 * 0x55555556) >> 0x20) -
         (char)((int)uVar2 >> 0x1f)) * -3 + '\x01';
    uVar2 = DAT_83cc65ac;
    *(undefined1 *)(iVar4 + DAT_83cc65ac + 9) = 1;
  } while (uVar7 < 0x32);
  return uVar2;
}
