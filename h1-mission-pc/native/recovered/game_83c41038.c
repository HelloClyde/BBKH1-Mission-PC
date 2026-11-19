#include "recovered.h"

uint game_83c41038(uint param_1,uchar param_2,uchar param_3,uchar param_4,uchar param_5)

{
  ushort *puVar1;
  uint uVar2;

  puVar1 = game_83c50908(param_1,param_2);
  uVar2 = game_83c50984(param_1,(uint)param_2);
  uVar2 = game_83c410c0((int)puVar1,uVar2,param_3,param_4,param_5);
  return uVar2;
}
