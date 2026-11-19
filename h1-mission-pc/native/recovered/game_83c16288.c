#include "recovered.h"

uint game_83c16288(ushort *param_1,ushort *param_2)

{
  ushort uVar1;
  uint uVar2;

  uVar1 = *param_1;
  if (((((short)*param_2 <= (short)*param_1) || ((short)param_1[2] <= (short)*param_2)) ||
      ((short)param_2[1] <= (short)param_1[1])) ||
     (uVar2 = 1, (short)param_1[3] <= (short)param_2[1])) {
    if ((((((short)param_2[2] <= (short)uVar1) || ((short)param_1[2] <= (short)param_2[2])) ||
         (((short)param_2[1] <= (short)param_1[1] ||
          (uVar2 = 1, (short)param_1[3] <= (short)param_2[1])))) &&
        ((((int)((uint)*param_2 << 0x10) <= (int)((uint)uVar1 << 0x10) ||
          ((int)(short)param_1[2] <= (int)((uint)*param_2 << 0x10) >> 0x10)) ||
         (((short)param_2[3] <= (short)param_1[1] ||
          (uVar2 = 1, (short)param_1[3] <= (short)param_2[3])))))) &&
       (((int)((uint)param_2[2] << 0x10) <= (int)((uint)uVar1 << 0x10) ||
        (((uVar2 = 0, (int)((uint)param_2[2] << 0x10) >> 0x10 < (int)(short)param_1[2] &&
          ((short)param_1[1] < (short)param_2[3])) &&
         (uVar2 = 1, (short)param_1[3] <= (short)param_2[3])))))) {
      uVar2 = 0;
    }
  }
  return uVar2;
}
