#include "recovered.h"

uint game_83c403ac(uint param_1,uchar param_2,int param_3,ushort param_4)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined *puVar5;
  uchar uVar6;

  uVar2 = game_83c41038(param_1,param_2,'\x05','\x06','\0');
  if (uVar2 == 0xffff) {
    uVar2 = 0;
  }
  else {
    uVar2 = game_83c67e00();
    uVar2 = game_83c67de0((int)uVar2 % 0x19);
    uVar2 = uVar2 & 0xffff;
  }
  uVar1 = *(ushort *)(param_3 + 0x36);
  if (uVar1 == 2) {
    uVar3 = game_83c40c20(param_1,0,0,2,'\0','\0');
    puVar5 = &DAT_83c6c1fc;
    if (uVar3 != 0) {
      uVar3 = game_83c67e00();
      iVar4 = game_83c67de0((int)uVar3 % 100);
      uVar2 = (uint)(iVar4 < (int)(uVar2 + 0x37));
      uVar6 = '\x02';
LAB_83c40534:
      uVar2 = game_83c40684('\x03',uVar6,uVar2,param_1,param_2,param_3,param_4,'\0','\0',(uchar)uVar1
                           ,'\0','\0');
      return uVar2;
    }
  }
  else {
    if (uVar1 < 3) {
      if (uVar1 == 1) {
        uVar3 = game_83c40c20(param_1,0,0,1,'\0','\0');
        puVar5 = &DAT_83c6c1dc;
        if (uVar3 != 0) {
          uVar3 = game_83c67e00();
          iVar4 = game_83c67de0((int)uVar3 % 100);
          uVar2 = (uint)(iVar4 < (int)(uVar2 + 0x4b));
          uVar6 = '\x01';
          goto LAB_83c40534;
        }
        goto LAB_83c4047c;
      }
    }
    else if (uVar1 == 3) {
      uVar3 = game_83c40c20(param_1,0,0,3,'\0','\0');
      puVar5 = &DAT_83c6c1ec;
      if (uVar3 != 0) {
        uVar3 = game_83c67e00();
        iVar4 = game_83c67de0((int)uVar3 % 100);
        uVar2 = (uint)(iVar4 < (int)(uVar2 + 0x23));
        uVar6 = '\x03';
        goto LAB_83c40534;
      }
      goto LAB_83c4047c;
    }
    puVar5 = &DAT_83c6c1c4;
  }
LAB_83c4047c:
  game_83c13910((uint)puVar5,0,0);
  return 0;
}
