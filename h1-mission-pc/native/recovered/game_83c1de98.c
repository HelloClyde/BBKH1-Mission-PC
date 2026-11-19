#include "recovered.h"

uint game_83c1de98(void)

{
  uint uVar1;
  char *pcVar2;

  uVar1 = 0;
  do {
    pcVar2 = &DAT_83cc1080 + uVar1;
    if (*pcVar2 == '\x01') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar1 * 0xc));
    }
    uVar1 = uVar1 + 1 & 0xffff;
    *pcVar2 = '\0';
  } while (uVar1 < 0x3a99);
  return 0;
}
