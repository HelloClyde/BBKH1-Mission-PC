#include "recovered.h"

uint game_83c0c2b0(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;









  uVar2 = param_1 & 0xff;
  game_83c2c240((&DAT_83cc66ce)[uVar2 * 0x3ec],(&DAT_83cc66d0)[uVar2 * 0x3ec],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  game_83c2e634((int *)&(*(short *)(native_locals+8)),(&DAT_83cc66a8)[uVar2 * 0x7d8],(*(ushort *)(native_locals+2)));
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
          return 0xffff;
        }
        if (iVar1 <= iVar3) {
          return 0xffff;
        }
        if ((*(ushort *)(iVar3 * 4 + DAT_83c79b14 + 2) & 0x2000) == 0) {
          iVar3 = iVar4 + (*(short *)(native_locals+14));
          if (iVar3 < 1) {
            return 0xffff;
          }
          if (iVar1 <= iVar3) {
            return 0xffff;
          }
          if ((*(ushort *)(iVar3 * 4 + DAT_83c79b14 + 2) & 0x2000) == 0) {
            return 0xffff;
          }
        }
      }
      uVar2 = 0;
      if (-1 < iVar3) {
        iVar4 = 0;
        do {
          iVar4 = iVar4 * 0x10 + uVar2 * 0x15;
          if ((&DAT_83caa9b0)[iVar4 * 4] != 0) {
            if (((&DAT_83caa9c8)[iVar4 * 4] != 0) &&
               (game_83c2c240((&DAT_83caa9f0)[iVar4 * 4],(&DAT_83caa9f2)[iVar4 * 4],&(*(ushort *)(native_locals+4)),
                             &(*(ushort *)(native_locals+6))),
               iVar3 == (int)(short)(*(ushort *)(native_locals+6)) * (uint)FIELD2(DAT_83c79af4,2) + (int)(short)(*(ushort *)(native_locals+4)))) {
              return uVar2;
            }
          }
          uVar2 = uVar2 + 1 & 0xffff;
          iVar4 = uVar2 << 1;
        } while (uVar2 < 0x32);
      }
    }
  }
  return 0xffff;
}
