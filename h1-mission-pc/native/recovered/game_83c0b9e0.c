#include "recovered.h"

uint game_83c0b9e0(void)

{
  uint uVar1;

  uVar1 = DAT_83cc66b0 & 0x7f;
  if ((char)DAT_83cc66b0 < '\0') {
    if (uVar1 < 0xf) {
      game_83c2ed10(0x50,0,0,(ushort)uVar1,DAT_83c7949c);
      uVar1 = DAT_83cc66b0 + 1 & 0x7f;
      DAT_83cc66b0 = (byte)(DAT_83cc66b0 + 1);
      if ((&DAT_83cc10c1)[uVar1] != '\0') {
        uVar1 = (*h1_gui->api_990)((uint)(&UNK_83c7eb6c + uVar1 * 0xc));
        (&DAT_83cc10c1)[DAT_83cc66b0 & 0x7f] = 0;
      }
    }
    else {
      DAT_83cc66b0 = 0;
      uVar1 = 0;
    }
  }
  return uVar1;
}
