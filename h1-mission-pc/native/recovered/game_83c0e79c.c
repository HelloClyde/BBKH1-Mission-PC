#include "recovered.h"

uint game_83c0e79c(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;

  uVar3 = 0;
  while (*(short *)(&DAT_83caab20 + ((param_1 & 0xffff) * 0xd4 + uVar3) * 2) != 0) {
    uVar3 = uVar3 + 1 & 0xff;
    if (2 < uVar3) {
      return 0;
    }
  }
  if (2 < uVar3) {
    return 0;
  }
  if (3 < (param_2 & 0xff) + uVar3) {
    return 0;
  }
  uVar2 = 0;
  do {
    iVar1 = (param_1 & 0xffff) * 0xd4 + uVar3;
    uVar3 = uVar3 + 1 & 0xff;
    *(undefined2 *)(&DAT_83caab20 + iVar1 * 2) = *(undefined2 *)(uVar2 * 4 + param_3);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar3 < 3);
  return 1;
}
