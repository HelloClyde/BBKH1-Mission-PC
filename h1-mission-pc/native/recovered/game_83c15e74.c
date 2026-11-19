#include "recovered.h"

int game_83c15e74(uchar *param_1)

{
  return ((uint)param_1[3] * 0x100 + (uint)param_1[2]) * 0x10000 +
         (uint)param_1[1] * 0x100 + (uint)*param_1;
}
