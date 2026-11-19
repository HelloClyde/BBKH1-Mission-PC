#include "recovered.h"

uint game_83c4b244(short param_1)

{
  short *psVar1;
  uint uVar2;
  uint uVar3;

  uVar2 = game_83c4b0c4(-0x7c3399e0,param_1,1);
  uVar3 = 1;
  if ((uVar2 + 2 & 0xffff) < 2) {
    uVar2 = game_83c4b0c4(-0x7c3399e0,param_1,2);
    uVar3 = 1;
    if ((uVar2 + 2 & 0xffff) < 2) {
      uVar3 = 0;
      uVar2 = 1;
      do {
        psVar1 = &DAT_83cc6628 + uVar3;
        uVar3 = uVar2 & 0xffff;
        if (*psVar1 == param_1) {
          return 1;
        }
        uVar2 = uVar3 + 1;
      } while (uVar3 < 10);
      uVar3 = 0;
    }
  }
  return uVar3;
}
