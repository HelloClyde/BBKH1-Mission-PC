#include "recovered.h"

uint game_83c0f900(uint param_1,ushort *param_2,ushort *param_3)

{
  _Alignas(16) byte native_locals[64];
  short sVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  short *psVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;





  uVar7 = param_1 & 0xffff;
  iVar8 = uVar7 * 0x1a8;
  uVar9 = (uint)(byte)(&DAT_83caab2c)[iVar8];
  uVar5 = 2;
  if ((int)uVar9 <= (int)((byte)(&DAT_83caab2d)[iVar8] - 1)) {
    iVar4 = (uVar7 * 0x6a + uVar9) * 4;
    uVar5 = game_83c10f90(*(short *)(&DAT_83caab30 + iVar4),*(short *)(&DAT_83caab32 + iVar4),
                         *(short *)(&DAT_83caab34 + iVar4),*(short *)(&DAT_83caab36 + iVar4));
    (&DAT_83caa9dc)[iVar8] = (char)uVar5;
    sVar1 = (&DAT_83caa9f2)[uVar7 * 0xd4];
    sVar2 = *(short *)(&DAT_83caab36 + iVar4);
    uVar3 = *(short *)(&DAT_83caab34 + iVar4) - (&DAT_83caa9f0)[uVar7 * 0xd4];
    *param_2 = (short)uVar3 >> 3;
    *param_3 = (short)(sVar2 - sVar1) >> 2;
    if ((*param_2 != 0) && (uVar3 = 8, (short)*param_2 < 1)) {
      uVar3 = 0xfff8;
    }
    *param_2 = uVar3;
    if (*param_3 == 0) {
      *param_3 = sVar2 - sVar1;
    }
    else {
      uVar3 = 0xfffc;
      if (0 < (short)*param_3) {
        uVar3 = 4;
      }
      *param_3 = uVar3;
    }
    game_83c2c240((&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    game_83c2c240((&DAT_83caa9f0)[uVar7 * 0xd4] + *param_2,(&DAT_83caa9f2)[uVar7 * 0xd4] + *param_3,
                 &(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    if ((((int)(short)(*(ushort *)(native_locals+4)) == (int)(short)(*(ushort *)(native_locals+0))) &&
        ((int)(short)(*(ushort *)(native_locals+6)) == (int)(short)(*(ushort *)(native_locals+2)))) ||
       ((psVar6 = (short *)(((int)(short)(*(ushort *)(native_locals+0)) + (int)(short)(*(ushort *)(native_locals+2)) * (uint)FIELD2(DAT_83c79af4,2))
                            * 4 + DAT_83c79b14), -1 < *psVar6 &&
        ((-1 < psVar6[1] && ((psVar6[1] & 0x2000U) == 0)))))) {
      iVar8 = (uVar7 * 0x6a + uVar9) * 4;
      if (((int)(short)(&DAT_83caa9f0)[uVar7 * 0xd4] + (int)(short)*param_2 ==
           (int)*(short *)(&DAT_83caab34 + iVar8)) &&
         ((int)(short)(&DAT_83caa9f2)[uVar7 * 0xd4] + (int)(short)*param_3 ==
          (int)*(short *)(&DAT_83caab36 + iVar8))) {
        (&DAT_83caab2c)[uVar7 * 0x1a8] = (&DAT_83caab2c)[uVar7 * 0x1a8] + '\x01';
      }
      uVar5 = 1;
    }
    else {
      uVar5 = 0;
    }
  }
  return uVar5;
}
