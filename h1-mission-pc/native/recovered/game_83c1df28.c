#include "recovered.h"

uint game_83c1df28(ushort *param_1,uint param_2)

{
  uint uVar1;
  uchar *puVar2;

  puVar2 = (uchar *)0x0;
  if ((param_2 & 0xffff) == 0) {
    return 0;
  }
  uVar1 = param_2 & 0xc000;
  if (uVar1 != 0x4000) {
    if (uVar1 < 0x4001) {
      if (uVar1 == 0) {
        puVar2 = (uchar *)game_83c1d918(param_2 & 0xffff);
      }
      goto LAB_83c1df6c;
    }
    if ((uVar1 != 0x8000) && (uVar1 != 0xc000)) goto LAB_83c1df6c;
  }
  puVar2 = (uchar *)(&DAT_83cc5920)[param_2 & 0x3fff];
LAB_83c1df6c:
  if (puVar2 == (uchar *)0x0) {
    return 0;
  }
  *param_1 = (ushort)param_2;
  game_83c510d4((uchar *)(param_1 + 2),puVar2,0x14);
  game_83c510d4((uchar *)(param_1 + 0xc),puVar2 + 0x14,0x2c);
  return 1;
}
