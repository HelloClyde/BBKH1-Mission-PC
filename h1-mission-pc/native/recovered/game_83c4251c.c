#include "recovered.h"

uint game_83c4251c(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;

  uVar1 = game_83c67e00();
  uVar4 = param_2 - 3U & 0xff;
  iVar2 = game_83c67de0((int)uVar1 % 6);
  *(short *)(param_1 + 0x20) = (short)iVar2 + 1;
  uVar1 = game_83c67e00();
  iVar2 = uVar4 * 0x1a;
  if ((ushort)(&DAT_83c7e7e0)[uVar4 * 0xd] + 1 == 0) {
    trap(7);
  }
  iVar3 = game_83c67de0((int)uVar1 % (int)((ushort)(&DAT_83c7e7e0)[uVar4 * 0xd] + 1));
  *(short *)(param_1 + 0x22) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  if (*(ushort *)(&DAT_83c7e7e2 + iVar2) + 1 == 0) {
    trap(7);
  }
  iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7e2 + iVar2) + 1));
  *(short *)(param_1 + 0x24) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  if (*(ushort *)(&DAT_83c7e7e4 + iVar2) + 1 == 0) {
    trap(7);
  }
  iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7e4 + iVar2) + 1));
  *(short *)(param_1 + 0x26) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  if (*(ushort *)(&DAT_83c7e7e6 + iVar2) + 1 == 0) {
    trap(7);
  }
  iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7e6 + iVar2) + 1));
  *(short *)(param_1 + 0x28) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 3);
  *(short *)(param_1 + 0x2a) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  if (*(ushort *)(&DAT_83c7e7e8 + iVar2) + 1 == 0) {
    trap(7);
  }
  iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7e8 + iVar2) + 1));
  *(short *)(param_1 + 0x2c) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7ea + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7ea + iVar2) + 1));
    *(short *)(param_1 + 0x2e) = (short)iVar3 + 1;
  }
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7ec + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7ec + iVar2) + 1));
    *(short *)(param_1 + 0x30) = (short)iVar3 + 1;
  }
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7ee + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7ee + iVar2) + 1));
    *(short *)(param_1 + 0x32) = (short)iVar3 + 1;
  }
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7f0 + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7f0 + iVar2) + 1));
    *(short *)(param_1 + 0x34) = (short)iVar3 + 1;
  }
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 3);
  *(short *)(param_1 + 0x36) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  if (*(ushort *)(&DAT_83c7e7f2 + iVar2) + 1 == 0) {
    trap(7);
  }
  iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7f2 + iVar2) + 1));
  *(short *)(param_1 + 0x38) = (short)iVar3 + 1;
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7f4 + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7f4 + iVar2) + 1));
    *(short *)(param_1 + 0x3a) = (short)iVar3 + 1;
  }
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7f6 + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar3 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7f6 + iVar2) + 1));
    *(short *)(param_1 + 0x3c) = (short)iVar3 + 1;
  }
  uVar1 = game_83c67e00();
  iVar3 = game_83c67de0((int)uVar1 % 100);
  uVar1 = 0;
  if (iVar3 < 0x32) {
    uVar1 = game_83c67e00();
    if (*(ushort *)(&DAT_83c7e7f8 + iVar2) + 1 == 0) {
      trap(7);
    }
    iVar2 = game_83c67de0((int)uVar1 % (int)(*(ushort *)(&DAT_83c7e7f8 + iVar2) + 1));
    uVar1 = iVar2 + 1;
    *(short *)(param_1 + 0x3e) = (short)uVar1;
  }
  return uVar1;
}
