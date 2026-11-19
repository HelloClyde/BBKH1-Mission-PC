#include "recovered.h"

uint game_83c21f30(short param_1,short param_2)

{
  short sVar1;
  int iVar2;
  short *psVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int unaff_s4;

  iVar6 = (int)*(short *)(param_1 * 0x14 + DAT_83cc1068 + 4);
  iVar2 = game_83c22870();
  iVar7 = DAT_83cc106c;
  iVar5 = DAT_83cc1068;
  uVar4 = 0;
  if (-1 < iVar2) {
    if (iVar6 < 0) {
      *(short *)(param_1 * 0x14 + DAT_83cc1068 + 4) = (short)iVar2;
    }
    else {
      iVar6 = iVar6 * 4;
      sVar1 = *(short *)(iVar6 + DAT_83cc106c + 2);
      while (-1 < sVar1) {
        if ((int)*(short *)(iVar6 + DAT_83cc106c) == (int)param_2) {
          return 0;
        }
        iVar6 = ((short *)(iVar6 + DAT_83cc106c))[1] * 4;
        sVar1 = *(short *)(iVar6 + DAT_83cc106c + 2);
      }
      *(short *)(iVar6 + DAT_83cc106c + 2) = (short)iVar2;
    }
    psVar3 = (short *)(iVar2 * 4 + iVar7);
    iVar7 = param_2 * 0x14;
    psVar3[1] = -1;
    *psVar3 = param_2;
    iVar5 = iVar7 + iVar5;
    *(char *)(iVar5 + 0xb) = *(char *)(iVar5 + 0xb) + '\x01';
    iVar5 = game_83c22870();
    iVar6 = DAT_83cc106c;
    uVar4 = 0;
    if (-1 < iVar5) {
      iVar7 = iVar7 + DAT_83cc1068;
      iVar2 = (int)*(short *)(iVar7 + 6);
      if (iVar2 == -1) {
        *(short *)(iVar7 + 6) = (short)iVar5;
      }
      else {
        while (iVar7 = iVar2, -1 < iVar7) {
          unaff_s4 = iVar7;
          iVar2 = (int)*(short *)(iVar7 * 4 + DAT_83cc106c + 2);
        }
        *(short *)(unaff_s4 * 4 + DAT_83cc106c + 2) = (short)iVar5;
      }
      psVar3 = (short *)(iVar5 * 4 + iVar6);
      *psVar3 = param_1;
      psVar3[1] = -1;
      uVar4 = 1;
    }
  }
  return uVar4;
}
