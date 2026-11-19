#include "recovered.h"

uint game_83c0fbf4(uint param_1)

{
  _Alignas(16) byte native_locals[56];
  char cVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  undefined1 uVar6;
  uchar uVar7;
  uint uVar8;
  char *pcVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;





  uVar13 = param_1 & 0xffff;
  iVar10 = uVar13 * 0x1a8;
  if (*(ushort *)(&DAT_83caa9c2 + iVar10) / 10 < 0xc) {
    if ((int)(uint)(byte)(&DAT_83caa9df)[iVar10] <
        (int)(0xb - *(ushort *)(&DAT_83caa9c2 + iVar10) / 10)) {
      (&DAT_83caa9df)[iVar10] = (&DAT_83caa9df)[iVar10] + 1;
      return 1;
    }
    (&DAT_83caa9df)[iVar10] = 1;
  }
  iVar10 = uVar13 * 0x1a8;
  game_83c2c240((&DAT_83caa9f0)[uVar13 * 0xd4],(&DAT_83caa9f2)[uVar13 * 0xd4],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  game_83c10c70(uVar13,(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)));
  uVar8 = (uint)(byte)(&DAT_83caa9e3)[iVar10];
  if (uVar8 == 0xff) {
    if (((&DAT_83caa9e5)[iVar10] & 8) != 0) {
      (&DAT_83caa9e5)[iVar10] = 2;
      (&DAT_83caa9dd)[iVar10] = 0;
      (&DAT_83caaa06)[iVar10 + (uint)(byte)(&DAT_83caa9d3)[iVar10] * 0x48] = 0;
    }
    (&DAT_83caa9e1)[iVar10] = 2;
    return 1;
  }
  game_83c2c240((&DAT_83cc66ce)[uVar8 * 0x3ec],(&DAT_83cc66d0)[uVar8 * 0x3ec],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  if ((((&DAT_83caa9e5)[iVar10] & 8) != 0) &&
     ((&DAT_83caaa31)[iVar10 + (uint)(byte)(&DAT_83caa9d3)[iVar10] * 0x48] == '\x01')) {
    return 1;
  }
  uVar8 = (uint)(byte)(&DAT_83caa9fa)[iVar10];
  if ((uVar8 == 0) && ((&DAT_83caa9fb)[iVar10] == '\0')) {
    if ((&DAT_83caab2b)[iVar10] != '\0') goto LAB_83c0fed8;
    if ((&DAT_83cc0ef2)[uVar13 * 4] == '\0') {
      uVar8 = game_83c317f0((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(uint)(&DAT_83caab30 + iVar10),
                           (uint)(&DAT_83caab2d + iVar10),'\x06');
      if (uVar8 != 0) {
        (&DAT_83caab2b)[iVar10] = 1;
        (&DAT_83caab2c)[iVar10] = 0;
        goto LAB_83c0fed8;
      }
      pcVar9 = &DAT_83cc0ef3 + uVar13 * 4;
      cVar1 = *pcVar9;
LAB_83c100f0:
      *pcVar9 = cVar1 + '\x01';
    }
  }
  else {
    uVar11 = (uint)(byte)(&DAT_83caa9e2)[iVar10];
    if (((short)(*(ushort *)(native_locals+0)) + -1 < (int)((*(ushort *)(&DAT_83caa9f6 + iVar10) - uVar8) - uVar11)) ||
       ((int)(*(ushort *)(&DAT_83caa9f6 + iVar10) + uVar8 + uVar11) < (short)(*(ushort *)(native_locals+0)) + 1)) {
LAB_83c0fe38:
      (&DAT_83caa9e1)[uVar13 * 0x1a8] = 7;
      return 1;
    }
    if (((short)(*(ushort *)(native_locals+2)) + -1 <
         (int)(((uint)*(ushort *)(&DAT_83caa9f8 + iVar10) - (uint)(byte)(&DAT_83caa9fb)[iVar10]) -
              uVar11)) ||
       ((int)((uint)*(ushort *)(&DAT_83caa9f8 + iVar10) + (uint)(byte)(&DAT_83caa9fb)[iVar10] +
             uVar11) < (short)(*(ushort *)(native_locals+2)) + 1)) goto LAB_83c0fe38;
    if ((&DAT_83caab2b)[iVar10] != '\0') goto LAB_83c0fed8;
    if ((&DAT_83cc0ef2)[uVar13 * 4] == '\0') {
      uVar8 = game_83c317f0((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),(uint)(&DAT_83caab30 + iVar10),
                           (uint)(&DAT_83caab2d + iVar10),'\x06');
      if (uVar8 != 0) {
        (&DAT_83caab2b)[iVar10] = 1;
        (&DAT_83caab2c)[iVar10] = 0;
        goto LAB_83c0fed8;
      }
      pcVar9 = &DAT_83cc0ef3 + uVar13 * 4;
      cVar1 = *pcVar9;
      goto LAB_83c100f0;
    }
  }
  uVar8 = game_83c10f90((*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)));
  (&DAT_83caa9dc)[iVar10] = (char)uVar8;
LAB_83c0fed8:
  iVar10 = uVar13 * 0x1a8;
  if ((((&DAT_83caa9e5)[iVar10] & 8) == 0) ||
     (iVar12 = iVar10 + (uint)(byte)(&DAT_83caa9d3)[iVar10] * 0x48,
     (&DAT_83caaa31)[iVar12] != '\x02')) {
    game_83c108b4(uVar13);
    iVar10 = uVar13 * 0x1a8;
    if ((&DAT_83caa9d2)[iVar10] == '\x02') {
      sVar2 = (&DAT_83caa9f2)[uVar13 * 0xd4];
      sVar3 = (&DAT_83cc66d0)[(uint)(byte)(&DAT_83caa9e3)[iVar10] * 0x3ec];
      sVar4 = (&DAT_83caa9f0)[uVar13 * 0xd4];
      sVar5 = (&DAT_83cc66ce)[(uint)(byte)(&DAT_83caa9e3)[iVar10] * 0x3ec];
      (&DAT_83caa9e1)[iVar10] = 5;
      uVar13 = game_83c10f90(sVar4,sVar2,sVar5,sVar3);
      (&DAT_83caa9dc)[iVar10] = (char)uVar13;
    }
    else {
      if ((&DAT_83caa9d2)[iVar10] == '\x01') {
        (&DAT_83caa9e1)[iVar10] = 3;
      }
      uVar8 = game_83c0d1f0(uVar13);
      uVar6 = 4;
      if (uVar8 == 0xff) {
        uVar8 = game_83c0ee28(uVar13);
        if (uVar8 != 0) {
          return 1;
        }
        if ((&DAT_83caab2b)[iVar10] == '\x01') {
          (&DAT_83cc0ef1)[uVar13 * 4] = (&DAT_83cc0ef1)[uVar13 * 4] + '\x01';
        }
        uVar6 = 6;
      }
      (&DAT_83caa9e1)[iVar10] = uVar6;
    }
  }
  else {
    uVar8 = (uint)(byte)(&DAT_83caa9e3)[iVar10];
    if (uVar8 == 0xff) {
      (&DAT_83caa9e5)[iVar10] = 2;
      (&DAT_83caa9dd)[iVar10] = 0;
      (&DAT_83caa9e1)[iVar10] = 2;
      (&DAT_83caaa06)[iVar12] = 0;
    }
    else {
      uVar7 = game_83c28770((&DAT_83caa9f0)[uVar13 * 0xd4],(&DAT_83caa9f2)[uVar13 * 0xd4],
                           (&DAT_83cc66ce)[uVar8 * 0x3ec],(&DAT_83cc66d0)[uVar8 * 0x3ec]);
      (&DAT_83caa9e6)[iVar10] = uVar7;
    }
  }
  return 1;
}
