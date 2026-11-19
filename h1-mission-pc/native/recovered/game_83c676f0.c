#include "recovered.h"

int game_83c676f0(uchar *param_1,uchar *param_2)

{
  uint uVar1;
  uint uVar2;

  do {
    uVar2 = (uint)*param_1;
    param_1 = param_1 + 1;
    uVar1 = (uint)*param_2;
    param_2 = param_2 + 1;
    if (uVar2 == 0) {
      return -uVar1;
    }
  } while (uVar2 == uVar1);
  return uVar2 - uVar1;
}
