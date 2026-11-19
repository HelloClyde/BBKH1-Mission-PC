#include "recovered.h"

uint game_83c49000(uint param_1,ushort param_2,uchar param_3)

{
  ushort *argument0;
  uint uVar1;

  argument0 = (ushort *)(*h1_gui->api_860)(0x6e);
  uVar1 = 0;
  if (argument0 != (ushort *)0x0) {
    game_83c510ac((uchar *)argument0,'\0',0x6e);
    uVar1 = game_83c1df28(argument0,(uint)param_2);
    if ((uVar1 == 0) || (uVar1 = game_83c490d8(param_1,argument0,(uint)param_3), uVar1 == 0)) {
      (*h1_gui->api_864)((uint)argument0);
      uVar1 = 0;
    }
    else {
      (*h1_gui->api_864)((uint)argument0);
      uVar1 = 1;
    }
  }
  return uVar1;
}
