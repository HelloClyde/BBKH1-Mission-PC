#include "recovered.h"

int game_83c2f614(short param_1,short param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;

  iVar3 = (int)param_1;
  iVar4 = (int)param_2;
  uVar2 = 0;
  iVar1 = 0;
  do {
    iVar1 = iVar1 * 0x10 + uVar2 * 0x15;
    if ((&DAT_83caa9b0)[iVar1 * 4] != 0) {
      if (((((int)(((ushort)(&DAT_83caa9f0)[iVar1 * 4] - 0x14) * 0x10000) >> 0x10 < iVar3) &&
           ((int)(((ushort)(&DAT_83caa9f2)[iVar1 * 4] - 0x32) * 0x10000) >> 0x10 < iVar4)) &&
          (iVar3 < (int)(((ushort)(&DAT_83caa9f0)[iVar1 * 4] + 0x14) * 0x10000) >> 0x10)) &&
         (iVar4 < (int)(((ushort)(&DAT_83caa9f2)[iVar1 * 4] + 0x14) * 0x10000) >> 0x10)) {
        return uVar2 + 0x20000;
      }
    }
    uVar2 = uVar2 + 1 & 0xffff;
    iVar1 = uVar2 << 1;
    if (0x31 < uVar2) {
      uVar2 = 0;
      do {
        iVar1 = uVar2 * 0x5c;
        if ((&DAT_83cdc910)[uVar2 * 0x2e] != 0) {
          if ((((int)(((uint)*(ushort *)(&DAT_83cdc92a + iVar1) -
                      (uint)(*(ushort *)(&UNK_83cdc938 + iVar1) >> 1)) * 0x10000) >> 0x10 < iVar3)
              && ((int)((((uint)*(ushort *)(&DAT_83cdc92c + iVar1) -
                         (uint)*(ushort *)(&UNK_83cdc93a + iVar1)) + 0x14) * 0x10000) >> 0x10 <
                  iVar4)) &&
             ((iVar3 < (int)(((uint)*(ushort *)(&DAT_83cdc92a + iVar1) +
                             (uint)(*(ushort *)(&UNK_83cdc938 + iVar1) >> 1)) * 0x10000) >> 0x10 &&
              (iVar4 < (int)((*(ushort *)(&DAT_83cdc92c + iVar1) + 0x14) * 0x10000) >> 0x10)))) {
            return uVar2 + 0x10000;
          }
        }
        uVar2 = uVar2 + 1 & 0xffff;
        if (0x13 < uVar2) {
          return 0;
        }
      } while( true );
    }
  } while( true );
}
