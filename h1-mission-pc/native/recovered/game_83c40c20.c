#include "recovered.h"

uint game_83c40c20(uint param_1,ushort param_2,ushort param_3,ushort param_4,uchar param_5,
                 uchar param_6)

{
  ushort *puVar1;
  uint uVar2;
  uint uVar3;

  puVar1 = game_83c50908(param_1,'\x01');
  if ((param_2 & 0xff) != 0) {
    uVar2 = game_83c41038(param_1,'\x01','\x05','\x01','\0');
    if (uVar2 == 0xffff) {
      return 0;
    }
    if (puVar1[uVar2 * 2] < (param_2 & 0xff)) {
      return 0;
    }
  }
  if ((param_3 & 0xff) != 0) {
    uVar2 = game_83c41038(param_1,'\x01','\x05','\x02','\0');
    if (uVar2 == 0xffff) {
      return 0;
    }
    if (puVar1[uVar2 * 2] < (param_3 & 0xff)) {
      return 0;
    }
  }
  if ((param_4 & 0xff) != 0) {
    uVar2 = game_83c41038(param_1,'\x01','\x05','\x03','\0');
    if (uVar2 == 0xffff) {
      return 0;
    }
    if (puVar1[uVar2 * 2] < (param_4 & 0xff)) {
      return 0;
    }
  }
  if (param_5 != 0) {
    uVar2 = game_83c41038(param_1,'\x01','\x05','\x04','\0');
    if (uVar2 == 0xffff) {
      return 0;
    }
    if (puVar1[uVar2 * 2] < (ushort)param_5) {
      return 0;
    }
  }
  if (param_6 == 0) {
    uVar3 = 1;
  }
  else {
    uVar2 = game_83c41038(param_1,'\x01','\x05','\x05','\0');
    uVar3 = 0;
    if ((uVar2 != 0xffff) && ((ushort)param_6 <= puVar1[uVar2 * 2])) {
      uVar3 = 1;
    }
  }
  return uVar3;
}
