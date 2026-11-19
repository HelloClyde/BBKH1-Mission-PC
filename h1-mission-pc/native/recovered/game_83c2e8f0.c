#include "recovered.h"

uint game_83c2e8f0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uchar *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;

  DAT_83c793ac = 0;
  DAT_83c793eb = 0;
  uVar7 = 0;
  iVar1 = 0;
  do {
    iVar1 = iVar1 * 4 + uVar7 * -5;
    iVar2 = iVar1 * 8;
    (&DAT_83cc66cb)[iVar2] = 10;
    (&DAT_83cc66a0)[iVar2] = 0;
    (&DAT_83cc66ca)[iVar2] = 1;
    (&DAT_83cc66a9)[iVar2] = 0;
    (&DAT_83cc6dcb)[iVar2] = 0;
    (&DAT_83cc66bc)[iVar2] = 0;
    (&DAT_83cc66c0)[iVar2] = 1;
    uVar5 = 0;
    do {
      iVar3 = iVar2 + uVar5 * 0x48;
      uVar6 = uVar5 + 1 & 0xff;
      (&DAT_83cc6828)[iVar3] = 0;
      (&DAT_83cc682a)[iVar3] = 0;
      (&DAT_83cc6826)[uVar5 * 0x24 + iVar1 * 4] = 0;
      uVar5 = uVar6;
    } while (uVar6 < 0x14);
    uVar7 = uVar7 + 1 & 0xff;
    iVar1 = uVar7 << 6;
  } while (uVar7 < 5);
  puVar4 = game_83c510ac((uchar *)&DAT_83cc8d70,'\0',80000);
  return (uint)puVar4;
}
