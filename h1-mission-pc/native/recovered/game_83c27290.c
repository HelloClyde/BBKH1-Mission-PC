#include "recovered.h"

uint game_83c27290(int param_1,short param_2,short param_3,uint param_4,uchar param_5,uint param_6)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;

  uVar5 = param_4 & 0xff;
  if ((*(char *)(param_1 + 0x2e) != '\0') && (*(char *)(param_1 + 0x31) == '\x03')) {
    param_2 = *(short *)(param_1 + 8);
    param_3 = *(short *)(param_1 + 10);
    uVar5 = (uint)*(byte *)(param_1 + 7);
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
  uVar6 = 0x48 / uVar1;
  if (uVar1 == 0) {
    trap(7);
  }
  if (uVar6 < *(byte *)(param_1 + 0x32)) {
    *(char *)(param_1 + 0x32) = (char)uVar6;
  }
  game_83c26810(param_2,param_3,param_1,(uchar)uVar5,0,param_5,'\0',param_6,0);
  uVar1 = (uint)*(byte *)(param_1 + 0x32);
  uVar3 = 0;
  if (0 < (int)(uVar1 - 1) >> 1) {
    do {
      uVar4 = uVar3 + 1;
      uVar1 = uVar4 * *(byte *)(param_1 + 0x36) + uVar5;
      game_83c26810(param_2,param_3,param_1,(char)uVar1 + (char)(uVar1 / 0x48) * -0x48,0,param_5,'\0'
                   ,param_6,0);
      uVar3 = uVar4 & 0xff;
      iVar2 = (uVar5 - uVar4 * *(byte *)(param_1 + 0x36)) + 0x48;
      game_83c26810(param_2,param_3,param_1,(char)iVar2 + (char)(iVar2 / 0x48) * -0x48,0,param_5,'\0'
                   ,param_6,0);
      uVar1 = (uint)*(byte *)(param_1 + 0x32);
    } while ((int)uVar3 < (int)(uVar1 - 1) >> 1);
  }
  if (uVar6 <= uVar1) {
    uVar5 = (uVar6 >> 1) * (uint)*(byte *)(param_1 + 0x36) + uVar5;
    game_83c26810(param_2,param_3,param_1,(char)uVar5 + (char)(uVar5 / 0x48) * -0x48,0,param_5,'\0',
                 param_6,0);
  }
  return 0;
}
