#include "recovered.h"

uint game_83c3cfd4(uchar param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;

  if ((int)(short)DAT_83cc65a6 < (int)DAT_83cc65ab) {
    uVar1 = DAT_83cc65a6 + 1;
  }
  else {
    uVar1 = DAT_83cc65a6 - 1;
    if ((int)(short)DAT_83cc65a6 <= (int)DAT_83cc65ab) {
      uVar1 = DAT_83c79270 - 1;
      if (DAT_83c79270 == 0) {
        if (param_1 == '\x03') {
          uVar1 = game_83c67e00();
          DAT_83cc65ab = ((char)uVar1 + (char)((int)uVar1 / 0xb) * -0xb) * '\n' + -0x32;
          uVar1 = game_83c67e00();
          uVar2 = uVar1 + 0x3f;
          if (-1 < (int)uVar1) {
            uVar2 = uVar1;
          }
          iVar3 = ((int)uVar2 >> 6) << 6;
        }
        else {
          if (param_1 < 4) {
            if (param_1 != '\x02') {
              return 2;
            }
            uVar1 = game_83c67e00();
            DAT_83cc65ab = ((char)uVar1 + (char)((int)uVar1 / 7) * -7) * '\n' + -0x1e;
            uVar1 = game_83c67e00();
            uVar1 = (int)uVar1 % 0x60;
            goto LAB_83c3d0e4;
          }
          if (param_1 == '\x04') {
            uVar1 = game_83c67e00();
            DAT_83cc65ab = ((char)uVar1 + (char)((int)uVar1 / 0x11) * -0x11) * '\n' + -0x50;
            uVar1 = game_83c67e00();
            uVar2 = uVar1 + 0xf;
            if (-1 < (int)uVar1) {
              uVar2 = uVar1;
            }
            iVar3 = ((int)uVar2 >> 4) << 4;
          }
          else {
            if (param_1 != '\x05') {
              return 5;
            }
            uVar1 = game_83c67e00();
            DAT_83cc65ab = ((char)uVar1 + (char)((int)uVar1 / 5) * -5) * '\n' + -0x14;
            uVar1 = game_83c67e00();
            uVar2 = uVar1 + 0x7f;
            if (-1 < (int)uVar1) {
              uVar2 = uVar1;
            }
            iVar3 = ((int)uVar2 >> 7) << 7;
          }
        }
        uVar1 = uVar1 - iVar3;
      }
LAB_83c3d0e4:
      DAT_83c79270 = (char)uVar1;
      return uVar1;
    }
  }
  DAT_83cc65a6 = (short)uVar1;
  return uVar1;
}
