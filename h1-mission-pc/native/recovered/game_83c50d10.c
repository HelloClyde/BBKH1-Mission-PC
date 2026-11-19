#include "recovered.h"

char * game_83c50d10(char *param_1,int param_2,int param_3)

{
  char *pcVar1;

  do {
    pcVar1 = param_1;
    param_3 = param_3 + -1;
    if (param_3 < 0) {
      return (char *)0x0;
    }
    param_1 = pcVar1 + 1;
  } while (*pcVar1 != param_2);
  return pcVar1;
}
