#include "recovered.h"

uint game_83c66070(char *param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;

  if ((param_2 == DAT_83c794b4) || (uVar3 = 0xffffffff, param_2 == DAT_83c794c8)) {
    iVar4 = 0;
    cVar1 = *param_1;
    pcVar2 = param_1;
    while (cVar1 != '\0') {
      uVar3 = game_83c67e40((int)*pcVar2,param_2);
      if (uVar3 == 0xffffffff) {
        return 0xffffffff;
      }
      iVar4 = iVar4 + 1;
      pcVar2 = param_1 + iVar4;
      cVar1 = param_1[iVar4];
    }
    uVar3 = 0;
  }
  return uVar3;
}
