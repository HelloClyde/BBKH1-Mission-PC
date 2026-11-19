#include "recovered.h"

uint game_83c4ad94(int param_1,ushort param_2,ushort param_3,uint param_4,ushort param_5)

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;

  uVar3 = param_4 & 0xff;
  switch(uVar3) {
  default:
    puVar1 = (undefined2 *)0x0;
    break;
  case 1:
    puVar1 = (undefined2 *)(param_1 + 0xb8);
    break;
  case 2:
    puVar1 = (undefined2 *)(param_1 + 0x184);
    break;
  case 0xb:
    puVar1 = &DAT_83cc5310;
    break;
  case 0xc:
    puVar1 = (undefined2 *)&DAT_83cc53c6;
    break;
  case 0xd:
    puVar1 = (undefined2 *)&DAT_83cc547c;
    break;
  case 0xe:
    puVar1 = (undefined2 *)&DAT_83cc5532;
    break;
  case 0xf:
    puVar1 = (undefined2 *)&DAT_83cc55e8;
  }
  uVar2 = 0x20;
  if (uVar3 != 2) {
    if (uVar3 < 3) {
      uVar2 = 0x33;
      if (uVar3 != 1) {
        uVar2 = 0;
      }
    }
    else {
      uVar2 = 0x1e;
      if (4 < uVar3 - 0xb) {
        uVar2 = 0;
      }
    }
  }
  uVar3 = game_83c4ae8c((int)puVar1,uVar2,(uint)param_2,param_3,param_5);
  return uVar3;
}
