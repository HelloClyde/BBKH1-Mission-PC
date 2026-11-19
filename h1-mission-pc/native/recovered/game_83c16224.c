#include "recovered.h"

uint game_83c16224(char *param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;

  iVar1 = game_83c50d94(param_1);
  iVar3 = 0;
  uVar4 = 0;
  pcVar2 = param_1;
  if (0 < iVar1) {
    do {
      uVar4 = 1;
      if (*pcVar2 < '\0') {
        uVar4 = 2;
        iVar3 = iVar3 + 2;
      }
      else {
        iVar3 = iVar3 + 1;
      }
      pcVar2 = param_1 + iVar3;
    } while (iVar3 < iVar1);
  }
  return uVar4;
}
