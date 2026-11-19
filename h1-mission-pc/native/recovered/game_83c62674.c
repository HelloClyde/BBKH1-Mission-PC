#include "recovered.h"

ulonglong game_83c62674(uint param_1,uint param_2,uint param_3,uint param_4,uint *param_5)

{
  _Alignas(16) byte native_locals[2368];
  ulonglong uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;












  iVar4 = 0;
  puVar3 = &DAT_83c783b0;
  do {
    uVar2 = *param_5;
    game_83c6416c(param_1,param_2,(*(uint (*)[82])(native_locals+0)),uVar2);
    game_83c6416c(param_3,param_4,(*(uint (*)[82])(native_locals+328)),uVar2);
    game_83c655b0((int)(*(uint (*)[82])(native_locals+328)),(int)(*(uint (*)[82])(native_locals+0)),(uint)(*(int (*)[82])(native_locals+656)),uVar2);
    game_83c6416c(*puVar3,puVar3[1],(*(uint (*)[82])(native_locals+1968)),uVar2);
    game_83c65048((*(int (*)[82])(native_locals+656)),(int *)(*(uint (*)[82])(native_locals+1968)),(*(int (*)[82])(native_locals+1640)),uVar2);
    game_83c64c9c((int)(*(int (*)[82])(native_locals+656)),(int)(*(int (*)[82])(native_locals+1640)),(int)(*(int (*)[82])(native_locals+984)),uVar2);
    game_83c64e5c((int)(*(int (*)[82])(native_locals+656)),(int)(*(int (*)[82])(native_locals+1640)),(int)(*(int (*)[82])(native_locals+1312)),uVar2);
    game_83c64070((*(int (*)[82])(native_locals+984)),&(*(uint *)(native_locals+2296)),uVar2);
    game_83c64070((*(int (*)[82])(native_locals+1312)),&(*(uint *)(native_locals+2304)),uVar2);
    uVar1 = CONCAT44((*(uint *)(native_locals+2300)),(*(uint *)(native_locals+2296)));
    uVar2 = game_83c69380((*(uint *)(native_locals+2296)),(*(uint *)(native_locals+2300)),(*(uint *)(native_locals+2304)),(*(uint *)(native_locals+2308)));
    iVar4 = iVar4 + 1;
    param_5 = param_5 + 1;
    puVar3 = puVar3 + 2;
    if (uVar2 == 0) {
      return uVar1;
    }
  } while (iVar4 < 5);
  return uVar1;
}
