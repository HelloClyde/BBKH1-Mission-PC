#include "recovered.h"

uint title_menu_run(void)

{
  _Alignas(16) byte native_locals[72];
  bool bVar1;
  uint uVar2;
  uint uVar3;


  game_83c3c1cc(0x2711,(*(int (*)[8])(native_locals+0)));
  audio_play_sample(3,(*(int (*)[8])(native_locals+0)),0,1);
  uVar3 = 0xfe;
  bVar1 = true;
  do {
    DAT_83c793ea = 0;
    uVar2 = game_83c173c0();
    if (uVar2 == 2) {
      game_83c1ad88();
    }
    else if ((int)uVar2 < 3) {
      if (uVar2 == 0) {
        uVar2 = game_83c17834();
      }
      else {
        if (uVar2 != 1) goto LAB_83c17308;
        uVar2 = game_83c17878();
      }
      uVar3 = 0;
      if (uVar2 == 1) break;
      uVar3 = 1;
    }
    else if ((uVar2 == 3) || (uVar2 == 0xfe)) {
      uVar3 = 0xfe;
      game_83c178e0();
      bVar1 = false;
    }
LAB_83c17308:
  } while (bVar1);
  audio_play_sample(3,(int *)0x0,0,0);
  (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+0)));
  resource_release(0x2711);
  return uVar3;
}
