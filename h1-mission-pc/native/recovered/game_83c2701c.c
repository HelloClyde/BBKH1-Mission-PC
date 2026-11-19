#include "recovered.h"

uint game_83c2701c(int param_1,short param_2,short param_3,uint param_4,uchar param_5,uint param_6)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;

  uVar3 = param_4 & 0xff;
  if ((*(char *)(param_1 + 0x2e) != '\0') && (*(char *)(param_1 + 0x31) == '\x03')) {
    param_2 = *(short *)(param_1 + 8);
    param_3 = *(short *)(param_1 + 10);
    uVar3 = (uint)*(byte *)(param_1 + 7);
  }
  uVar1 = (uint)*(byte *)(param_1 + 0x36);
  if (0x48 < uVar1) {
    *(undefined1 *)(param_1 + 0x36) = 0x48;
    uVar1 = 0x48;
  }
  if (uVar1 == 0) {
    *(undefined1 *)(param_1 + 0x36) = 2;
    uVar1 = 2;
  }
  uVar4 = 0x48 / uVar1;
  if (uVar1 == 0) {
    trap(7);
  }
  if (uVar4 < *(byte *)(param_1 + 0x32)) {
    *(char *)(param_1 + 0x32) = (char)uVar4;
  }
  game_83c2813c(param_2,param_3,param_1,uVar3,param_5,param_6);
  uVar1 = (uint)*(byte *)(param_1 + 0x32);
  uVar2 = 0;
  if (0 < (int)(uVar1 - 1) >> 1) {
    do {
      uVar1 = uVar2 + 1;
      game_83c2813c(param_2,param_3,param_1,(uVar1 * *(byte *)(param_1 + 0x36) + uVar3) % 0x48,
                   param_5,param_6);
      uVar2 = uVar1 & 0xff;
      game_83c2813c(param_2,param_3,param_1,
                   (int)((uVar3 - uVar1 * *(byte *)(param_1 + 0x36)) + 0x48) % 0x48 & 0xff,param_5,
                   param_6);
      uVar1 = (uint)*(byte *)(param_1 + 0x32);
    } while ((int)uVar2 < (int)(uVar1 - 1) >> 1);
  }
  if (uVar4 <= uVar1) {
    game_83c2813c(param_2,param_3,param_1,
                 ((uVar4 >> 1) * (uint)*(byte *)(param_1 + 0x36) + uVar3) % 0x48,param_5,param_6);
  }
  return 0;
}
