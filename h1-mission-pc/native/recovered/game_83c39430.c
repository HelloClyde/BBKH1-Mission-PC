#include "recovered.h"

/* WARNING: Type propagation algorithm not settling */

uint game_83c39430(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[64];
  int *piVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  undefined2 extraout_var;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  char *pcVar9;





  iVar3 = *param_2;
  *param_2 = iVar3 + 1;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+2)),(uchar *)(param_1 + iVar3 + 1),2);
  iVar3 = *param_2;
  *param_2 = iVar3 + 2;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+4)),(uchar *)(param_1 + iVar3 + 2),2);
  iVar3 = *param_2 + 3;
  iVar5 = *param_2 + 2;
  pcVar9 = (char *)(param_1 + iVar3);
  *param_2 = iVar5;
  uVar8 = (uint)*(byte *)(param_1 + iVar5);
  *param_2 = iVar3;
  iVar3 = game_83c50d94(pcVar9);
  *param_2 = *param_2 + iVar3 + 1;
  game_83c510ac((uchar *)(*(int (*)[4])(native_locals+8)),'\0',0xc);
  game_83c13578(pcVar9,(int)(*(int (*)[4])(native_locals+8)));
  uVar7 = 0;
  uVar4 = 0;
  do {
    piVar1 = (int *)((int)(*(int (*)[4])(native_locals+8)) + uVar4);
    uVar4 = uVar4 + (int)&(*(ushort *)(native_locals+0));
    if (*piVar1 == 0) break;
    uVar7 = uVar7 + 1 & 0xff;
    uVar4 = uVar7 << 2;
  } while (uVar7 < 3);
  if (uVar8 == 0) {
    return uVar4;
  }
  uVar6 = (uint)(*(ushort *)(native_locals+2));
  if (uVar8 != uVar7) {
    return uVar4;
  }
  if (uVar6 == 0) {
    if ((*(ushort (*)[2])(native_locals+4))[0] == 0) {
      return 0;
    }
    sVar2 = game_83c11bd8((*(ushort (*)[2])(native_locals+4))[0],&(*(ushort *)(native_locals+0)));
    if (CONCAT22(extraout_var,sVar2) == 0) {
      return 0;
    }
    uVar6 = (uint)(*(ushort *)(native_locals+0));
    if (1 < CONCAT22(extraout_var,sVar2)) {
      return 0;
    }
  }
  else if ((*(ushort (*)[2])(native_locals+4))[0] != 0) {
    return (uint)(*(ushort (*)[2])(native_locals+4))[0];
  }
  uVar4 = game_83c0e79c(uVar6,uVar8,(int)(*(int (*)[4])(native_locals+8)));
  return uVar4;
}
