#include "recovered.h"

uint game_83c3fc5c(uint param_1,uchar param_2,uint param_3,ushort param_4,uchar param_5)

{
  uint uVar1;
  uint uVar2;
  uint unaff_s5;

  uVar1 = game_83c40bc0((char *)param_3);
  uVar2 = 0;
  if (uVar1 != 0) {
    if (param_5 == '\x02') {
      uVar2 = game_83c400d4(param_1,param_2,param_3,param_4);
    }
    else {
      uVar2 = unaff_s5;
      if (param_5 < 3) {
        if (param_5 == '\x01') {
          uVar2 = game_83c3fd44(param_1,param_2,param_3,param_4);
        }
      }
      else if (param_5 == '\x03') {
        uVar2 = game_83c403ac(param_1,param_2,param_3,param_4);
      }
    }
  }
  return uVar2;
}
