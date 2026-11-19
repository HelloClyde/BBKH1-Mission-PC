#include "recovered.h"

uint game_83c0d968(uint param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint in_v1;

  uVar1 = 0;
  if (param_3 != 0) {
    if (param_3 == 1) {
      game_83c0cce8(in_v1,'\x03');
      uVar1 = 1;
    }
    else if (param_3 == 2) {
      game_83c0d404(in_v1);
      uVar1 = 1;
    }
    else {
      uVar1 = 1;
    }
  }
  return uVar1;
}
