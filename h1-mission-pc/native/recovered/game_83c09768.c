#include "recovered.h"

uint game_83c09768(void)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;

  uVar5 = (uint)DAT_83c79454;
  uVar6 = 0;
  uVar4 = 0;
  do {
    if ((&DAT_83cc6620)[uVar4 * 0x3ec] != 0) {
      uVar1 = (&DAT_83cc668c)[uVar4 * 0x3ec];
      uVar2 = (&DAT_83cc667a)[uVar4 * 0x3ec];
      if (((uint)uVar1 != (uint)uVar2) &&
         (iVar3 = 0x65 - (uint)(byte)(&UNK_83cc669b)[uVar4 * 0x7d8],
         (byte)(&UNK_83cc669b)[uVar4 * 0x7d8] != 0)) {
        if (iVar3 == 0) {
          trap(7);
        }
        if ((int)uVar5 % iVar3 < 2) {
          if ((uint)uVar1 < (uint)uVar2 + (uint)(byte)(&UNK_83cc669a)[uVar4 * 0x7d8]) {
            (&DAT_83cc667a)[uVar4 * 0x3ec] = uVar1;
          }
          else {
            (&DAT_83cc667a)[uVar4 * 0x3ec] = (byte)(&UNK_83cc669a)[uVar4 * 0x7d8] + uVar2;
          }
          uVar6 = 1;
        }
      }
      uVar1 = (&DAT_83cc668e)[uVar4 * 0x3ec];
      uVar2 = (&DAT_83cc667c)[uVar4 * 0x3ec];
      if (((uint)uVar1 != (uint)uVar2) &&
         (iVar3 = 0x65 - (uint)(byte)(&UNK_83cc669d)[uVar4 * 0x7d8],
         (byte)(&UNK_83cc669d)[uVar4 * 0x7d8] != 0)) {
        if (iVar3 == 0) {
          trap(7);
        }
        if ((int)uVar5 % iVar3 < 2) {
          if ((uint)uVar1 < (uint)uVar2 + (uint)(byte)(&UNK_83cc669c)[uVar4 * 0x7d8]) {
            (&DAT_83cc667c)[uVar4 * 0x3ec] = uVar1;
          }
          else {
            (&DAT_83cc667c)[uVar4 * 0x3ec] = (byte)(&UNK_83cc669c)[uVar4 * 0x7d8] + uVar2;
          }
          uVar6 = 1;
        }
      }
      uVar1 = (&DAT_83cc6690)[uVar4 * 0x3ec];
      uVar2 = (&DAT_83cc667e)[uVar4 * 0x3ec];
      if (((uint)uVar1 != (uint)uVar2) &&
         (iVar3 = 0x65 - (uint)(byte)(&UNK_83cc669f)[uVar4 * 0x7d8],
         (byte)(&UNK_83cc669f)[uVar4 * 0x7d8] != 0)) {
        if (iVar3 == 0) {
          trap(7);
        }
        if ((int)uVar5 % iVar3 < 2) {
          if ((uint)uVar1 < (uint)uVar2 + (uint)(byte)(&UNK_83cc669e)[uVar4 * 0x7d8]) {
            (&DAT_83cc667e)[uVar4 * 0x3ec] = uVar1;
          }
          else {
            (&DAT_83cc667e)[uVar4 * 0x3ec] = (byte)(&UNK_83cc669e)[uVar4 * 0x7d8] + uVar2;
          }
          uVar6 = 1;
        }
      }
    }
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 5);
  return uVar6;
}
