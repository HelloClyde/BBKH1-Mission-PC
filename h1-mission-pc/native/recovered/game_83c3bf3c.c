#include "recovered.h"

uint game_83c3bf3c(uint param_1,uint param_2,uchar *param_3,char param_4)

{
  char cVar1;
  uint uVar2;
  H1SystemApi_5c *pHVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;

  uVar4 = param_1 & 0xffff;
  cVar1 = (&DAT_83cc8d74)[uVar4 * 8];
  if (cVar1 == '\0') {
    game_83c37b40(0x61,'\x05',uVar4);
    cVar1 = (&DAT_83cc8d74)[uVar4 * 8];
  }
  uVar2 = (uint)((byte)(cVar1 + 2U) < 2);
  if (uVar2 != 0) {
    return uVar2;
  }
  uVar2 = (param_2 & 0xff) + (&DAT_83cc8d70)[uVar4 * 2];
  iVar6 = (param_2 & 0xff) * 0x20;
  if (*(char *)(uVar2 + 0x60) != '\x01') {
    return uVar2;
  }
  piVar5 = (int *)((&DAT_83cc8d70)[uVar4 * 2] + iVar6);
  if (((piVar5 != (int *)0x0) && (*piVar5 != 0)) && (piVar5[1] != 0)) {
    (*h1_system->api_50)((uint)piVar5);
  }
  piVar5 = (int *)((&DAT_83cc8d70)[uVar4 * 2] + iVar6);
  if (piVar5 == (int *)0x0) {
    piVar5 = (int *)0x0;
    uVar4 = 0;
    pHVar3 = h1_system->api_5c;
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    if (*piVar5 == 0) goto LAB_83c3c020;
    uVar4 = 1;
    uVar2 = 0;
    if (piVar5[1] == 0) goto LAB_83c3c020;
    uVar2 = 1;
    pHVar3 = h1_system->api_5c;
  }
  uVar2 = (*pHVar3)((uint)*param_3,(uint)piVar5,uVar4,uVar2);
LAB_83c3c020:
  if (param_4 != '\0') {
    uVar2 = (uint)((byte)(*param_3 + 1) < 8);
    *param_3 = *param_3 + 1;
    if (uVar2 == 0) {
      uVar2 = 3;
      *param_3 = '\x03';
    }
  }
  return uVar2;
}
