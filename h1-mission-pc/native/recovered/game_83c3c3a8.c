#include "recovered.h"

/* WARNING: Removing unreachable block (ram,0x83c3c498) */

uint game_83c3c3a8(ushort param_1)

{
  _Alignas(16) byte native_locals[32];
  uint uVar1;


  DAT_83c79540 = resource_load((uint)param_1,(*(int (*)[2])(native_locals+0)));
  DAT_83c79544 = (*(int (*)[2])(native_locals+0))[0];
  if (DAT_83c79540 == 0) {
    DAT_83c79544 = 0;
  }
  else if ((*(int (*)[2])(native_locals+0))[0] != 0) {
    (*h1_system->api_50)(0x83c79540);
  }
  if ((DAT_83c79540 != 0) && (DAT_83c79544 != 0)) {
    (*h1_system->api_5c)((uint)DAT_83c793c6,0x83c79540,1,1);
  }
  DAT_83c793c6 = DAT_83c793c6 + 1;
  uVar1 = (uint)(DAT_83c793c6 < 8);
  if (uVar1 == 0) {
    uVar1 = 3;
    DAT_83c793c6 = 3;
  }
  return uVar1;
}
