#include "recovered.h"

int game_83c42c30(int param_1,uchar param_2,int param_3)

{
  uint uVar1;
  undefined2 *puVar2;

  switch(param_2) {
  default:
    return param_3;
  case '\x01':
    uVar1 = game_83c4b200(param_1 + 0xb8,0x33);
    if (uVar1 == 0xffff) {
      return 0x33;
    }
    return uVar1;
  case '\x02':
    uVar1 = game_83c4b200(param_1 + 0x184,0x20);
    if (uVar1 != 0xffff) {
      return uVar1;
    }
    return 0x20;
  case '\v':
    puVar2 = &DAT_83cc5310;
    break;
  case '\f':
    puVar2 = (undefined2 *)&DAT_83cc53c6;
    break;
  case '\r':
    puVar2 = (undefined2 *)&DAT_83cc547c;
    break;
  case '\x0e':
    puVar2 = (undefined2 *)&DAT_83cc5532;
    break;
  case '\x0f':
    uVar1 = game_83c4b200(-0x7c33aa18,0x1e);
    if (uVar1 != 0xffff) {
      return uVar1;
    }
    return 0x1e;
  }
  uVar1 = game_83c4b200((int)puVar2,0x1e);
  if (uVar1 == 0xffff) {
    uVar1 = 0x1e;
  }
  return uVar1;
}
