#include "recovered.h"

uint game_83c30d54(uchar param_1,short param_2,short param_3,short *param_4,short *param_5)

{
  uint uVar1;

  *param_4 = param_2;
  *param_5 = param_3;
  uVar1 = 0;
  if (param_1 < 7) {
    uVar1 = (uint)param_1 * 4;
    switch(param_1) {
    case '\x02':
    case '\x03':
      *param_5 = (short)-(int)param_3;
      return -(int)param_3;
    case '\x04':
      uVar1 = -(int)param_2;
      *param_4 = (short)uVar1;
      *param_5 = -param_3;
      return uVar1;
    case '\x05':
    case '\x06':
      uVar1 = -(int)param_2;
      *param_4 = (short)uVar1;
      return uVar1;
    }
  }
  return uVar1;
}
