#include "recovered.h"

uint game_83c3dab8(uint param_1,short param_2,ushort param_3)

{
  short sVar1;
  uint uVar2;
  H1GuiApi_88c *pHVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;

  iVar8 = (int)param_2;
  iVar9 = 0;
  do {
    iVar7 = iVar9 * 8;
    *(char *)(iVar7 + DAT_83c79560 + 6) = *(char *)(iVar7 + DAT_83c79560 + 6) + -1;
    iVar5 = DAT_83c79560;
    psVar4 = (short *)(iVar7 + DAT_83c79560);
    sVar1 = psVar4[1];
    psVar4[1] = sVar1 + psVar4[2];
    if (((char)psVar4[3] == '\0') || (0x110 < (short)(sVar1 + psVar4[2]))) {
      uVar2 = (*h1_gui->api_88c)();
      pHVar3 = h1_gui->api_88c;
      iVar6 = iVar7 + DAT_83c79560;
      *psVar4 = (short)uVar2 + (short)((int)uVar2 / 0x370) * -0x370 + -200;
      uVar2 = (*pHVar3)();
      pHVar3 = h1_gui->api_88c;
      iVar5 = iVar7 + DAT_83c79560;
      *(short *)(iVar6 + 2) = (short)uVar2 + (short)((int)uVar2 / 3) * -3;
      uVar2 = (*pHVar3)();
      *(char *)(iVar5 + 7) = (char)uVar2 + (char)((int)uVar2 / 2) * -2;
      iVar5 = iVar7 + DAT_83c79560;
      uVar2 = (*h1_gui->api_88c)();
      pHVar3 = h1_gui->api_88c;
      iVar6 = iVar7 + DAT_83c79560;
      *(short *)(iVar5 + 4) = (short)uVar2 + (short)((int)uVar2 / 3) * -3 + 1;
      uVar2 = (*pHVar3)();
      *(char *)(iVar6 + 6) = (char)uVar2 + (char)((int)uVar2 / 0x96) * 'j' + '\n';
      iVar5 = DAT_83c79560;
    }
    if (iVar8 < 1) {
      if (iVar8 < 0) {
        uVar2 = (*h1_gui->api_88c)();
        if (iVar8 + -1 == 0) {
          trap(7);
        }
        sVar1 = *(short *)(iVar7 + iVar5) - (short)((int)uVar2 % (iVar8 + -1));
        goto LAB_83c3dcf4;
      }
      iVar6 = iVar5;
      if ((uint)*(byte *)(iVar7 + iVar5 + 6) % 10 == 0) {
        uVar2 = (*h1_gui->api_88c)();
        iVar5 = DAT_83c79560;
        if ((uVar2 & 1) == 0) {
          psVar4 = (short *)(iVar7 + DAT_83c79560);
          uVar2 = (*h1_gui->api_88c)();
          sVar1 = *psVar4 - ((short)uVar2 +
                            ((short)((ulonglong)((longlong)(int)uVar2 * 0x55555556) >> 0x20) -
                            (short)((int)uVar2 >> 0x1f)) * -3);
        }
        else {
          psVar4 = (short *)(iVar7 + DAT_83c79560);
          uVar2 = (*h1_gui->api_88c)();
          sVar1 = *psVar4 + (short)uVar2 +
                            ((short)((ulonglong)((longlong)(int)uVar2 * 0x55555556) >> 0x20) -
                            (short)((int)uVar2 >> 0x1f)) * -3;
        }
        iVar6 = DAT_83c79560;
        *(short *)(iVar7 + iVar5) = sVar1;
      }
    }
    else {
      uVar2 = (*h1_gui->api_88c)();
      if (iVar8 + 1 == 0) {
        trap(7);
      }
      sVar1 = *(short *)(iVar7 + iVar5) + (short)((int)uVar2 % (iVar8 + 1));
LAB_83c3dcf4:
      iVar6 = DAT_83c79560;
      *(short *)(iVar7 + iVar5) = sVar1;
    }
    psVar4 = (short *)(iVar7 + iVar6);
    resource_draw((uint)param_3,*psVar4,psVar4[1],9,8,(ushort)*(byte *)((int)psVar4 + 7) * 9,0,
                 param_1,1);
    iVar9 = (iVar9 + 1) * 0x10000 >> 0x10;
    if (0x31 < iVar9) {
      return 0;
    }
  } while( true );
}
