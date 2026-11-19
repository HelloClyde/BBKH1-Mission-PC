#include "recovered.h"

uint game_83c0b814(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint argument0;
  uint uVar5;
  char *argument2;

  uVar5 = 0;
  do {
    iVar4 = uVar5 * 0x5c;
    if ((&DAT_83cdc910)[uVar5 * 0x2e] != 0) {
      argument2 = &UNK_83cdc914 + iVar4;
      uVar1 = game_83c2dd50(*(short *)(&DAT_83cdc92e + iVar4));
      if (uVar1 != 0) {
        iVar2 = game_83c50d94(argument2);
        uVar3 = iVar2 * 3 & 0xff;
        argument0 = (int)((((uint)*(ushort *)(&DAT_83cdc92a + iVar4) - (uint)DAT_83c7941c) - uVar3)
                         * 0x10000) >> 0x10;
        uVar1 = (int)(((((uint)*(ushort *)(&DAT_83cdc92c + iVar4) - (uint)DAT_83c7946a) -
                       (uint)*(ushort *)(uVar1 + 2)) + -0x14) * 0x10000) >> 0x10;
        if (((((int)argument0 < 0x1e0) && ((int)uVar1 < 0x110)) &&
            (-1 < (int)(argument0 + uVar3 * 2))) && (-1 < (int)(uVar1 + 0x14))) {
          (*h1_gui->api_900)(0,DAT_83c7949c);
          (*h1_gui->api_914)((int)((argument0 + 1) * 0x10000) >> 0x10,
                             (int)((uVar1 + 1) * 0x10000) >> 0x10,(uint)argument2,DAT_83c7949c,1);
          (*h1_gui->api_900)(0x15f9fc,DAT_83c7949c);
          (*h1_gui->api_914)(argument0,uVar1,(uint)argument2,DAT_83c7949c,1);
        }
      }
    }
    uVar1 = uVar5 + 1;
    uVar5 = uVar1 & 0xff;
  } while (uVar5 < 0x14);
  return uVar1;
}
