#include "recovered.h"

uint game_83c14214(short param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;

  uVar1 = (uint)(ushort)param_1;
  uVar2 = game_83c1d918(uVar1);
  if (uVar2 != 0) {
    uVar3 = 0;
    if (*(char *)(uVar2 + 0xc) == '\x01') {
      if (DAT_83cc56a0 == uVar1) {
        DAT_83cc56a0 = 0;
        DAT_83cc56a2 = 0;
        DAT_83cc56a3 = 0;
        DAT_83cc56a8 = 0;
        DAT_83cc56ac = 0;
        return 1;
      }
    }
    else {
      iVar4 = 0;
      do {
        uVar3 = uVar3 + 1 & 0xff;
        if (*(ushort *)((int)&DAT_83cc56a0 + iVar4) == uVar1) {
          *(undefined4 *)((int)&DAT_83cc56a8 + iVar4) = 0;
          *(undefined4 *)((int)&DAT_83cc56ac + iVar4) = 0;
          *(ushort *)((int)&DAT_83cc56a0 + iVar4) = 0;
          (&DAT_83cc56a2)[iVar4] = 0;
          (&DAT_83cc56a3)[iVar4] = 0;
          return 1;
        }
        iVar4 = uVar3 << 4;
      } while (uVar3 < 0x28);
    }
    resource_release(uVar1);
  }
  return 0;
}
