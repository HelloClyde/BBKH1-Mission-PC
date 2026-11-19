#include "recovered.h"

int game_83c005a8(int param_1,int param_2,char param_3)

{
  char cVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;

  uVar5 = (uint)DAT_83cc66a5;
  uVar3 = game_83c67e00();
  iVar4 = game_83c67de0((int)uVar3 % 100);
  if (iVar4 < (int)uVar5) {
    return 0;
  }
  if (param_3 == '\x02') {
    cVar1 = *(char *)((uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1 + 0x210);
    if (cVar1 == '\x01') {
      uVar2 = *(ushort *)(param_1 + 0x54);
    }
    else {
      if (cVar1 != '\x02') goto LAB_83c0062c;
      uVar2 = *(ushort *)(param_1 + 0x56);
    }
    uVar3 = (uint)*(ushort *)(param_1 + 0x52) + (uint)uVar2 & 0xffff;
  }
  else {
LAB_83c0062c:
    uVar3 = (uint)*(ushort *)(param_1 + 0x52);
  }
  if (param_3 == '\x02') {
    cVar1 = *(char *)((uint)*(byte *)(param_2 + 0x23) * 0x48 + param_2 + 0x5c);
    if (cVar1 == '\x01') {
      uVar2 = *(ushort *)(param_2 + 0x24);
    }
    else {
      if (cVar1 != '\x02') goto LAB_83c0063c;
      uVar2 = *(ushort *)(param_2 + 0x2a);
    }
    uVar5 = (uint)*(ushort *)(param_2 + 0xc) + (uint)uVar2;
  }
  else {
LAB_83c0063c:
    uVar5 = (uint)*(ushort *)(param_2 + 0xc);
  }
  uVar6 = (uint)DAT_83cc66a6;
  iVar7 = (int)((uVar5 - (uVar3 >> 1)) * 0x10000) >> 0x10;
  uVar5 = game_83c67e00();
  iVar4 = game_83c67de0((int)uVar5 % 100);
  if (iVar4 < (int)uVar6) {
    iVar4 = (int)((iVar7 - (uVar3 >> 1)) * 0x10000) >> 0x10;
    if (iVar4 < 0) {
      iVar4 = 0;
    }
  }
  else {
    iVar4 = 0;
    if (-1 < iVar7) {
      iVar4 = iVar7;
    }
  }
  return iVar4;
}
