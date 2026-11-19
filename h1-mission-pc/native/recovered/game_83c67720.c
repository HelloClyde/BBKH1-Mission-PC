#include "recovered.h"

int game_83c67720(uchar *param_1,uchar *param_2,uint param_3)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;

  if (0xf < (int)param_3) {
    while (((uint)param_2 & 3) != 0) {
      bVar1 = *param_1;
      uVar3 = *(uint *)param_2;
      param_1 = param_1 + 1;
      param_2 = (uchar *)((int)param_2 + 1);
      iVar4 = (uint)bVar1 - (uint)(byte)uVar3;
      if (iVar4 != 0) {
        return iVar4;
      }
      param_3 = param_3 - 1;
    }
    if (((uint)param_1 & 3) == 0) {
      iVar4 = game_83c67818((int *)param_1,(int *)param_2,param_3 >> 2);
    }
    else {
      iVar4 = game_83c679d4((uint)param_1,(uint *)param_2,param_3 >> 2);
    }
    if (iVar4 != 0) {
      return iVar4;
    }
    param_1 = param_1 + (param_3 & 0xfffffffc);
    param_2 = (uchar *)((int)param_2 + (param_3 & 0xfffffffc));
    param_3 = param_3 & 3;
  }
  while( true ) {
    if (param_3 == 0) {
      return 0;
    }
    bVar1 = *param_1;
    bVar2 = *param_2;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    if ((uint)bVar1 - (uint)bVar2 != 0) break;
    param_3 = param_3 - 1;
  }
  return (uint)bVar1 - (uint)bVar2;
}
