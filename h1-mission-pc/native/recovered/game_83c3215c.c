#include "recovered.h"

uint game_83c3215c(short param_1,short param_2,int param_3,short *param_4,uchar param_5)

{
  _Alignas(16) byte native_locals[72];
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;










  if (((*param_4 != param_1) || (param_4[1] != param_2)) &&
     (uVar1 = game_83c327b0(param_1,param_2), uVar1 == 0)) {
    return 1;
  }
  game_83c510ac((uchar *)&(*(short *)(native_locals+0)),'\0',0x14);
  switch(param_5) {
  case '\0':
    break;
  case '\x01':
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4);
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6) + -0x10;
    break;
  case '\x02':
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6);
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4) + -0x20;
    break;
  case '\x03':
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6);
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4) + 0x20;
    break;
  case '\x04':
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4);
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6) + 0x10;
    break;
  case '\x05':
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6);
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4) + -0x10;
    goto LAB_83c323a8;
  case '\x06':
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6);
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4) + 0x10;
LAB_83c323a8:
    (*(short *)(native_locals+6)) = (*(short *)(native_locals+6)) + -8;
    break;
  case '\a':
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6);
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4) + -0x10;
    goto LAB_83c323cc;
  case '\b':
    (*(short *)(native_locals+6)) = *(short *)(param_3 + 6);
    (*(short *)(native_locals+4)) = *(short *)(param_3 + 4) + 0x10;
LAB_83c323cc:
    (*(short *)(native_locals+6)) = (*(short *)(native_locals+6)) + 8;
    break;
  default:
    goto switchD_83c321e0_default;
  }
switchD_83c321e0_default:
  uVar1 = game_83c31e10(0,(*(short *)(native_locals+4)),(*(short *)(native_locals+6)),-0x7c322fc0);
  uVar4 = 1;
  if (uVar1 == 0xffff) {
    uVar1 = game_83c31e10(0,(*(short *)(native_locals+4)),(*(short *)(native_locals+6)),-0x7c341840);
    uVar4 = 1;
    if (uVar1 == 0xffff) {
      (*(undefined2 *)(native_locals+16)) = *(undefined2 *)(param_3 + 4);
      (*(undefined2 *)(native_locals+18)) = *(undefined2 *)(param_3 + 6);
      if (param_5 < 5) {
        (*(short *)(native_locals+8)) = *(short *)(param_3 + 8) + 4;
      }
      else {
        (*(short *)(native_locals+8)) = *(short *)(param_3 + 8) + 3;
      }
      (*(short *)(native_locals+0)) = param_1;
      (*(short *)(native_locals+2)) = param_2;
      iVar2 = game_83c67de0((int)param_4[2] - (int)(*(short *)(native_locals+4)));
      iVar3 = game_83c67de0((int)param_4[3] - (int)(*(short *)(native_locals+6)));
      (*(short *)(native_locals+10)) = ((short)(iVar2 >> 3) + (short)(iVar3 >> 2)) * 4;
      (*(short *)(native_locals+12)) = (*(short *)(native_locals+8)) + (*(short *)(native_locals+10));
      uVar4 = 0;
      if (DAT_83cdf750 < 500) {
        game_83c510d4(&DAT_83cdd040 + (uint)DAT_83cdf750 * 0x14,(uchar *)&(*(short *)(native_locals+0)),0x14);
        uVar4 = 1;
        (&DAT_83cdd04e)[(uint)DAT_83cdf750 * 0x14] = 1;
        DAT_83cdf750 = DAT_83cdf750 + 1;
      }
    }
  }
  return uVar4;
}
