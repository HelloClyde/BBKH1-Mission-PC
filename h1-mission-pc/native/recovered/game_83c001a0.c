#include "recovered.h"

uint game_83c001a0(int param_1)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint unaff_s1;
  uint uVar4;
  uint uVar5;

  iVar3 = (uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1;
  uVar4 = 0;
  if (*(char *)(iVar3 + 0x211) == '\x01') {
    unaff_s1 = (uint)*(byte *)(iVar3 + 0x222);
    uVar4 = (uint)*(ushort *)(iVar3 + 0x21e);
  }
  uVar1 = *(ushort *)(param_1 + 0x22);
  if (unaff_s1 == 0) {
    uVar5 = (uint)*(ushort *)(param_1 + 0x60);
  }
  else {
    if (unaff_s1 == 0) {
      trap(7);
    }
    uVar5 = (int)(uint)*(ushort *)(param_1 + 0x60) / (int)unaff_s1;
  }
  uVar5 = game_83c687c0(uVar5);
  uVar2 = game_83c687c0((int)(short)uVar1);
  if ((short)uVar1 < 0) {
    uVar2 = game_83c681dc(uVar2,DAT_83c79078);
  }
  uVar2 = game_83c684a0(uVar2,DAT_83c7907c);
  uVar5 = game_83c681dc(uVar5,uVar2);
  uVar2 = game_83c687c0(uVar4);
  uVar5 = game_83c681dc(uVar5,uVar2);
  iVar3 = game_83c67f30(uVar5);
  *(short *)(param_1 + 100) = (short)iVar3;
  if (unaff_s1 == 0) {
    uVar5 = (uint)*(ushort *)(param_1 + 0x62);
  }
  else {
    if (unaff_s1 == 0) {
      trap(7);
    }
    uVar5 = (int)(uint)*(ushort *)(param_1 + 0x62) / (int)unaff_s1;
  }
  uVar5 = game_83c687c0(uVar5 + (uVar1 >> 2));
  uVar4 = game_83c687c0(uVar4);
  uVar4 = game_83c682b0(uVar4,DAT_83c79080);
  uVar4 = game_83c681dc(uVar5,uVar4);
  uVar4 = game_83c67f30(uVar4);
  *(short *)(param_1 + 0x66) = (short)uVar4;
  return uVar4;
}
