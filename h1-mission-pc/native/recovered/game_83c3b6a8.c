#include "recovered.h"

uint game_83c3b6a8(void)

{
  DAT_83c793c0 = (*h1_gui->api_860)(400);
  if (DAT_83c793c0 == 0) {
    DAT_83c793ea = 2;
  }
  return (uint)(DAT_83c793c0 != 0);
}
