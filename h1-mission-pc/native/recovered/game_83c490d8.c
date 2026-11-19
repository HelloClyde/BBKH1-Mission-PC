#include "recovered.h"

uint game_83c490d8(int param_1,ushort *param_2,uint param_3)

{
  uint uVar1;
  undefined2 *puVar2;
  ushort uVar3;
  uint uVar4;

  uVar4 = param_3 & 0xff;
  if ((*(char *)((int)param_2 + 0x15) != '\x01') || (uVar1 = 0, *param_2 >> 0xe == 3)) {
    if (uVar4 == 1) {
      if ((char)param_2[2] == '\x01') {
        if ((*(short *)((uint)*(byte *)((int)param_2 + 5) * 2 + param_1 + 6) == 0) &&
           (uVar1 = game_83c4b794(param_1,(uint)param_2), uVar1 == 1)) {
          *(ushort *)((uint)*(byte *)((int)param_2 + 5) * 2 + param_1 + 6) = *param_2;
          game_83c013b0(param_1,*(char *)((int)param_2 + 5) + 0xff,'\x01');
          return 1;
        }
      }
      else if ((char)param_2[2] == '\x02') {
        DAT_83c79488 = 1;
      }
    }
    puVar2 = (undefined2 *)0x0;
    switch(uVar4) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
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
    uVar3 = 0x20;
    if (uVar4 != 2) {
      if (uVar4 < 3) {
        uVar3 = 0x33;
        if (uVar4 != 1) {
          uVar3 = 0;
        }
      }
      else {
        uVar3 = 0x1e;
        if (4 < uVar4 - 0xb) {
          uVar3 = 0;
        }
      }
    }
    uVar1 = game_83c492a0((int)puVar2,uVar3,(uint)*param_2);
  }
  return uVar1;
}
