#include "recovered.h"

uint game_83c41ebc(int param_1,int param_2,uint param_3,uchar param_4)

{
  uint *puVar1;
  uchar *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;

  uVar4 = param_3 & 0xffff;
  iVar5 = uVar4 << 2;
  switch(param_4) {
  case '\0':
    iVar5 = uVar4 << 2;
    break;
  case '\x01':
    iVar5 = uVar4 * 4;
    game_83c41fbc(*(int *)(iVar5 + param_2));
    break;
  case '\x02':
    game_83c422c8(*(int *)(uVar4 * 4 + param_2));
    puVar1 = (uint *)(uVar4 * 4 + param_2);
    goto LAB_83c41f18;
  case '\x03':
    iVar5 = *(int *)(uVar4 * 4 + param_2);
    iVar3 = 3;
    goto LAB_83c41f84;
  case '\x04':
    iVar5 = *(int *)(uVar4 * 4 + param_2);
    iVar3 = 4;
    goto LAB_83c41f84;
  case '\x05':
    iVar5 = *(int *)(uVar4 * 4 + param_2);
    iVar3 = 5;
LAB_83c41f84:
    game_83c4251c(iVar5,iVar3);
    puVar1 = (uint *)(uVar4 * 4 + param_2);
    goto LAB_83c41f18;
  }
  puVar1 = (uint *)(iVar5 + param_2);
LAB_83c41f18:
  puVar2 = (uchar *)*puVar1;
  if (puVar2[0x40] == '\0') {
    puVar2 = game_83c510d4(puVar2 + 0x40,(uchar *)(param_1 + 0x28),0xc);
  }
  return (uint)puVar2;
}
