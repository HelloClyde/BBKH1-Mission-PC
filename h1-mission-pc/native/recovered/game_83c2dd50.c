#include "recovered.h"

uint game_83c2dd50(short param_1)

{
  int iVar1;
  uchar *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;

  uVar4 = (uint)DAT_83c79484;
  uVar5 = 0;
  if (uVar4 < 800) {
    uVar5 = 0;
    if (uVar4 != 0) {
      iVar1 = 0;
      do {
        uVar5 = uVar5 + 1 & 0xffff;
        if ((uint)*(ushort *)((int)&DAT_83c7ceb4 + iVar1) == (uint)(ushort)param_1) {
          return *(uint *)((int)&DAT_83c7ceb0 + iVar1);
        }
        iVar1 = uVar5 << 3;
      } while (uVar5 < uVar4);
    }
    puVar2 = (uchar *)game_83c1d918((uint)(ushort)param_1);
    uVar5 = 0;
    if (puVar2 != (uchar *)0x0) {
      uVar5 = (uint)DAT_83c79484;
      uVar4 = (*h1_gui->api_860)((uint)puVar2[0x11] * 4 + 0x14);
      uVar3 = (uint)DAT_83c79484;
      (&DAT_83c7ceb0)[uVar5 * 2] = uVar4;
      uVar5 = 0;
      if ((uchar *)(&DAT_83c7ceb0)[uVar3 * 2] != (uchar *)0x0) {
        game_83c510d4((uchar *)(&DAT_83c7ceb0)[uVar3 * 2],puVar2,(uint)puVar2[0x11] * 4 + 0x14);
        uVar5 = *(uint *)(&DAT_83c7cea8 + (uint)(ushort)(DAT_83c79484 + 1) * 8);
        (&DAT_83c7ceb4)[(uint)DAT_83c79484 * 4] = param_1;
        DAT_83c79484 = DAT_83c79484 + 1;
      }
    }
  }
  return uVar5;
}
