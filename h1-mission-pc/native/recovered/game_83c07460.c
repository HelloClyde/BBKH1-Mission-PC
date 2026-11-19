#include "recovered.h"

uint game_83c07460(uint param_1,ushort param_2,ushort param_3,ushort param_4)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  short *psVar5;
  ushort *puVar6;
  uint uVar7;

  uVar7 = param_1 & 0xff;
  psVar5 = &DAT_83cc6620 + uVar7 * 0x3ec;
  uVar3 = 0;
  if (*psVar5 == 0) {
    game_83c510ac((uchar *)psVar5,'\0',0x7d8);
    uVar2 = game_83c19288((int)psVar5);
    uVar3 = 0;
    if (uVar2 != 0) {
      uVar3 = 0x24;
      if ((&DAT_83cc6654)[uVar7 * 0x7d8] == '\0') {
        uVar3 = 5;
        param_3 = param_2;
      }
      game_83c37b40(99,'\x01',uVar3);
      iVar4 = uVar7 * 0x7d8;
      puVar6 = &DAT_83cc6620 + uVar7 * 0x3ec;
      DAT_83c7944c = DAT_83c793a8;
      game_83c075d4((int)puVar6,param_4);
      game_83c0760c(puVar6,param_3);
      sVar1 = *(short *)(&DAT_83cc6646 + iVar4);
      (&DAT_83cc66d2)[uVar7 * 0x3ec] = sVar1;
      uVar3 = game_83c2dd50(sVar1);
      *(undefined2 *)(&DAT_83cc66d4 + iVar4) = *(undefined2 *)(uVar3 + 4);
      *(undefined2 *)(&UNK_83cc66d6 + iVar4) = *(undefined2 *)(uVar3 + 4);
      game_83c07690((int)puVar6);
      game_83c0779c();
      uVar3 = 1;
    }
  }
  return uVar3;
}
