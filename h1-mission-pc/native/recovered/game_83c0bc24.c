#include "recovered.h"

char game_83c0bc24(short param_1,uchar *param_2)

{
  uint uVar1;
  char cVar2;

  cVar2 = '\0';
  uVar1 = 0;
  do {
    if ((&DAT_83cdc910)[uVar1 * 0x2e] == param_1) {
      *param_2 = (uchar)uVar1;
      cVar2 = cVar2 + '\x01';
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return cVar2;
}
