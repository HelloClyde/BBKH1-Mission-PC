#include "recovered.h"

int game_83c484f4(short param_1)

{
  uint uVar1;
  int iVar2;

  iVar2 = 0;
  if (param_1 != 0) {
    uVar1 = game_83c1dff4((uint)(ushort)param_1);
    iVar2 = uVar1 + 4;
    if (uVar1 == 0) {
      iVar2 = 0;
    }
  }
  return iVar2;
}
