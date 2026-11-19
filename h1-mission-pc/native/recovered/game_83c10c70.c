#include "recovered.h"

uint game_83c10c70(uint param_1,short param_2,short param_3)

{
  _Alignas(16) byte native_locals[72];
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;





  uVar8 = param_1 & 0xffff;
  (*(int *)(native_locals+4)) = uVar8 * 2;
  uVar7 = (uint)param_3;
  iVar3 = (int)param_2;
  (&DAT_83caa9e3)[uVar8 * 0x1a8] = 0xff;
  uVar2 = (uint)(byte)(&DAT_83caa9e2)[uVar8 * 0x1a8];
  if ((uVar7 & 1) == 0) {
    iVar6 = (int)((uVar7 + uVar2 * -4) * 0x10000) >> 0x10;
    if (iVar6 <= (int)(uVar7 + uVar2 * 4)) {
      (*(int *)(native_locals+8)) = iVar3 - uVar2;
      do {
        for (iVar5 = (*(int *)(native_locals+8)) + iVar6 % 2; iVar5 = iVar5 * 0x10000 >> 0x10,
            iVar5 <= (int)(iVar3 + uVar2); iVar5 = iVar5 + 1) {
          if ((-1 < iVar5) && (-1 < iVar6)) {
            uVar4 = 0;
            iVar1 = 0;
            do {
              iVar1 = iVar1 * 4 + uVar4 * -5;
              if ((((&DAT_83cc6620)[iVar1 * 4] != 0) &&
                  (game_83c2c240((&DAT_83cc66ce)[iVar1 * 4],(&DAT_83cc66d0)[iVar1 * 4],&(*(ushort *)(native_locals+0)),
                                &(*(ushort *)(native_locals+2))), (short)(*(ushort *)(native_locals+0)) == iVar5)) && ((short)(*(ushort *)(native_locals+2)) == iVar6)
                 ) goto LAB_83c10e40;
              uVar4 = uVar4 + 1 & 0xff;
              iVar1 = uVar4 << 6;
            } while (uVar4 < 5);
          }
        }
        iVar6 = (int)(short)((short)iVar6 + 1);
      } while (iVar6 <= (int)(uVar7 + uVar2 * 4));
    }
  }
  else {
    iVar6 = (int)((uVar7 + uVar2 * -4) * 0x10000) >> 0x10;
    if (iVar6 <= (int)(uVar7 + uVar2 * 4)) {
      (*(int *)(native_locals+8)) = iVar3 - uVar2;
      do {
        for (iVar5 = (int)(short)(*(int *)(native_locals+8)); iVar5 <= (int)((iVar3 + uVar2) - (iVar6 + 1) % 2);
            iVar5 = (iVar5 + 1) * 0x10000 >> 0x10) {
          if ((-1 < iVar5) && (-1 < iVar6)) {
            uVar4 = 0;
            iVar1 = 0;
            do {
              iVar1 = iVar1 * 4 + uVar4 * -5;
              if ((((&DAT_83cc6620)[iVar1 * 4] != 0) &&
                  (game_83c2c240((&DAT_83cc66ce)[iVar1 * 4],(&DAT_83cc66d0)[iVar1 * 4],&(*(ushort *)(native_locals+0)),
                                &(*(ushort *)(native_locals+2))), (short)(*(ushort *)(native_locals+0)) == iVar5)) && ((short)(*(ushort *)(native_locals+2)) == iVar6)
                 ) {
LAB_83c10e40:
                iVar3 = (*(int *)(native_locals+4)) * 0x80 + uVar8 * 0xa8;
                (&DAT_83caa9e1)[iVar3] = 3;
                (&DAT_83caa9e3)[iVar3] = (char)uVar4;
                return 1;
              }
              uVar4 = uVar4 + 1 & 0xff;
              iVar1 = uVar4 << 6;
            } while (uVar4 < 5);
          }
        }
        iVar6 = (iVar6 + 1) * 0x10000 >> 0x10;
      } while (iVar6 <= (int)(uVar7 + uVar2 * 4));
    }
  }
  return 1;
}
