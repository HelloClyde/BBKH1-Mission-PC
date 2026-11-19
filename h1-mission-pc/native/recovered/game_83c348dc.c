#include "recovered.h"

uint game_83c348dc(int param_1,uint param_2)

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
        if ((byte)(bVar1 - 1) < 0x16) {
          bVar2 = bVar1 + 0x84;
        }
        else {
          bVar2 = bVar1 - 0x30;
          if (((((0x17 < (byte)(bVar1 - 0x17)) &&
                (bVar2 = bVar1 + 0x76, 0x41 < (byte)(bVar1 - 0x2f))) &&
               (bVar2 = bVar1 + 0x98, 0xc < (byte)(bVar1 + 0x8f))) &&
              ((bVar2 = bVar1 + 0xaf, 0x57 < (byte)(bVar1 + 0x82) &&
               (bVar2 = bVar1 + 0x2b, 7 < (byte)(bVar1 + 0x2a))))) &&
             (bVar2 = bVar1 + 0x38, 0x16 < (byte)(bVar1 + 0x22))) {
            if ((0xf4 < bVar1) && (bVar1 != 0xff)) {
              *pbVar3 = bVar1 + 0xa6;
            }
            goto LAB_83c348fc;
          }
        }
        *pbVar3 = bVar2;
      }
LAB_83c348fc:
      uVar4 = uVar4 + 1;
      in_v0 = 0;
    } while (uVar4 < param_2);
  }
  return in_v0;
}
