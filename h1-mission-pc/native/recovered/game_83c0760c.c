#include "recovered.h"

uint game_83c0760c(ushort *param_1,ushort param_2)

{
  uint uVar1;
  uint uVar2;

  uVar2 = (uint)param_2;
  if (uVar2 - 1 < 15000) {
    uVar1 = game_83c1d918(uVar2);
    if ((uchar *)(uVar1 + 0x10) != (uchar *)0x0) {
      *(undefined1 *)((int)param_1 + 3) = 1;
      *param_1 = param_2;
      *(undefined1 *)(param_1 + 1) = 1;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[0x3d2] = 0;
      param_1[0x3d3] = 0;
      game_83c510d4((uchar *)(param_1 + 0xe),(uchar *)(uVar1 + 0x10),0xc);
      uVar2 = resource_release(uVar2);
      return uVar2;
    }
  }
  return 0;
}
