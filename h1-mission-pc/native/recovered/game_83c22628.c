#include "recovered.h"

uint game_83c22628(short param_1)

{
  _Alignas(16) byte native_locals[48];
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  ushort *puVar6;
  uint uVar7;
  int iVar8;
  short sVar9;
  uint uVar10;
  short sVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;




  iVar13 = (int)param_1;
  puVar6 = (ushort *)(iVar13 * 0x14 + DAT_83cc1068);
  uVar1 = puVar6[1];
  uVar15 = (uint)uVar1;
  uVar2 = *puVar6;
  uVar7 = (short)uVar1 + 1 >> 1;
  sVar9 = (FIELD2(DAT_83c79af4,2) - uVar2) + (short)uVar7;
  uVar10 = (uint)DAT_83cc1064;
  iVar12 = 0;
  if (0 < (short)DAT_83cc1064) {
    iVar14 = 0;
    do {
      if (iVar12 != iVar13) {
        iVar8 = game_83c67de0(uVar15 - (int)*(short *)(iVar14 + DAT_83cc1068 + 2));
        if ((iVar8 < 0xb) &&
           (puVar6 = (ushort *)(iVar14 + DAT_83cc1068), 1 < *(byte *)(*(int *)(puVar6 + 6) + 0x11)))
        {
          uVar3 = puVar6[1];
          uVar4 = *puVar6;
          if (((int)uVar15 <= (int)(short)uVar3) &&
             ((uVar15 != (int)(short)uVar3 || ((int)(uint)uVar2 < (int)(short)uVar4)))) {
            sVar11 = (short)iVar12;
            uVar7 = game_83c22904(param_1,sVar11);
            if (uVar7 != 0) {
              uVar7 = game_83c22c58(iVar13,iVar12);
              if (uVar7 == 0) {
                game_83c22a5c(sVar11,(short *)&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)),(*(ushort (*)[2])(native_locals+4)));
                iVar8 = (int)(short)(uVar2 + ((short)uVar1 >> 1));
                if ((int)(uint)uVar2 < (int)*(short *)(iVar14 + DAT_83cc1068)) {
                  if ((int)(uint)(*(ushort *)(native_locals+0)) <= iVar8) {
                    bVar5 = (int)sVar9 <
                            (int)((((uint)FIELD2(DAT_83c79af4,2) - (uint)uVar4) +
                                  (((int)((uint)uVar3 << 0x10) >> 0x10) + 1 >> 1)) * 0x10000) >>
                            0x10;
LAB_83c22820:
                    if (!bVar5) {
                      game_83c21f30(sVar11,param_1);
                    }
                  }
                }
                else if ((int)(((uint)uVar4 + ((int)((uint)uVar3 << 0x10) >> 0x11)) * 0x10000) >>
                         0x10 <= iVar8) {
                  bVar5 = (int)sVar9 < (int)(uint)(*(ushort *)(native_locals+2));
                  goto LAB_83c22820;
                }
              }
            }
          }
        }
        uVar10 = (uint)DAT_83cc1064;
      }
      iVar8 = (iVar12 + 1) * 0x10000;
      iVar14 = iVar14 + 0x14;
      iVar12 = iVar8 >> 0x10;
      uVar7 = 0;
    } while (iVar8 < (int)(uVar10 << 0x10));
  }
  return uVar7;
}
