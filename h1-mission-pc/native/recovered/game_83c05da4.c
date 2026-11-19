#include "recovered.h"

uint game_83c05da4(int param_1,char param_2,char param_3)

{
  short sVar1;
  ushort *argument0;
  uint uVar2;
  short sVar3;
  short sVar4;

  argument0 = (ushort *)(*h1_gui->api_860)(0x6e);
  if (argument0 == (ushort *)0x0) {
    return 0;
  }
  game_83c510ac((uchar *)argument0,'\0',0x6e);
  if (param_3 == '\x01') {
    if ((*(ushort *)(param_1 + 8) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 8)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 8),(int)argument0);
      *(ushort *)(param_1 + 0x52) = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(ushort *)(param_1 + 0x58) = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(ushort *)(param_1 + 0x6e) = *(short *)(param_1 + 0x6e) + argument0[0x28];
      *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x70) + argument0[0x29];
    }
    if ((*(ushort *)(param_1 + 10) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 10)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 10),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(short *)(param_1 + 0x52) = sVar1;
      sVar3 = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(short *)(param_1 + 0x58) = sVar3;
      *(ushort *)(param_1 + 0x52) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x58) = sVar3 + argument0[0x29];
    }
    if ((*(ushort *)(param_1 + 0xc) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0xc)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0xc),(int)argument0);
      *(ushort *)(param_1 + 0x52) = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(ushort *)(param_1 + 0x58) = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(ushort *)(param_1 + 0x4e) = *(short *)(param_1 + 0x4e) + argument0[0x28];
    }
    if ((*(ushort *)(param_1 + 0xe) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0xe)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0xe),(int)argument0);
      *(ushort *)(param_1 + 0x52) = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(ushort *)(param_1 + 0x58) = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(ushort *)(param_1 + 0x50) = *(short *)(param_1 + 0x50) + argument0[0x28];
    }
    if ((*(ushort *)(param_1 + 0x10) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x10)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x10),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x60) + argument0[0x23];
      *(short *)(param_1 + 0x60) = sVar1;
      sVar3 = *(short *)(param_1 + 0x62) + argument0[0x24];
      *(short *)(param_1 + 0x62) = sVar3;
      sVar4 = *(short *)(param_1 + 0x4c) + argument0[0x25];
      *(short *)(param_1 + 0x4c) = sVar4;
      *(ushort *)(param_1 + 0x60) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x62) = sVar3 + argument0[0x28];
      *(ushort *)(param_1 + 0x4c) = sVar4 + argument0[0x29];
    }
    if ((*(ushort *)(param_1 + 0x12) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x12)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x12),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x60) + argument0[0x23];
      *(short *)(param_1 + 0x60) = sVar1;
      sVar3 = *(short *)(param_1 + 0x62) + argument0[0x23];
      *(short *)(param_1 + 0x62) = sVar3;
      sVar4 = *(short *)(param_1 + 0x52) + argument0[0x25];
      *(short *)(param_1 + 0x52) = sVar4;
      *(ushort *)(param_1 + 0x60) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x62) = sVar3 + argument0[0x28];
      *(ushort *)(param_1 + 0x52) = sVar4 + argument0[0x29];
      *(ushort *)(param_1 + 0x6c) = *(short *)(param_1 + 0x6c) + argument0[0x2a];
      *(ushort *)(param_1 + 0x6e) = *(short *)(param_1 + 0x6e) + argument0[0x2b];
      *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x70) + argument0[0x2c];
      *(char *)(param_1 + 0x83) = *(char *)(param_1 + 0x83) + (char)argument0[0x2e];
      *(char *)(param_1 + 0x84) = *(char *)(param_1 + 0x84) + (char)argument0[0x2f];
      *(char *)(param_1 + 0x85) = *(char *)(param_1 + 0x85) + (char)argument0[0x30];
      *(char *)(param_1 + 0x86) = *(char *)(param_1 + 0x86) + (char)argument0[0x31];
    }
    if ((*(ushort *)(param_1 + 0x14) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x14)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x14),(int)argument0);
      *(char *)(param_1 + 0x7c) = *(char *)(param_1 + 0x7c) + (char)argument0[0x23];
      *(char *)(param_1 + 0x7e) = *(char *)(param_1 + 0x7e) + (char)argument0[0x25];
      *(ushort *)(param_1 + 0x6e) = *(short *)(param_1 + 0x6e) + argument0[0x28];
      *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x70) + argument0[0x29];
      *(char *)(param_1 + 0x84) = *(char *)(param_1 + 0x84) + (char)argument0[0x2e];
    }
    if ((*(ushort *)(param_1 + 0x16) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x16)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x16),(int)argument0);
      *(char *)(param_1 + 0x7a) = *(char *)(param_1 + 0x7a) + (char)argument0[0x23];
      *(ushort *)(param_1 + 0x6c) = *(short *)(param_1 + 0x6c) + argument0[0x28];
      *(char *)(param_1 + 0x86) = *(char *)(param_1 + 0x86) + (char)argument0[0x2e];
    }
    if ((*(ushort *)(param_1 + 0x18) != 0) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x18)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x18),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x60) + argument0[0x23];
      *(short *)(param_1 + 0x60) = sVar1;
      sVar3 = *(short *)(param_1 + 0x62) + argument0[0x23];
      *(short *)(param_1 + 0x62) = sVar3;
      *(ushort *)(param_1 + 0x60) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x62) = sVar3 + argument0[0x28];
      *(char *)(param_1 + 0x83) = *(char *)(param_1 + 0x83) + (char)argument0[0x2e];
    }
    uVar2 = (uint)*(ushort *)(param_1 + 0x1a);
    if (uVar2 == 0) goto LAB_83c05f58;
  }
  else {
    if (((*(ushort *)(param_1 + 8) != 0) && (param_2 != '\0')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 8)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 8),(int)argument0);
      *(ushort *)(param_1 + 0x52) = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(ushort *)(param_1 + 0x58) = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(ushort *)(param_1 + 0x6e) = *(short *)(param_1 + 0x6e) + argument0[0x28];
      *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x70) + argument0[0x29];
    }
    if (((*(ushort *)(param_1 + 10) != 0) && (param_2 != '\x01')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 10)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 10),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(short *)(param_1 + 0x52) = sVar1;
      sVar3 = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(short *)(param_1 + 0x58) = sVar3;
      *(ushort *)(param_1 + 0x52) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x58) = sVar3 + argument0[0x29];
    }
    if (((*(ushort *)(param_1 + 0xc) != 0) && (param_2 != '\x02')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0xc)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0xc),(int)argument0);
      *(ushort *)(param_1 + 0x52) = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(ushort *)(param_1 + 0x58) = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(ushort *)(param_1 + 0x4e) = *(short *)(param_1 + 0x4e) + argument0[0x28];
    }
    if (((*(ushort *)(param_1 + 0xe) != 0) && (param_2 != '\x03')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0xe)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0xe),(int)argument0);
      *(ushort *)(param_1 + 0x52) = *(short *)(param_1 + 0x52) + argument0[0x23];
      *(ushort *)(param_1 + 0x58) = *(short *)(param_1 + 0x58) + argument0[0x25];
      *(ushort *)(param_1 + 0x50) = *(short *)(param_1 + 0x50) + argument0[0x28];
    }
    if (((*(ushort *)(param_1 + 0x10) != 0) && (param_2 != '\x04')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x10)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x10),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x60) + argument0[0x23];
      *(short *)(param_1 + 0x60) = sVar1;
      sVar3 = *(short *)(param_1 + 0x62) + argument0[0x24];
      *(short *)(param_1 + 0x62) = sVar3;
      sVar4 = *(short *)(param_1 + 0x4c) + argument0[0x25];
      *(short *)(param_1 + 0x4c) = sVar4;
      *(ushort *)(param_1 + 0x60) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x62) = sVar3 + argument0[0x28];
      *(ushort *)(param_1 + 0x4c) = sVar4 + argument0[0x29];
    }
    if (((*(ushort *)(param_1 + 0x12) != 0) && (param_2 != '\x05')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x12)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x12),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x60) + argument0[0x23];
      *(short *)(param_1 + 0x60) = sVar1;
      sVar3 = *(short *)(param_1 + 0x62) + argument0[0x23];
      *(short *)(param_1 + 0x62) = sVar3;
      sVar4 = *(short *)(param_1 + 0x52) + argument0[0x25];
      *(short *)(param_1 + 0x52) = sVar4;
      *(ushort *)(param_1 + 0x60) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x62) = sVar3 + argument0[0x28];
      *(ushort *)(param_1 + 0x52) = sVar4 + argument0[0x29];
      *(ushort *)(param_1 + 0x6c) = *(short *)(param_1 + 0x6c) + argument0[0x2a];
      *(ushort *)(param_1 + 0x6e) = *(short *)(param_1 + 0x6e) + argument0[0x2b];
      *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x70) + argument0[0x2c];
      *(char *)(param_1 + 0x83) = *(char *)(param_1 + 0x83) + (char)argument0[0x2e];
      *(char *)(param_1 + 0x84) = *(char *)(param_1 + 0x84) + (char)argument0[0x2f];
      *(char *)(param_1 + 0x85) = *(char *)(param_1 + 0x85) + (char)argument0[0x30];
      *(char *)(param_1 + 0x86) = *(char *)(param_1 + 0x86) + (char)argument0[0x31];
    }
    if (((*(ushort *)(param_1 + 0x14) != 0) && (param_2 != '\x06')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x14)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x14),(int)argument0);
      *(char *)(param_1 + 0x7c) = *(char *)(param_1 + 0x7c) + (char)argument0[0x23];
      *(char *)(param_1 + 0x7e) = *(char *)(param_1 + 0x7e) + (char)argument0[0x25];
      *(ushort *)(param_1 + 0x6e) = *(short *)(param_1 + 0x6e) + argument0[0x28];
      *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x70) + argument0[0x29];
      *(char *)(param_1 + 0x84) = *(char *)(param_1 + 0x84) + (char)argument0[0x2e];
    }
    if (((*(ushort *)(param_1 + 0x16) != 0) && (param_2 != '\a')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x16)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x16),(int)argument0);
      *(char *)(param_1 + 0x7a) = *(char *)(param_1 + 0x7a) + (char)argument0[0x23];
      *(ushort *)(param_1 + 0x6c) = *(short *)(param_1 + 0x6c) + argument0[0x28];
      *(char *)(param_1 + 0x86) = *(char *)(param_1 + 0x86) + (char)argument0[0x2e];
    }
    if (((*(ushort *)(param_1 + 0x18) != 0) && (param_2 != '\b')) &&
       (uVar2 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x18)), uVar2 != 0)) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x18),(int)argument0);
      sVar1 = *(short *)(param_1 + 0x60) + argument0[0x23];
      *(short *)(param_1 + 0x60) = sVar1;
      sVar3 = *(short *)(param_1 + 0x62) + argument0[0x23];
      *(short *)(param_1 + 0x62) = sVar3;
      *(ushort *)(param_1 + 0x60) = sVar1 + argument0[0x28];
      *(ushort *)(param_1 + 0x62) = sVar3 + argument0[0x28];
      *(char *)(param_1 + 0x83) = *(char *)(param_1 + 0x83) + (char)argument0[0x2e];
    }
    uVar2 = (uint)*(ushort *)(param_1 + 0x1a);
    if ((uVar2 == 0) || (param_2 == '\t')) goto LAB_83c05f58;
  }
  uVar2 = game_83c1df28(argument0,uVar2);
  if (uVar2 != 0) {
    game_83c0086c((uint)*(ushort *)(param_1 + 0x1a),(int)argument0);
    sVar1 = *(short *)(param_1 + 0x52) + argument0[0x23];
    *(short *)(param_1 + 0x52) = sVar1;
    *(ushort *)(param_1 + 0x52) = sVar1 + argument0[0x28];
    *(char *)(param_1 + 0x85) = *(char *)(param_1 + 0x85) + (char)argument0[0x2e];
  }
LAB_83c05f58:
  uVar2 = (*h1_gui->api_864)((uint)argument0);
  return uVar2;
}
