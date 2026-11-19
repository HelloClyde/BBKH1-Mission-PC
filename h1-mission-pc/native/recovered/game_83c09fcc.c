#include "recovered.h"

uint game_83c09fcc(uint param_1)

{
  _Alignas(16) byte native_locals[80];
  byte bVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  undefined1 uVar7;
  uchar uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;









  uVar15 = param_1 & 0xff;
  iVar9 = game_83c67de0((int)DAT_83cc66ce - (int)(&DAT_83cc66ce)[uVar15 * 0x3ec]);
  if (iVar9 < 0x12d) {
    iVar9 = game_83c67de0((int)DAT_83cc66d0 - (int)(&DAT_83cc66d0)[uVar15 * 0x3ec]);
    if (iVar9 < 0xc9) {
      uVar16 = (uint)(byte)(&DAT_83cc66c3)[uVar15 * 0x7d8];
      game_83c2c240((&DAT_83cc66ce)[uVar15 * 0x3ec],(&DAT_83cc66d0)[uVar15 * 0x3ec],&(*(ushort *)(native_locals+0)),
                   &(*(ushort *)(native_locals+2)));
      uVar13 = (uint)(*(ushort *)(native_locals+2));
      iVar9 = uVar16 * 2;
      if (((*(ushort *)(native_locals+2)) & 1) == 0) {
        iVar14 = (int)((uVar13 + uVar16 * -2) * 0x10000) >> 0x10;
        uVar11 = (uint)(*(ushort *)(native_locals+0));
        (*(int *)(native_locals+20)) = iVar9;
        if (iVar14 <= (short)(*(ushort *)(native_locals+2)) + iVar9) {
          do {
            iVar9 = (int)(((uVar11 - uVar16) + iVar14 % 2) * 0x10000) >> 0x10;
            if (iVar9 <= (int)((int)(short)uVar11 + uVar16)) {
              do {
                if ((-1 < iVar9) && (-1 < iVar14)) {
                  uVar13 = 0;
                  iVar10 = 0;
                  do {
                    iVar10 = iVar10 * 0x10 + uVar13 * 0x15;
                    if (((((&DAT_83caa9b0)[iVar10 * 4] != 0) && ((&DAT_83caa9c8)[iVar10 * 4] != 0))
                        && (game_83c2c240((&DAT_83caa9f0)[iVar10 * 4],(&DAT_83caa9f2)[iVar10 * 4],
                                         &(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6))), (short)(*(ushort *)(native_locals+4)) == iVar9)) &&
                       (iVar6 = uVar15 * 0xfb, (short)(*(ushort *)(native_locals+6)) == iVar14)) goto LAB_83c0a314;
                    uVar13 = uVar13 + 1 & 0xffff;
                    iVar10 = uVar13 << 1;
                  } while (uVar13 < 0x32);
                  uVar11 = (uint)(*(ushort *)(native_locals+0));
                }
                iVar9 = (int)(short)((short)iVar9 + 1);
              } while (iVar9 <= (int)((int)(short)uVar11 + uVar16));
              uVar13 = (uint)(*(ushort *)(native_locals+2));
            }
            iVar14 = (iVar14 + 1) * 0x10000 >> 0x10;
          } while (iVar14 <= (short)uVar13 + (*(int *)(native_locals+20)));
        }
      }
      else {
        iVar14 = (int)((uVar13 + uVar16 * -2) * 0x10000) >> 0x10;
        uVar11 = (uint)(*(ushort *)(native_locals+0));
        (*(int *)(native_locals+8)) = iVar9;
        if (iVar14 <= (short)(*(ushort *)(native_locals+2)) + iVar9) {
          do {
            iVar12 = (iVar14 + 1) % 2;
            iVar9 = (int)((uVar11 - uVar16) * 0x10000) >> 0x10;
            if (iVar9 <= (int)(((int)(short)uVar11 + uVar16) - iVar12)) {
              (*(int *)(native_locals+12)) = uVar15 * 0xfc;
              do {
                if ((-1 < iVar9) && (-1 < iVar14)) {
                  uVar13 = 0;
                  (*(int *)(native_locals+16)) = (*(int *)(native_locals+12)) - uVar15;
                  iVar10 = 0;
                  do {
                    iVar10 = iVar10 * 0x10 + uVar13 * 0x15;
                    if ((((&DAT_83caa9b0)[iVar10 * 4] != 0) && ((&DAT_83caa9c8)[iVar10 * 4] != 0))
                       && ((game_83c2c240((&DAT_83caa9f0)[iVar10 * 4],(&DAT_83caa9f2)[iVar10 * 4],
                                         &(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6))), (short)(*(ushort *)(native_locals+4)) == iVar9 &&
                           (iVar6 = (*(int *)(native_locals+16)), (short)(*(ushort *)(native_locals+6)) == iVar14)))) {
LAB_83c0a314:
                      iVar12 = iVar6 * 8;
                      *(short *)(&DAT_83cc66c6 + iVar12) = (short)uVar13;
                      if ((&DAT_83cc66a7)[iVar12] == '\x02') {
                        uVar15 = game_83c10f90((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(short)iVar9,(short)iVar14);
                        sVar2 = (&DAT_83caa9f2)[iVar10 * 4];
                        sVar3 = (&DAT_83caa9f0)[iVar10 * 4];
                        sVar4 = (&DAT_83cc66d0)[iVar6 * 4];
                        sVar5 = (&DAT_83cc66ce)[iVar6 * 4];
                        (&DAT_83cc66a8)[iVar12] = (char)uVar15;
                        uVar8 = game_83c28770(sVar5,sVar4,sVar3,sVar2);
                        (&DAT_83cc66ad)[iVar12] = uVar8;
                        uVar7 = 5;
                      }
                      else {
                        uVar7 = 3;
                      }
                      (&DAT_83cc66c2)[iVar12] = uVar7;
                      return 1;
                    }
                    uVar13 = uVar13 + 1 & 0xffff;
                    iVar10 = uVar13 << 1;
                  } while (uVar13 < 0x32);
                  uVar11 = (uint)(*(ushort *)(native_locals+0));
                }
                iVar9 = (iVar9 + 1) * 0x10000 >> 0x10;
              } while (iVar9 <= (int)(((int)(short)uVar11 + uVar16) - iVar12));
              uVar13 = (uint)(*(ushort *)(native_locals+2));
            }
            iVar14 = (iVar14 + 1) * 0x10000 >> 0x10;
          } while (iVar14 <= (short)uVar13 + (*(int *)(native_locals+8)));
        }
      }
      uVar13 = game_83c67e00();
      iVar9 = game_83c67de0((int)uVar13 % 100);
      if (0 < iVar9) {
        return 1;
      }
      bVar1 = (&DAT_83cc66a8)[uVar15 * 0x7d8];
      uVar13 = game_83c67e00();
      iVar9 = game_83c67de0((int)uVar13 % 3);
      iVar9 = (uint)bVar1 + iVar9;
      iVar14 = iVar9 + 7;
      iVar9 = iVar9 + 0xe;
      if (-1 < iVar14) {
        iVar9 = iVar14;
      }
      (&DAT_83cc66a8)[uVar15 * 0x7d8] = (char)iVar14 + (char)(iVar9 >> 3) * -8;
      return 1;
    }
  }
  (&DAT_83cc66c2)[uVar15 * 0x7d8] = 4;
  return 1;
}
