#include "recovered.h"

uint resource_read(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;

  uVar2 = param_3 >> 0xc & 0xffff;
  uVar1 = 0;
  (*h1_gui->api_944)(DAT_83c7947c,param_2,0);
  if (uVar2 != 0) {
    do {
      (*h1_gui->api_940)((&DAT_83cafd40)[param_1 & 0xffff] + uVar1 * 0x1000,0x1000,1,DAT_83c7947c);
      uVar1 = uVar1 + 1 & 0xffff;
    } while (uVar1 < uVar2);
  }
  (*h1_gui->api_940)((&DAT_83cafd40)[param_1 & 0xffff] + uVar2 * 0x1000,
                     param_3 + uVar2 * -0x1000 & 0xffff,1,DAT_83c7947c);
  return 1;
}
