#include "recovered.h"

uint game_83c11554(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  uint argument2;
  int iVar7;
  short sVar8;
  ushort *puVar9;
  uint uVar10;
  int iVar11;
  uint argument4;

  uVar10 = 0;
  iVar7 = 0;
  do {
    iVar5 = iVar7 * 0x10 + uVar10 * 0x15;
    iVar6 = iVar5 * 8;
    if ((((&DAT_83caa9b0)[iVar5 * 4] != 0) && (puVar9 = &DAT_83caa9c8 + iVar5 * 4, *puVar9 != 0)) &&
       (uVar2 = game_83c2dd50(*(short *)(&DAT_83caa9f4 + iVar6)), uVar2 != 0)) {
      iVar3 = ((((uint)(ushort)(&DAT_83caa9f2)[iVar5 * 4] - (uint)*(ushort *)(uVar2 + 2)) -
               (uint)DAT_83c7946a) + -0x1e) * 0x10000;
      iVar5 = ((uint)(ushort)(&DAT_83caa9f0)[iVar5 * 4] - (uint)DAT_83c7941c) * 0x10000;
      iVar11 = iVar5 >> 0x10;
      uVar2 = iVar3 >> 0x10;
      if (((&UNK_83caa9b8)[iVar6] == '\x01') || ((&UNK_83caa9b8)[iVar6] == '\x03')) {
        if (((iVar11 + 0x1eU & 0xffff) < 0x21c) && ((-1 < (int)(uVar2 + 7) && ((int)uVar2 < 0x110)))
           ) {
          if (*(ushort *)(&DAT_83caa9d0 + iVar6) == 0) {
            trap(7);
          }
          sVar1 = (short)(((uint)*puVar9 * 0x3c) / (uint)*(ushort *)(&DAT_83caa9d0 + iVar6)) + -0x1e
          ;
          goto LAB_83c116d0;
        }
      }
      else if ((((iVar11 + 0x14U & 0xffff) < 0x208) && (-1 < (int)(uVar2 + 5))) &&
              ((int)uVar2 < 0x110)) {
        if (*(ushort *)(&DAT_83caa9d0 + iVar6) == 0) {
          trap(7);
        }
        sVar1 = (short)(((uint)*puVar9 * 0x28) / (uint)*(ushort *)(&DAT_83caa9d0 + iVar6)) + -0x14;
LAB_83c116d0:
        sVar8 = (short)((uint)iVar3 >> 0x10);
        sVar4 = (short)((uint)iVar5 >> 0x10);
        if (((&UNK_83caa9b8)[iVar7 * 0x80 + uVar10 * 0xa8] == '\x01') ||
           ((&UNK_83caa9b8)[iVar7 * 0x80 + uVar10 * 0xa8] == '\x03')) {
          (*h1_gui->api_8e0)((iVar11 + -0x1e) * 0x10000 >> 0x10,uVar2,
                             (iVar11 + 0x1e) * 0x10000 >> 0x10,(int)((uVar2 + 7) * 0x10000) >> 0x10,
                             0,0,DAT_83c7949c);
          sVar8 = sVar8 + 6;
          sVar4 = sVar4 + -0x1d;
          argument4 = 0xaf00;
        }
        else {
          (*h1_gui->api_8e0)((iVar11 + -0x14) * 0x10000 >> 0x10,uVar2,
                             (iVar11 + 0x14) * 0x10000 >> 0x10,(int)((uVar2 + 5) * 0x10000) >> 0x10,
                             0,0,DAT_83c7949c);
          argument4 = 0xe6;
          sVar8 = sVar8 + 4;
          sVar4 = sVar4 + -0x13;
        }
        argument2 = (iVar11 + sVar1) * 0x10000 >> 0x10;
        uVar2 = (int)((uVar2 + 1) * 0x10000) >> 0x10;
        (*h1_gui->api_8e4)((int)sVar4,uVar2,argument2,(int)sVar8,argument4,DAT_83c7949c);
        (*h1_gui->api_8dc)(argument2,uVar2,argument2,(int)sVar8,0,0,DAT_83c7949c);
      }
    }
    uVar2 = uVar10 + 1;
    uVar10 = uVar2 & 0xffff;
    iVar7 = uVar10 << 1;
    if (0x31 < uVar10) {
      return uVar2;
    }
  } while( true );
}
