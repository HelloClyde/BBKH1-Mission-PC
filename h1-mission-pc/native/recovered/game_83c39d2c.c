#include "recovered.h"

uint game_83c39d2c(int param_1,int *param_2)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;

  iVar4 = *param_2;
  iVar3 = iVar4 + 1;
  *param_2 = iVar3;
  pbVar2 = (byte *)(param_1 + iVar3);
  bVar1 = *pbVar2;
  *param_2 = iVar4 + 2;
  if (bVar1 < 5) {
    pbVar2 = (byte *)game_83c468d0(-0x7c3399e0,(uint)(byte)(bVar1 + 0xb));
  }
  return (uint)pbVar2;
}
