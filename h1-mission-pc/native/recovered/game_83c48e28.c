#include "recovered.h"

ushort game_83c48e28(short param_1)

{
  uint uVar1;
  ushort uVar2;

  uVar2 = 0xffff;
  if (param_1 != 0) {
    uVar1 = game_83c1dff4((uint)(ushort)param_1);
    uVar2 = 0xffff;
    if (uVar1 != 0) {
      uVar2 = *(ushort *)(uVar1 + 0x12);
    }
  }
  return uVar2;
}
