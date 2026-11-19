#include "recovered.h"

int game_83c67bf0(int param_1)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  int unaff_gp;

  if (param_1 != 0) {
    piVar3 = (int *)(*(int *)(unaff_gp + 0x13c) + -8);
    if (7 < *(int *)(unaff_gp + 0x144) - *(int *)(unaff_gp + 0x14c)) {
      uVar2 = 0;
      if (*(int *)(unaff_gp + 0x148) != 0) {
        do {
          uVar1 = piVar3[1];
          if (((uVar1 & 1) == 0) && (uVar4 = param_1 + 3U & 0xfffffffc, uVar4 <= uVar1)) {
            piVar3[1] = uVar4 | 1;
            iVar5 = *piVar3;
            if (uVar1 - uVar4 == 0) {
              return iVar5;
            }
            game_83c67ea0(*(uint **)(unaff_gp + 0x144),(*(int *)(unaff_gp + 0x148) - uVar2) + -1);
            piVar3[-1] = uVar1 - uVar4;
            piVar3[-2] = iVar5 + uVar4;
            *(int *)(unaff_gp + 0x144) = *(int *)(unaff_gp + 0x144) + -8;
            *(int *)(unaff_gp + 0x148) = *(int *)(unaff_gp + 0x148) + 1;
            return iVar5;
          }
          uVar2 = uVar2 + 1;
          piVar3 = piVar3 + -2;
        } while (uVar2 < *(uint *)(unaff_gp + 0x148));
      }
      if ((param_1 + 3U & 0xfffffffc) + 8 <=
          (uint)(*(int *)(unaff_gp + 0x144) - *(int *)(unaff_gp + 0x14c))) {
        iVar5 = *(int *)(unaff_gp + 0x14c);
        *piVar3 = iVar5;
        uVar2 = param_1 + 3U & 0xfffffffc;
        piVar3[1] = uVar2 | 1;
        *(uint *)(unaff_gp + 0x14c) = uVar2 + *(int *)(unaff_gp + 0x14c);
        *(int *)(unaff_gp + 0x148) = *(int *)(unaff_gp + 0x148) + 1;
        *(int *)(unaff_gp + 0x144) = *(int *)(unaff_gp + 0x144) + -8;
        return iVar5;
      }
    }
    DAT_83c794b0 = 0xc;
  }
  return 0;
}
