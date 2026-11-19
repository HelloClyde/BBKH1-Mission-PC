#include "recovered.h"

uint game_83c422c8(int param_1)

{
  uint uVar1;
  int iVar2;

  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 3);
  *(short *)(param_1 + 0x36) = (short)iVar2 + 1;
  uVar1 = game_83c67e00();
  if (*(ushort *)(&DAT_83cdf788 + (uint)*(byte *)(param_1 + 1) * 8) + 1 == 0) {
    trap(7);
  }
  iVar2 = game_83c67de0((int)uVar1 %
                       (int)(*(ushort *)(&DAT_83cdf788 + (uint)*(byte *)(param_1 + 1) * 8) + 1));
  *(short *)(param_1 + 0x38) = (short)iVar2 + 1;
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83cdf78a + (uint)*(byte *)(param_1 + 1) * 8) + 1 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 %
                         (int)(*(ushort *)(&DAT_83cdf78a + (uint)*(byte *)(param_1 + 1) * 8) + 1));
    *(short *)(param_1 + 0x3a) = (short)iVar2 + 1;
  }
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83cdf78c + (uint)*(byte *)(param_1 + 1) * 8) + 1 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 %
                         (int)(*(ushort *)(&DAT_83cdf78c + (uint)*(byte *)(param_1 + 1) * 8) + 1));
    *(short *)(param_1 + 0x3c) = (short)iVar2 + 1;
  }
  uVar1 = game_83c67e00();
  iVar2 = game_83c67de0((int)uVar1 % 100);
  uVar1 = 0;
  if (iVar2 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83cdf78e + (uint)*(byte *)(param_1 + 1) * 8) + 1 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 %
                         (int)(*(ushort *)(&DAT_83cdf78e + (uint)*(byte *)(param_1 + 1) * 8) + 1));
    uVar1 = iVar2 + 1;
    *(short *)(param_1 + 0x3e) = (short)uVar1;
  }
  return uVar1;
}
