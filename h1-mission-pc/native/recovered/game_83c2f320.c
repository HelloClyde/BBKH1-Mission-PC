#include "recovered.h"

uint game_83c2f320(ushort param_1,short param_2,short param_3,uint param_4,uchar param_5)

{
  uint uVar1;
  short *psVar2;
  uint uVar3;

  uVar1 = game_83c1d918((uint)param_1);
  uVar3 = 0;
  if (uVar1 != 0) {
    psVar2 = (short *)game_83c1d918((uint)*(ushort *)(uVar1 + 0x38));
    uVar3 = 0;
    if (psVar2 != (short *)0x0) {
      game_83c2f10c(psVar2[4],param_2 + *psVar2,param_3 + psVar2[1],param_4,param_5);
      uVar3 = 1;
    }
  }
  return uVar3;
}
