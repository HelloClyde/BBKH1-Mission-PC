#include "recovered.h"

uint game_83c30c24(ushort param_1,char param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;

  iVar2 = (int)(short)param_1;
  if (param_2 == '\x01') {
    if (iVar2 - 0x152U < 0x17) {
      return 6;
    }
    if (param_1 < 0x17) {
      return 6;
    }
    if (iVar2 - 0x17U < 0x2d) {
      return 5;
    }
    if (iVar2 - 0x44U < 0x2d) {
      return 4;
    }
    if (iVar2 - 0x71U < 0x2d) {
      return 3;
    }
    if (iVar2 - 0x9eU < 0x2d) {
      return 2;
    }
    if (iVar2 - 0xcbU < 0x2d) {
      return 1;
    }
    if (iVar2 - 0xf8U < 0x2d) {
      return 0;
    }
    bVar1 = iVar2 - 0x125U < 0x2d;
    uVar3 = 7;
  }
  else {
    if ((iVar2 == 0) || (iVar2 == 0x168)) {
      return 1;
    }
    if (iVar2 - 1U < 0x59) {
      return 2;
    }
    if (iVar2 == 0x5a) {
      return 3;
    }
    if (iVar2 - 0x5bU < 0x59) {
      return 4;
    }
    if (iVar2 == 0xb4) {
      return 5;
    }
    if (iVar2 - 0xb5U < 0x59) {
      return 6;
    }
    if (iVar2 == 0x10e) {
      return 7;
    }
    bVar1 = iVar2 - 0x10fU < 0x59;
    uVar3 = 8;
  }
  if (!bVar1) {
    uVar3 = 0xff;
  }
  return uVar3;
}
