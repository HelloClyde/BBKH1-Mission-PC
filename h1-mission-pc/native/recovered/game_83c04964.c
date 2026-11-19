#include "recovered.h"

uint game_83c04964(int param_1,uchar param_2)

{
  _Alignas(16) byte native_locals[68];
  short sVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  ushort *argument0;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;



  argument0 = (ushort *)(*h1_gui->api_860)(0x6e);
  uVar8 = 0;
  if (argument0 != (ushort *)0x0) {
    game_83c510ac((uchar *)argument0,'\0',0x6e);
    uVar8 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x14));
    if (uVar8 != 0) {
      uVar8 = 0;
      game_83c0086c((uint)*(ushort *)(param_1 + 0x14),(int)argument0);
      *(ushort *)(param_1 + 0x62) = *(ushort *)(param_1 + 0x1c) >> 2;
      *(ushort *)(param_1 + 0x60) = *(ushort *)(param_1 + 0x1c) / 6;
      game_83c001a0(param_1);
      uVar16 = (uint)*(byte *)(param_1 + 0x81);
      iVar13 = uVar16 * 0x48 + param_1;
      if (*(char *)(iVar13 + 0x211) == '\x01') {
        uVar8 = (uint)*(ushort *)(iVar13 + 0x21e);
      }
      sVar2 = *(short *)(param_1 + 0x24);
      uVar15 = (uint)sVar2;
      uVar9 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar8);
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
      uVar8 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar8);
      uVar9 = game_83c687c0(uVar15);
      if ((int)uVar15 < 0) {
        uVar9 = game_83c681dc(uVar9,DAT_83c79078);
      }
      uVar9 = game_83c684a0(uVar9,DAT_83c79084);
      uVar9 = game_83c681dc(uVar9,uVar10);
      uVar9 = game_83c684a0(uVar9,uVar11);
      uVar8 = game_83c682b0(uVar8,uVar9);
      iVar13 = game_83c67f30(uVar8);
      uVar3 = *(ushort *)(param_1 + 0x1e);
      uVar4 = *(ushort *)(param_1 + 0x38);
      uVar5 = *(ushort *)(param_1 + 0x1c);
      *(short *)(param_1 + 0x6a) = (short)iVar13;
      iVar13 = uVar16 * 0x48 + param_1;
      *(undefined2 *)(param_1 + 0x50) = 100;
      *(ushort *)(param_1 + 0x4c) = uVar3 + uVar4 * 3 + (uVar5 >> 2);
      *(ushort *)(param_1 + 0x52) = uVar3 / 3;
      *(ushort *)(param_1 + 0x4e) = uVar3;
      if (*(char *)(iVar13 + 0x211) == '\x02') {
        if (*(char *)(iVar13 + 0x212) == '\x01') {
          (*(uint *)(native_locals+0)) = (uint)*(ushort *)(iVar13 + 0x21e);
        }
      }
      else {
        (*(uint *)(native_locals+0)) = 0;
      }
      uVar6 = *(ushort *)(param_1 + 0x52);
      uVar8 = game_83c687c0(uVar6 + (*(uint *)(native_locals+0)));
      sVar1 = *(short *)(param_1 + 0x22);
      sVar7 = *(short *)(param_1 + 0x22);
      uVar9 = game_83c687c0((int)sVar1);
      if (sVar1 < 0) {
        uVar9 = game_83c681dc(uVar9,DAT_83c79078);
      }
      uVar9 = game_83c684a0(uVar9,DAT_83c79090);
      uVar9 = game_83c684a0(uVar9,uVar11);
      uVar8 = game_83c682b0(uVar8,uVar9);
      iVar13 = game_83c67f30(uVar8);
      iVar14 = uVar16 * 0x48 + param_1;
      *(short *)(param_1 + 0x54) = (short)iVar13;
      if (*(char *)(iVar14 + 0x211) == '\x02') {
        if (*(char *)(iVar14 + 0x212) == '\x01') {
          (*(uint *)(native_locals+8)) = (uint)*(ushort *)(iVar14 + 0x21e);
        }
      }
      else {
        (*(uint *)(native_locals+8)) = 0;
      }
      uVar8 = game_83c687c0(uVar6 + (*(uint *)(native_locals+8)));
      uVar16 = game_83c687c0((int)sVar2);
      if (sVar2 < 0) {
        uVar16 = game_83c681dc(uVar16,DAT_83c79078);
      }
      uVar16 = game_83c684a0(uVar16,DAT_83c79084);
      uVar16 = game_83c684a0(uVar16,uVar11);
      uVar8 = game_83c682b0(uVar8,uVar16);
      iVar13 = game_83c67f30(uVar8);
      *(short *)(param_1 + 0x56) = (short)iVar13;
      *(ushort *)(param_1 + 0x58) = uVar3 / 3;
      uVar8 = game_83c687c0((uint)uVar5);
      uVar16 = game_83c682b0(uVar8,DAT_83c79094);
      uVar8 = DAT_83c79098;
      uVar16 = game_83c682b0(uVar16,DAT_83c79098);
      uVar16 = game_83c681dc(uVar16,DAT_83c7909c);
      uVar9 = game_83c687c0((uint)uVar4);
      uVar9 = game_83c682b0(uVar9,DAT_83c790a0);
      uVar8 = game_83c682b0(uVar9,uVar8);
      uVar8 = game_83c681dc(uVar16,uVar8);
      iVar13 = game_83c67f30(uVar8);
      *(undefined1 *)(param_1 + 0x7f) = 1;
      *(undefined1 *)(param_1 + 0x7b) = 1;
      *(undefined1 *)(param_1 + 0x7c) = 1;
      *(undefined1 *)(param_1 + 0x7d) = 1;
      *(undefined1 *)(param_1 + 0x7e) = 1;
      *(undefined1 *)(param_1 + 0x7a) = 0;
      *(short *)(param_1 + 0x6c) = (short)iVar13;
      *(short *)(param_1 + 0x6e) = sVar7 * 2 + (short)((int)((uint)uVar4 * 3) >> 1) + 200;
      *(ushort *)(param_1 + 0x70) = (uVar4 >> 1) + sVar2 + 200;
      game_83c05da4(param_1,'\x06',param_2);
    }
    uVar8 = (*h1_gui->api_864)((uint)argument0);
  }
  return uVar8;
}
