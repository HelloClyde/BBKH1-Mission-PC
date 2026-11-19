#include "recovered.h"

uint game_83c387d8(int param_1,int *param_2)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  H1GuiApi *pHVar4;
  uint uVar5;
  uchar *argument0;
  int iVar6;
  int *piVar7;
  int iVar8;
  uint uVar9;
  char *pcVar10;

  iVar6 = *param_2;
  *param_2 = iVar6 + 1;
  uVar9 = (uint)*(byte *)(param_1 + iVar6 + 1);
  pcVar10 = (char *)(param_1 + iVar6 + 3);
  *param_2 = iVar6 + 2;
  uVar1 = *(undefined1 *)(param_1 + iVar6 + 2);
  *param_2 = iVar6 + 3;
  uVar5 = game_83c50d94(pcVar10);
  *param_2 = *param_2 + uVar5 + 1;
  if (uVar9 < 5) {
    argument0 = (uchar *)(*h1_gui->api_860)(0x1ea);
    uVar5 = 0;
    if (argument0 != (uchar *)0x0) {
      game_83c510ac(argument0,'\0',0x1ea);
      game_83c13578(pcVar10,(int)argument0);
      game_83c510ac((uchar *)(&DAT_83cc5310 + uVar9 * 0x5b),'\0',0xb6);
      uVar5 = 0;
      iVar6 = 0;
      do {
        iVar6 = uVar9 * 0xb6 + iVar6;
        piVar7 = (int *)(argument0 + uVar5 * 0x10);
        iVar8 = uVar9 * 0xb6 + uVar5;
        uVar5 = uVar5 + 1 & 0xff;
        if (*piVar7 == 0) break;
        iVar2 = *piVar7;
        iVar3 = piVar7[2];
        *(short *)((int)&DAT_83cc5310 + iVar6) = (short)piVar7[1];
        *(short *)((int)&DAT_83cc5312 + iVar6) = (short)iVar2;
        (&DAT_83cc5388)[iVar8] = (uchar)iVar3;
        (&DAT_83cc53a6)[iVar8] = (uchar)piVar7[3];
        iVar6 = uVar5 << 2;
      } while (uVar5 < 0x1e);
      pHVar4 = h1_gui;
      (&DAT_83cc53c4)[uVar9 * 0xb6] = uVar1;
      uVar5 = (*pHVar4->api_864)((uint)argument0);
    }
  }
  return uVar5;
}
