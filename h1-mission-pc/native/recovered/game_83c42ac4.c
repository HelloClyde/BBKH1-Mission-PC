#include "recovered.h"

uint game_83c42ac4(short *param_1,uchar param_2)

{
  short sVar1;
  undefined *puVar2;

  switch(param_2) {
  default:
    return 1;
  case '\x01':
    if ((char)*param_1 == '\x01') {
      return 1;
    }
    break;
  case '\x02':
    if ((char)*param_1 == '\x01') {
      sVar1 = param_1[0x15];
      puVar2 = (undefined *)0x83c6c340;
LAB_83c42b48:
      if (sVar1 != 0) {
        return 1;
      }
      goto LAB_83c42b0c;
    }
    break;
  case '\x03':
    if (((char)*param_1 == '\x01') && ((byte)(*(char *)((int)param_1 + 1) - 1U) < 4)) {
      sVar1 = param_1[0x15];
      puVar2 = &DAT_83c6c364;
      goto LAB_83c42b48;
    }
    break;
  case '\x04':
    if ((*param_1 == 0x601) && (param_1[0xf] != 0)) {
      return 1;
    }
    puVar2 = &DAT_83c6c388;
    goto LAB_83c42b0c;
  case '\x05':
    if ((*param_1 == 0x601) && (1 < (ushort)param_1[0xf])) {
      return 1;
    }
    puVar2 = &DAT_83c6c3ac;
    goto LAB_83c42b0c;
  }
  puVar2 = &DAT_83c6c32c;
LAB_83c42b0c:
  game_83c13910((uint)puVar2,100,0);
  return 0;
}
