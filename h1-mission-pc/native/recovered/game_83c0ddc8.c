#include "recovered.h"

uint game_83c0ddc8(ushort *param_1,short *param_2,short *param_3,uchar *param_4,uchar *param_5,
                 char *param_6,ushort *param_7,ushort *param_8,short *param_9,short *param_10,
                 char *param_11,char *param_12)

{
  H1GuiApi *pHVar1;
  int iVar2;
  uint uVar3;
  H1GuiApi_88c *pHVar4;
  ushort uVar5;
  uint uVar6;
  ushort *puVar7;
  short *psVar8;
  ushort uVar9;
  uint uVar10;
  ushort uVar11;

  uVar10 = 0;
  iVar2 = 0;
  do {
    if (*(short *)((int)&DAT_83c7e830 + iVar2) == 0) break;
    uVar10 = uVar10 + 1 & 0xff;
    iVar2 = uVar10 << 2;
  } while (uVar10 < 10);
  uVar6 = 0;
  if (uVar10 != 0) {
    uVar6 = 0;
    do {
      puVar7 = &DAT_83c7e832 + uVar6 * 2;
      if ((&DAT_83c7e830)[uVar6 * 2] == 0) break;
      if (*puVar7 == 0) {
        *puVar7 = 1;
      }
      else if (100 < *puVar7) {
        *puVar7 = 100;
      }
      uVar6 = uVar6 + 1 & 0xffff;
    } while (uVar6 < 10);
    uVar11 = 0;
    do {
      uVar6 = (*h1_gui->api_88c)();
      if (uVar10 == 0) {
        trap(7);
      }
      uVar3 = game_83c67de0((int)uVar6 % (int)uVar10);
      uVar9 = (&DAT_83c7e832)[(uVar3 & 0xff) * 2];
      uVar6 = (*h1_gui->api_88c)();
      iVar2 = game_83c67de0((int)uVar6 % 100);
      uVar5 = uVar11 + 1;
    } while (((int)(uint)uVar9 <= iVar2) && (uVar11 = uVar5, uVar5 < 500));
    uVar6 = 0;
    if (uVar11 != 500) {
      *param_1 = (&DAT_83c7e830)[(uVar3 & 0xff) * 2];
      uVar11 = 0;
      do {
        uVar10 = (*h1_gui->api_88c)();
        if (FIELD2(DAT_83c79af4,2) == 0) {
          trap(7);
        }
        iVar2 = game_83c67de0((int)uVar10 % (int)(uint)FIELD2(DAT_83c79af4,2));
        pHVar1 = h1_gui;
        *param_2 = (short)iVar2;
        uVar10 = (*pHVar1->api_88c)();
        if (DAT_83c79af8 == 0) {
          trap(7);
        }
        iVar2 = game_83c67de0((int)uVar10 % (int)(uint)DAT_83c79af8);
        *param_3 = (short)iVar2;
        psVar8 = (short *)(((int)(short)iVar2 * (uint)FIELD2(DAT_83c79af4,2) + (int)*param_2) * 4 +
                          DAT_83c79b14);
        uVar9 = uVar11 + 1;
      } while ((((*psVar8 < 0) || (psVar8[1] < 0)) || ((psVar8[1] & 0x6000U) != 0)) &&
              (uVar11 = uVar9, uVar9 < 500));
      uVar6 = 0;
      if (uVar11 != 500) {
        uVar6 = (*h1_gui->api_88c)();
        uVar10 = uVar6 + 7;
        if (-1 < (int)uVar6) {
          uVar10 = uVar6;
        }
        iVar2 = game_83c67de0(uVar6 + ((int)uVar10 >> 3) * -8);
        *param_4 = (uchar)iVar2;
        *param_5 = '\x06';
        uVar10 = (*h1_gui->api_88c)();
        iVar2 = game_83c67de0((int)uVar10 % 3);
        *param_6 = (char)iVar2 + '\b';
        *param_7 = 0;
        *param_8 = 0;
        *param_9 = *param_2;
        pHVar4 = h1_gui->api_88c;
        *param_10 = *param_3;
        uVar10 = (*pHVar4)();
        iVar2 = game_83c67de0((int)uVar10 % 0x14);
        *param_11 = (char)iVar2 + '\x14';
        uVar10 = (*h1_gui->api_88c)();
        iVar2 = game_83c67de0((int)uVar10 % 0x14);
        *param_12 = (char)iVar2 * '\x04' + 'P';
        uVar6 = 1;
      }
    }
  }
  return uVar6;
}
