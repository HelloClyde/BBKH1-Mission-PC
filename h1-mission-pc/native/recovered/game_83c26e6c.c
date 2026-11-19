#include "recovered.h"

uint game_83c26e6c(int param_1,short param_2,short param_3)

{
  _Alignas(16) byte native_locals[40];
  bool bVar1;
  short *psVar2;
  int iVar3;
  uint uVar4;
  short sVar5;
  int unaff_s0;
  short sVar6;
  int unaff_s1;



  game_83c2c240(param_2,param_3,&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  bVar1 = false;
  uVar4 = 0;
  do {
    sVar6 = (short)unaff_s1;
    sVar5 = (short)unaff_s0;
    if (bVar1) goto LAB_83c26f98;
    unaff_s1 = (int)(((*(ushort (*)[3])(native_locals+2))[0] - uVar4) * 0x10000) >> 0x10;
    if (unaff_s1 < (int)((int)(short)(*(ushort (*)[3])(native_locals+2))[0] + uVar4)) {
      iVar3 = unaff_s1 * (uint)FIELD2(DAT_83c79af4,2);
      do {
        if (bVar1) break;
        unaff_s0 = (int)(((*(ushort *)(native_locals+0)) - uVar4) * 0x10000) >> 0x10;
        if (unaff_s0 < (int)((int)(short)(*(ushort *)(native_locals+0)) + uVar4)) {
          psVar2 = (short *)((iVar3 + unaff_s0) * 4 + DAT_83c79b14);
          do {
            if (((-1 < *psVar2) && (-1 < psVar2[1])) && ((psVar2[1] & 0x2000U) == 0)) {
              bVar1 = true;
              break;
            }
            unaff_s0 = (unaff_s0 + 1) * 0x10000 >> 0x10;
            psVar2 = psVar2 + 2;
          } while (unaff_s0 < (int)((int)(short)(*(ushort *)(native_locals+0)) + uVar4));
        }
        unaff_s1 = (unaff_s1 + 1) * 0x10000 >> 0x10;
        iVar3 = iVar3 + (uint)FIELD2(DAT_83c79af4,2);
      } while (unaff_s1 < (int)((int)(short)(*(ushort (*)[3])(native_locals+2))[0] + uVar4));
    }
    sVar6 = (short)unaff_s1;
    sVar5 = (short)unaff_s0;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 5);
  uVar4 = 0;
  if (bVar1) {
LAB_83c26f98:
    game_83c09984(param_1,sVar5,sVar6);
    *(undefined1 *)(param_1 + 6) = 0;
    uVar4 = 1;
  }
  return uVar4;
}
