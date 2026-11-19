#include "recovered.h"

uint game_83c66c38(int param_1,uint param_2,uint param_3,char *param_4)

{
  _Alignas(16) byte native_locals[49];
  uint uVar1;
  char *pcVar2;
  int iVar3;

  int iVar4;

  pcVar2 = s_0123456789ABCDEF_83c78f98;
  if (*param_4 != 'X') {
    pcVar2 = s_0123456789abcdef_83c78f84;
  }
  iVar3 = 0x18;
  do {
    iVar4 = iVar3;
    iVar3 = iVar4 + -1;
    if (param_3 == 0) {
      trap(7);
    }
    (*(uchar (*)[25])(native_locals+0))[iVar4] = pcVar2[param_2 % param_3];
    if (param_3 == 0) {
      trap(7);
    }
  } while ((param_2 / param_3 != 0) && (param_2 = param_2 / param_3, 0 < iVar3));
  *(int *)(param_1 + 0x3c) = 0x18 - iVar3;
  game_83c510d4(*(uchar **)(param_1 + 0x20),(*(uchar (*)[25])(native_locals+0)) + iVar4,0x18 - iVar3);
  iVar3 = *(int *)(param_1 + 0x1c);
  if (iVar3 < 1) {
    if (*(int *)(param_1 + 0x1c) == 0) {
      if (**(char **)(param_1 + 0x20) != '0') {
        return 0x30;
      }
      *(undefined4 *)(param_1 + 0x3c) = 0;
      return 0x30;
    }
    if (*(int *)(param_1 + 0xc) != 0x48) {
      return 0x48;
    }
    if (*(int *)(param_1 + 4) != 0x4c) {
      return 0x4c;
    }
    uVar1 = *(int *)(param_1 + 0x18) - *(int *)(param_1 + 0x3c);
    if (*(int *)(param_1 + 0x18) <= *(int *)(param_1 + 0x3c) + *(int *)(param_1 + 0x38)) {
      return uVar1;
    }
    uVar1 = uVar1 - *(int *)(param_1 + 0x38);
  }
  else {
    if (iVar3 <= *(int *)(param_1 + 0x3c)) {
      return 0;
    }
    uVar1 = iVar3 - *(int *)(param_1 + 0x3c);
  }
  *(uint *)(param_1 + 0x28) = uVar1;
  return uVar1;
}
