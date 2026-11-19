#include "recovered.h"

uint game_83c236f8(short param_1,short param_2)

{
  uchar *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;

  uVar5 = (uint)param_1;
  DAT_83cc1060 = 0;
  DAT_83cc1062 = 0;
  DAT_83cc1064 = 0;
  DAT_83cc1066 = 0;
  DAT_83c79446 = 0;
  DAT_83c7944e = 0;
  if (DAT_83c79418 != (uchar *)0x0) {
    (*h1_gui->api_864)((uint)DAT_83c79418);
  }
  DAT_83c79418 = (uchar *)0x0;
  if (DAT_83c793d4 != 0) {
    (*h1_gui->api_864)(DAT_83c793d4);
  }
  DAT_83c793d4 = 0;
  if (DAT_83c79410 != 0) {
    (*h1_gui->api_864)(DAT_83c79410);
  }
  DAT_83c79410 = 0;
  if (DAT_83cc1068 != (uchar *)0x0) {
    (*h1_gui->api_864)((uint)DAT_83cc1068);
  }
  DAT_83cc1068 = (uchar *)0x0;
  if (DAT_83cc106c != (undefined2 *)0x0) {
    (*h1_gui->api_864)((uint)DAT_83cc106c);
  }
  DAT_83cc106c = (undefined2 *)0x0;
  DAT_83cc1060 = param_1;
  DAT_83cc1062 = param_2;
  DAT_83c79418 = (uchar *)(*h1_gui->api_860)(uVar5 << 1);
  DAT_83c793d4 = (*h1_gui->api_860)(uVar5);
  DAT_83c79410 = (*h1_gui->api_860)(uVar5 << 1);
  DAT_83cc1068 = (uchar *)(*h1_gui->api_860)(uVar5 * 0x14);
  DAT_83cc106c = (undefined2 *)(*h1_gui->api_860)((int)param_2 << 2);
  if ((((DAT_83c79418 == (uchar *)0x0) || (DAT_83c793d4 == 0)) || (DAT_83c79410 == 0)) ||
     ((DAT_83cc1068 == (uchar *)0x0 || (DAT_83cc106c == (undefined2 *)0x0)))) {
    (*h1_gui->api_864)((uint)DAT_83c79418);
    (*h1_gui->api_864)(DAT_83c793d4);
    (*h1_gui->api_864)(DAT_83c79410);
    (*h1_gui->api_864)((uint)DAT_83cc1068);
    (*h1_gui->api_864)((uint)DAT_83cc106c);
    uVar5 = 0;
  }
  else {
    iVar4 = (int)DAT_83cc1060;
    DAT_83cc1066 = 0;
    DAT_83cc1064 = 0;
    DAT_83c79446 = 0;
    iVar6 = (int)DAT_83cc1062;
    game_83c510ac(DAT_83c79418,0xff,iVar4 << 1);
    game_83c510ac(DAT_83cc1068,'\0',iVar4 * 0x14);
    iVar3 = 0;
    puVar1 = DAT_83cc1068;
    if (0 < iVar4) {
      do {
        iVar3 = (iVar3 + 1) * 0x10000 >> 0x10;
        puVar1[4] = 0xff;
        puVar1[5] = 0xff;
        puVar1[6] = 0xff;
        puVar1[7] = 0xff;
        puVar1 = puVar1 + 0x14;
      } while (iVar3 < iVar4);
    }
    iVar3 = 0;
    puVar2 = DAT_83cc106c;
    if (0 < iVar6) {
      do {
        iVar4 = iVar3 + 1;
        iVar3 = iVar4 * 0x10000 >> 0x10;
        *puVar2 = 0xffff;
        puVar2[1] = (short)iVar4;
        puVar2 = puVar2 + 2;
      } while (iVar3 < iVar6);
    }
    DAT_83c793de = 0;
    uVar5 = 1;
  }
  return uVar5;
}
