#include "recovered.h"

uint game_83c41fbc(int param_1)

{
  uint uVar1;
  int iVar2;

  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 3);
  *(short *)(param_1 + 0x2a) = (short)iVar2 + 1;
  uVar1 = game_83c67e00();
  if ((ushort)(&DAT_83cc65a6)[(uint)*(byte *)(param_1 + 1) * 5] + 1 == 0) {
    trap(7);
  }
  iVar2 = game_83c67de0((int)uVar1 %
                       (int)((ushort)(&DAT_83cc65a6)[(uint)*(byte *)(param_1 + 1) * 5] + 1));
  *(short *)(param_1 + 0x2c) = (short)iVar2 + 1;
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83cc65a8 + (uint)*(byte *)(param_1 + 1) * 10) + 1 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 %
                         (int)(*(ushort *)(&DAT_83cc65a8 + (uint)*(byte *)(param_1 + 1) * 10) + 1));
    *(short *)(param_1 + 0x2e) = (short)iVar2 + 1;
  }
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83cc65aa + (uint)*(byte *)(param_1 + 1) * 10) + 1 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 %
                         (int)(*(ushort *)(&DAT_83cc65aa + (uint)*(byte *)(param_1 + 1) * 10) + 1));
    *(short *)(param_1 + 0x30) = (short)iVar2 + 1;
  }
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    iVar2 = *(ushort *)((int)&DAT_83cc65ac + (uint)*(byte *)(param_1 + 1) * 10) + 1;
    if (iVar2 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 % iVar2);
    *(short *)(param_1 + 0x32) = (short)iVar2 + 1;
  }
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  uVar1 = 0;
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    iVar2 = *(ushort *)((int)&DAT_83cc65ac + (uint)*(byte *)(param_1 + 1) * 10 + 2) + 1;
    if (iVar2 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 % iVar2);
    uVar1 = iVar2 + 1;
    *(short *)(param_1 + 0x34) = (short)uVar1;
  }
  return uVar1;
}
