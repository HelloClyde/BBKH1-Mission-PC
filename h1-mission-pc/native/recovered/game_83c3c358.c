#include "recovered.h"

uint game_83c3c358(uint *param_1)

{
  if (*param_1 != 0) {
    (*h1_gui->api_864)(*param_1);
    *(undefined1 *)(param_1 + 1) = 0;
    *param_1 = 0;
  }
  return 1;
}
