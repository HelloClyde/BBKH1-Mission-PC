#include "recovered.h"

uint game_83c3e72c(uint param_1,uint param_2)

{
  uint uVar1;
  int in_v1;

  if (in_v1 != 0) {
    (*h1_gui->api_8f8)(0,0);
  }
  if (DAT_83c794ac == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = (*h1_gui->api_8f8)(DAT_83c794ac,param_2);
  }
  return uVar1;
}
