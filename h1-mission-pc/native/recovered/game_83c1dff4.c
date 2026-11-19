#include "recovered.h"

uint game_83c1dff4(uint param_1)

{
  uint uVar1;

  if ((param_1 & 0xffff) == 0) {
    return 0;
  }
  uVar1 = param_1 & 0xc000;
  if (uVar1 != 0x4000) {
    if (uVar1 < 0x4001) {
      if (uVar1 != 0) {
        return 0;
      }
      uVar1 = game_83c1d918(param_1 & 0xffff);
      return uVar1;
    }
    if ((uVar1 != 0x8000) && (uVar1 != 0xc000)) {
      return 0;
    }
  }
  return (&DAT_83cc5920)[param_1 & 0x3fff];
}
