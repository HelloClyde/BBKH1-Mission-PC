#include "recovered.h"

uint game_83c0d0c8(uint param_1,int param_2,short param_3,uint param_4)

{
  _Alignas(16) byte native_locals[40];
  uint uVar1;
  int iVar2;



  uVar1 = (*h1_gui->api_88c)();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  uVar1 = 0;
  if (iVar2 < (int)(param_4 & 0xffff)) {
    if ((int)(uint)*(ushort *)(param_2 + 0x5a) < (int)param_3) {
      *(undefined2 *)(param_2 + 0x5a) = 0;
    }
    else {
      *(ushort *)(param_2 + 0x5a) = *(ushort *)(param_2 + 0x5a) - param_3;
    }
    uVar1 = (uint)*(ushort *)(param_2 + 0x5a);
    if (uVar1 == 0) {
      *(undefined1 *)(param_2 + 0x89) = 0x14;
      *(undefined1 *)(param_2 + 0x91) = 1;
      if (*(char *)(param_2 + 3) == '\x01') {
        game_83c12610(0x83c6a490);
        uVar1 = game_83c0d654();
      }
      else {
        game_83c2c240(*(short *)(param_2 + 0xae),*(short *)(param_2 + 0xb0),&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
        game_83c2dc40((*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0]);
        uVar1 = game_83c21d20(*(short *)(param_2 + 0xac));
        DAT_83c79440 = 1;
      }
    }
  }
  return uVar1;
}
