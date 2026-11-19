#include "recovered.h"

uint game_83c013b0(int param_1,uchar param_2,uchar param_3)

{
  short sVar1;
  uint uVar2;

  uVar2 = 0;
  switch(param_2) {
  case '\0':
    uVar2 = game_83c015cc(param_1,param_3);
    break;
  case '\x01':
    uVar2 = game_83c01f34(param_1,param_3);
    break;
  case '\x02':
    uVar2 = game_83c0287c(param_1,param_3);
    break;
  case '\x03':
    uVar2 = game_83c031c4(param_1,param_3);
    break;
  case '\x04':
    uVar2 = game_83c03b0c(param_1,param_3);
    break;
  case '\x05':
    uVar2 = game_83c04454(param_1,param_3);
    break;
  case '\x06':
    uVar2 = game_83c04964(param_1,param_3);
    break;
  case '\a':
    uVar2 = game_83c04e74(param_1,param_3);
    break;
  case '\b':
    uVar2 = game_83c05384(param_1,param_3);
    break;
  case '\t':
    goto LAB_83c0148c;
  case '\n':
    if (*(short *)(param_1 + 8) == 0) {
      sVar1 = *(short *)(param_1 + 10);
    }
    else {
      game_83c015cc(param_1,param_3);
      sVar1 = *(short *)(param_1 + 10);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0xc);
    }
    else {
      game_83c01f34(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0xc);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0xe);
    }
    else {
      game_83c0287c(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0xe);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0x10);
    }
    else {
      game_83c031c4(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0x10);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0x12);
    }
    else {
      game_83c03b0c(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0x12);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0x14);
    }
    else {
      game_83c04454(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0x14);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0x16);
    }
    else {
      game_83c04964(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0x16);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0x18);
    }
    else {
      game_83c04e74(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0x18);
    }
    if (sVar1 == 0) {
      sVar1 = *(short *)(param_1 + 0x1a);
    }
    else {
      game_83c05384(param_1,param_3);
      sVar1 = *(short *)(param_1 + 0x1a);
    }
    if (sVar1 == 0) {
      return 0;
    }
LAB_83c0148c:
    uVar2 = game_83c05894(param_1,param_3);
  }
  return uVar2;
}
