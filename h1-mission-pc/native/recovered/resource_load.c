#include "recovered.h"

uint resource_load(uint param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;

  uVar2 = param_1 & 0xffff;
  if (14999 < uVar2 - 1) {
    return 0;
  }
  uVar1 = uVar2 * 0xc - 0xc;
  if ((&DAT_83cafd40)[uVar2] == 0) {
    (*h1_gui->api_944)(DAT_83c7946c,uVar1,0);
    (*h1_gui->api_940)(0x83cc1070,0xc,1,DAT_83c7946c);
    if (DAT_83cc1078 == 0) {
      return 0;
    }
    uVar1 = resource_allocate(DAT_83cc1078 + 1);
    (&DAT_83cafd40)[uVar2] = uVar1;
    if (uVar1 == 0) {
      return 0;
    }
    resource_read(uVar2,DAT_83cc1074,DAT_83cc1078);
  }
  else {
    (*h1_gui->api_944)(DAT_83c7946c,uVar1,0);
    (*h1_gui->api_940)(0x83cc1070,0xc,1,DAT_83c7946c);
  }
  uVar2 = (&DAT_83cafd40)[uVar2];
  *param_2 = DAT_83cc1078;
  return uVar2;
}
