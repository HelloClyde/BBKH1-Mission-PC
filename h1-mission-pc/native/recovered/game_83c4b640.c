#include "recovered.h"

uint game_83c4b640(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;

  uVar2 = 0;
  do {
    if (uVar2 != 5) {
      uVar1 = (uint)*(ushort *)(uVar2 * 2 + param_1 + 8);
      if (uVar1 == 0) {
        (*h1_gui->api_8e4)((int)(((uint)DAT_83c6aa38 + (uint)(ushort)(&DAT_83c6aa84)[uVar2 * 2]) *
                                0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6aa3a + (uint)(ushort)(&DAT_83c6aa86)[uVar2 * 2]) *
                                0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6aa38 + (uint)(ushort)(&DAT_83c6aa84)[uVar2 * 2] +
                                 0x1f) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6aa3a + (uint)(ushort)(&DAT_83c6aa86)[uVar2 * 2] +
                                 0x1f) * 0x10000) >> 0x10,0,param_2);
      }
      else {
        uVar1 = game_83c1dff4(uVar1);
        if (uVar1 != 0) {
          resource_draw((uint)*(ushort *)(uVar1 + 0x12),DAT_83c6aa38 + (&DAT_83c6aa84)[uVar2 * 2],
                       DAT_83c6aa3a + (&DAT_83c6aa86)[uVar2 * 2],0x20,0x20,0,0,param_2,1);
        }
      }
    }
    uVar1 = uVar2 + 1;
    uVar2 = uVar1 & 0xff;
  } while (uVar2 < 10);
  return uVar1;
}
