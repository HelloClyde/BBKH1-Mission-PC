#include "recovered.h"

uint game_83c2e9f0(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;

  iVar3 = (int)DAT_83c7941c;
  iVar1 = (int)DAT_83c7946a;
  DAT_83c7941c = (short)((uint)(ushort)(&DAT_83cc66ce)[(uint)DAT_83c7943e * 0x3ec] -
                        (uint)DAT_83c793e0);
  DAT_83c7946a = (short)((uint)(ushort)(&DAT_83cc66d0)[(uint)DAT_83c7943e * 0x3ec] -
                        (uint)DAT_83c7943a);
  if ((((int)(((uint)(ushort)(&DAT_83cc66ce)[(uint)DAT_83c7943e * 0x3ec] - (uint)DAT_83c793e0) *
             0x10000) >> 0x10 != iVar3) ||
      ((int)(((uint)(ushort)(&DAT_83cc66d0)[(uint)DAT_83c7943e * 0x3ec] - (uint)DAT_83c7943a) *
            0x10000) >> 0x10 != iVar1)) || (DAT_83c79440 != 0)) {
    game_83c2bdb0();
    DAT_83c79440 = 0;
  }
  (*h1_gui->api_8a0)(DAT_83c7949c,DAT_83c79448);
  game_83c2bbb0(DAT_83c7941c,DAT_83c7946a);
  game_83c1136c();
  game_83c22cac(DAT_83c7941c,DAT_83c7946a);
  game_83c0b814();
  game_83c118cc();
  game_83c11554();
  game_83c0b9e0();
  game_83c0785c((int)(&DAT_83cc6620 + (uint)DAT_83c7943e * 0x3ec));
  uVar2 = (*h1_gui->api_8a0)(0,DAT_83c7949c);
  return uVar2;
}
