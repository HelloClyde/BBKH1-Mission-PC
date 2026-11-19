#include "recovered.h"

uchar * game_83c510d4(uchar *param_1,uchar *param_2,int param_3)

{
  uchar uVar1;
  uchar *puVar2;

  puVar2 = param_1;
  while (param_3 = param_3 + -1, param_3 != -1) {
    uVar1 = *param_2;
    param_2 = param_2 + 1;
    *puVar2 = uVar1;
    puVar2 = puVar2 + 1;
  }
  return param_1;
}
