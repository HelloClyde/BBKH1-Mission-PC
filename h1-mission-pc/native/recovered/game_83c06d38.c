#include "recovered.h"

uint game_83c06d38(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;

  iVar6 = (uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1;
  uVar8 = 0;
  if (*(char *)(iVar6 + 0x211) == '\x01') {
    uVar8 = (uint)*(ushort *)(iVar6 + 0x21e);
  }
  uVar7 = (uint)*(short *)(param_1 + 0x24);
  uVar2 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar8);
  uVar3 = game_83c687c0(uVar7);
  if ((int)uVar7 < 0) {
    uVar3 = game_83c681dc(uVar3,DAT_83c79078);
  }
  uVar1 = DAT_83c79084;
  uVar4 = game_83c684a0(uVar3,DAT_83c79084);
  uVar3 = DAT_83c79088;
  uVar5 = game_83c681dc(uVar4,DAT_83c79088);
  uVar4 = DAT_83c7908c;
  uVar5 = game_83c684a0(uVar5,DAT_83c7908c);
  uVar2 = game_83c682b0(uVar2,uVar5);
  iVar6 = game_83c67f30(uVar2);
  *(short *)(param_1 + 0x68) = (short)iVar6;
  uVar8 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar8);
  uVar2 = game_83c687c0(uVar7);
  if ((int)uVar7 < 0) {
    uVar2 = game_83c681dc(uVar2,DAT_83c79078);
  }
  uVar2 = game_83c684a0(uVar2,uVar1);
  uVar2 = game_83c681dc(uVar2,uVar3);
  uVar2 = game_83c684a0(uVar2,uVar4);
  uVar8 = game_83c682b0(uVar8,uVar2);
  uVar8 = game_83c67f30(uVar8);
  *(short *)(param_1 + 0x6a) = (short)uVar8;
  return uVar8;
}
