#include "recovered.h"

uint game_83c140d8(short param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;

  uVar2 = (uint)(ushort)param_1;
  uVar4 = game_83c1d918(uVar2);
  uVar6 = 0;
  if (uVar4 != 0) {
    cVar1 = *(char *)(uVar4 + 0xc);
    uVar4 = 0;
    if (cVar1 == '\x01') {
      uVar6 = 1;
      if (DAT_83cc56a0 != uVar2) {
LAB_83c14184:
        iVar7 = uVar4 * 0x10;
        (&DAT_83cc56a0)[uVar4 * 8] = param_1;
        (&DAT_83cc56a3)[iVar7] = cVar1;
        (&DAT_83cc56a2)[iVar7] = 0;
        if (cVar1 == '\x03') {
          uVar4 = 0;
          do {
            iVar5 = uVar4 * 4;
            iVar3 = uVar4 * 2;
            uVar4 = uVar4 + 1 & 0xff;
          } while (uVar2 != (ushort)(&DAT_83c79b20)[iVar3]);
          (&DAT_83cc56a2)[iVar7] = (&DAT_83c79b22)[iVar5];
        }
        DAT_83c79470 = 1;
        resource_release(uVar2);
        uVar6 = 1;
      }
    }
    else {
      iVar7 = 0;
      do {
        uVar4 = uVar4 + 1 & 0xff;
        if (*(ushort *)((int)&DAT_83cc56a0 + iVar7) == uVar2) {
          return 1;
        }
        iVar7 = uVar4 << 4;
      } while (uVar4 < 0x28);
      uVar4 = 0;
      iVar7 = 0;
      do {
        if (*(short *)((int)&DAT_83cc56a0 + iVar7) == 0) {
          if (0x27 < uVar4) {
            return 0;
          }
          goto LAB_83c14184;
        }
        uVar4 = uVar4 + 1 & 0xff;
        iVar7 = uVar4 << 4;
      } while (uVar4 < 0x28);
      uVar6 = 0;
    }
  }
  return uVar6;
}
