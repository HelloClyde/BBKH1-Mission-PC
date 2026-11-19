#include "recovered.h"

uint game_83c37b40(ushort param_1,uchar param_2,uint param_3)

{
  _Alignas(16) byte native_locals[48];
  int iVar1;
  uint uVar2;


  uVar2 = param_3 & 0xffff;
  DAT_83c793bc = (uchar *)game_83c1d918((uint)param_1);
  if (DAT_83c793bc == (uchar *)0x0) {
    DAT_83c793ea = 3;
    return 0;
  }
  game_83c510d4((*(uchar (*)[16])(native_locals+0)),DAT_83c793bc,10);
  iVar1 = game_83c67720((*(uchar (*)[16])(native_locals+0)),(uchar *)s_SCRIPT_83c6a940,6);
  if (iVar1 != 0) {
    DAT_83c793ea = 3;
    return 0;
  }
  DAT_83c7945c = 1;
  DAT_83c793bc = DAT_83c793bc + 10;
  if (param_2 == '\x02') {
    iVar1 = uVar2 * 0xc;
  }
  else if (param_2 < 3) {
    iVar1 = uVar2 << 2;
    if (param_2 != '\x01') goto LAB_83c37c04;
  }
  else {
    if (param_2 == '\x03') {
      DAT_83c7945c = uVar2 * 0xc + 7;
      goto LAB_83c37c04;
    }
    if (param_2 != '\x05') goto LAB_83c37c04;
    iVar1 = uVar2 * 9;
  }
  DAT_83c7945c = iVar1 + 1;
LAB_83c37c04:
  DAT_83c7940c = 1;
  uVar2 = game_83c37c74(&DAT_83c7940c,(int)DAT_83c793bc,&DAT_83c7945c);
  return (uint)(uVar2 != 0);
}
