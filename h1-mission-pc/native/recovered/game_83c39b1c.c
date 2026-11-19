#include "recovered.h"

uint game_83c39b1c(int param_1,int *param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;

  iVar3 = *param_2;
  iVar2 = iVar3 + 1;
  *param_2 = iVar2;
  bVar1 = *(byte *)(param_1 + iVar2);
  *param_2 = iVar3 + 3;
  DAT_83c793c4 = (ushort)bVar1;
  game_83c510ac(&DAT_83c7e7b0,'\0',0x2a);
  uVar4 = 0;
  game_83c51088(&DAT_83c7e7b0,(char *)(param_1 + *param_2));
  iVar2 = game_83c50d94((char *)(param_1 + *param_2));
  *param_2 = *param_2 + iVar2 + 1;
  DAT_83c793b0 = 1;
  iVar2 = game_83c50d94(&DAT_83c7e7b0);
  DAT_83c793a6 = 0x20;
  DAT_83c793fc = (undefined2)(iVar2 * -6 + 0x1d0U >> 1);
  iVar2 = game_83c50d94(&DAT_83c7e7b0);
  DAT_83c79456 = (short)iVar2 * 6 + 0x10;
  DAT_83c79452 = 0;
  DAT_83c793fe = (byte)((int)(DAT_83c793c4 - 1) / 0x14);
  do {
    iVar2 = (uint)DAT_83c793fe * 9 + uVar4;
    game_83c3c1cc(*(ushort *)(&DAT_83c6b1a4 + iVar2 * 2),(int *)(&DAT_83c79670 + iVar2 * 0x20));
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 5);
  iVar2 = (uint)(DAT_83cc6654 != '\0') * 4;
  game_83c3c1cc(*(ushort *)(&DAT_83c6b1ae + (uint)DAT_83c793fe * 0x12 + iVar2),
               (int *)(&DAT_83c79710 + (uint)DAT_83c793fe * 0x120));
  uVar4 = game_83c3c1cc(*(ushort *)(&DAT_83c6b1b0 + (uint)DAT_83c793fe * 0x12 + iVar2),
                       (int *)(&DAT_83c79730 + (uint)DAT_83c793fe * 0x120));
  return uVar4;
}
