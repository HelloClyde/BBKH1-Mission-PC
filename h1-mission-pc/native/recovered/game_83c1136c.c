#include "recovered.h"

uint game_83c1136c(void)

{
  ushort *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;

  uVar6 = 0;
  iVar7 = 0;
  do {
    iVar2 = iVar7 * 0x10 + uVar6 * 0x15;
    iVar5 = iVar2 * 8;
    if (((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] == 0)) {
      if ((&DAT_83caa9e4)[iVar5] == '\0') {
        game_83c510ac((uchar *)(&DAT_83caa9b0 + iVar2 * 4),'\0',0x1a8);
      }
      else {
        (&DAT_83caa9e4)[iVar5] = (&DAT_83caa9e4)[iVar5] + -1;
        puVar1 = (ushort *)game_83c2dd50(*(short *)(&DAT_83caa9f4 + iVar5));
        if (puVar1 == (ushort *)0x0) {
          return 0;
        }
        uVar3 = 7;
        if (((&UNK_83caa9b8)[iVar5] != '\x01') && (uVar3 = 0x10, (&UNK_83caa9b8)[iVar5] != '\x03'))
        {
          uVar3 = (uint)(byte)(&DAT_83caa9dd)[iVar5] + (uint)(byte)(&DAT_83caa9dc)[iVar5] * 8 & 0xff
          ;
        }
        iVar2 = ((((int)(short)(&DAT_83caa9f0)[uVar6 * 0x54 + iVar7 * 0x40] - (uint)*puVar1) -
                 (uint)DAT_83c7941c) + -0x10) * 0x10000;
        iVar5 = iVar2 >> 0x10;
        iVar7 = ((((int)(short)(&DAT_83caa9f2)[uVar6 * 0x54 + iVar7 * 0x40] - (uint)puVar1[1]) -
                 (uint)DAT_83c7946a) + -8) * 0x10000;
        iVar4 = iVar7 >> 0x10;
        if ((((iVar5 < 0x1e1) && (iVar4 < 0xf9)) && (-1 < (int)(iVar5 + (uint)puVar1[2]))) &&
           (-1 < (int)(iVar4 + (uint)puVar1[3]))) {
          game_83c1c9b0((uint)puVar1[4],puVar1[2],puVar1[3],uVar3,(short)((uint)iVar2 >> 0x10),
                       (short)((uint)iVar7 >> 0x10),DAT_83c7949c,1);
        }
      }
    }
    uVar3 = uVar6 + 1;
    uVar6 = uVar3 & 0xffff;
    iVar7 = uVar6 << 1;
  } while (uVar6 < 0x32);
  return uVar3;
}
