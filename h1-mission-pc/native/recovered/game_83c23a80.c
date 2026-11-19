#include "recovered.h"

uint game_83c23a80(void)

{
  uint in_v0;

  DAT_83cc1060 = 0;
  DAT_83cc1062 = 0;
  DAT_83cc1064 = 0;
  DAT_83cc1066 = 0;
  DAT_83c79446 = 0;
  DAT_83c7944e = 0;
  if (DAT_83c79418 != 0) {
    in_v0 = (*h1_gui->api_864)(DAT_83c79418);
  }
  DAT_83c79418 = 0;
  if (DAT_83c793d4 != 0) {
    in_v0 = (*h1_gui->api_864)(DAT_83c793d4);
  }
  DAT_83c793d4 = 0;
  if (DAT_83c79410 != 0) {
    in_v0 = (*h1_gui->api_864)(DAT_83c79410);
  }
  DAT_83c79410 = 0;
  if (DAT_83cc1068 != 0) {
    in_v0 = (*h1_gui->api_864)(DAT_83cc1068);
  }
  DAT_83cc1068 = 0;
  if (DAT_83cc106c != 0) {
    in_v0 = (*h1_gui->api_864)(DAT_83cc106c);
  }
  DAT_83cc106c = 0;
  return in_v0;
}
