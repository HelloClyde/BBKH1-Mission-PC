#include "recovered.h"

uint game_83c220f0(short param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int iVar7;

  iVar2 = DAT_83cc1068;
  iVar7 = (int)*(short *)(((param_2 << 0x10) >> 0xe) + DAT_83cc106c);
  uVar1 = iVar7 * 0x14;
  sVar3 = *(short *)(uVar1 + DAT_83cc1068 + 6);
  iVar5 = (int)sVar3;
  if (-1 < iVar5) {
    psVar6 = (short *)(iVar5 * 4 + DAT_83cc106c);
    if (*psVar6 == param_1) {
      *(short *)(uVar1 + DAT_83cc1068 + 6) = psVar6[1];
    }
    else {
      psVar6 = (short *)(iVar5 * 4 + DAT_83cc106c);
      do {
        iVar4 = iVar5;
        sVar3 = psVar6[1];
        iVar5 = (int)sVar3;
        if (iVar5 < 0) break;
        psVar6 = (short *)(iVar5 * 4 + DAT_83cc106c);
      } while (*psVar6 != param_1);
      *(undefined2 *)(iVar4 * 4 + DAT_83cc106c + 2) = *(undefined2 *)(iVar5 * 4 + DAT_83cc106c + 2);
    }
    iVar2 = iVar7 * 0x14 + iVar2;
    *(char *)(iVar2 + 0xb) = *(char *)(iVar2 + 0xb) + -1;
    uVar1 = game_83c228b8(sVar3);
  }
  return uVar1;
}
