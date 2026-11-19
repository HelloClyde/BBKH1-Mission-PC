#include "recovered.h"

uint game_83c3c6d8(uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 in_v1;

  switch(in_v1) {
  case 0:
    DAT_83cc65a0 = '\x02';
    uVar1 = game_83c67e00();
    DAT_83cc65a1 = (char)uVar1 + (char)((int)uVar1 / 10) * -10 + '\x0f';
    uVar1 = game_83c67e00();
    DAT_83cc65a2 = (short)uVar1 +
                   ((short)((ulonglong)((longlong)(int)uVar1 * 0x51eb851f) >> 0x28) -
                   (short)((int)uVar1 >> 0x1f)) * -800 + 0x1800;
    uVar1 = game_83c67e00();
    DAT_83cc65a8 = '\0';
    DAT_83cc65a6 = 0;
    DAT_83cc65ab = ((char)uVar1 + (char)((int)uVar1 / 7) * -7) * '\n' + -0x1e;
    (*h1_gui->api_87c)((uint)DAT_83cc65ac,0,600);
    game_83c3cdc0();
    break;
  case 1:
    DAT_83cc65a2 = DAT_83cc65a2 - 1;
    if (DAT_83cc65a2 == 0) {
      DAT_83cc65a0 = '\0';
    }
    break;
  case 2:
    game_83c3d240(param_1,DAT_83cc65ac,10,(short)DAT_83cc65a8,(short)DAT_83cc65a9,DAT_83cc65a6,
                 (int)DAT_83cc65a1,&DAT_83cc65a4,'\0');
    if ((uint)DAT_83cc65aa % 10 == 0) {
      if (DAT_83cc65a8 < '\x14') {
        DAT_83cc65a8 = DAT_83cc65a8 + '\x01';
      }
      game_83c3cfd4('\x02');
    }
    DAT_83cc65a2 = DAT_83cc65a2 - 1;
    if (DAT_83cc65a2 == 0) {
      DAT_83cc65a0 = '\x03';
      uVar1 = game_83c67e00();
      DAT_83cc65a1 = DAT_83cc65a1 +
                     (char)uVar1 +
                     ((char)((ulonglong)((longlong)(int)uVar1 * 0x55555556) >> 0x20) -
                     (char)((int)uVar1 >> 0x1f)) * -3;
      uVar2 = game_83c67e00();
      uVar1 = uVar2 + 0x7ff;
      if (-1 < (int)uVar2) {
        uVar1 = uVar2;
      }
      DAT_83cc65a2 = (short)uVar2 + (short)((int)uVar1 >> 0xb) * -0x800 + 0x1800;
      if (DAT_83cc65a6 < 0) {
        DAT_83cc65a6 = DAT_83cc65a6 + -0x14;
      }
      else {
        DAT_83cc65a6 = DAT_83cc65a6 + 0x14;
      }
    }
    break;
  case 3:
    game_83c3d240(param_1,DAT_83cc65ac,0x1e,(short)DAT_83cc65a8,(short)DAT_83cc65a9,DAT_83cc65a6,
                 (int)DAT_83cc65a1,&DAT_83cc65a4,'\0');
    if ((uint)DAT_83cc65aa % 10 == 0) {
      if (DAT_83cc65a8 < '(') {
        DAT_83cc65a8 = DAT_83cc65a8 + '\x01';
      }
      game_83c3cfd4('\x03');
    }
    DAT_83cc65a2 = DAT_83cc65a2 - 1;
    if (DAT_83cc65a2 == 0) {
      uVar1 = game_83c67e00();
      DAT_83cc65a0 = (char)uVar1 + (char)((int)uVar1 / 2) * -2 + '\x04';
      uVar1 = game_83c67e00();
      DAT_83cc65a1 = DAT_83cc65a1 +
                     (char)uVar1 +
                     ((char)((ulonglong)((longlong)(int)uVar1 * 0x55555556) >> 0x20) -
                     (char)((int)uVar1 >> 0x1f)) * -3;
      uVar2 = game_83c67e00();
      uVar1 = uVar2 + 0x7ff;
      if (-1 < (int)uVar2) {
        uVar1 = uVar2;
      }
      DAT_83cc65a2 = (short)uVar2 + (short)((int)uVar1 >> 0xb) * -0x800 + 0x1000;
      DAT_83cc65a4 = 0;
      if (DAT_83cc65a6 < 0) {
        DAT_83cc65a6 = DAT_83cc65a6 + -0x14;
      }
      else {
        DAT_83cc65a6 = DAT_83cc65a6 + 0x14;
      }
      DAT_83cc65a9 = '2';
    }
    break;
  case 4:
    game_83c3d240(param_1,DAT_83cc65ac,0x32,(short)DAT_83cc65a8,(short)DAT_83cc65a9,DAT_83cc65a6,
                 (int)DAT_83cc65a1,&DAT_83cc65a4,'\x01');
    if ((uint)DAT_83cc65aa % 10 == 0) {
      if (DAT_83cc65a8 < '2') {
        DAT_83cc65a8 = DAT_83cc65a8 + '\x01';
      }
      game_83c3cfd4('\x04');
    }
    DAT_83cc65a2 = DAT_83cc65a2 - 1;
    if (DAT_83cc65a2 == 0) {
      DAT_83cc65a0 = '\x05';
      DAT_83cc65a1 = DAT_83cc65a1 + -5;
      uVar2 = game_83c67e00();
      uVar1 = uVar2 + 0x7ff;
      if (-1 < (int)uVar2) {
        uVar1 = uVar2;
      }
      DAT_83cc65a2 = (short)uVar2 + (short)((int)uVar1 >> 0xb) * -0x800 + 0x800;
      if (DAT_83cc65a6 < 0) {
        DAT_83cc65a6 = DAT_83cc65a6 + 0x28;
      }
      else {
        DAT_83cc65a6 = DAT_83cc65a6 + -0x28;
      }
    }
    break;
  case 5:
    game_83c3d240(param_1,DAT_83cc65ac,DAT_83cc65a2 / 100 + 5 & 0xff,(short)DAT_83cc65a8,
                 (short)DAT_83cc65a9,DAT_83cc65a6,(int)DAT_83cc65a1,&DAT_83cc65a4,'\0');
    if ((uint)DAT_83cc65aa % 10 == 0) {
      if ('\0' < DAT_83cc65a8) {
        DAT_83cc65a8 = DAT_83cc65a8 + -1;
      }
      game_83c3cfd4('\x05');
    }
    DAT_83cc65a2 = DAT_83cc65a2 - 1;
    if (DAT_83cc65a2 == 0) {
      DAT_83cc65a0 = '\x01';
      uVar2 = game_83c67e00();
      uVar1 = uVar2 + 0x3fff;
      if (-1 < (int)uVar2) {
        uVar1 = uVar2;
      }
      DAT_83cc65a2 = (short)uVar2 + (short)((int)uVar1 >> 0xe) * -0x4000 + 0x8000;
    }
  }
  uVar1 = DAT_83cc65aa + 1;
  if (DAT_83cc65aa < 200) {
    DAT_83cc65aa = (byte)uVar1;
  }
  else {
    DAT_83cc65aa = 0;
  }
  return uVar1;
}
