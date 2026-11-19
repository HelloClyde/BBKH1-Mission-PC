#include "recovered.h"

int game_83c50bec(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;

  uVar1 = (uint)*(ushort *)(param_2 * 2 + param_1);
  iVar2 = 0;
  if (uVar1 != 0) {
    uVar1 = game_83c1dff4(uVar1);
    iVar2 = uVar1 + 4;
    if (uVar1 == 0) {
      iVar2 = 0;
    }
  }
  return iVar2;
}
