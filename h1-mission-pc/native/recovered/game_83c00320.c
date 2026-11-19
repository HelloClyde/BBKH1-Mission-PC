#include "recovered.h"

int game_83c00320(int param_1,int param_2,char param_3)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;

  if (param_3 == '\x01') {
    cVar1 = *(char *)((uint)*(byte *)(param_2 + 0x23) * 0x48 + param_2 + 0x5c);
    if (cVar1 == '\x01') {
      uVar3 = *(ushort *)(param_2 + 0x28);
    }
    else {
      if (cVar1 != '\x02') goto LAB_83c0034c;
      uVar3 = *(ushort *)(param_2 + 0x2a);
    }
    uVar11 = (uint)*(ushort *)(param_2 + 0x14) + (uint)uVar3 & 0xffff;
  }
  else {
LAB_83c0034c:
    uVar11 = (uint)*(ushort *)(param_2 + 0x14);
  }
  uVar6 = (*h1_gui->api_88c)();
  iVar7 = ((uint)*(ushort *)(param_1 + 0x62) - (uint)*(ushort *)(param_1 + 0x60)) + 1;
  if (iVar7 == 0) {
    trap(7);
  }
  iVar7 = game_83c67de0((int)uVar6 % iVar7);
  sVar2 = *(short *)(param_1 + 0x60);
  uVar6 = (*h1_gui->api_88c)();
  iVar8 = ((uint)*(ushort *)(param_1 + 0x66) - (uint)*(ushort *)(param_1 + 100)) + 1;
  if (iVar8 == 0) {
    trap(7);
  }
  iVar8 = game_83c67de0((int)uVar6 % iVar8);
  sVar5 = *(short *)(param_1 + 100);
  uVar6 = (*h1_gui->api_88c)();
  iVar9 = ((uint)*(ushort *)(param_1 + 0x6a) - (uint)*(ushort *)(param_1 + 0x68)) + 1;
  if (iVar9 == 0) {
    trap(7);
  }
  iVar9 = game_83c67de0((int)uVar6 % iVar9);
  sVar4 = (short)uVar11;
  if (param_3 == '\x01') {
    cVar1 = *(char *)((uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1 + 0x210);
    sVar5 = (sVar5 + (short)iVar8) - sVar4;
    if ((cVar1 == '\x01') ||
       (sVar5 = (*(short *)(param_1 + 0x68) + (short)iVar9) - sVar4, cVar1 == '\x02'))
    goto LAB_83c00444;
  }
  sVar5 = (sVar2 + (short)iVar7) - sVar4;
LAB_83c00444:
  uVar10 = (uint)DAT_83cc66a3;
  iVar8 = (int)sVar5;
  uVar6 = game_83c67e00();
  iVar7 = game_83c67de0((int)uVar6 % 100);
  if (iVar7 < (int)uVar10) {
    iVar7 = (iVar8 + uVar11) * 0x10000;
  }
  else {
    uVar6 = (uint)DAT_83cc66a4;
    uVar11 = game_83c67e00();
    iVar9 = game_83c67de0((int)uVar11 % 100);
    iVar7 = iVar8 << 0x11;
    if ((int)uVar6 <= iVar9) {
      if (-1 < iVar8) {
        return iVar8;
      }
      return 0;
    }
  }
  iVar7 = iVar7 >> 0x10;
  if (iVar7 < 0) {
    iVar7 = 0;
  }
  return iVar7;
}
