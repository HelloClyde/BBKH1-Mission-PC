#include "recovered.h"

uint game_83c1a9d8(char *param_1,uint param_2)

{
  uint argument3;
  uint uVar1;

  argument3 = (*h1_gui->api_934)((uint)param_1,0x83c6a72c);
  uVar1 = 0;
  if (argument3 != 0) {
    game_83c510ac((uchar *)param_1,'\0',0x10);
    (*h1_gui->api_940)((uint)param_1,0x10,1,argument3);
    if ((*param_1 != 'V') ||
       ((((uVar1 = 0x1c, param_1[1] == 'E' && (param_1[2] == 'R')) && (param_1[3] == 'S')) &&
        (((param_1[4] == 'I' && (param_1[5] == 'O')) && (uVar1 = 0x2c, param_1[6] != 'N')))))) {
      uVar1 = 0x1c;
    }
    (*h1_gui->api_944)(argument3,uVar1,0);
    (*h1_gui->api_940)(param_2,0x1c,1,argument3);
    game_83c349c0(param_2,0x1c);
    (*h1_gui->api_924)(argument3);
    uVar1 = 1;
  }
  return uVar1;
}
