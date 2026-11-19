#include "recovered.h"

uint game_83c40e14(uint param_1,char param_2,char param_3,char param_4,char param_5,char param_6)

{
  ushort *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;

  puVar1 = game_83c50908(param_1,'\x01');
  uVar2 = game_83c50984(param_1,1);
  if (param_2 != '\0') {
    uVar4 = game_83c41038(param_1,'\x01','\x05','\x01','\0');
    if (uVar4 == 0xffff) {
      return 0;
    }
    game_83c4ae8c((int)puVar1,uVar2,uVar4,puVar1[uVar4 * 2 + 1],(ushort)(byte)param_2);
  }
  if (param_3 != '\0') {
    uVar4 = game_83c41038(param_1,'\x01','\x05','\x02','\0');
    if (uVar4 == 0xffff) {
      return 0;
    }
    game_83c4ae8c((int)puVar1,uVar2,uVar4,puVar1[uVar4 * 2 + 1],(ushort)(byte)param_3);
  }
  if (param_4 != '\0') {
    uVar4 = game_83c41038(param_1,'\x01','\x05','\x03','\0');
    if (uVar4 == 0xffff) {
      return 0;
    }
    game_83c4ae8c((int)puVar1,uVar2,uVar4,puVar1[uVar4 * 2 + 1],(ushort)(byte)param_4);
  }
  if (param_5 != '\0') {
    uVar4 = game_83c41038(param_1,'\x01','\x05','\x04','\0');
    if (uVar4 == 0xffff) {
      return 0;
    }
    game_83c4ae8c((int)puVar1,uVar2,uVar4,puVar1[uVar4 * 2 + 1],(ushort)(byte)param_5);
  }
  uVar4 = 1;
  if (param_6 != '\0') {
    uVar3 = game_83c41038(param_1,'\x01','\x05','\x05','\0');
    uVar4 = 0;
    if (uVar3 != 0xffff) {
      game_83c4ae8c((int)puVar1,uVar2,uVar3,puVar1[uVar3 * 2 + 1],(ushort)(byte)param_6);
      uVar4 = 1;
    }
  }
  return uVar4;
}
