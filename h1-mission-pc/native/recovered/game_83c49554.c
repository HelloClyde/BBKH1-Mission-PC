#include "recovered.h"

uint game_83c49554(void)

{
  bool bVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;

  bVar1 = false;
  uVar4 = 0;
  while( true ) {
    pcVar2 = (char *)game_83c1dff4((uint)(ushort)(&DAT_83caa792)[uVar4 * 2]);
    if ((pcVar2 != (char *)0x0) && (*pcVar2 != '\x04')) break;
    uVar4 = uVar4 + 1 & 0xff;
    if (0x13 < uVar4) {
LAB_83c495a0:
      uVar3 = 0;
      if (bVar1) {
        for (; uVar4 < 0x13; uVar4 = uVar4 + 1 & 0xff) {
          game_83c510d4((uchar *)(&DAT_83caa790 + uVar4 * 2),(uchar *)(&DAT_83caa794 + uVar4 * 2),4);
        }
        DAT_83caa7de = 0;
        DAT_83caa7dc = 0;
        uVar3 = 1;
      }
      return uVar3;
    }
  }
  bVar1 = true;
  goto LAB_83c495a0;
}
