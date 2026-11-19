#include "recovered.h"

uint game_83c221c0(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  uchar *argument0;
  ushort *puVar4;
  int iVar5;
  short *psVar6;
  uint uVar7;
  int iVar8;

  uVar7 = (uint)DAT_83c79446;
  puVar3 = (ushort *)(param_1 * 0x14 + DAT_83cc1068);
  uVar1 = puVar3[1];
  iVar8 = 0;
  psVar6 = DAT_83c79418;
  if (uVar7 != 0) {
    while( true ) {
      puVar4 = (ushort *)(*psVar6 * 0x14 + DAT_83cc1068);
      uVar2 = puVar4[1];
      if (uVar1 < uVar2) break;
      if (((uVar2 == uVar1) && (*puVar3 < *puVar4)) ||
         (iVar8 = (iVar8 + 1) * 0x10000 >> 0x10, psVar6 = psVar6 + 1, (int)uVar7 <= iVar8)) break;
    }
  }
  iVar5 = (int)((uVar7 - iVar8) * 0x10000) >> 0x10;
  if (iVar5 == 0) {
    DAT_83c79418[iVar8] = param_1;
  }
  else {
    uVar7 = iVar5 << 1;
    argument0 = (uchar *)(*h1_gui->api_860)(uVar7);
    if (argument0 == (uchar *)0x0) {
      return 0;
    }
    game_83c510d4(argument0,(uchar *)(DAT_83c79418 + iVar8),uVar7);
    psVar6 = DAT_83c79418 + iVar8;
    *psVar6 = param_1;
    game_83c510d4((uchar *)(psVar6 + 1),argument0,uVar7);
    (*h1_gui->api_864)((uint)argument0);
  }
  uVar7 = (uint)DAT_83c79446;
  DAT_83c79446 = (short)(uVar7 + 1);
  return uVar7 + 1;
}
