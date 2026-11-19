#include "recovered.h"

uint game_83c654e8(int param_1,uint param_2,int param_3,uint param_4)

{
  _Alignas(16) byte native_locals[376];
  uint uVar1;
  uint uVar2;
  uint uVar3;


  uVar1 = DAT_83c7889c;
  uVar3 = DAT_83c78898;
  uVar2 = game_83c69380(*(uint *)(param_1 + 8),*(uint *)(param_1 + 0xc),DAT_83c78898,DAT_83c7889c);
  if (uVar2 == 0) {
    *(uint *)(param_3 + 8) = uVar3;
    *(uint *)(param_3 + 0xc) = uVar1;
    uVar3 = 0;
  }
  else {
    game_83c65364((int *)param_2,(*(int (*)[82])(native_locals+0)),param_4);
    uVar3 = game_83c65048((int *)param_1,(*(int (*)[82])(native_locals+0)),(int *)param_3,param_4);
  }
  return uVar3;
}
