#include "recovered.h"

uint game_83c2aaa0(int param_1,uint param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;

  puVar3 = &DAT_83caa9c8 + (param_2 & 0xffff) * 0xd4;
  uVar1 = *(ushort *)(&DAT_83caa9d0 + (param_2 & 0xffff) * 0x1a8);
  uVar2 = *puVar3 + *(short *)(*(int *)(param_1 + 0x1c) + 0x1a);
  *puVar3 = uVar2;
  if (uVar1 < uVar2) {
    *puVar3 = uVar1;
  }
  return 1;
}
