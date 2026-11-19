#include "recovered.h"

uint game_83c41214(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  uVar1 = (param_2 & 0xffff) << 3;
  uVar2 = 1;
  if (1 < uVar1) {
    do {
      uVar3 = uVar2 + 1 & 0xffff;
      if ((1 << (uVar2 & 7) & (uint)*(byte *)(param_1 + (uVar2 >> 3))) == 0) {
        return uVar2;
      }
      uVar2 = uVar3;
    } while (uVar3 < uVar1);
  }
  return 0;
}
