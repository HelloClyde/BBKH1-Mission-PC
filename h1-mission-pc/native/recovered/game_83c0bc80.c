#include "recovered.h"

uint game_83c0bc80(uint param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;

  uVar5 = param_1 & 0xff;
  iVar4 = uVar5 * 0x7d8;
  if ((*(ushort *)(&DAT_83cc666e + iVar4) / 0x14 < 7) &&
     ((int)(uint)(byte)(&DAT_83cc66ac)[iVar4] < (int)(6 - *(ushort *)(&DAT_83cc666e + iVar4) / 0x14)
     )) {
    uVar3 = 1;
    (&DAT_83cc66ac)[iVar4] = (&DAT_83cc66ac)[iVar4] + 1;
  }
  else {
    iVar4 = uVar5 * 0x7d8;
    if (((&DAT_83cc66ca)[iVar4] & 4) == 0) {
      (&DAT_83cc66ca)[iVar4] = 4;
      (&DAT_83cc66a9)[iVar4] = 0xb;
      (&DAT_83cc66cb)[iVar4] = 1;
      (&DAT_83cc66b1)[iVar4] = 1;
    }
    if ((char)(&DAT_83cc66cb)[iVar4] < '\x01') {
      cVar1 = (&DAT_83cc66a9)[iVar4] + '\x01';
      (&DAT_83cc66a9)[iVar4] = cVar1;
      (&DAT_83cc66b1)[iVar4] = 1;
      (&DAT_83cc66cb)[iVar4] = 1;
      if (cVar1 == '\x10') {
        uVar2 = game_83c0c2b0(uVar5);
        uVar3 = 0;
        if (uVar2 != 0xffff) {
          (&DAT_83cc66ac)[iVar4] = 1;
          game_83c0be78((uint)(&DAT_83cc6620 + uVar5 * 0x3ec),(uint)(&DAT_83caa9b0 + uVar2 * 0xd4),
                       '\0');
          uVar3 = 1;
        }
      }
      else {
        if ('\x10' < cVar1) {
          (&DAT_83cc66b1)[iVar4] = 1;
          (&DAT_83cc66cb)[iVar4] = 10;
          (&DAT_83cc66c2)[iVar4] = 2;
          (&DAT_83cc66a9)[iVar4] = 0;
          (&DAT_83cc66a0)[iVar4] = 0;
          (&DAT_83cc66ca)[iVar4] = 1;
        }
        uVar3 = 1;
      }
    }
    else {
      uVar3 = 0;
      (&DAT_83cc66cb)[iVar4] = (&DAT_83cc66cb)[iVar4] + -1;
    }
  }
  return uVar3;
}
