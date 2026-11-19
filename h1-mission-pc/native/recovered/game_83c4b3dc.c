#include "recovered.h"

uint game_83c4b3dc(int param_1,short param_2)

{
  uint uVar1;
  uint uVar2;

  uVar2 = 0;
  if (param_2 != 0) {
    uVar1 = game_83c492a0(param_1 + 0xb8,0x33,(uint)(ushort)param_2);
    uVar2 = 0;
    if (uVar1 != 0) {
      uVar1 = game_83c1dff4((uint)(ushort)param_2);
      uVar2 = 0;
      if (uVar1 != 0) {
        game_83c013b0(param_1,*(char *)(uVar1 + 1) + 0xff,'\0');
        uVar2 = 1;
        *(undefined2 *)((uint)*(byte *)(uVar1 + 1) * 2 + param_1 + 6) = 0;
      }
    }
  }
  return uVar2;
}
