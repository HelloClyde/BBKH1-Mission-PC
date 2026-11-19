#include "recovered.h"

uint game_83c3902c(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[120];
  undefined2 uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  uint uVar8;



  iVar4 = *param_2 + 2;
  iVar2 = *param_2 + 1;
  pcVar7 = (char *)(param_1 + iVar4);
  *param_2 = iVar2;
  uVar8 = (uint)*(byte *)(param_1 + iVar2);
  *param_2 = iVar4;
  iVar2 = game_83c50d94(pcVar7);
  *param_2 = *param_2 + iVar2 + 1;
  game_83c510ac((uchar *)&(*(int *)(native_locals+0)),'\0',0x50);
  game_83c13578(pcVar7,(int)&(*(int *)(native_locals+0)));
  uVar5 = 0;
  piVar3 = (int *)0x0;
  do {
    piVar3 = (int *)((int)piVar3 + (int)&(*(int *)(native_locals+0)));
    if (*piVar3 == 0) break;
    uVar5 = uVar5 + 1 & 0xff;
    piVar3 = (int *)(uVar5 << 3);
  } while (uVar5 < 10);
  if (uVar8 == uVar5) {
    piVar3 = (int *)game_83c510ac((uchar *)&DAT_83c7e830,'\0',0x28);
    if (uVar8 != 0) {
      piVar3 = (int *)0x0;
      uVar5 = 0;
      do {
        uVar1 = *(undefined2 *)((int)piVar3 + (int)&(*(int *)(native_locals+0)));
        uVar6 = uVar5 + 1 & 0xff;
        (&DAT_83c7e832)[uVar5 * 2] = *(undefined2 *)((*(uchar (*)[76])(native_locals+4)) + (int)piVar3);
        (&DAT_83c7e830)[uVar5 * 2] = uVar1;
        piVar3 = (int *)(uVar6 << 3);
        uVar5 = uVar6;
      } while (uVar6 < uVar8);
    }
  }
  return (uint)piVar3;
}
