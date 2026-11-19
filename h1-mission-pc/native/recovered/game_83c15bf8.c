#include "recovered.h"

uint game_83c15bf8(void)

{
  uint uVar1;

  audio_play_sample(0,(int *)0x0,0,0);
  audio_play_sample(1,(int *)0x0,0,0);
  audio_play_sample(2,(int *)0x0,0,0);
  audio_play_sample(3,(int *)0x0,0,0);
  audio_play_sample(4,(int *)0x0,0,0);
  audio_play_sample(5,(int *)0x0,0,0);
  audio_play_sample(6,(int *)0x0,0,0);
  audio_play_sample(7,(int *)0x0,0,0);
  (*h1_system->api_64)();
  resources_release_all();
  game_83c1de98();
  uVar1 = game_83c3c5f0();
  return uVar1;
}
