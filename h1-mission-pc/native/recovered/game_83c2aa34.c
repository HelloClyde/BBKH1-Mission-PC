#include "recovered.h"

uint game_83c2aa34(int param_1,uint param_2)

{
  short sVar1;
  uint uVar2;
  int iVar3;

  uVar2 = param_2 & 0xffff;
  iVar3 = *(int *)(param_1 + 0x1c);
  sVar1 = (&DAT_83cc667a)[uVar2 * 0x3ec] + *(short *)(iVar3 + 0x1a);
  (&DAT_83cc667a)[uVar2 * 0x3ec] = sVar1;
  if ((ushort)(&DAT_83cc668c)[uVar2 * 0x3ec] < (ushort)(sVar1 + *(short *)(iVar3 + 0x1a))) {
    (&DAT_83cc667a)[uVar2 * 0x3ec] = (&DAT_83cc668c)[uVar2 * 0x3ec];
  }
  return 1;
}
