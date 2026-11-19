#include "recovered.h"

uint game_83c2d0a0(uchar param_1,ushort *param_2,ushort *param_3)

{
  uint uVar1;
  ushort uVar2;

  *param_2 = 0;
  *param_3 = 0;
  uVar1 = 0;
  switch(param_1) {
  case '\0':
    uVar1 = 4;
    goto LAB_83c2d0d0;
  case '\x01':
    uVar1 = 0xfffffff8;
    *param_2 = 0xfff8;
    uVar2 = 4;
    goto LAB_83c2d0ec;
  case '\x02':
    uVar1 = 0xfffffff8;
    goto LAB_83c2d0f8;
  case '\x03':
    uVar1 = 0xfffffff8;
    break;
  case '\x04':
    uVar1 = 0xfffffffc;
LAB_83c2d0d0:
    *param_3 = (ushort)uVar1;
    return uVar1;
  case '\x05':
    uVar1 = 8;
    break;
  case '\x06':
    uVar1 = 8;
LAB_83c2d0f8:
    *param_2 = (ushort)uVar1;
    return uVar1;
  case '\a':
    uVar1 = 8;
    *param_2 = 8;
    *param_3 = 4;
  default:
    return uVar1;
  }
  uVar2 = 0xfffc;
  *param_2 = (ushort)uVar1;
LAB_83c2d0ec:
  *param_3 = uVar2;
  return uVar1;
}
