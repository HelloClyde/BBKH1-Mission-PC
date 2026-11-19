#include "recovered.h"

uint game_83c0a508(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;





  uVar4 = param_1 & 0xff;
  iVar3 = uVar4 * 0x7d8;
  iVar1 = game_83c67de0((int)DAT_83cc66ce - (int)(&DAT_83cc66ce)[uVar4 * 0x3ec]);
  if (iVar1 < 0x12d) {
    iVar1 = game_83c67de0((int)DAT_83cc66d0 - (int)(&DAT_83cc66d0)[uVar4 * 0x3ec]);
    if (iVar1 < 0xc9) {
      game_83c2c240((&DAT_83cc66ce)[uVar4 * 0x3ec],(&DAT_83cc66d0)[uVar4 * 0x3ec],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6))
                  );
      game_83c2c240((&DAT_83caa9f0)[(uint)*(ushort *)(&DAT_83cc66c6 + iVar3) * 0xd4],
                   (&DAT_83caa9f2)[(uint)*(ushort *)(&DAT_83cc66c6 + iVar3) * 0xd4],&(*(ushort *)(native_locals+0)),
                   &(*(ushort *)(native_locals+2)));
      if ((&DAT_83cc6dcb)[iVar3] == '\0') {
        uVar2 = game_83c317f0((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(uint)(&DAT_83cc6dd0 + iVar3),
                             (uint)(&DAT_83cc6dcd + iVar3),'\x06');
        if (uVar2 == 0) {
          uVar2 = game_83c10f90((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
          (&DAT_83cc66a8)[iVar3] = (char)uVar2;
        }
        else {
          (&DAT_83cc6dcb)[iVar3] = 1;
          (&DAT_83cc6dcc)[iVar3] = 0;
        }
      }
      uVar2 = game_83c0c2b0(uVar4);
      if (uVar2 != 0xffff) {
        (&DAT_83cc66c2)[uVar4 * 0x7d8] = 5;
        return 1;
      }
      game_83c2c5e0(uVar4,(&DAT_83cc66a8)[uVar4 * 0x7d8]);
      return 1;
    }
  }
  (&DAT_83cc66c2)[iVar3] = 4;
  return 1;
}
