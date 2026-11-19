#include "recovered.h"

uint game_83c22420(short param_1)

{
  _Alignas(16) byte native_locals[48];
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iVar12;




  puVar5 = (ushort *)(param_1 * 0x14 + DAT_83cc1068);
  uVar1 = puVar5[1];
  uVar2 = *puVar5;
  sVar4 = FIELD2(DAT_83c79af4,2) - uVar2;
  game_83c22a5c(param_1,(short *)&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)),(*(ushort (*)[2])(native_locals+4)));
  uVar6 = (uint)(short)DAT_83cc1064;
  uVar10 = (uint)DAT_83cc1064;
  iVar11 = 0;
  if (0 < (int)uVar6) {
    iVar12 = 0;
    do {
      if (iVar11 != param_1) {
        puVar5 = (ushort *)(iVar12 + DAT_83cc1068);
        uVar3 = *puVar5;
        uVar6 = (int)((uint)puVar5[1] << 0x10) >> 0x10;
        if (((int)uVar6 <= (int)(uint)uVar1) &&
           (((uVar6 != uVar1 || ((int)(short)uVar3 < (int)(uint)uVar2)) &&
            ((int)(uint)(*(ushort (*)[2])(native_locals+4))[0] <= (int)uVar6)))) {
          iVar9 = (int)(short)(uVar2 + ((short)uVar1 >> 1));
          iVar7 = (int)(((uint)uVar3 + ((int)((uint)puVar5[1] << 0x10) >> 0x11)) * 0x10000) >> 0x10;
          uVar6 = (int)((((uint)FIELD2(DAT_83c79af4,2) - (uint)uVar3) + ((int)(uVar6 + 1) >> 1)) *
                       0x10000) >> 0x10;
          if ((iVar9 != iVar7) &&
             (uVar8 = (uint)(short)(sVar4 + (short)((short)uVar1 + 1 >> 1)), uVar8 != uVar6)) {
            if ((int)(short)*puVar5 < (int)(uint)uVar2) {
              if ((int)(uint)(*(ushort *)(native_locals+0)) <= iVar7) {
LAB_83c225b8:
                if ((int)uVar8 <= (int)uVar6) {
                  uVar6 = game_83c22904(param_1,(short)iVar11);
                  if (uVar6 != 0) {
                    game_83c21f30(param_1,(short)iVar11);
                  }
                  uVar10 = (uint)DAT_83cc1064;
                }
              }
            }
            else if (iVar9 <= iVar7) {
              uVar8 = (uint)(*(ushort *)(native_locals+2));
              goto LAB_83c225b8;
            }
          }
        }
      }
      iVar7 = (iVar11 + 1) * 0x10000;
      iVar12 = iVar12 + 0x14;
      iVar11 = iVar7 >> 0x10;
      uVar6 = 0;
    } while (iVar7 < (int)(uVar10 << 0x10));
  }
  return uVar6;
}
