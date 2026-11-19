#include "recovered.h"

uint game_83c1d7e8(uint param_1)

{
  int in_v1;

  (**(code **)(in_v1 + 0x944))(DAT_83c7946c,(param_1 & 0xffff) * 0xc + -0xc,0);
  (*h1_gui->api_940)(0x83cc1070,0xc,1,DAT_83c7946c);
  return 1;
}
