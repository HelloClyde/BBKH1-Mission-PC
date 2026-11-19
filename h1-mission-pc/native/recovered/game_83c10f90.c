#include "recovered.h"

uint game_83c10f90(short param_1,short param_2,short param_3,short param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;

  iVar2 = ((int)param_3 - (int)param_1) * 0x10000 >> 0x10;
  iVar3 = ((int)param_4 - (int)param_2) * 0x10000 >> 0x10;
  uVar1 = 0;
  if (iVar3 <= iVar2) {
    uVar1 = 4;
  }
  if (iVar2 != 0) {
    uVar1 = 6;
    if (iVar2 <= iVar3) {
      uVar1 = 2;
    }
    if (iVar3 != 0) {
      uVar1 = 3;
      if (-1 < iVar3) {
        uVar1 = 1;
      }
      if (-1 < iVar2) {
        uVar1 = 0xff;
        if ((0 < iVar2) && (uVar1 = 5, -1 < iVar3)) {
          uVar1 = 7;
        }
      }
    }
  }
  return uVar1;
}
