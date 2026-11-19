#include "recovered.h"

uint game_83c2b96c(void)

{
  if (DAT_83c79b14 != 0) {
    (*h1_gui->api_864)(DAT_83c79b14);
    DAT_83c79b14 = 0;
  }
  if (DAT_83c79b18 != 0) {
    (*h1_gui->api_864)(DAT_83c79b18);
    DAT_83c79b18 = 0;
  }
  if (DAT_83c79b1c != 0) {
    (*h1_gui->api_864)(DAT_83c79b1c);
    DAT_83c79b1c = 0;
  }
  if (DAT_83c793b8 != 0) {
    (*h1_gui->api_864)(DAT_83c793b8);
    DAT_83c793b8 = 0;
  }
  if (DAT_83c79464 != 0) {
    (*h1_gui->api_864)(DAT_83c79464);
    DAT_83c79464 = 0;
  }
  DAT_83c79440 = 1;
  return 1;
}
