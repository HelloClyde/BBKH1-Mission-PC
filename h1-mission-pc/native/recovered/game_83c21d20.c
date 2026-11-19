#include "recovered.h"

uint game_83c21d20(short param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  undefined2 *puVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;

  iVar11 = (int)param_1;
  puVar5 = (undefined2 *)(uint)(DAT_83cc1064 < iVar11);
  if (puVar5 == (undefined2 *)0x0) {
    sVar2 = *(short *)(iVar11 * 0x14 + DAT_83cc1068 + 4);
    while (iVar4 = (int)sVar2, iVar4 != -1) {
      sVar1 = *(short *)(iVar4 * 4 + DAT_83cc106c + 2);
      game_83c220f0(param_1,iVar4);
      game_83c228b8(sVar2);
      sVar2 = sVar1;
    }
    sVar2 = *(short *)(iVar11 * 0x14 + DAT_83cc1068 + 6);
    while (sVar2 != -1) {
      psVar6 = (short *)(sVar2 * 4 + DAT_83cc106c);
      sVar1 = *psVar6;
      sVar3 = psVar6[1];
      game_83c228b8(sVar2);
      iVar4 = DAT_83cc106c;
      iVar8 = sVar1 * 0x14 + DAT_83cc1068;
      iVar9 = (int)*(short *)(iVar8 + 4);
      iVar7 = iVar9 * 4;
      iVar10 = iVar9;
      if (*(short *)(iVar7 + DAT_83cc106c) == iVar11) {
        *(short *)(iVar8 + 4) = ((short *)(iVar7 + DAT_83cc106c))[1];
      }
      else if (iVar9 != -1) {
        do {
          iVar9 = iVar10;
          iVar10 = (int)*(short *)(iVar7 + DAT_83cc106c + 2);
          iVar7 = iVar10 * 4;
          if (iVar10 == -1) break;
        } while (*(short *)(iVar7 + DAT_83cc106c) != iVar11);
      }
      sVar2 = sVar3;
      if ((-1 < iVar9) && (-1 < iVar10)) {
        *(undefined2 *)(iVar9 * 4 + iVar4 + 2) = *(undefined2 *)(iVar10 * 4 + iVar4 + 2);
        game_83c228b8((short)iVar10);
      }
    }
    game_83c22344(param_1);
    if (iVar11 == DAT_83cc1064 + -1) {
      DAT_83cc1064 = DAT_83cc1064 + -1;
    }
    puVar5 = (undefined2 *)(iVar11 * 0x14 + DAT_83cc1068);
    *(undefined1 *)(puVar5 + 5) = 0;
    iVar4 = DAT_83cc1068;
    puVar5[3] = 0xffff;
    *(undefined1 *)(iVar11 * 0x14 + iVar4 + 0xb) = 0;
    *puVar5 = 0;
    puVar5[1] = 0;
    puVar5[2] = 0xffff;
    puVar5[4] = 0;
  }
  return (uint)puVar5;
}
