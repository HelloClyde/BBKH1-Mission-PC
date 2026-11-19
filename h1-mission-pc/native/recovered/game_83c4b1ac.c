#include "recovered.h"

uint game_83c4b1ac(int param_1,uint param_2,short param_3)

{
  short sVar1;
  uint uVar2;
  uint uVar3;

  uVar2 = 0xfffe;
  if (param_3 != 0) {
    uVar2 = 0;
    if ((param_2 & 0xffff) != 0) {
      do {
        sVar1 = *(short *)(uVar2 * 4 + param_1 + 2);
        if (sVar1 == 0) {
          return 0xfffe;
        }
        uVar3 = uVar2 + 1 & 0xffff;
        if (sVar1 == param_3) {
          return uVar2;
        }
        uVar2 = uVar3;
      } while (uVar3 < (param_2 & 0xffff));
    }
    uVar2 = 0xffff;
  }
  return uVar2;
}
