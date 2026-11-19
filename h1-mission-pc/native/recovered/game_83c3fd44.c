#include "recovered.h"

uint game_83c3fd44(uint param_1,uchar param_2,int param_3,ushort param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined *puVar5;
  uchar uVar6;
  uchar uVar7;

  uVar2 = game_83c41038(param_1,param_2,'\x05','\x06','\0');
  if (uVar2 == 0xffff) {
    uVar2 = 0;
  }
  else {
    uVar2 = game_83c67e00();
    uVar2 = game_83c67de0((int)uVar2 % 0x19);
    uVar2 = uVar2 & 0xffff;
  }
  switch(*(undefined2 *)(param_3 + 0x20)) {
  default:
    puVar5 = &DAT_83c6c10c;
    break;
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
    uVar3 = game_83c40c20(param_1,1,0,0,'\0','\0');
    puVar5 = &DAT_83c6c0fc;
    if (uVar3 != 0) {
      uVar3 = game_83c67e00();
      iVar4 = game_83c67de0((int)uVar3 % 100);
      bVar1 = (int)(uVar2 + 0x4b) <= iVar4;
      uVar6 = '\x01';
      uVar7 = '\x01';
LAB_83c3fea4:
      uVar2 = game_83c40684('\x01',uVar6,(uint)!bVar1,param_1,param_2,param_3,param_4,uVar7,'\0','\0'
                           ,'\0','\0');
      return uVar2;
    }
    break;
  case 7:
    uVar3 = game_83c40c20(param_1,2,0,0,'\0','\0');
    puVar5 = &DAT_83c6c124;
    if (uVar3 != 0) {
      uVar3 = game_83c67e00();
      iVar4 = game_83c67de0((int)uVar3 % 100);
      bVar1 = (int)(uVar2 + 0x41) <= iVar4;
      uVar6 = '\x02';
      uVar7 = '\x02';
      goto LAB_83c3fea4;
    }
    break;
  case 8:
    uVar3 = game_83c40c20(param_1,3,0,0,'\0','\0');
    puVar5 = &DAT_83c6c134;
    if (uVar3 != 0) {
      uVar3 = game_83c67e00();
      iVar4 = game_83c67de0((int)uVar3 % 100);
      bVar1 = (int)(uVar2 + 0x37) <= iVar4;
      uVar6 = '\x03';
      uVar7 = '\x03';
      goto LAB_83c3fea4;
    }
    break;
  case 9:
    uVar3 = game_83c40c20(param_1,4,0,0,'\0','\0');
    puVar5 = &DAT_83c6c144;
    if (uVar3 != 0) {
      uVar3 = game_83c67e00();
      iVar4 = game_83c67de0((int)uVar3 % 100);
      bVar1 = (int)(uVar2 + 0x28) <= iVar4;
      uVar6 = '\x04';
      uVar7 = '\x04';
      goto LAB_83c3fea4;
    }
  }
  game_83c13910((uint)puVar5,0,0);
  return 0;
}
