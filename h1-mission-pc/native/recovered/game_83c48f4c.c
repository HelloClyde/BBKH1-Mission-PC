#include "recovered.h"

uint game_83c48f4c(uint param_1,ushort *param_2,uchar param_3)

{
  uint uVar1;
  uint uVar2;
  uint unaff_s3;

  uVar1 = game_83c4b0a4(param_1,*param_2,param_3);
  uVar2 = 0;
  if (1 < (uVar1 + 2 & 0xffff)) {
    if ((char)param_2[2] == '\x01') {
      unaff_s3 = game_83c4b2f0(param_1,(ushort)uVar1,param_2,param_3);
    }
    else if ((char)param_2[2] == '\x02') {
      unaff_s3 = game_83c4b47c(param_1,(ushort)uVar1,param_2,param_3);
    }
    uVar2 = (uint)(unaff_s3 != 0);
  }
  return uVar2;
}
