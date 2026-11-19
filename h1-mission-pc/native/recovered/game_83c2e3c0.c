#include "recovered.h"

uint game_83c2e3c0(void)

{
  _Alignas(16) byte native_locals[40];
  byte bVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;







  game_83c2c240((&DAT_83cc66ce)[(uint)DAT_83c7943e * 0x3ec],
               (&DAT_83cc66d0)[(uint)DAT_83c7943e * 0x3ec],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  game_83c2e634((int *)&(*(short *)(native_locals+8)),(&DAT_83cc66a8)[(uint)DAT_83c7943e * 0x7d8],(*(ushort (*)[3])(native_locals+2))[0]);
  (*(ushort *)(native_locals+0)) = (*(ushort *)(native_locals+0)) + (*(short *)(native_locals+8));
  (*(ushort (*)[3])(native_locals+2))[0] = (*(ushort (*)[3])(native_locals+2))[0] + (*(short *)(native_locals+10));
  iVar4 = (int)(short)(*(ushort *)(native_locals+0));
  if (iVar4 < 0) {
    return 0;
  }
  iVar3 = (int)(short)(*(ushort (*)[3])(native_locals+2))[0];
  if (iVar3 < 0) {
    return 0;
  }
  uVar5 = (uint)FIELD2(DAT_83c79af4,2);
  if ((int)(uVar5 - 1) < iVar4) {
    return 0;
  }
  uVar6 = (uint)DAT_83c79af8;
  if ((int)(uVar6 - 1) < iVar3) {
    return 0;
  }
  iVar4 = iVar3 * uVar5 + iVar4;
  iVar3 = iVar4 * 4 + DAT_83c79b14;
  if (((*(ushort *)(iVar3 + 2) & 0x2000) == 0) && ((*(ushort *)(iVar3 + 2) & 0x400) != 0)) {
LAB_83c2e598:
    bVar1 = *(byte *)(iVar3 + 2);
LAB_83c2e588:
    game_83c3b8b0((uint)bVar1);
    return 1;
  }
  iVar3 = iVar4 + (*(short *)(native_locals+12));
  if ((0 < iVar3) && (iVar3 < (int)(uVar5 * uVar6))) {
    iVar3 = iVar3 * 4 + DAT_83c79b14;
    if (((*(ushort *)(iVar3 + 2) & 0x2000) == 0) && ((*(ushort *)(iVar3 + 2) & 0x400) != 0))
    goto LAB_83c2e598;
  }
  iVar4 = iVar4 + (*(short *)(native_locals+14));
  if (0 < iVar4) {
    if ((int)(uVar5 * uVar6) <= iVar4) {
      return 0;
    }
    iVar4 = iVar4 * 4 + DAT_83c79b14;
    uVar2 = *(ushort *)(iVar4 + 2);
    if ((uVar2 & 0x2000) != 0) {
      return 0;
    }
    if ((uVar2 & 0x400) != 0) {
      bVar1 = *(byte *)(iVar4 + 2);
      goto LAB_83c2e588;
    }
  }
  return 0;
}
