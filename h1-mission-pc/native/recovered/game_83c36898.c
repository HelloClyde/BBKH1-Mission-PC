#include "recovered.h"

uint game_83c36898(char param_1,ushort param_2,ushort param_3,uint param_4)

{
  uint uVar1;
  undefined2 uVar2;
  int iVar3;
  uchar *puVar4;
  uint uVar5;
  uint uVar6;

  uVar2 = DAT_83c793e8;
  uVar6 = 0;
  iVar3 = 0;
  do {
    iVar3 = iVar3 + uVar6;
    uVar6 = uVar6 + 1 & 0xff;
    if ((&DAT_83cdc603)[iVar3 * 4] == param_1) {
      return (uint)(uVar6 < 0x28);
    }
    iVar3 = uVar6 << 2;
  } while (uVar6 < 0x28 != 0);
  uVar6 = (uint)DAT_83c793fe * 10;
  uVar5 = uVar6 + 10;
  do {
    uVar1 = uVar6 & 0xff;
    if (uVar5 <= uVar1) break;
    uVar6 = uVar1 + 1;
  } while ((&DAT_83cdc603)[uVar1 * 0x14] != '\0');
  puVar4 = (uchar *)0x0;
  if (uVar1 < (uint)DAT_83c793fe * 10 + 10) {
    iVar3 = uVar1 * 0x14;
    (&DAT_83cdc603)[iVar3] = (undefined1)DAT_83c793c4;
    *(undefined2 *)(&DAT_83cdc5f0 + iVar3) = uVar2;
    *(ushort *)(&DAT_83cdc5f2 + iVar3) = param_2;
    *(ushort *)(&DAT_83cdc5f4 + iVar3) = param_3;
    puVar4 = game_83c510d4(&DAT_83cdc5f6 + iVar3,(uchar *)param_4,0xc);
    (&DAT_83cdc602)[iVar3] = 0;
  }
  return (uint)puVar4;
}
