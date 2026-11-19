#include "recovered.h"

uint game_83c21b34(int param_1)

{
  _Alignas(16) byte native_locals[48];
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;


  uVar1 = game_83c41214(-0x7c33f040,100);
  puVar4 = &DAT_83cc5920 + uVar1;
  if (uVar1 == 0) {
    uVar2 = game_83c13910(0x83c6b990,100,0);
  }
  else {
    uVar3 = game_83c1e0b0();
    *puVar4 = uVar3;
    uVar2 = 0;
    if (uVar3 != 0) {
      game_83c41270(-0x7c33f040,uVar1);
      uVar2 = game_83c1e280(0,*puVar4,uVar1,(*(int (*)[2])(native_locals+0)));
      if (uVar2 >> 0x10 == 0) {
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) - (*(int (*)[2])(native_locals+0))[0];
        if ((uVar2 & 0xffff) < 15000) {
          game_83c42bfc(-0x7c33f040,uVar1);
          (*h1_gui->api_864)(*puVar4);
          *puVar4 = 0;
        }
        uVar2 = game_83c49000(param_1,(ushort)uVar2,'\x01');
      }
      else {
        game_83c42bfc(-0x7c33f040,uVar1);
        uVar2 = (*h1_gui->api_864)(*puVar4);
        *puVar4 = 0;
      }
    }
  }
  return uVar2;
}
