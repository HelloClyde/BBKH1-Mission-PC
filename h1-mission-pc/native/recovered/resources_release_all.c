#include "recovered.h"

uint resources_release_all(void)

{
  int iVar1;
  uint argument0;
  uint uVar2;

  uVar2 = 0;
  iVar1 = 0;
  do {
    argument0 = *(uint *)((int)&DAT_83cafd40 + iVar1);
    if (argument0 != 0) {
      (*h1_gui->api_864)(argument0);
      *(uint *)((int)&DAT_83cafd40 + iVar1) = 0;
    }
    uVar2 = uVar2 + 1 & 0xffff;
    iVar1 = uVar2 << 2;
  } while (uVar2 < 15000);
  return 1;
}
