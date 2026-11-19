#include "recovered.h"

uint game_83c349c0(int param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  uint in_v0;
  byte *pbVar3;
  uint uVar4;

  uVar4 = 0;
  if (param_2 != 0) {
    do {
      pbVar3 = (byte *)(param_1 + uVar4);
      bVar1 = *pbVar3;
      if (bVar1 != 0) {
        if ((byte)(bVar1 - 1) < 8) {
          bVar2 = bVar1 - 0x2b;
        }
        else {
          bVar2 = bVar1 + 0x68;
          if (((((0xc < (byte)(bVar1 - 9)) && (bVar2 = bVar1 - 0x38, 0x16 < (byte)(bVar1 - 0x16)))
               && (bVar2 = bVar1 + 0x51, 0x57 < (byte)(bVar1 - 0x2d))) &&
              ((bVar2 = bVar1 + 0x7c, 0x15 < (byte)(bVar1 + 0x7b) &&
               (bVar2 = bVar1 + 0x5a, 9 < (byte)(bVar1 + 0x65))))) &&
             (bVar2 = bVar1 + 0x8a, 0x41 < (byte)(bVar1 + 0x5b))) {
            if ((0xe6 < bVar1) && (bVar1 != 0xff)) {
              *pbVar3 = bVar1 + 0x30;
            }
            goto LAB_83c349e0;
          }
        }
        *pbVar3 = bVar2;
      }
LAB_83c349e0:
      uVar4 = uVar4 + 1;
      in_v0 = 0;
    } while (uVar4 < param_2);
  }
  return in_v0;
}
