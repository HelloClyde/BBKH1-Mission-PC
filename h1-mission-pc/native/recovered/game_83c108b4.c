#include "recovered.h"

uint game_83c108b4(uint param_1)

{
  uchar uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;

  uVar6 = param_1 & 0xffff;
  iVar5 = uVar6 * 0x1a8;
  if ((&DAT_83caaa00)[uVar6 * 0xd4] != 0) {
    uVar2 = game_83c67e00();
    iVar3 = game_83c67de0((int)uVar2 % 100);
    if (iVar3 < 0x32) {
      (&DAT_83caa9d2)[iVar5] = 2;
      (&DAT_83caa9e5)[iVar5] = 8;
      (&DAT_83caa9dd)[iVar5] = 4;
      uVar2 = 0;
      iVar3 = 0;
      do {
        if ((&DAT_83caaa00)[(iVar3 + uVar2) * 4 + uVar6 * 0xd4] == 0) break;
        uVar2 = uVar2 + 1 & 0xff;
        iVar3 = uVar2 << 3;
      } while (uVar2 < 4);
      uVar4 = game_83c67e00();
      if (uVar2 == 0) {
        trap(7);
      }
      uVar2 = game_83c67de0((int)uVar4 % (int)uVar2);
      if ((uint)(byte)(&DAT_83caa9d3)[iVar5] != (uVar2 & 0xff)) {
        (&DAT_83caaa06)[iVar5 + (uint)(byte)(&DAT_83caa9d3)[iVar5] * 0x48] = 0;
      }
      uVar4 = (uint)(byte)(&DAT_83caa9e3)[iVar5];
      (&DAT_83caa9d3)[iVar5] = (char)uVar2;
      if (uVar4 == 0xff) {
        (&DAT_83caa9e1)[iVar5] = 2;
        return 1;
      }
      uVar1 = game_83c28770((&DAT_83caa9f0)[uVar6 * 0xd4],(&DAT_83caa9f2)[uVar6 * 0xd4],
                           (&DAT_83cc66ce)[uVar4 * 0x3ec],(&DAT_83cc66d0)[uVar4 * 0x3ec]);
      (&DAT_83caa9e6)[iVar5] = uVar1;
      iVar3 = iVar5 + (uint)(byte)(&DAT_83caa9d3)[iVar5] * 0x48;
      if (*(short *)(&DAT_83caaa02 + iVar3) == 0) {
        (&DAT_83caaa06)[iVar3] = 1;
      }
      else {
        (&DAT_83caa9d2)[iVar5] = 1;
      }
      goto LAB_83c10910;
    }
  }
  (&DAT_83caa9d2)[iVar5] = 1;
LAB_83c10910:
  (&DAT_83caa9e1)[uVar6 * 0x1a8] = 5;
  return 1;
}
