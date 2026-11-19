#include "recovered.h"

uint game_83c0bed8(uint param_1,int param_2,short param_3,uint param_4)

{
  _Alignas(16) byte native_locals[40];
  uint uVar1;
  int iVar2;
  short sVar3;



  uVar1 = (*h1_gui->api_88c)();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  uVar1 = 0;
  if (iVar2 < (int)(param_4 & 0xffff)) {
    if ((int)(uint)*(ushort *)(param_2 + 0x18) < (int)param_3) {
      *(undefined2 *)(param_2 + 0x18) = 0;
    }
    else {
      *(ushort *)(param_2 + 0x18) = *(ushort *)(param_2 + 0x18) - param_3;
    }
    uVar1 = (uint)*(ushort *)(param_2 + 0x18);
    if (uVar1 == 0) {
      *(undefined1 *)(param_2 + 0x2d) = 7;
      *(undefined1 *)(param_2 + 0x39) = 1;
      *(undefined1 *)(param_2 + 0x34) = 200;
      game_83c3bf3c((uint)*(ushort *)(param_2 + 0x44),2,&DAT_83c793c6,'\x01');
      game_83c072a8(-0x7c3399e0,param_2);
      game_83c00778(-0x7c3399e0);
      if (*(char *)(param_2 + 8) == '\x02') {
        game_83c0c060(0x83cc6620,param_2);
        sVar3 = *(short *)(param_2 + 0x178);
      }
      else {
        sVar3 = *(short *)(param_2 + 0x178);
      }
      if (sVar3 == 0) {
        sVar3 = *(short *)(param_2 + 0x40);
      }
      else {
        game_83c3b8b0((uint)*(byte *)(param_2 + 0x178));
        sVar3 = *(short *)(param_2 + 0x40);
      }
      game_83c2c240(sVar3,*(short *)(param_2 + 0x42),&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
      game_83c2dc40((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
      game_83c21d20(*(short *)(param_2 + 0x3e));
      uVar1 = 1;
      DAT_83c79440 = 1;
    }
  }
  return uVar1;
}
