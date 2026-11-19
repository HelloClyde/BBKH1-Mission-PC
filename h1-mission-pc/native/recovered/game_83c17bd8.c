#include "recovered.h"

uint game_83c17bd8(void)

{
  uint uVar1;
  int iVar2;

  if (DAT_83caa891 == '\0') {
    DAT_83caa891 = '\x01';
    audio_play_sample(0,&DAT_83caa870,0,1);
  }
  if ((uint)DAT_83c79454 % 1000 == 0) {
    if ((&DAT_83cafca0)[(uint)DAT_83c794e0 * 0x24] == '\x01') {
      uVar1 = game_83c67e00();
      iVar2 = game_83c67de0((int)uVar1 % 100);
      if (0x1d < iVar2) {
        uVar1 = game_83c67e00();
        uVar1 = game_83c67de0((int)uVar1 % 3 + 1);
        audio_play_sample(1,&DAT_83cafc80 + (uint)DAT_83c794e0 * 9,uVar1,1);
      }
    }
    uVar1 = game_83c67e00();
    iVar2 = game_83c67de0((int)uVar1 % 5);
    DAT_83c794e0 = (byte)iVar2;
  }
  return 1;
}
