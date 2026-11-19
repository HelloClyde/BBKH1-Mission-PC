#include "recovered.h"

uint game_83c26fd0(int param_1,ushort param_2,ushort param_3,uchar param_4)

{
  uint uVar1;

  uVar1 = 0;
  if (((*(char *)(param_1 + 0x2e) != '\0') && (uVar1 = 3, *(char *)(param_1 + 4) == '\0')) &&
     (*(char *)(param_1 + 0x31) == '\x03')) {
    *(uchar *)(param_1 + 7) = param_4;
    *(ushort *)(param_1 + 8) = param_2;
    *(ushort *)(param_1 + 10) = param_3;
    return 3;
  }
  return uVar1;
}
