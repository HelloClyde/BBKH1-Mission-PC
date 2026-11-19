#include "recovered.h"

uint game_83c17878(void)

{
  _Alignas(16) byte native_locals[88];
  uint uVar1;
  uint uVar2;


  do {
    uVar1 = game_83c1a054();
    if (uVar1 == 0) {
      return 0;
    }
    game_83c15d9c(uVar1,(uint)(*(undefined1 (*)[56])(native_locals+0)));
    uVar2 = game_83c33854((uint)(*(undefined1 (*)[56])(native_locals+0)));
  } while (uVar2 != 1);
  DAT_83c79438 = (char)uVar1;
  return 1;
}
