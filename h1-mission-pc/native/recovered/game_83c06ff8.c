#include "recovered.h"

uint game_83c06ff8(int param_1,uint param_2,uint param_3)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;

  iVar4 = (uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1;
  if (*(char *)(iVar4 + 0x211) == '\x02') {
    if (*(char *)(iVar4 + 0x212) == '\x01') {
      param_3 = (uint)*(ushort *)(iVar4 + 0x21e);
    }
  }
  else {
    param_3 = 0;
  }
  uVar2 = game_83c687c0(*(ushort *)(param_1 + 0x52) + param_3);
  sVar1 = *(short *)(param_1 + 0x24);
  uVar3 = game_83c687c0((int)sVar1);
  if (sVar1 < 0) {
    uVar3 = game_83c681dc(uVar3,DAT_83c79078);
  }
  uVar3 = game_83c684a0(uVar3,DAT_83c79084);
  uVar3 = game_83c684a0(uVar3,DAT_83c7908c);
  uVar2 = game_83c682b0(uVar2,uVar3);
  uVar2 = game_83c67f30(uVar2);
  *(short *)(param_1 + 0x56) = (short)uVar2;
  return uVar2;
}
