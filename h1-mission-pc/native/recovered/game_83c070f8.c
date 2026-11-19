#include "recovered.h"

uint game_83c070f8(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  uVar1 = game_83c687c0((uint)*(ushort *)(param_1 + 0x1c));
  uVar2 = game_83c682b0(uVar1,DAT_83c79094);
  uVar1 = DAT_83c79098;
  uVar2 = game_83c682b0(uVar2,DAT_83c79098);
  uVar2 = game_83c681dc(uVar2,DAT_83c7909c);
  uVar3 = game_83c687c0((uint)*(ushort *)(param_1 + 0x38));
  uVar3 = game_83c682b0(uVar3,DAT_83c790a0);
  uVar1 = game_83c682b0(uVar3,uVar1);
  uVar1 = game_83c681dc(uVar2,uVar1);
  uVar1 = game_83c67f30(uVar1);
  *(short *)(param_1 + 0x6c) = (short)uVar1;
  return uVar1;
}
