#include "recovered.h"

uint game_83c0c4c4(uint param_1)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;

  uVar6 = param_1 & 0xff;
  iVar5 = uVar6 * 0x7d8;
  if ((&DAT_83cc6623)[iVar5] == '\x01') {
    if ((uint)(byte)(&DAT_83cc66a2)[iVar5] <= (uint)(byte)(&DAT_83cc66a1)[iVar5]) {
      return 0;
    }
    iVar5 = iVar5 + (uint)(byte)(&DAT_83cc66a1)[iVar5] * 0x48;
    if ((&DAT_83cc6830)[iVar5] == '\x01') {
      bVar2 = (ushort)(&DAT_83cc667c)[uVar6 * 0x3ec] < *(ushort *)(&DAT_83cc683c + iVar5);
    }
    else {
      if ((&DAT_83cc6830)[iVar5] != '\x02') goto LAB_83c0c51c;
      bVar2 = (ushort)(&DAT_83cc667e)[uVar6 * 0x3ec] < *(ushort *)(&DAT_83cc683c + iVar5);
    }
    if (bVar2) {
      return 1;
    }
  }
LAB_83c0c51c:
  iVar5 = uVar6 * 0x7d8;
  uVar4 = (uint)(byte)(&DAT_83cc66a1)[iVar5];
  if ((&DAT_83cc6826)[uVar4 * 0x24 + uVar6 * 0x3ec] == 0) {
    (&DAT_83cc6826)[uVar4 * 0x24 + uVar6 * 0x3ec] = 1;
    uVar4 = (uint)(byte)(&DAT_83cc66a1)[iVar5];
  }
  (&DAT_83cc682a)[iVar5 + uVar4 * 0x48] = 1;
  (&DAT_83cc6828)[iVar5 + (uint)(byte)(&DAT_83cc66a1)[iVar5] * 0x48] = 0;
  (&DAT_83cc6829)[iVar5 + (uint)(byte)(&DAT_83cc66a1)[iVar5] * 0x48] = 0;
  if (((&DAT_83cc66ca)[iVar5] & 8) == 0) {
    (&DAT_83cc66ca)[iVar5] = 8;
    (&DAT_83cc66a9)[iVar5] = 0x11;
    (&DAT_83cc66b1)[iVar5] = 1;
    (&DAT_83cc66cb)[iVar5] = 1;
  }
  if ((char)(&DAT_83cc66cb)[iVar5] < '\x01') {
    cVar1 = (&DAT_83cc66a9)[iVar5];
    (&DAT_83cc66cb)[iVar5] = 1;
    (&DAT_83cc66a9)[iVar5] = cVar1 + '\x01';
    (&DAT_83cc66b1)[iVar5] = 1;
    if ((char)(cVar1 + '\x01') < '\x14') {
      uVar6 = 1;
    }
    else {
      (&DAT_83cc682a)[iVar5 + (uint)(byte)(&DAT_83cc66a1)[iVar5] * 0x48] = 2;
      game_83c001a0((int)(&DAT_83cc6620 + uVar6 * 0x3ec));
      game_83c265a8((int)(&DAT_83cc6824 + (uint)(byte)(&DAT_83cc66a1)[iVar5] * 0x24 + uVar6 * 0x3ec),
                   (&DAT_83cc66ce)[uVar6 * 0x3ec],(&DAT_83cc66d0)[uVar6 * 0x3ec],
                   (&DAT_83cc66ad)[iVar5],(int)(&DAT_83cc6620 + uVar6 * 0x3ec));
      (&DAT_83cc66a0)[iVar5] = 0;
      iVar3 = iVar5 + (uint)(byte)(&DAT_83cc66a1)[iVar5] * 0x48;
      if ((&DAT_83cc6852)[iVar3] == '\0') {
        (&DAT_83cc66b1)[iVar5] = 1;
        (&DAT_83cc66cb)[iVar5] = 10;
        (&DAT_83cc66a9)[iVar5] = 0;
        (&DAT_83cc66ca)[iVar5] = 1;
      }
      else if ((&DAT_83cc6855)[iVar3] == '\x03') {
        (&DAT_83cc66b1)[iVar5] = 1;
        (&DAT_83cc66ca)[iVar5] = 1;
        (&DAT_83cc66a9)[iVar5] = 0;
      }
      else {
        (&DAT_83cc66a9)[iVar5] = (&DAT_83cc66a9)[iVar5] + -1;
      }
      (&DAT_83cc66c2)[uVar6 * 0x7d8] = 2;
      uVar6 = 1;
    }
  }
  else {
    uVar6 = 0;
    (&DAT_83cc66cb)[iVar5] = (&DAT_83cc66cb)[iVar5] + -1;
  }
  return uVar6;
}
