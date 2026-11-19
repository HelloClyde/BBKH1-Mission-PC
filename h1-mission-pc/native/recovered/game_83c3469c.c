#include "recovered.h"

uint game_83c3469c(void)

{
  _Alignas(16) byte native_locals[40];
  uint uVar1;
  uint uVar2;
  int iVar3;


  if (DAT_83cc0ed8 != 0) {
    DAT_83caa870 = resource_load((uint)DAT_83cc0ed8,(*(int (*)[2])(native_locals+0)));
    if (DAT_83caa870 != 0) {
      DAT_83caa890 = 1;
      DAT_83caa874 = (*(int (*)[2])(native_locals+0))[0];
      DAT_83caa891 = 0;
    }
  }
  if (DAT_83cc0eda != 0) {
    DAT_83cdf760 = resource_load((uint)DAT_83cc0eda,(*(int (*)[2])(native_locals+0)));
    if (DAT_83cdf760 != 0) {
      DAT_83cdf780 = 1;
      DAT_83cdf764 = (*(int (*)[2])(native_locals+0))[0];
      DAT_83cdf781 = 0;
    }
  }
  uVar2 = 0;
  do {
    iVar3 = uVar2 * 0x24;
    if ((ushort)(&DAT_83cc0edc)[uVar2] == 0) {
      (&DAT_83cafca0)[iVar3] = 0xff;
      (&DAT_83cafca1)[iVar3] = 0;
      (&DAT_83cafc80)[uVar2 * 9] = 0;
      (&DAT_83cafc84)[uVar2 * 9] = 0;
    }
    else {
      uVar1 = resource_load((uint)(ushort)(&DAT_83cc0edc)[uVar2],(*(int (*)[2])(native_locals+0)));
      (&DAT_83cafc84)[uVar2 * 9] = (*(int (*)[2])(native_locals+0))[0];
      (&DAT_83cafca0)[iVar3] = 1;
      (&DAT_83cafca1)[iVar3] = 0;
      (&DAT_83cafc80)[uVar2 * 9] = uVar1;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 5);
  uVar2 = 0;
  do {
    iVar3 = (uint)DAT_83c793fe * 9 + uVar2;
    game_83c3c1cc(*(ushort *)(&DAT_83c6b1a4 + iVar3 * 2),(int *)(&DAT_83c79670 + iVar3 * 0x20));
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 5);
  iVar3 = (uint)(DAT_83cc6654 != '\0') * 4;
  game_83c3c1cc(*(ushort *)(&DAT_83c6b1ae + (uint)DAT_83c793fe * 0x12 + iVar3),
               (int *)(&DAT_83c79710 + (uint)DAT_83c793fe * 0x120));
  game_83c3c1cc(*(ushort *)(&DAT_83c6b1b0 + (uint)DAT_83c793fe * 0x12 + iVar3),
               (int *)(&DAT_83c79730 + (uint)DAT_83c793fe * 0x120));
  return 1;
}
