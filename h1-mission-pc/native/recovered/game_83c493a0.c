#include "recovered.h"

uint game_83c493a0(ushort param_1)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;

  uVar4 = game_83c1dff4((uint)param_1);
  bVar3 = DAT_83c79458;
  if ((uVar4 != 0) && ((*(char *)(uVar4 + 0x11) != '\x01' || (param_1 >> 0xe == 3)))) {
    uVar4 = game_83c4950c(param_1);
    if (uVar4 == 0xff) {
      uVar4 = game_83c494d0();
      bVar2 = DAT_83c79458;
      if (uVar4 == 0xff) {
        uVar4 = game_83c49554();
        bVar3 = DAT_83c79458;
        if (uVar4 == 1) {
          DAT_83caa7dc = 1;
          DAT_83caa7de = param_1;
        }
      }
      else {
        (&DAT_83caa790)[uVar4 * 2] = 1;
        (&DAT_83caa792)[uVar4 * 2] = param_1;
        bVar3 = bVar2 + 1;
        if (4 < bVar2) {
          DAT_83c793f5 = DAT_83c793f5 + '\x01';
          bVar3 = DAT_83c79458;
        }
      }
    }
    else {
      uVar1 = (&DAT_83caa790)[uVar4 * 2];
      bVar3 = DAT_83c79458;
      if (uVar1 < 10) {
        (&DAT_83caa790)[uVar4 * 2] = uVar1 + 1;
        bVar3 = DAT_83c79458;
      }
    }
  }
  DAT_83c79458 = bVar3;
  return 1;
}
