#include "recovered.h"

uint game_83c16e00(void)

{
  uint argument0;
  uint uVar1;

  uVar1 = 0;
  (*h1_system->api_40)((int)DAT_83c79430);
  audio_play_sample(0,(int *)0x0,0,0);
  audio_play_sample(1,(int *)0x0,0,0);
  audio_play_sample(2,(int *)0x0,0,0);
  audio_play_sample(3,(int *)0x0,0,0);
  audio_play_sample(4,(int *)0x0,0,0);
  audio_play_sample(5,(int *)0x0,0,0);
  audio_play_sample(6,(int *)0x0,0,0);
  audio_play_sample(7,(int *)0x0,0,0);
  (*h1_system->api_64)();
  (*h1_system->api_68)();
  game_83c3c5f0();
  (*h1_system->api_40)((int)DAT_83c79430);
  (*h1_gui->api_894)(1);
  game_83c2b96c();
  game_83c2dcbc();
  resources_release_all();
  game_83c23a80();
  game_83c3b6f4();
  do {
    argument0 = (&DAT_83cc5920)[uVar1];
    if (argument0 != 0) {
      (*h1_gui->api_864)(argument0);
      (&DAT_83cc5920)[uVar1] = 0;
    }
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 800);
  if (DAT_83cc65ac != 0) {
    (*h1_gui->api_864)(DAT_83cc65ac);
    DAT_83cc65ac = 0;
  }
  if (DAT_83cbe7b0 != 0) {
    (*h1_gui->api_864)(DAT_83cbe7b0);
    DAT_83cbe7b0 = 0;
  }
  if (DAT_83c793f0 != 0) {
    (*h1_gui->api_89c)(DAT_83c793f0);
  }
  game_83c1de98();
  if (DAT_83c7949c != 0) {
    (*h1_gui->api_89c)(DAT_83c7949c);
  }
  if (DAT_83c79448 != 0) {
    (*h1_gui->api_89c)(DAT_83c79448);
  }
  game_83c1d794();
  game_83c1d8cc();
  return 1;
}
