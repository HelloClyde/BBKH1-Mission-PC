#include "recovered.h"

uchar game_83c19fd0(void)

{
  _Alignas(16) byte native_locals[280];
  uint argument0;
  uint uVar1;


  uVar1 = 1;
  do {
    game_83c15d9c(uVar1,(uint)(*(undefined1 (*)[256])(native_locals+0)));
    argument0 = (*h1_gui->api_934)((uint)(*(undefined1 (*)[256])(native_locals+0)),0x83c6a72c);
    if (argument0 == 0) {
      return (uchar)uVar1;
    }
    (*h1_gui->api_924)(argument0);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0xd);
  return '\0';
}
