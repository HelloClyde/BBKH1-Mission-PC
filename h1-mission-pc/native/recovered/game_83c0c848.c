#include "recovered.h"

uint game_83c0c848(void)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;

  uVar9 = 0;
  iVar10 = 0;
  do {
    iVar3 = iVar10 * 4 + uVar9 * -5;
    if (((&DAT_83cc6620)[iVar3 * 4] != 0) && ((&DAT_83cc667a)[iVar3 * 4] != 0)) {
      uVar8 = 0;
      iVar4 = 0;
      do {
        iVar4 = iVar4 + uVar8;
        iVar7 = iVar3 * 8 + iVar4 * 8;
        if ((&DAT_83cc6824)[iVar4 * 4 + iVar3 * 4] != 0) {
          sVar1 = (&DAT_83cc6826)[iVar4 * 4 + iVar3 * 4];
          if ((sVar1 != 0) &&
             (uVar2 = *(ushort *)(&UNK_83cc683a + iVar3 * 8 + iVar4 * 8),
             (&DAT_83cc6826)[iVar4 * 4 + iVar3 * 4] = sVar1 + 1, uVar2 <= (ushort)(sVar1 + 1U))) {
            (&DAT_83cc6826)[iVar4 * 4 + iVar3 * 4] = 0;
          }
          if (1 < (byte)(&DAT_83cc682a)[iVar7]) {
            if ((byte)(&DAT_83cc6829)[iVar7] < (byte)(&UNK_83cc6854)[iVar7]) {
              (&DAT_83cc6829)[iVar7] = (&DAT_83cc6829)[iVar7] + 1;
            }
            else {
              game_83c265a8((int)(&DAT_83cc6824 + iVar4 * 4 + iVar3 * 4),(&DAT_83cc66ce)[iVar3 * 4],
                           (&DAT_83cc66d0)[iVar3 * 4],(&DAT_83cc66ad)[iVar3 * 8],
                           (int)(&DAT_83cc6620 + iVar3 * 4));
            }
          }
        }
        uVar8 = uVar8 + 1 & 0xff;
        iVar4 = uVar8 << 3;
      } while (uVar8 < 0x14);
      uVar5 = (uint)DAT_83c79220;
      iVar4 = 1;
      iVar3 = 0;
      uVar8 = 0;
      do {
        uVar6 = uVar8;
        iVar3 = (iVar10 * 4 + uVar9 * -5) * 8 + (iVar3 + uVar6) * 8;
        if ((&DAT_83cc6855)[iVar3] != '\x03') {
          if ((&DAT_83cc682a)[iVar3] != '\0') {
            iVar4 = 2;
            break;
          }
          if (uVar5 == uVar6) {
            iVar4 = 4;
            uVar6 = uVar5;
            break;
          }
        }
        uVar8 = uVar6 + 1 & 0xff;
        iVar3 = uVar8 << 3;
        uVar6 = uVar5;
      } while (uVar8 < 0x14);
      DAT_83c79220 = (byte)uVar6;
      if ((iVar4 == 4) &&
         (iVar10 = (iVar10 * 4 + uVar9 * -5) * 8, ((&DAT_83cc66ca)[iVar10] & 8) != 0)) {
        (&DAT_83cc66ca)[iVar10] = 1;
        (&DAT_83cc66b1)[iVar10] = 1;
        DAT_83c79220 = 0xfe;
        (&DAT_83cc66a9)[iVar10] = 0;
      }
    }
    uVar9 = uVar9 + 1 & 0xffff;
    iVar10 = uVar9 << 6;
  } while (uVar9 < 5);
  uVar9 = 0;
  iVar10 = 0;
  do {
    iVar3 = iVar10 * 0x10 + uVar9 * 0x15;
    if (((&DAT_83caa9b0)[iVar3 * 4] != 0) && ((&DAT_83caa9c8)[iVar3 * 4] != 0)) {
      uVar8 = 0;
      do {
        iVar4 = iVar3 * 8 + uVar8 * 0x48;
        iVar7 = iVar3 * 8 + uVar8 * 0x48;
        if ((&DAT_83caaa00)[uVar8 * 0x24 + iVar3 * 4] != 0) {
          sVar1 = *(short *)(&DAT_83caaa02 + iVar4);
          if ((sVar1 != 0) &&
             (*(short *)(&DAT_83caaa02 + iVar4) = sVar1 + 1,
             *(ushort *)(&UNK_83caaa16 + iVar4) <= (ushort)(sVar1 + 1U))) {
            *(undefined2 *)(&DAT_83caaa02 + iVar4) = 0;
          }
          if (1 < (byte)(&DAT_83caaa06)[iVar7]) {
            if ((byte)(&DAT_83caaa05)[iVar7] < (byte)(&UNK_83caaa30)[iVar7]) {
              (&DAT_83caaa05)[iVar7] = (&DAT_83caaa05)[iVar7] + 1;
            }
            else {
              game_83c265a8((int)(&DAT_83caaa00 + uVar8 * 0x24 + iVar3 * 4),
                           (&DAT_83caa9f0)[iVar3 * 4],(&DAT_83caa9f2)[iVar3 * 4],
                           (&DAT_83caa9e6)[iVar3 * 8],(int)(&DAT_83caa9b0 + iVar3 * 4));
            }
          }
        }
        uVar8 = uVar8 + 1 & 0xff;
      } while (uVar8 < 4);
      uVar8 = 0;
      iVar3 = 0;
      do {
        iVar3 = iVar3 + uVar8;
        uVar8 = uVar8 + 1 & 0xff;
        if ((&DAT_83caaa06)[iVar10 * 0x80 + uVar9 * 0xa8 + iVar3 * 8] != '\0') goto LAB_83c0c8dc;
        iVar3 = uVar8 << 3;
      } while (uVar8 < 4);
      iVar10 = (iVar10 * 0x10 + uVar9 * 0x15) * 8;
      if (((&DAT_83caa9e5)[iVar10] & 8) != 0) {
        (&DAT_83caa9e9)[iVar10] = 1;
        (&DAT_83caa9e5)[iVar10] = 2;
        (&DAT_83caa9dd)[iVar10] = 0;
      }
    }
LAB_83c0c8dc:
    uVar9 = uVar9 + 1 & 0xffff;
    iVar10 = uVar9 << 1;
    if (0x31 < uVar9) {
      return 1;
    }
  } while( true );
}
