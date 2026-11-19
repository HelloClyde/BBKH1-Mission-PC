#include "recovered.h"

uint game_83c492a0(int param_1,ushort param_2,uint param_3)

{
  ushort uVar1;
  uint uVar2;
  undefined2 *puVar3;
  ushort *puVar4;

  uVar2 = game_83c1dff4(param_3 & 0xffff);
  if (uVar2 == 0) {
    return 0;
  }
  if ((*(char *)(uVar2 + 0x11) == '\x01') && ((param_3 & 0xffff) >> 0xe != 3)) {
    return 0;
  }
  uVar2 = game_83c4b1ac(param_1,(uint)param_2,(short)param_3);
  if (uVar2 == 0xffff) {
LAB_83c49348:
    game_83c13910(0x83c6c51c,100,0);
    uVar2 = 0;
  }
  else {
    if (uVar2 == 0xfffe) {
      uVar2 = game_83c4b200(param_1,(uint)param_2);
      if (uVar2 == 0xffff) goto LAB_83c49348;
      puVar3 = (undefined2 *)(uVar2 * 4 + param_1);
      *puVar3 = 1;
      puVar3[1] = (short)param_3;
    }
    else {
      puVar4 = (ushort *)(uVar2 * 4 + param_1);
      uVar1 = *puVar4;
      if (0x31 < uVar1) goto LAB_83c49348;
      *puVar4 = uVar1 + 1;
    }
    uVar2 = 1;
  }
  return uVar2;
}
