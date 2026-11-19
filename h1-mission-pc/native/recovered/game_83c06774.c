#include "recovered.h"

uint game_83c06774(int param_1)

{
  _Alignas(16) byte native_locals[72];
  byte bVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  short sVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;



  *(ushort *)(param_1 + 0x62) = *(ushort *)(param_1 + 0x1c) >> 2;
  uVar16 = 0;
  *(ushort *)(param_1 + 0x60) = *(ushort *)(param_1 + 0x1c) / 6;
  game_83c001a0(param_1);
  iVar13 = (uint)*(byte *)(param_1 + 0x81) * 0x48 + param_1;
  if (*(char *)(iVar13 + 0x211) == '\x01') {
    uVar16 = (uint)*(ushort *)(iVar13 + 0x21e);
  }
  sVar3 = *(short *)(param_1 + 0x24);
  uVar15 = (uint)sVar3;
  uVar9 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar16);
  uVar10 = game_83c687c0(uVar15);
  if ((int)uVar15 < 0) {
    uVar10 = game_83c681dc(uVar10,DAT_83c79078);
  }
  uVar11 = game_83c684a0(uVar10,DAT_83c79084);
  uVar10 = DAT_83c79088;
  uVar12 = game_83c681dc(uVar11,DAT_83c79088);
  uVar11 = DAT_83c7908c;
  uVar12 = game_83c684a0(uVar12,DAT_83c7908c);
  uVar9 = game_83c682b0(uVar9,uVar12);
  iVar13 = game_83c67f30(uVar9);
  *(short *)(param_1 + 0x68) = (short)iVar13;
  uVar16 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar16);
  uVar9 = game_83c687c0(uVar15);
  if ((int)uVar15 < 0) {
    uVar9 = game_83c681dc(uVar9,DAT_83c79078);
  }
  uVar9 = game_83c684a0(uVar9,DAT_83c79084);
  uVar9 = game_83c681dc(uVar9,uVar10);
  uVar9 = game_83c684a0(uVar9,uVar11);
  uVar16 = game_83c682b0(uVar16,uVar9);
  iVar13 = game_83c67f30(uVar16);
  uVar4 = *(ushort *)(param_1 + 0x1e);
  uVar5 = *(ushort *)(param_1 + 0x38);
  bVar1 = *(byte *)(param_1 + 0x81);
  uVar6 = *(ushort *)(param_1 + 0x1c);
  *(short *)(param_1 + 0x6a) = (short)iVar13;
  iVar13 = (uint)bVar1 * 0x48 + param_1;
  *(undefined2 *)(param_1 + 0x50) = 100;
  *(ushort *)(param_1 + 0x4c) = uVar4 + uVar5 * 3 + (uVar6 >> 2);
  *(ushort *)(param_1 + 0x52) = uVar4 / 3;
  *(ushort *)(param_1 + 0x4e) = uVar4;
  if (*(char *)(iVar13 + 0x211) == '\x02') {
    if (*(char *)(iVar13 + 0x212) == '\x01') {
      (*(uint *)(native_locals+0)) = (uint)*(ushort *)(iVar13 + 0x21e);
    }
  }
  else {
    (*(uint *)(native_locals+0)) = 0;
  }
  uVar7 = *(ushort *)(param_1 + 0x52);
  uVar16 = game_83c687c0(uVar7 + (*(uint *)(native_locals+0)));
  sVar2 = *(short *)(param_1 + 0x22);
  sVar8 = *(short *)(param_1 + 0x22);
  uVar9 = game_83c687c0((int)sVar2);
  if (sVar2 < 0) {
    uVar9 = game_83c681dc(uVar9,DAT_83c79078);
  }
  uVar9 = game_83c684a0(uVar9,DAT_83c79090);
  uVar9 = game_83c684a0(uVar9,uVar11);
  uVar16 = game_83c682b0(uVar16,uVar9);
  iVar13 = game_83c67f30(uVar16);
  iVar14 = (uint)bVar1 * 0x48 + param_1;
  *(short *)(param_1 + 0x54) = (short)iVar13;
  if (*(char *)(iVar14 + 0x211) == '\x02') {
    if (*(char *)(iVar14 + 0x212) == '\x01') {
      (*(uint *)(native_locals+8)) = (uint)*(ushort *)(iVar14 + 0x21e);
    }
  }
  else {
    (*(uint *)(native_locals+8)) = 0;
  }
  uVar16 = game_83c687c0(uVar7 + (*(uint *)(native_locals+8)));
  uVar9 = game_83c687c0((int)sVar3);
  if (sVar3 < 0) {
    uVar9 = game_83c681dc(uVar9,DAT_83c79078);
  }
  uVar9 = game_83c684a0(uVar9,DAT_83c79084);
  uVar9 = game_83c684a0(uVar9,uVar11);
  uVar16 = game_83c682b0(uVar16,uVar9);
  iVar13 = game_83c67f30(uVar16);
  *(short *)(param_1 + 0x56) = (short)iVar13;
  *(ushort *)(param_1 + 0x58) = uVar4 / 3;
  uVar16 = game_83c687c0((uint)uVar6);
  uVar9 = game_83c682b0(uVar16,DAT_83c79094);
  uVar16 = DAT_83c79098;
  uVar9 = game_83c682b0(uVar9,DAT_83c79098);
  uVar9 = game_83c681dc(uVar9,DAT_83c7909c);
  uVar10 = game_83c687c0((uint)uVar5);
  uVar10 = game_83c682b0(uVar10,DAT_83c790a0);
  uVar16 = game_83c682b0(uVar10,uVar16);
  uVar16 = game_83c681dc(uVar9,uVar16);
  uVar16 = game_83c67f30(uVar16);
  *(ushort *)(param_1 + 0x70) = (uVar5 >> 1) + sVar3 + 200;
  *(undefined1 *)(param_1 + 0x7f) = 1;
  *(short *)(param_1 + 0x6c) = (short)uVar16;
  *(short *)(param_1 + 0x6e) = sVar8 * 2 + (short)((int)((uint)uVar5 * 3) >> 1) + 200;
  *(undefined1 *)(param_1 + 0x7a) = 0;
  *(undefined1 *)(param_1 + 0x7b) = 1;
  *(undefined1 *)(param_1 + 0x7c) = 1;
  *(undefined1 *)(param_1 + 0x7d) = 1;
  *(undefined1 *)(param_1 + 0x7e) = 1;
  return uVar16;
}
