#include "recovered.h"

uint game_83c0d1f0(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;









  uVar2 = param_1 & 0xffff;
  game_83c2c240((&DAT_83caa9f0)[uVar2 * 0xd4],(&DAT_83caa9f2)[uVar2 * 0xd4],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  game_83c2e634((int *)&(*(short *)(native_locals+8)),(&DAT_83caa9dc)[uVar2 * 0x1a8],(*(ushort *)(native_locals+2)));
  (*(ushort *)(native_locals+0)) = (*(ushort *)(native_locals+0)) + (*(short *)(native_locals+8));
  iVar4 = (int)(short)(*(ushort *)(native_locals+0));
  (*(ushort *)(native_locals+2)) = (*(ushort *)(native_locals+2)) + (*(short *)(native_locals+10));
  if (((-1 < iVar4) && (iVar3 = (int)(short)(*(ushort *)(native_locals+2)), -1 < iVar3)) &&
     (uVar2 = (uint)FIELD2(DAT_83c79af4,2), iVar4 <= (int)(uVar2 - 1))) {
    if (iVar3 <= (int)(DAT_83c79af8 - 1)) {
      iVar4 = iVar3 * uVar2 + iVar4;
      iVar3 = iVar4;
      if ((*(ushort *)(iVar4 * 4 + DAT_83c79b14 + 2) & 0x2000) == 0) {
        iVar3 = iVar4 + (*(short *)(native_locals+12));
        iVar1 = uVar2 * DAT_83c79af8;
        if (iVar3 < 1) {
          return 0xff;
        }
        if (iVar1 <= iVar3) {
          return 0xff;
        }
        if ((*(ushort *)(iVar3 * 4 + DAT_83c79b14 + 2) & 0x2000) == 0) {
          iVar3 = iVar4 + (*(short *)(native_locals+14));
          if (iVar3 < 1) {
            return 0xff;
          }
          if (iVar1 <= iVar3) {
            return 0xff;
          }
          if ((*(ushort *)(iVar3 * 4 + DAT_83c79b14 + 2) & 0x2000) == 0) {
            return 0xff;
          }
        }
      }
      uVar2 = 0;
      if (-1 < iVar3) {
        iVar4 = 0;
        do {
          iVar4 = iVar4 * 4 + uVar2 * -5;
          if ((&DAT_83cc6620)[iVar4 * 4] != 0) {
            if (((&DAT_83cc667a)[iVar4 * 4] != 0) &&
               (game_83c2c240((&DAT_83cc66ce)[iVar4 * 4],(&DAT_83cc66d0)[iVar4 * 4],&(*(ushort *)(native_locals+4)),
                             &(*(ushort *)(native_locals+6))),
               iVar3 == (int)(short)(*(ushort *)(native_locals+6)) * (uint)FIELD2(DAT_83c79af4,2) + (int)(short)(*(ushort *)(native_locals+4)))) {
              return uVar2;
            }
          }
          uVar2 = uVar2 + 1 & 0xff;
          iVar4 = uVar2 << 6;
        } while (uVar2 < 5);
      }
    }
  }
  return 0xff;
}
