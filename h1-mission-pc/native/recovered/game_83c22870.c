#include "recovered.h"

int game_83c22870(void)

{
  int iVar1;

  iVar1 = (int)DAT_83c793de;
  if (iVar1 != -1) {
    DAT_83c793de = *(short *)(iVar1 * 4 + DAT_83cc106c + 2);
  }
  DAT_83cc1066 = DAT_83cc1066 + 1;
  return iVar1;
}
