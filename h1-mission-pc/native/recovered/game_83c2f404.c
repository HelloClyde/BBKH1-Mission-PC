#include "recovered.h"

uint game_83c2f404(void)

{
  _Alignas(16) byte native_locals[32];
  short in_v0;
  uint uVar1;
  int iVar2;
  short *psVar3;
  short in_t0;
  short in_t1;
  short in_t2;
  short in_t3;





  DAT_83cc66ba = in_t0 + in_v0;
  DAT_83c79478 = 1;
  DAT_83cc66b4 = in_t2;
  DAT_83cc66b6 = in_t3;
  DAT_83cc66b8 = in_t1;
  game_83c2c240(in_t2,in_t3,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  game_83c2c240(DAT_83cc66b8,DAT_83cc66ba,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  if (((*(ushort *)(native_locals+4)) == (*(ushort *)(native_locals+0))) && ((*(ushort *)(native_locals+6)) == (*(ushort *)(native_locals+2)))) {
    return 0;
  }
  uVar1 = game_83c2f614(DAT_83cc66b8,DAT_83cc66ba);
  if ((uVar1 & 0x10000) == 0) {
    if ((uVar1 & 0x20000) == 0) {
      psVar3 = (short *)(((int)(short)(*(ushort *)(native_locals+2)) * (uint)FIELD2(DAT_83c79af4,2) + (int)(short)(*(ushort *)(native_locals+0))) * 4
                        + DAT_83c79b14);
      if (((-1 < *psVar3) && (-1 < psVar3[1])) && ((psVar3[1] & 0x4000U) == 0)) {
        DAT_83cc66bc = 1;
        DAT_83cc66bd = 1;
        DAT_83cc66c0 = 1;
        return 1;
      }
      DAT_83cc66bc = 4;
      DAT_83cc66bd = 4;
      DAT_83cc66c0 = 1;
      return 1;
    }
    DAT_83cc66ba = (&DAT_83caa9f2)[(uVar1 & 0xffff) * 0xd4];
    DAT_83cc66b8 = (&DAT_83caa9f0)[(uVar1 & 0xffff) * 0xd4];
    DAT_83cc66bc = 3;
  }
  else {
    iVar2 = (uVar1 & 0xffff) * 0x5c;
    DAT_83cc66ba = *(short *)(&DAT_83cdc92c + iVar2);
    DAT_83cc66b8 = *(short *)(&DAT_83cdc92a + iVar2);
    DAT_83cc66bc = 2;
  }
  DAT_83cc66c0 = 1;
  DAT_83cc66be = (short)uVar1;
  DAT_83cc66bd = 1;
  return 1;
}
