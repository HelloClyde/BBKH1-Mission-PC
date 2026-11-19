#include "recovered.h"

uint game_83c22c58(int param_1,int param_2)

{
  short sVar1;
  short *psVar2;

  sVar1 = *(short *)(param_1 * 0x14 + DAT_83cc1068 + 4);
  while( true ) {
    if (sVar1 < 0) {
      return 0;
    }
    psVar2 = (short *)(sVar1 * 4 + DAT_83cc106c);
    if (*psVar2 == param_2) break;
    sVar1 = psVar2[1];
  }
  return 1;
}
