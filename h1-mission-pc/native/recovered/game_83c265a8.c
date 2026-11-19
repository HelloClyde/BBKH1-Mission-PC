#include "recovered.h"

uint game_83c265a8(int param_1,short param_2,short param_3,uchar param_4,int param_5)

{
  byte bVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  uchar unaff_s7;

  if (param_1 == 0) {
    return 0;
  }
  iVar5 = 0;
  if (*(char *)(param_5 + 2) == '\x01') {
    unaff_s7 = '\x01';
    iVar4 = param_5;
  }
  else {
    iVar4 = 0;
    if (*(char *)(param_5 + 2) == '\x02') {
      unaff_s7 = '\x02';
      iVar5 = param_5;
    }
  }
  if (*(char *)(param_1 + 0x20) != '\0') {
    uVar2 = game_83c26e6c(param_1,param_2,param_3);
    return uVar2;
  }
  game_83c26fd0(param_1,param_2,param_3,param_4);
  bVar1 = *(byte *)(param_1 + 0x2c);
  if (bVar1 == 2) {
    game_83c27290(param_1,param_2,param_3,(uint)param_4,unaff_s7,param_5);
    cVar3 = *(char *)(param_1 + 4);
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) {
      return 0;
    }
    game_83c2701c(param_1,param_2,param_3,(uint)param_4,unaff_s7,param_5);
    cVar3 = *(char *)(param_1 + 4);
  }
  else if (bVar1 == 3) {
    game_83c27534(param_1,param_2,param_3,param_4,unaff_s7,param_5);
    cVar3 = *(char *)(param_1 + 4);
  }
  else {
    if (bVar1 != 4) {
      return 0;
    }
    game_83c27570(param_1,param_2,param_3,param_4,unaff_s7,param_5);
    cVar3 = *(char *)(param_1 + 4);
  }
  if (cVar3 == '\0') {
    if (iVar4 == 0) {
      if (*(char *)(param_1 + 0xc) == '\x01') {
        *(short *)(iVar5 + 0x1a) = *(short *)(iVar5 + 0x1a) - *(short *)(param_1 + 0x18);
      }
      else {
        if (*(char *)(param_1 + 0xc) != '\x02') goto LAB_83c266d4;
        *(short *)(iVar5 + 0x1c) = *(short *)(iVar5 + 0x1c) - *(short *)(param_1 + 0x18);
      }
    }
    else if (*(char *)(param_1 + 0xc) == '\x01') {
      *(short *)(iVar4 + 0x5c) = *(short *)(iVar4 + 0x5c) - *(short *)(param_1 + 0x18);
    }
    else {
      if (*(char *)(param_1 + 0xc) != '\x02') goto LAB_83c266d4;
      *(short *)(iVar4 + 0x5e) = *(short *)(iVar4 + 0x5e) - *(short *)(param_1 + 0x18);
    }
    cVar3 = *(char *)(param_1 + 4);
  }
LAB_83c266d4:
  *(byte *)(param_1 + 4) = cVar3 + 1U;
  *(undefined1 *)(param_1 + 5) = 0;
  if (*(char *)(param_1 + 0x2e) == '\0') {
    *(undefined1 *)(param_1 + 6) = 0;
  }
  else {
    if ((byte)(cVar3 + 1U) < *(byte *)(param_1 + 0x2f)) {
      return 1;
    }
    *(undefined1 *)(param_1 + 6) = 0;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return 1;
}
