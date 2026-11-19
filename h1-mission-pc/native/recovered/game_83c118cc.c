#include "recovered.h"

uint game_83c118cc(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  char *argument2;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint argument0;

  uVar6 = 0;
  uVar3 = 0;
  do {
    iVar2 = uVar3 * 0x10 + uVar6 * 0x15;
    if (((((&DAT_83caa9b0)[iVar2 * 4] != 0) && ((&DAT_83caa9c8)[iVar2 * 4] != 0)) &&
        (((&UNK_83caa9b8)[iVar2 * 8] == '\x01' || ((&UNK_83caa9b8)[iVar2 * 8] == '\x03')))) &&
       (uVar3 = game_83c2dd50(*(short *)(&DAT_83caa9f4 + iVar2 * 8)), uVar3 != 0)) {
      argument2 = (char *)game_83c1d918((uint)(ushort)(&DAT_83caa9b0)[iVar2 * 4]);
      if (argument2 == (char *)0x0) {
        return 0;
      }
      iVar4 = game_83c50d94(argument2);
      uVar5 = iVar4 * 3 & 0xff;
      argument0 = (int)((((uint)(ushort)(&DAT_83caa9f0)[iVar2 * 4] - (uint)DAT_83c7941c) - uVar5) *
                       0x10000) >> 0x10;
      uVar3 = (int)(((((uint)(ushort)(&DAT_83caa9f2)[iVar2 * 4] - (uint)*(ushort *)(uVar3 + 2)) -
                     (uint)DAT_83c7946a) + -0x14) * 0x10000) >> 0x10;
      if (((((int)argument0 < 0x1e0) && ((int)uVar3 < 0x110)) && (-1 < (int)(argument0 + uVar5 * 2))
          ) && (-1 < (int)(uVar3 + 0xf))) {
        cVar1 = argument2[0xc];
        argument2[0xc] = '\0';
        (*h1_gui->api_900)(0,DAT_83c7949c);
        (*h1_gui->api_914)((int)((argument0 + 1) * 0x10000) >> 0x10,
                           (int)((uVar3 + 1) * 0x10000) >> 0x10,(uint)argument2,DAT_83c7949c,1);
        (*h1_gui->api_900)(0x15f9fc,DAT_83c7949c);
        (*h1_gui->api_914)(argument0,uVar3,(uint)argument2,DAT_83c7949c,1);
        argument2[0xc] = cVar1;
      }
    }
    uVar6 = uVar6 + 1 & 0xffff;
    uVar3 = uVar6 << 1;
  } while (uVar6 < 0x32);
  return uVar3;
}
