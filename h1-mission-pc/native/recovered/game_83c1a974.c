#include "recovered.h"

uint game_83c1a974(uchar param_1)

{
  _Alignas(16) byte native_locals[80];
  uint argument0;


  game_83c15d9c((uint)param_1,(uint)(*(undefined1 (*)[56])(native_locals+0)));
  argument0 = (*h1_gui->api_934)((uint)(*(undefined1 (*)[56])(native_locals+0)),0x83c6a72c);
  if (argument0 != 0) {
    (*h1_gui->api_924)(argument0);
  }
  return (uint)(argument0 != 0);
}
