#include "recovered.h"

uint game_83c4154c(uint param_1,uchar param_2,uint param_3,ushort param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;

  uVar1 = game_83c41038(param_1,param_2,'\x05','\x06','\0');
  if (uVar1 == 0xffff) {
    uVar1 = 0;
  }
  else {
    uVar1 = game_83c67e00();
    uVar1 = game_83c67de0((int)uVar1 % 0x19);
    uVar1 = uVar1 & 0xffff;
  }
  uVar2 = game_83c40c20(param_1,3,3,3,'\x02','\x01');
  if (uVar2 != 0) {
    uVar3 = game_83c67e00();
    iVar4 = game_83c67de0((int)uVar3 % 100);
    game_83c41bc0('\x02',(uint)(iVar4 < (int)(uVar1 + 0x32)),param_1,param_2,param_3,param_4,'\x03',
                 '\x03','\x03','\x02','\x01');
  }
  else {
    game_83c13910(0x83c6c298,0,0);
  }
  return (uint)(uVar2 != 0);
}
