#include "recovered.h"

uint game_83c2a638(short *param_1)

{
  _Alignas(16) byte native_locals[48];
  byte bVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;



  iVar6 = 0;
  iVar7 = 0;
  if (*(char *)((int)param_1 + 0x1b) == '\x01') {
    iVar6 = *(int *)(param_1 + 0x12);
LAB_83c2a834:
    if (iVar6 == 0) goto LAB_83c2a674;
    sVar2 = *(short *)(iVar6 + 0xb2);
  }
  else {
    if (*(char *)((int)param_1 + 0x1b) == '\x02') {
      iVar7 = *(int *)(param_1 + 0x12);
      goto LAB_83c2a834;
    }
LAB_83c2a674:
    sVar2 = *(short *)(iVar7 + 0x44);
  }
  uVar3 = game_83c2dd50(sVar2);
  if (uVar3 == 0) {
    return 0;
  }
  uVar4 = game_83c2dd50(*(short *)(*(int *)(param_1 + 0xe) + 0x44));
  if (uVar4 == 0) {
    return 0;
  }
  bVar1 = *(byte *)(*(int *)(param_1 + 0xe) + 0x2d);
  if (bVar1 != 2) {
    if (bVar1 < 3) {
      if (bVar1 == 1) {
        if (iVar6 == 0) {
          param_1[1] = *(short *)(iVar7 + 0x40);
          sVar2 = (*(short *)(iVar7 + 0x42) - *(short *)(uVar3 + 2)) + -0x14;
        }
        else {
          param_1[1] = *(short *)(iVar6 + 0xae);
          sVar2 = *(short *)(iVar6 + 0xb0) - *(short *)(uVar3 + 2);
        }
        param_1[2] = sVar2;
      }
      goto LAB_83c2a6c8;
    }
    if (bVar1 != 3) goto LAB_83c2a6c8;
  }
  if (iVar6 == 0) {
    param_1[1] = *(short *)(iVar7 + 0x40);
    sVar2 = *(short *)(iVar7 + 0x42);
  }
  else {
    param_1[1] = *(short *)(iVar6 + 0xae);
    sVar2 = *(short *)(iVar6 + 0xb0);
  }
  param_1[2] = sVar2;
LAB_83c2a6c8:
  game_83c2c240(param_1[1],param_1[2],&(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2)));
  game_83c21d20(*param_1);
  uVar3 = game_83c2dd50(*(short *)(*(int *)(param_1 + 0xe) + 0x44));
  iVar5 = game_83c23ca0('\x04',(*(ushort *)(native_locals+0)),(*(ushort (*)[3])(native_locals+2))[0],uVar3,(uint)param_1);
  *param_1 = (short)iVar5;
  if (2 < (byte)(*(char *)(*(int *)(param_1 + 0xe) + 0xd) - 1U)) {
    uVar3 = (uint)*(byte *)(*(int *)(param_1 + 0xe) + 0x3d);
    if (uVar3 != 0) {
      if (uVar3 == 0) {
        trap(7);
      }
      if ((uint)*(byte *)(param_1 + 9) % uVar3 != 0) {
        return 0;
      }
    }
    if (*(char *)((int)param_1 + 0x15) == '\0') {
      return 0;
    }
    *(undefined1 *)((int)param_1 + 0x15) = 0;
  }
  uVar3 = 0;
  if (*(char *)((int)param_1 + 0x13) != '\x03') {
    if (iVar6 == 0) {
      iVar6 = 0;
    }
    else {
      iVar7 = 0;
    }
    uVar3 = game_83c2ab0c((int)param_1,iVar6,iVar7);
  }
  return uVar3;
}
