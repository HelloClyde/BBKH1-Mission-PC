#include "recovered.h"

uint game_83c2cce0(uint param_1,ushort *param_2,ushort *param_3)

{
  _Alignas(16) byte native_locals[56];
  short sVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  short *psVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;





  uVar8 = param_1 & 0xffff;
  uVar9 = (uint)(byte)(&DAT_83cc6dcc)[uVar8 * 0x7d8];
  if ((int)((byte)(&DAT_83cc6dcd)[uVar8 * 0x7d8] - 1) < (int)uVar9) {
    uVar5 = 2;
  }
  else {
    iVar4 = uVar8 * 0x1f6 + uVar9;
    iVar7 = iVar4 * 4;
    uVar5 = 2;
    if (*(short *)(&DAT_83cc6dd0 + iVar7) != -1) {
      sVar1 = *(short *)(&DAT_83cc6dd6 + iVar7);
      sVar2 = (&DAT_83cc66d0)[uVar8 * 0x3ec];
      uVar3 = (&DAT_83cc6dd4)[iVar4 * 2] - (&DAT_83cc66ce)[uVar8 * 0x3ec];
      *param_2 = (short)uVar3 >> 3;
      *param_3 = (short)(sVar1 - sVar2) >> 2;
      if ((*param_2 != 0) && (uVar3 = 8, (short)*param_2 < 1)) {
        uVar3 = 0xfff8;
      }
      *param_2 = uVar3;
      if (*param_3 == 0) {
        *param_3 = sVar1 - sVar2;
      }
      else {
        uVar3 = 0xfffc;
        if (0 < (short)*param_3) {
          uVar3 = 4;
        }
        *param_3 = uVar3;
      }
      game_83c2c240((&DAT_83cc66ce)[uVar8 * 0x3ec],(&DAT_83cc66d0)[uVar8 * 0x3ec],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6))
                  );
      game_83c2c240((&DAT_83cc66ce)[uVar8 * 0x3ec] + *param_2,
                   (&DAT_83cc66d0)[uVar8 * 0x3ec] + *param_3,&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
      if (((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+0))) || ((*(ushort *)(native_locals+6)) != (*(ushort *)(native_locals+2)))) {
        psVar6 = (short *)(((int)(short)(*(ushort *)(native_locals+2)) * (uint)FIELD2(DAT_83c79af4,2) + (int)(short)(*(ushort *)(native_locals+0)))
                           * 4 + DAT_83c79b14);
        if (*psVar6 < 0) {
          return 0;
        }
        if ((psVar6[1] < 0) || ((psVar6[1] & 0x2000U) != 0)) {
          return 0;
        }
      }
      iVar4 = uVar8 * 0x1f6 + uVar9;
      if (((int)(short)(&DAT_83cc66ce)[uVar8 * 0x3ec] + (int)(short)*param_2 ==
           (int)(short)(&DAT_83cc6dd4)[iVar4 * 2]) &&
         ((int)(short)(&DAT_83cc66d0)[uVar8 * 0x3ec] + (int)(short)*param_3 ==
          (int)*(short *)(&DAT_83cc6dd6 + iVar4 * 4))) {
        (&DAT_83cc6dcc)[uVar8 * 0x7d8] = (&DAT_83cc6dcc)[uVar8 * 0x7d8] + '\x01';
      }
      uVar5 = 1;
    }
  }
  return uVar5;
}
