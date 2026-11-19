#include "recovered.h"

uint game_83c06c08(int param_1)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;

  uVar1 = *(ushort *)(param_1 + 0x38);
  uVar2 = (uint)uVar1 * 3;
  *(ushort *)(param_1 + 0x4c) =
       *(short *)(param_1 + 0x1e) + (short)uVar2 + (*(ushort *)(param_1 + 0x1c) >> 2);
  uVar3 = game_83c687c0((uint)*(ushort *)(param_1 + 0x1c));
  uVar4 = game_83c682b0(uVar3,DAT_83c79094);
  uVar3 = DAT_83c79098;
  uVar4 = game_83c682b0(uVar4,DAT_83c79098);
  uVar4 = game_83c681dc(uVar4,DAT_83c7909c);
  uVar5 = game_83c687c0((uint)uVar1);
  uVar5 = game_83c682b0(uVar5,DAT_83c790a0);
  uVar3 = game_83c682b0(uVar5,uVar3);
  uVar3 = game_83c681dc(uVar4,uVar3);
  uVar3 = game_83c67f30(uVar3);
  *(short *)(param_1 + 0x6c) = (short)uVar3;
  *(ushort *)(param_1 + 0x70) = *(short *)(param_1 + 0x24) + (uVar1 >> 1) + 200;
  *(short *)(param_1 + 0x6e) = *(short *)(param_1 + 0x22) * 2 + (short)(uVar2 >> 1) + 200;
  return uVar3;
}
