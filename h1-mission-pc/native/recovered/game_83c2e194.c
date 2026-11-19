#include "recovered.h"

uint game_83c2e194(void)

{
  _Alignas(16) byte native_locals[56];
  int iVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  byte *pbVar7;
  byte *pbVar8;









  game_83c2c240((&DAT_83cc66ce)[(uint)DAT_83c7943e * 0x3ec],
               (&DAT_83cc66d0)[(uint)DAT_83c7943e * 0x3ec],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  game_83c2e634((int *)&(*(short *)(native_locals+8)),(&DAT_83cc66a8)[(uint)DAT_83c7943e * 0x7d8],(*(ushort *)(native_locals+2)));
  (*(ushort *)(native_locals+0)) = (*(ushort *)(native_locals+0)) + (*(short *)(native_locals+8));
  iVar5 = (int)(short)(*(ushort *)(native_locals+0));
  (*(ushort *)(native_locals+2)) = (*(ushort *)(native_locals+2)) + (*(short *)(native_locals+10));
  if (-1 < iVar5) {
    iVar3 = (int)(short)(*(ushort *)(native_locals+2));
    if (iVar3 < 0) {
      return 0;
    }
    uVar6 = (uint)FIELD2(DAT_83c79af4,2);
    if ((int)(uVar6 - 1) < iVar5) {
      return 0;
    }
    if ((int)(DAT_83c79af8 - 1) < iVar3) {
      return 0;
    }
    iVar5 = iVar3 * uVar6 + iVar5;
    if ((*(ushort *)(iVar5 * 4 + DAT_83c79b14 + 2) & 0x2000) == 0) {
      iVar3 = iVar5 + (*(short *)(native_locals+12));
      if (iVar3 < 1) {
        return 0;
      }
      iVar1 = uVar6 * DAT_83c79af8;
      if (iVar1 <= iVar3) {
        return 0;
      }
      iVar4 = iVar5 + (*(short *)(native_locals+14));
      iVar5 = -1;
      if ((*(ushort *)(iVar3 * 4 + DAT_83c79b14 + 2) & 0x2000) != 0) {
        iVar5 = iVar3;
      }
      if (((0 < iVar4) && (iVar4 < iVar1)) &&
         ((*(ushort *)(iVar4 * 4 + DAT_83c79b14 + 2) & 0x2000) != 0)) {
        iVar5 = iVar4;
      }
    }
    sVar2 = 0;
    if (-1 < iVar5) {
      pbVar7 = &UNK_83cdc912;
      pbVar8 = pbVar7;
      do {
        if (((*(short *)(pbVar7 + -2) != 0) &&
            (game_83c2c240(*(short *)(pbVar7 + 0x18),*(short *)(pbVar7 + 0x1a),&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)))
            , iVar5 == (int)(short)(*(ushort *)(native_locals+6)) * (uint)FIELD2(DAT_83c79af4,2) + (int)(short)(*(ushort *)(native_locals+4)))) &&
           (*(short *)pbVar7 != 0)) {
          game_83c3b8b0((uint)*pbVar8);
          return 1;
        }
        sVar2 = sVar2 + 1;
        pbVar7 = pbVar7 + 0x5c;
        pbVar8 = pbVar8 + 0x5c;
      } while (sVar2 < 0x14);
    }
  }
  return 0;
}
