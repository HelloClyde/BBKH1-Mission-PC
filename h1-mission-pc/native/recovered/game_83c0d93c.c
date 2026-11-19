#include "recovered.h"

uint game_83c0d93c(uint param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;

  uVar3 = param_1 & 0xffff;
  cVar1 = (&DAT_83caa9d2)[uVar3 * 0x1a8];
  uVar2 = 0;
  if (cVar1 != '\0') {
    if (cVar1 == '\x01') {
      game_83c0cce8(uVar3,'\x03');
      uVar2 = 1;
    }
    else if (cVar1 == '\x02') {
      game_83c0d404(uVar3);
      uVar2 = 1;
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}
