#include "recovered.h"

uint game_83c23bb0(void)

{
  uchar *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;

  iVar4 = (int)DAT_83cc1060;
  DAT_83cc1066 = 0;
  DAT_83cc1064 = 0;
  DAT_83c79446 = 0;
  iVar5 = (int)DAT_83cc1062;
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
  if (0 < iVar5) {
    do {
      iVar4 = iVar3 + 1;
      iVar3 = iVar4 * 0x10000 >> 0x10;
      *puVar2 = 0xffff;
      puVar2[1] = (short)iVar4;
      puVar2 = puVar2 + 2;
    } while (iVar3 < iVar5);
  }
  DAT_83c793de = 0;
  return 1;
}
