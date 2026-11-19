#include "recovered.h"

uint game_83c3c2ac(int *param_1,uint param_2,ushort param_3)

{
  _Alignas(16) byte native_locals[48];
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;


  uVar6 = param_2 & 0xff;
  uVar3 = 0;
  if (uVar6 < 3) {
    iVar4 = *param_1;
    uVar3 = resource_load((uint)param_3,(*(int (*)[2])(native_locals+0)));
    iVar2 = *param_1;
    *(uint *)(uVar6 * 0x20 + iVar4) = uVar3;
    piVar5 = (int *)(uVar6 * 0x20 + iVar2);
    if (*piVar5 != 0) {
      uVar1 = 1;
      piVar5[1] = (*(int (*)[2])(native_locals+0))[0];
    }
    else {
      uVar1 = 0xff;
      piVar5[1] = 0;
    }
    uVar3 = (uint)(*piVar5 != 0);
    *(undefined1 *)(uVar6 + iVar2 + 0x60) = uVar1;
  }
  return uVar3;
}
