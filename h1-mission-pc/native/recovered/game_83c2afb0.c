#include "recovered.h"

/* WARNING: Removing unreachable block (ram,0x83c2b614) */
/* WARNING: Removing unreachable block (ram,0x83c2b518) */
/* WARNING: Removing unreachable block (ram,0x83c2b400) */
/* WARNING: Removing unreachable block (ram,0x83c2b254) */
/* WARNING: Removing unreachable block (ram,0x83c2b108) */
/* WARNING: Removing unreachable block (ram,0x83c2b164) */
/* WARNING: Removing unreachable block (ram,0x83c2b39c) */
/* WARNING: Removing unreachable block (ram,0x83c2b4a8) */
/* WARNING: Removing unreachable block (ram,0x83c2b58c) */
/* WARNING: Removing unreachable block (ram,0x83c2b690) */

uint game_83c2afb0(ushort param_1,short param_2,short param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;

  uVar2 = (uint)DAT_83c793c4;
  if (uVar2 == 0) {
    uVar2 = 1;
    DAT_83c793c4 = 1;
  }
  if (0x50 < uVar2) {
    DAT_83c793c4 = 0x50;
    uVar2 = 0x50;
  }
  iVar1 = (int)(uVar2 - 1) >> 0x1f;
  iVar3 = (int)(uVar2 - 1) / 0x14 + iVar1;
  iVar4 = iVar3 - iVar1;
  if (iVar4 == 1) {
    uVar2 = 0x20;
  }
  else if (iVar4 < 2) {
    if (iVar3 != iVar1) {
LAB_83c2b078:
      DAT_83c793a8 = 0;
      goto LAB_83c2b080;
    }
    uVar2 = 0x1f;
  }
  else if (iVar4 == 2) {
    uVar2 = 0x21;
  }
  else {
    if (iVar4 != 3) goto LAB_83c2b078;
    uVar2 = 0x22;
  }
  game_83c37b40(99,'\x01',uVar2);
LAB_83c2b080:
  uVar8 = (uint)DAT_83c793a8;
  game_83c37b40(99,'\x01',0x23);
  uVar7 = (uint)DAT_83c793a8;
  resource_draw(uVar8,0,0,0x1e0,0x110,0,0,0,0);
  resource_draw(uVar7,0xa5,0xf8,0xf,4,0,0,0,0);
  uVar2 = game_83c67e00();
  uVar6 = 0;
  iVar1 = game_83c67de0((int)uVar2 % 5);
  game_83c13760(iVar1);
  game_83c2dcbc();
  resource_draw(uVar7,0xb4,0xf8,0xf,4,0,0,0,0);
  uVar2 = game_83c67e00();
  iVar1 = game_83c67de0((int)uVar2 % 5);
  game_83c13760(iVar1);
  iVar1 = 0;
  do {
    game_83c510ac((uchar *)(&DAT_83cdc910 + uVar6 * 0xe + iVar1 * 0x10),'\0',0x5c);
    uVar6 = uVar6 + 1 & 0xffff;
    iVar1 = uVar6 << 1;
  } while (uVar6 < 0x14);
  uVar2 = 0;
  do {
    game_83c510ac((uchar *)(&DAT_83caa9b0 + uVar2 * 0xd4),'\0',0x1a8);
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x32);
  game_83c510ac(&DAT_83c79fd0,'\0',12000);
  resource_draw(uVar7,0xc3,0xf8,0xf,4,0,0,0,0);
  uVar2 = game_83c67e00();
  iVar1 = game_83c67de0((int)uVar2 % 5);
  game_83c13760(iVar1);
  DAT_83c793ac = 0;
  DAT_83c793eb = 0;
  uVar2 = 0;
  iVar1 = 0;
  do {
    iVar1 = iVar1 * 4 + uVar2 * -5;
    iVar3 = iVar1 * 8;
    (&DAT_83cc66cb)[iVar3] = 10;
    (&DAT_83cc66a0)[iVar3] = 0;
    (&DAT_83cc66ca)[iVar3] = 1;
    (&DAT_83cc66a9)[iVar3] = 0;
    (&DAT_83cc6dcb)[iVar3] = 0;
    (&DAT_83cc66bc)[iVar3] = 0;
    (&DAT_83cc66c0)[iVar3] = 1;
    uVar6 = 0;
    do {
      iVar4 = iVar3 + uVar6 * 0x48;
      uVar5 = uVar6 + 1 & 0xff;
      (&DAT_83cc6828)[iVar4] = 0;
      (&DAT_83cc682a)[iVar4] = 0;
      (&DAT_83cc6826)[uVar6 * 0x24 + iVar1 * 4] = 0;
      uVar6 = uVar5;
    } while (uVar5 < 0x14);
    uVar2 = uVar2 + 1 & 0xff;
    iVar1 = uVar2 << 6;
  } while (uVar2 < 5);
  game_83c510ac((uchar *)&DAT_83cc8d70,'\0',80000);
  resource_draw(uVar7,0xd2,0xf8,0xf,4,0,0,0,0);
  uVar2 = game_83c67e00();
  iVar1 = game_83c67de0((int)uVar2 % 5);
  game_83c13760(iVar1);
  resource_draw(uVar7,0xe1,0xf8,0xf,4,0,0,0,0);
  uVar2 = game_83c67e00();
  iVar1 = game_83c67de0((int)uVar2 % 5);
  game_83c13760(iVar1);
  uVar2 = game_83c2b780(param_1);
  uVar6 = 0;
  if (uVar2 != 0) {
    resource_draw(uVar7,0xf0,0xf8,0xf,4,0,0,0,0);
    uVar2 = game_83c67e00();
    iVar1 = game_83c67de0((int)uVar2 % 5);
    game_83c13760(iVar1);
    game_83c2c100(param_2,param_3);
    resource_draw(uVar7,0xff,0xf8,0xf,4,0,0,0,0);
    uVar2 = game_83c67e00();
    iVar1 = game_83c67de0((int)uVar2 % 5);
    game_83c13760(iVar1);
    uVar2 = game_83c2ba84();
    uVar6 = 0;
    if (uVar2 != 0) {
      resource_draw(uVar7,0x10e,0xf8,0xf,4,0,0,0,0);
      uVar2 = game_83c67e00();
      iVar1 = game_83c67de0((int)uVar2 % 5);
      game_83c13760(iVar1);
      uVar2 = game_83c236f8(FIELD2(DAT_83c79afc,2) + 0x36b,15000);
      uVar6 = 0;
      if (uVar2 != 0) {
        resource_draw(uVar7,0x11d,0xf8,0xf,4,0,0,0,0);
        uVar2 = game_83c67e00();
        iVar1 = game_83c67de0((int)uVar2 % 5);
        game_83c13760(iVar1);
        uVar2 = game_83c2de94();
        uVar6 = 0;
        if (uVar2 != 0) {
          resource_draw(uVar7,300,0xf8,0xf,4,0,0,0,0);
          uVar2 = game_83c67e00();
          iVar1 = game_83c67de0((int)uVar2 % 5);
          game_83c13760(iVar1);
          if ((&DAT_83cc1080)[uVar8] != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar8 * 0xc));
            (&DAT_83cc1080)[uVar8] = '\0';
          }
          if ((&DAT_83cc1080)[uVar7] != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar7 * 0xc));
            (&DAT_83cc1080)[uVar7] = '\0';
          }
          uVar6 = 1;
        }
      }
    }
  }
  return uVar6;
}
