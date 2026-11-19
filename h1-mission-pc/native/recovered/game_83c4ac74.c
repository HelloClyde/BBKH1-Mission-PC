#include "recovered.h"

uint game_83c4ac74(int param_1,short param_2,uint param_3,ushort param_4)

{
  uint uVar1;
  undefined2 *puVar2;
  uint uVar3;

  uVar3 = param_3 & 0xff;
  uVar1 = 1;
  if (param_2 != 0) {
    uVar1 = 0x20;
    if (uVar3 != 2) {
      if (uVar3 < 3) {
        uVar1 = 0x33;
        if (uVar3 != 1) {
          uVar1 = 0;
        }
      }
      else {
        uVar1 = 0x1e;
        if (4 < uVar3 - 0xb) {
          uVar1 = 0;
        }
      }
    }
    switch(uVar3) {
    default:
      puVar2 = (undefined2 *)0x0;
      break;
    case 1:
      puVar2 = (undefined2 *)(param_1 + 0xb8);
      break;
    case 2:
      puVar2 = (undefined2 *)(param_1 + 0x184);
      break;
    case 0xb:
      puVar2 = &DAT_83cc5310;
      break;
    case 0xc:
      puVar2 = (undefined2 *)&DAT_83cc53c6;
      break;
    case 0xd:
      puVar2 = (undefined2 *)&DAT_83cc547c;
      break;
    case 0xe:
      puVar2 = (undefined2 *)&DAT_83cc5532;
      break;
    case 0xf:
      puVar2 = (undefined2 *)&DAT_83cc55e8;
    }
    uVar1 = game_83c4b1ac((int)puVar2,uVar1,param_2);
    uVar1 = game_83c4ad94(param_1,(ushort)uVar1,param_2,uVar3,param_4);
    uVar1 = (uint)(uVar1 != 0);
  }
  return uVar1;
}
