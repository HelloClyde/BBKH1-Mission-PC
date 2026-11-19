#include "recovered.h"

uint game_83c30dc8(ushort *param_1,short *param_2,short *param_3,short *param_4,short *param_5)

{
  ushort uVar1;
  short sVar2;
  short sVar3;

  uVar1 = *param_1;
  if ((ushort)(uVar1 - 0x2d) < 0x5a) {
    sVar2 = *param_3;
    sVar3 = *param_5;
  }
  else if ((ushort)(uVar1 - 0x87) < 0x5a) {
    sVar2 = *param_2;
    sVar3 = *param_4;
  }
  else if ((ushort)(uVar1 - 0xe1) < 0x5a) {
    sVar3 = *param_3;
    sVar2 = *param_5;
  }
  else {
    if ((0x2d < (ushort)(uVar1 - 0x13b)) && (0x2c < uVar1)) {
      return 0;
    }
    sVar3 = *param_2;
    sVar2 = *param_4;
  }
  return (uint)(sVar3 <= sVar2);
}
