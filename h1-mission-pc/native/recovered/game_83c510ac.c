#include "recovered.h"

uchar * game_83c510ac(uchar *param_1,uchar param_2,int param_3)

{
  uchar *puVar1;

  puVar1 = param_1;
  while (param_3 = param_3 + -1, param_3 != -1) {
    *puVar1 = param_2;
    puVar1 = puVar1 + 1;
  }
  return param_1;
}
