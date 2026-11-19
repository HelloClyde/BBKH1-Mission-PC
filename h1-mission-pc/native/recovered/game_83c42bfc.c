#include "recovered.h"

uint game_83c42bfc(int param_1,uint param_2)

{
  uint uVar1;
  byte *pbVar2;

  pbVar2 = (byte *)(param_1 + ((param_2 & 0xffff) >> 3));
  uVar1 = ~(1 << (param_2 & 7));
  *pbVar2 = *pbVar2 & (byte)uVar1;
  return uVar1;
}
