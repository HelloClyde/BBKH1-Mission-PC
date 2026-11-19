#include "recovered.h"

uint game_83c34aa4(uchar param_1)

{
  _Alignas(16) byte native_locals[80];
  uint uVar1;
  uint argument0;


  uVar1 = game_83c16450();
  if (uVar1 == 0) {
    game_83c13910(0x83c6bed8,100,0);
    uVar1 = 0;
  }
  else {
    game_83c15d9c((uint)param_1,(uint)(*(undefined1 (*)[56])(native_locals+0)));
    argument0 = (*h1_gui->api_934)((uint)(*(undefined1 (*)[56])(native_locals+0)),0x83c6bef0);
    uVar1 = 0;
    if (argument0 != 0) {
      game_83c32fb0(argument0);
      (*h1_gui->api_924)(argument0);
      uVar1 = 1;
    }
  }
  return uVar1;
}
