#include "recovered.h"

uint game_83c4b818(int param_1,int param_2)

{
  bool bVar1;
  ushort uVar2;

  if (*(char *)(param_2 + 5) == '\x06') {
    uVar2 = *(ushort *)(param_2 + 0x22);
    if (uVar2 == 2) {
      uVar2 = *(short *)(param_2 + 0x44) * 4 + 200;
    }
    else if (uVar2 < 3) {
      if (uVar2 != 1) {
        return 0;
      }
      uVar2 = *(short *)(param_2 + 0x44) * 3 + 100;
    }
    else {
      if (uVar2 != 3) {
        return 0;
      }
      uVar2 = *(short *)(param_2 + 0x44) * 5 + 300;
    }
    bVar1 = *(ushort *)(param_1 + 0x38) < uVar2;
  }
  else {
    bVar1 = *(ushort *)(param_1 + 0x38) < *(ushort *)(param_2 + 0x18);
  }
  if (bVar1) {
    game_83c13910(0x83c6c618,100,0);
    return 0;
  }
  return 1;
}
