#include "recovered.h"

uint audio_play_sample(uint param_1,int *param_2,uint param_3,uint param_4)

{
  if (param_2 == (int *)0x0) {
    param_3 = 0;
    param_4 = 0;
  }
  else {
    if (*param_2 == 0) {
      return 0;
    }
    if (param_2[1] == 0) {
      return 0;
    }
  }
  (*h1_system->api_5c)(param_1,(uint)param_2,param_3,param_4);
  return 1;
}
