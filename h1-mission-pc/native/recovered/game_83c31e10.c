#include "recovered.h"

uint game_83c31e10(int param_1,short param_2,short param_3,int param_4)

{
  int iVar1;
  uint uVar2;

  if (param_1 == 0) {
    uVar2 = 0;
    if (*(ushort *)(param_4 + 10000) != 0) {
      while( true ) {
        iVar1 = uVar2 * 0x14 + param_4;
        if (((*(char *)(iVar1 + 0xe) != '\0') && (*(short *)(iVar1 + 4) == param_2)) &&
           (*(short *)(iVar1 + 6) == param_3)) break;
        uVar2 = uVar2 + 1 & 0xffff;
        if (*(ushort *)(param_4 + 10000) <= uVar2) {
          return 0xffff;
        }
      }
      return uVar2;
    }
  }
  else {
    uVar2 = 0;
    if (*(ushort *)(param_4 + 10000) != 0) {
      do {
        iVar1 = uVar2 * 0x14 + param_4;
        if (((*(char *)(iVar1 + 0xe) != '\0') && (*(short *)(param_1 + 4) == *(short *)(iVar1 + 4)))
           && (*(short *)(param_1 + 6) == *(short *)(iVar1 + 6))) {
          return uVar2;
        }
        uVar2 = uVar2 + 1 & 0xffff;
      } while (uVar2 < *(ushort *)(param_4 + 10000));
    }
  }
  return 0xffff;
}
