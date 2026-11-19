#include "recovered.h"

uint game_83c4b2f0(int param_1,ushort param_2,ushort *param_3,uchar param_4)

{
  byte bVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;

  uVar3 = game_83c4b794(param_1,(uint)param_3);
  uVar4 = 0;
  if (uVar3 != 0) {
    bVar1 = *(byte *)((int)param_3 + 5);
    iVar5 = (uint)bVar1 * 2 + param_1;
    sVar2 = *(short *)(iVar5 + 6);
    if ((sVar2 != 0) && (uVar3 = game_83c4b3dc(param_1,sVar2), uVar3 == 0)) {
      return 0;
    }
    *(ushort *)(iVar5 + 6) = *param_3;
    game_83c013b0(param_1,bVar1 - 1,'\x01');
    uVar3 = game_83c4ad94(param_1,param_2,*param_3,(uint)param_4,1);
    uVar4 = 0;
    if (uVar3 != 0) {
      uVar4 = 1;
    }
  }
  return uVar4;
}
