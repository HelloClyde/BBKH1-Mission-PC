#include "recovered.h"

uint game_83c0bcb0(uint param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint in_hi;

  if ((in_hi >> 4 < 7) && ((int)(uint)(byte)(&DAT_83cc66ac)[param_2] < (int)(6 - (in_hi >> 4)))) {
    uVar4 = 1;
    (&DAT_83cc66ac)[param_2] = (&DAT_83cc66ac)[param_2] + 1;
  }
  else {
    iVar2 = param_4 * 4 + param_3 * -5;
    iVar5 = iVar2 * 8;
    if (((&DAT_83cc66ca)[iVar5] & 4) == 0) {
      (&DAT_83cc66ca)[iVar5] = 4;
      (&DAT_83cc66a9)[iVar5] = 0xb;
      (&DAT_83cc66cb)[iVar5] = 1;
      (&DAT_83cc66b1)[iVar5] = 1;
    }
    if ((char)(&DAT_83cc66cb)[iVar5] < '\x01') {
      cVar1 = (&DAT_83cc66a9)[iVar5] + '\x01';
      (&DAT_83cc66a9)[iVar5] = cVar1;
      (&DAT_83cc66b1)[iVar5] = 1;
      (&DAT_83cc66cb)[iVar5] = 1;
      if (cVar1 == '\x10') {
        uVar3 = game_83c0c2b0(param_3);
        uVar4 = 0;
        if (uVar3 != 0xffff) {
          (&DAT_83cc66ac)[iVar5] = 1;
          game_83c0be78((uint)(&DAT_83cc6620 + iVar2 * 4),(uint)(&DAT_83caa9b0 + uVar3 * 0xd4),'\0');
          uVar4 = 1;
        }
      }
      else {
        if ('\x10' < cVar1) {
          (&DAT_83cc66b1)[iVar5] = 1;
          (&DAT_83cc66cb)[iVar5] = 10;
          (&DAT_83cc66c2)[iVar5] = 2;
          (&DAT_83cc66a9)[iVar5] = 0;
          (&DAT_83cc66a0)[iVar5] = 0;
          (&DAT_83cc66ca)[iVar5] = 1;
        }
        uVar4 = 1;
      }
    }
    else {
      uVar4 = 0;
      (&DAT_83cc66cb)[iVar5] = (&DAT_83cc66cb)[iVar5] + -1;
    }
  }
  return uVar4;
}
