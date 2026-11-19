#include "recovered.h"

uint game_83c41298(uint param_1,uchar param_2,uint param_3,ushort param_4,uchar param_5)

{
  uint uVar1;
  uint uVar2;

  uVar1 = game_83c42ac4((short *)param_3,param_5);
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = 1;
    switch(param_5) {
    case '\x01':
      game_83c413b0(param_1,param_2,param_3,param_4);
    case '\0':
      uVar2 = 1;
      break;
    case '\x02':
      game_83c4154c(param_1,param_2,param_3,param_4);
      uVar2 = 1;
      break;
    case '\x03':
      game_83c416f4(param_1,param_2,param_3,param_4);
      uVar2 = 1;
      break;
    case '\x04':
      game_83c41888(param_1,param_2,param_3,param_4);
      uVar2 = 1;
      break;
    case '\x05':
      game_83c41a24(param_1,param_2,param_3,param_4);
      uVar2 = 1;
    }
  }
  return uVar2;
}
