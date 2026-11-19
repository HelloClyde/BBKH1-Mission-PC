#include "recovered.h"

uint game_83c0779c(void)

{
  ushort *puVar1;
  uint uVar2;

  puVar1 = (ushort *)game_83c1d918((uint)(ushort)(&DAT_83cc66d2)[(uint)DAT_83c7943e * 0x3ec]);
  uVar2 = 0;
  if (puVar1 != (ushort *)0x0) {
    DAT_83c7943a = (short)((int)(0x120 - (uint)puVar1[3]) >> 1) + -8 + puVar1[1];
    DAT_83c793e0 = (undefined2)
                   (((int)((((int)(0x200 - (uint)puVar1[2]) >> 1) + (uint)*puVar1) * 0x10000) >>
                    0x12) << 2);
    uVar2 = resource_release((uint)(ushort)(&DAT_83cc66d2)[(uint)DAT_83c7943e * 0x3ec]);
  }
  return uVar2;
}
