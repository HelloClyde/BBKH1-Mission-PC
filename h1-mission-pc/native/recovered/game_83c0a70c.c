#include "recovered.h"

uint game_83c0a70c(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  uint uVar1;
  int iVar2;
  uint uVar3;





  uVar3 = param_1 & 0xff;
  game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  iVar2 = uVar3 * 0x7d8;
  game_83c2c240((&DAT_83cc66ce)[uVar3 * 0x3ec],(&DAT_83cc66d0)[uVar3 * 0x3ec],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  if ((&DAT_83cc6dcb)[iVar2] == '\0') {
    uVar1 = game_83c317f0((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(uint)(&DAT_83cc6dd0 + iVar2),
                         (uint)(&DAT_83cc6dcd + iVar2),'\n');
    if (uVar1 == 0) {
      uVar1 = game_83c10f90((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
      (&DAT_83cc66a8)[iVar2] = (char)uVar1;
    }
    else {
      (&DAT_83cc6dcb)[iVar2] = 1;
      (&DAT_83cc6dcc)[iVar2] = 0;
    }
  }
  game_83c2c5e0(uVar3,(&DAT_83cc66a8)[uVar3 * 0x7d8]);
  iVar2 = game_83c67de0((int)DAT_83cc66ce - (int)(&DAT_83cc66ce)[uVar3 * 0x3ec]);
  if ((iVar2 < 100) &&
     (iVar2 = game_83c67de0((int)DAT_83cc66d0 - (int)(&DAT_83cc66d0)[uVar3 * 0x3ec]), iVar2 < 100)) {
    (&DAT_83cc66c2)[uVar3 * 0x7d8] = 2;
  }
  return 1;
}
