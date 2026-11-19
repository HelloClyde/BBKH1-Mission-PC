#include "recovered.h"

uint game_83c1021c(uint param_1)

{
  _Alignas(16) byte native_locals[64];
  short sVar1;
  short sVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short sVar9;
  short sVar10;
  int iVar11;
  uint unaff_s1;
  uint uVar12;





  uVar12 = param_1 & 0xffff;
  iVar8 = uVar12 * 0x1a8;
  if (*(ushort *)(&DAT_83caa9c2 + iVar8) / 10 < 0xc) {
    if ((int)(uint)(byte)(&DAT_83caa9df)[iVar8] <
        (int)(0xb - *(ushort *)(&DAT_83caa9c2 + iVar8) / 10)) {
      (&DAT_83caa9df)[iVar8] = (&DAT_83caa9df)[iVar8] + 1;
      return 1;
    }
    (&DAT_83caa9df)[iVar8] = 1;
  }
  uVar4 = game_83c0ee28(uVar12);
  if (uVar4 == 0) {
    uVar5 = (*h1_gui->api_88c)();
    uVar4 = uVar5 + 7;
    if (-1 < (int)uVar5) {
      uVar4 = uVar5;
    }
    iVar8 = game_83c67de0(uVar5 + ((int)uVar4 >> 3) * -8);
    (&DAT_83caa9dc)[uVar12 * 0x1a8] = (char)iVar8;
    uVar5 = game_83c0ee28(uVar12);
    uVar4 = (uint)(*(ushort *)(native_locals+2));
    if (uVar5 == 0) {
      (&DAT_83cc0ef1)[uVar12 * 4] = (&DAT_83cc0ef1)[uVar12 * 4] + '\x01';
    }
  }
  else {
    iVar8 = uVar12 * 0x1a8;
    game_83c2c240((&DAT_83caa9f0)[uVar12 * 0xd4],(&DAT_83caa9f2)[uVar12 * 0xd4],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    if (((&DAT_83caa9fa)[iVar8] != 0) || ((&DAT_83caa9fb)[iVar8] != '\0')) {
      uVar4 = (uint)((byte)(&DAT_83caa9fa)[iVar8] >> 1);
      if (((int)(*(ushort *)(&DAT_83caa9f6 + iVar8) - uVar4) < (int)(short)(*(ushort *)(native_locals+0))) &&
         ((int)(short)(*(ushort *)(native_locals+0)) < (int)(*(ushort *)(&DAT_83caa9f6 + iVar8) + uVar4))) {
        if (((int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar8) -
                  (uint)((byte)(&DAT_83caa9fb)[iVar8] >> 1)) < (int)(short)(*(ushort *)(native_locals+2))) &&
           ((int)(short)(*(ushort *)(native_locals+2)) <
            (int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar8) +
                 (uint)((byte)(&DAT_83caa9fb)[iVar8] >> 1)))) {
          (&DAT_83caa9e1)[iVar8] = 6;
          return 1;
        }
      }
    }
    uVar4 = (uint)(*(ushort *)(native_locals+2));
    iVar8 = uVar12 * 0x1a8;
    if ((&DAT_83caab2b)[iVar8] == '\0') {
      if ((&DAT_83cc0ef2)[uVar12 * 4] == '\0') {
        uVar4 = game_83c317f0((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),*(short *)(&DAT_83caa9f6 + iVar8),
                             *(short *)(&DAT_83caa9f8 + iVar8),(uint)(&DAT_83caab30 + iVar8),
                             (uint)(&DAT_83caab2d + iVar8),'\n');
        if (uVar4 != 0) {
          uVar4 = (uint)(*(ushort *)(native_locals+2));
          (&DAT_83caab2b)[iVar8] = 1;
          (&DAT_83caab2c)[iVar8] = 0;
          goto LAB_83c10390;
        }
        sVar10 = *(short *)(&DAT_83caa9f8 + iVar8);
        sVar9 = *(short *)(&DAT_83caa9f6 + iVar8);
        (&DAT_83cc0ef3)[uVar12 * 4] = (&DAT_83cc0ef3)[uVar12 * 4] + '\x01';
      }
      else {
        sVar10 = *(short *)(&DAT_83caa9f8 + iVar8);
        sVar9 = *(short *)(&DAT_83caa9f6 + iVar8);
      }
      uVar5 = game_83c10f90((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),sVar9,sVar10);
      uVar4 = (uint)(*(ushort *)(native_locals+2));
      (&DAT_83caa9dc)[iVar8] = (char)uVar5;
    }
  }
LAB_83c10390:
  uVar5 = 0xff;
  bVar3 = true;
  if ((uVar4 & 1) == 0) {
    iVar8 = (int)((uVar4 - 2) * 0x10000) >> 0x10;
    if (iVar8 <= (short)uVar4 + 2) {
      do {
        iVar11 = (int)((((*(ushort *)(native_locals+0)) - 1) + iVar8 % 2) * 0x10000) >> 0x10;
        if ((bVar3) && (iVar11 <= (short)(*(ushort *)(native_locals+0)) + 1)) {
          do {
            if ((-1 < iVar11) && ((-1 < iVar8 && (unaff_s1 = 0, bVar3)))) {
              iVar7 = 0;
              do {
                iVar7 = iVar7 * 4 + unaff_s1 * -5;
                if ((((&DAT_83cc6620)[iVar7 * 4] != 0) &&
                    (game_83c2c240((&DAT_83cc66ce)[iVar7 * 4],(&DAT_83cc66d0)[iVar7 * 4],&(*(ushort *)(native_locals+4)),
                                  &(*(ushort *)(native_locals+6))), (short)(*(ushort *)(native_locals+4)) == iVar11)) &&
                   ((short)(*(ushort *)(native_locals+6)) == iVar8)) {
                  bVar3 = false;
                  uVar5 = unaff_s1;
                  break;
                }
                unaff_s1 = unaff_s1 + 1 & 0xff;
                iVar7 = unaff_s1 << 6;
              } while (unaff_s1 < 5);
            }
            iVar11 = (iVar11 + 1) * 0x10000 >> 0x10;
          } while ((bVar3) && (iVar11 <= (short)(*(ushort *)(native_locals+0)) + 1));
        }
        iVar8 = (int)(short)((short)iVar8 + 1);
      } while ((bVar3) && (iVar8 <= (short)(*(ushort *)(native_locals+2)) + 2));
    }
  }
  else {
    iVar8 = (int)((uVar4 - 2) * 0x10000) >> 0x10;
    if (iVar8 <= (short)uVar4 + 2) {
      do {
        iVar11 = (int)(((*(ushort *)(native_locals+0)) - 1) * 0x10000) >> 0x10;
        if ((bVar3) && (iVar7 = (iVar8 + 1) % 2, iVar11 <= ((short)(*(ushort *)(native_locals+0)) + 1) - iVar7)) {
          do {
            if ((-1 < iVar11) && ((-1 < iVar8 && (unaff_s1 = 0, bVar3)))) {
              iVar6 = 0;
              do {
                iVar6 = iVar6 * 4 + unaff_s1 * -5;
                if ((((&DAT_83cc6620)[iVar6 * 4] != 0) &&
                    (game_83c2c240((&DAT_83cc66ce)[iVar6 * 4],(&DAT_83cc66d0)[iVar6 * 4],&(*(ushort *)(native_locals+4)),
                                  &(*(ushort *)(native_locals+6))), (short)(*(ushort *)(native_locals+4)) == iVar11)) &&
                   ((short)(*(ushort *)(native_locals+6)) == iVar8)) {
                  bVar3 = false;
                  uVar5 = unaff_s1;
                  break;
                }
                unaff_s1 = unaff_s1 + 1 & 0xff;
                iVar6 = unaff_s1 << 6;
              } while (unaff_s1 < 5);
            }
            iVar11 = (iVar11 + 1) * 0x10000 >> 0x10;
          } while ((bVar3) && (iVar11 <= ((short)(*(ushort *)(native_locals+0)) + 1) - iVar7));
        }
        iVar8 = (iVar8 + 1) * 0x10000 >> 0x10;
      } while ((bVar3) && (iVar8 <= (short)(*(ushort *)(native_locals+2)) + 2));
    }
  }
  if (uVar5 != 0xff) {
    iVar8 = uVar12 * 0x1a8;
    sVar10 = (&DAT_83cc66d0)[unaff_s1 * 0x3ec];
    sVar9 = (&DAT_83cc66ce)[unaff_s1 * 0x3ec];
    sVar1 = (&DAT_83caa9f2)[uVar12 * 0xd4];
    sVar2 = (&DAT_83caa9f0)[uVar12 * 0xd4];
    (&DAT_83caa9e1)[iVar8] = 8;
    (&DAT_83caa9d2)[iVar8] = 1;
    uVar12 = game_83c10f90(sVar2,sVar1,sVar9,sVar10);
    (&DAT_83caa9dc)[iVar8] = (char)uVar12;
  }
  return 1;
}
