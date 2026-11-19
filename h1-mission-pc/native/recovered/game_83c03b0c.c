#include "recovered.h"

uint game_83c03b0c(int param_1,char param_2)

{
  _Alignas(16) byte native_locals[96];
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort *argument0;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  short sVar10;
  ushort uVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;





  argument0 = (ushort *)(*h1_gui->api_860)(0x6e);
  uVar6 = 0;
  if (argument0 != (ushort *)0x0) {
    game_83c510ac((uchar *)argument0,'\0',0x6e);
    uVar6 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 0x10));
    if (uVar6 != 0) {
      game_83c0086c((uint)*(ushort *)(param_1 + 0x10),(int)argument0);
      if (param_2 == '\0') {
        uVar11 = *(short *)(param_1 + 0x1c) - argument0[0x2e];
        *(ushort *)(param_1 + 0x62) = uVar11 >> 2;
        *(ushort *)(param_1 + 0x1c) = uVar11;
        uVar6 = 0;
        *(ushort *)(param_1 + 0x60) = uVar11 / 6;
        game_83c001a0(param_1);
        uVar15 = (uint)*(byte *)(param_1 + 0x81);
        iVar12 = uVar15 * 0x48 + param_1;
        if (*(char *)(iVar12 + 0x211) == '\x01') {
          uVar6 = (uint)*(ushort *)(iVar12 + 0x21e);
        }
        sVar1 = *(short *)(param_1 + 0x24);
        uVar14 = (uint)sVar1;
        uVar7 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar6);
        uVar8 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar9 = game_83c684a0(uVar8,DAT_83c79084);
        uVar8 = DAT_83c79088;
        uVar9 = game_83c681dc(uVar9,DAT_83c79088);
        uVar9 = game_83c684a0(uVar9,DAT_83c7908c);
        uVar7 = game_83c682b0(uVar7,uVar9);
        iVar12 = game_83c67f30(uVar7);
        *(short *)(param_1 + 0x68) = (short)iVar12;
        uVar6 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar6);
        uVar7 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar7 = game_83c681dc(uVar7,DAT_83c79078);
        }
        uVar7 = game_83c684a0(uVar7,DAT_83c79084);
        uVar7 = game_83c681dc(uVar7,uVar8);
        uVar7 = game_83c684a0(uVar7,DAT_83c7908c);
        uVar6 = game_83c682b0(uVar6,uVar7);
        iVar12 = game_83c67f30(uVar6);
        uVar11 = *(ushort *)(param_1 + 0x1e);
        uVar6 = (uint)*(ushort *)(param_1 + 0x38);
        uVar2 = *(ushort *)(param_1 + 0x1c);
        *(short *)(param_1 + 0x6a) = (short)iVar12;
        iVar12 = uVar15 * 0x48 + param_1;
        *(undefined2 *)(param_1 + 0x50) = 100;
        *(ushort *)(param_1 + 0x4c) = uVar11 + *(ushort *)(param_1 + 0x38) * 3 + (uVar2 >> 2);
        *(ushort *)(param_1 + 0x52) = uVar11 / 3;
        *(ushort *)(param_1 + 0x4e) = uVar11;
        if (*(char *)(iVar12 + 0x211) == '\x02') {
          if (*(char *)(iVar12 + 0x212) == '\x01') {
            (*(uint *)(native_locals+0)) = (uint)*(ushort *)(iVar12 + 0x21e);
          }
        }
        else {
          (*(uint *)(native_locals+0)) = 0;
        }
        uVar3 = *(ushort *)(param_1 + 0x52);
        uVar7 = game_83c687c0(uVar3 + (*(uint *)(native_locals+0)));
        sVar10 = *(short *)(param_1 + 0x22);
        sVar4 = *(short *)(param_1 + 0x22);
        uVar8 = game_83c687c0((int)sVar10);
        if (sVar10 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar8 = game_83c684a0(uVar8,DAT_83c79090);
        uVar8 = game_83c684a0(uVar8,DAT_83c7908c);
        uVar7 = game_83c682b0(uVar7,uVar8);
        iVar12 = game_83c67f30(uVar7);
        iVar13 = uVar15 * 0x48 + param_1;
        *(short *)(param_1 + 0x54) = (short)iVar12;
        if (*(char *)(iVar13 + 0x211) == '\x02') {
          if (*(char *)(iVar13 + 0x212) == '\x01') {
            (*(uint *)(native_locals+8)) = (uint)*(ushort *)(iVar13 + 0x21e);
          }
        }
        else {
          (*(uint *)(native_locals+8)) = 0;
        }
        uVar15 = game_83c687c0(uVar3 + (*(uint *)(native_locals+8)));
        uVar7 = game_83c687c0((int)sVar1);
        if (sVar1 < 0) {
          uVar7 = game_83c681dc(uVar7,DAT_83c79078);
        }
        uVar7 = game_83c684a0(uVar7,DAT_83c79084);
        uVar7 = game_83c684a0(uVar7,DAT_83c7908c);
        uVar15 = game_83c682b0(uVar15,uVar7);
        iVar12 = game_83c67f30(uVar15);
        *(short *)(param_1 + 0x56) = (short)iVar12;
        *(ushort *)(param_1 + 0x58) = uVar11 / 3;
        uVar15 = game_83c687c0((uint)uVar2);
        uVar7 = game_83c682b0(uVar15,DAT_83c79094);
        uVar15 = DAT_83c79098;
        uVar7 = game_83c682b0(uVar7,DAT_83c79098);
        uVar7 = game_83c681dc(uVar7,DAT_83c7909c);
        uVar8 = game_83c687c0(uVar6);
        uVar8 = game_83c682b0(uVar8,DAT_83c790a0);
        uVar15 = game_83c682b0(uVar8,uVar15);
        uVar15 = game_83c681dc(uVar7,uVar15);
        iVar12 = game_83c67f30(uVar15);
        uVar5 = (undefined2)iVar12;
        sVar10 = sVar4 * 2 + (short)((int)(uVar6 * 3) >> 1);
      }
      else {
        uVar11 = *(short *)(param_1 + 0x1c) + argument0[0x2e];
        *(ushort *)(param_1 + 0x62) = uVar11 >> 2;
        *(ushort *)(param_1 + 0x1c) = uVar11;
        uVar6 = 0;
        *(ushort *)(param_1 + 0x60) = uVar11 / 6;
        game_83c001a0(param_1);
        uVar15 = (uint)*(byte *)(param_1 + 0x81);
        iVar12 = uVar15 * 0x48 + param_1;
        if (*(char *)(iVar12 + 0x211) == '\x01') {
          uVar6 = (uint)*(ushort *)(iVar12 + 0x21e);
        }
        sVar1 = *(short *)(param_1 + 0x24);
        uVar14 = (uint)sVar1;
        uVar7 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar6);
        uVar8 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar9 = game_83c684a0(uVar8,DAT_83c79084);
        uVar8 = DAT_83c79088;
        uVar9 = game_83c681dc(uVar9,DAT_83c79088);
        uVar9 = game_83c684a0(uVar9,DAT_83c7908c);
        uVar7 = game_83c682b0(uVar7,uVar9);
        iVar12 = game_83c67f30(uVar7);
        *(short *)(param_1 + 0x68) = (short)iVar12;
        uVar6 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar6);
        uVar7 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar7 = game_83c681dc(uVar7,DAT_83c79078);
        }
        uVar7 = game_83c684a0(uVar7,DAT_83c79084);
        uVar7 = game_83c681dc(uVar7,uVar8);
        uVar7 = game_83c684a0(uVar7,DAT_83c7908c);
        uVar6 = game_83c682b0(uVar6,uVar7);
        iVar12 = game_83c67f30(uVar6);
        uVar11 = *(ushort *)(param_1 + 0x1e);
        uVar6 = (uint)*(ushort *)(param_1 + 0x38);
        uVar2 = *(ushort *)(param_1 + 0x1c);
        *(short *)(param_1 + 0x6a) = (short)iVar12;
        iVar12 = uVar15 * 0x48 + param_1;
        *(undefined2 *)(param_1 + 0x50) = 100;
        *(ushort *)(param_1 + 0x4c) = uVar11 + *(ushort *)(param_1 + 0x38) * 3 + (uVar2 >> 2);
        *(ushort *)(param_1 + 0x52) = uVar11 / 3;
        *(ushort *)(param_1 + 0x4e) = uVar11;
        if (*(char *)(iVar12 + 0x211) == '\x02') {
          if (*(char *)(iVar12 + 0x212) == '\x01') {
            (*(uint *)(native_locals+24)) = (uint)*(ushort *)(iVar12 + 0x21e);
          }
        }
        else {
          (*(uint *)(native_locals+24)) = 0;
        }
        uVar3 = *(ushort *)(param_1 + 0x52);
        uVar7 = game_83c687c0(uVar3 + (*(uint *)(native_locals+24)));
        sVar10 = *(short *)(param_1 + 0x22);
        sVar4 = *(short *)(param_1 + 0x22);
        uVar8 = game_83c687c0((int)sVar10);
        if (sVar10 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar8 = game_83c684a0(uVar8,DAT_83c79090);
        uVar8 = game_83c684a0(uVar8,DAT_83c7908c);
        uVar7 = game_83c682b0(uVar7,uVar8);
        iVar12 = game_83c67f30(uVar7);
        iVar13 = uVar15 * 0x48 + param_1;
        *(short *)(param_1 + 0x54) = (short)iVar12;
        if (*(char *)(iVar13 + 0x211) == '\x02') {
          if (*(char *)(iVar13 + 0x212) == '\x01') {
            (*(uint *)(native_locals+32)) = (uint)*(ushort *)(iVar13 + 0x21e);
          }
        }
        else {
          (*(uint *)(native_locals+32)) = 0;
        }
        uVar15 = game_83c687c0(uVar3 + (*(uint *)(native_locals+32)));
        uVar7 = game_83c687c0((int)sVar1);
        if (sVar1 < 0) {
          uVar7 = game_83c681dc(uVar7,DAT_83c79078);
        }
        uVar7 = game_83c684a0(uVar7,DAT_83c79084);
        uVar7 = game_83c684a0(uVar7,DAT_83c7908c);
        uVar15 = game_83c682b0(uVar15,uVar7);
        iVar12 = game_83c67f30(uVar15);
        *(short *)(param_1 + 0x56) = (short)iVar12;
        *(ushort *)(param_1 + 0x58) = uVar11 / 3;
        uVar15 = game_83c687c0((uint)uVar2);
        uVar7 = game_83c682b0(uVar15,DAT_83c79094);
        uVar15 = DAT_83c79098;
        uVar7 = game_83c682b0(uVar7,DAT_83c79098);
        uVar7 = game_83c681dc(uVar7,DAT_83c7909c);
        uVar8 = game_83c687c0(uVar6);
        uVar8 = game_83c682b0(uVar8,DAT_83c790a0);
        uVar15 = game_83c682b0(uVar8,uVar15);
        uVar15 = game_83c681dc(uVar7,uVar15);
        iVar12 = game_83c67f30(uVar15);
        uVar5 = (undefined2)iVar12;
        sVar10 = sVar4 * 2 + (short)((int)(uVar6 * 3) >> 1);
      }
      *(undefined1 *)(param_1 + 0x7f) = 1;
      *(undefined1 *)(param_1 + 0x7b) = 1;
      *(undefined1 *)(param_1 + 0x7c) = 1;
      *(undefined1 *)(param_1 + 0x7d) = 1;
      *(undefined1 *)(param_1 + 0x7e) = 1;
      *(undefined1 *)(param_1 + 0x7a) = 0;
      *(undefined2 *)(param_1 + 0x6c) = uVar5;
      *(short *)(param_1 + 0x6e) = sVar10 + 200;
      *(short *)(param_1 + 0x70) = (short)(uVar6 >> 1) + sVar1 + 200;
      game_83c05da4(param_1,'\x04',param_2);
    }
    uVar6 = (*h1_gui->api_864)((uint)argument0);
  }
  return uVar6;
}
