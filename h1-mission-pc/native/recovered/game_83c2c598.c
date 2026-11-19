#include "recovered.h"

uint game_83c2c598(int param_1,short param_2,short *param_3,short *param_4)

{
  int iVar1;

  iVar1 = (param_2 + 1) / 2;
  *param_3 = (short)((param_1 << 0x10) >> 0xb) + ((short)(param_2 + 1) + (short)iVar1 * -2) * 0x10 +
             0x10;
  *param_4 = param_2 * 8 + 8;
  return iVar1 * 2;
}
