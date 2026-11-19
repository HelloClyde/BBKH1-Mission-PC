#include "recovered.h"

uint game_83c015cc(int param_1,char param_2)

{
  _Alignas(16) byte native_locals[96];
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort *argument0;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  short sVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;





  argument0 = (ushort *)(*h1_gui->api_860)(0x6e);
  uVar7 = 0;
  if (argument0 != (ushort *)0x0) {
    game_83c510ac((uchar *)argument0,'\0',0x6e);
    uVar7 = game_83c1df28(argument0,(uint)*(ushort *)(param_1 + 8));
    if (uVar7 != 0) {
      game_83c0086c((uint)*(ushort *)(param_1 + 8),(int)argument0);
      if (param_2 == '\0') {
        *(ushort *)(param_1 + 0x22) = *(short *)(param_1 + 0x22) - argument0[0x2e];
        uVar1 = argument0[0x2f];
        *(ushort *)(param_1 + 0x62) = *(ushort *)(param_1 + 0x1c) >> 2;
        *(ushort *)(param_1 + 0x24) = *(short *)(param_1 + 0x24) - uVar1;
        uVar7 = 0;
        *(ushort *)(param_1 + 0x60) = *(ushort *)(param_1 + 0x1c) / 6;
        game_83c001a0(param_1);
        uVar15 = (uint)*(byte *)(param_1 + 0x81);
        iVar12 = uVar15 * 0x48 + param_1;
        if (*(char *)(iVar12 + 0x211) == '\x01') {
          uVar7 = (uint)*(ushort *)(iVar12 + 0x21e);
        }
        sVar2 = *(short *)(param_1 + 0x24);
        uVar14 = (uint)sVar2;
        uVar8 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar7);
        uVar9 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar9 = game_83c681dc(uVar9,DAT_83c79078);
        }
        uVar10 = game_83c684a0(uVar9,DAT_83c79084);
        uVar9 = DAT_83c79088;
        uVar10 = game_83c681dc(uVar10,DAT_83c79088);
        uVar10 = game_83c684a0(uVar10,DAT_83c7908c);
        uVar8 = game_83c682b0(uVar8,uVar10);
        iVar12 = game_83c67f30(uVar8);
        *(short *)(param_1 + 0x68) = (short)iVar12;
        uVar7 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar7);
        uVar8 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar8 = game_83c684a0(uVar8,DAT_83c79084);
        uVar8 = game_83c681dc(uVar8,uVar9);
        uVar8 = game_83c684a0(uVar8,DAT_83c7908c);
        uVar7 = game_83c682b0(uVar7,uVar8);
        iVar12 = game_83c67f30(uVar7);
        uVar1 = *(ushort *)(param_1 + 0x1e);
        uVar7 = (uint)*(ushort *)(param_1 + 0x38);
        uVar3 = *(ushort *)(param_1 + 0x1c);
        *(short *)(param_1 + 0x6a) = (short)iVar12;
        iVar12 = uVar15 * 0x48 + param_1;
        *(undefined2 *)(param_1 + 0x50) = 100;
        *(ushort *)(param_1 + 0x4c) = uVar1 + *(ushort *)(param_1 + 0x38) * 3 + (uVar3 >> 2);
        *(ushort *)(param_1 + 0x52) = uVar1 / 3;
        *(ushort *)(param_1 + 0x4e) = uVar1;
        if (*(char *)(iVar12 + 0x211) == '\x02') {
          if (*(char *)(iVar12 + 0x212) == '\x01') {
            (*(uint *)(native_locals+0)) = (uint)*(ushort *)(iVar12 + 0x21e);
          }
        }
        else {
          (*(uint *)(native_locals+0)) = 0;
        }
        uVar4 = *(ushort *)(param_1 + 0x52);
        uVar8 = game_83c687c0(uVar4 + (*(uint *)(native_locals+0)));
        sVar11 = *(short *)(param_1 + 0x22);
        sVar5 = *(short *)(param_1 + 0x22);
        uVar9 = game_83c687c0((int)sVar11);
        if (sVar11 < 0) {
          uVar9 = game_83c681dc(uVar9,DAT_83c79078);
        }
        uVar9 = game_83c684a0(uVar9,DAT_83c79090);
        uVar9 = game_83c684a0(uVar9,DAT_83c7908c);
        uVar8 = game_83c682b0(uVar8,uVar9);
        iVar12 = game_83c67f30(uVar8);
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
        uVar15 = game_83c687c0(uVar4 + (*(uint *)(native_locals+8)));
        uVar8 = game_83c687c0((int)sVar2);
        if (sVar2 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar8 = game_83c684a0(uVar8,DAT_83c79084);
        uVar8 = game_83c684a0(uVar8,DAT_83c7908c);
        uVar15 = game_83c682b0(uVar15,uVar8);
        iVar12 = game_83c67f30(uVar15);
        *(short *)(param_1 + 0x56) = (short)iVar12;
        *(ushort *)(param_1 + 0x58) = uVar1 / 3;
        uVar15 = game_83c687c0((uint)uVar3);
        uVar8 = game_83c682b0(uVar15,DAT_83c79094);
        uVar15 = DAT_83c79098;
        uVar8 = game_83c682b0(uVar8,DAT_83c79098);
        uVar8 = game_83c681dc(uVar8,DAT_83c7909c);
        uVar9 = game_83c687c0(uVar7);
        uVar9 = game_83c682b0(uVar9,DAT_83c790a0);
        uVar15 = game_83c682b0(uVar9,uVar15);
        uVar15 = game_83c681dc(uVar8,uVar15);
        iVar12 = game_83c67f30(uVar15);
        uVar6 = (undefined2)iVar12;
        sVar11 = sVar5 * 2 + (short)((int)(uVar7 * 3) >> 1);
      }
      else {
        *(ushort *)(param_1 + 0x22) = *(short *)(param_1 + 0x22) + argument0[0x2e];
        uVar1 = argument0[0x2f];
        *(ushort *)(param_1 + 0x62) = *(ushort *)(param_1 + 0x1c) >> 2;
        *(ushort *)(param_1 + 0x24) = *(short *)(param_1 + 0x24) + uVar1;
        uVar7 = 0;
        *(ushort *)(param_1 + 0x60) = *(ushort *)(param_1 + 0x1c) / 6;
        game_83c001a0(param_1);
        uVar15 = (uint)*(byte *)(param_1 + 0x81);
        iVar12 = uVar15 * 0x48 + param_1;
        if (*(char *)(iVar12 + 0x211) == '\x01') {
          uVar7 = (uint)*(ushort *)(iVar12 + 0x21e);
        }
        sVar2 = *(short *)(param_1 + 0x24);
        uVar14 = (uint)sVar2;
        uVar8 = game_83c687c0(*(ushort *)(param_1 + 0x60) + uVar7);
        uVar9 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar9 = game_83c681dc(uVar9,DAT_83c79078);
        }
        uVar10 = game_83c684a0(uVar9,DAT_83c79084);
        uVar9 = DAT_83c79088;
        uVar10 = game_83c681dc(uVar10,DAT_83c79088);
        uVar10 = game_83c684a0(uVar10,DAT_83c7908c);
        uVar8 = game_83c682b0(uVar8,uVar10);
        iVar12 = game_83c67f30(uVar8);
        *(short *)(param_1 + 0x68) = (short)iVar12;
        uVar7 = game_83c687c0(*(ushort *)(param_1 + 0x62) + uVar7);
        uVar8 = game_83c687c0(uVar14);
        if ((int)uVar14 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar8 = game_83c684a0(uVar8,DAT_83c79084);
        uVar8 = game_83c681dc(uVar8,uVar9);
        uVar8 = game_83c684a0(uVar8,DAT_83c7908c);
        uVar7 = game_83c682b0(uVar7,uVar8);
        iVar12 = game_83c67f30(uVar7);
        uVar1 = *(ushort *)(param_1 + 0x1e);
        uVar7 = (uint)*(ushort *)(param_1 + 0x38);
        uVar3 = *(ushort *)(param_1 + 0x1c);
        *(short *)(param_1 + 0x6a) = (short)iVar12;
        iVar12 = uVar15 * 0x48 + param_1;
        *(undefined2 *)(param_1 + 0x50) = 100;
        *(ushort *)(param_1 + 0x4c) = uVar1 + *(ushort *)(param_1 + 0x38) * 3 + (uVar3 >> 2);
        *(ushort *)(param_1 + 0x52) = uVar1 / 3;
        *(ushort *)(param_1 + 0x4e) = uVar1;
        if (*(char *)(iVar12 + 0x211) == '\x02') {
          if (*(char *)(iVar12 + 0x212) == '\x01') {
            (*(uint *)(native_locals+24)) = (uint)*(ushort *)(iVar12 + 0x21e);
          }
        }
        else {
          (*(uint *)(native_locals+24)) = 0;
        }
        uVar4 = *(ushort *)(param_1 + 0x52);
        uVar8 = game_83c687c0(uVar4 + (*(uint *)(native_locals+24)));
        sVar11 = *(short *)(param_1 + 0x22);
        sVar5 = *(short *)(param_1 + 0x22);
        uVar9 = game_83c687c0((int)sVar11);
        if (sVar11 < 0) {
          uVar9 = game_83c681dc(uVar9,DAT_83c79078);
        }
        uVar9 = game_83c684a0(uVar9,DAT_83c79090);
        uVar9 = game_83c684a0(uVar9,DAT_83c7908c);
        uVar8 = game_83c682b0(uVar8,uVar9);
        iVar12 = game_83c67f30(uVar8);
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
        uVar15 = game_83c687c0(uVar4 + (*(uint *)(native_locals+32)));
        uVar8 = game_83c687c0((int)sVar2);
        if (sVar2 < 0) {
          uVar8 = game_83c681dc(uVar8,DAT_83c79078);
        }
        uVar8 = game_83c684a0(uVar8,DAT_83c79084);
        uVar8 = game_83c684a0(uVar8,DAT_83c7908c);
        uVar15 = game_83c682b0(uVar15,uVar8);
        iVar12 = game_83c67f30(uVar15);
        *(short *)(param_1 + 0x56) = (short)iVar12;
        *(ushort *)(param_1 + 0x58) = uVar1 / 3;
        uVar15 = game_83c687c0((uint)uVar3);
        uVar8 = game_83c682b0(uVar15,DAT_83c79094);
        uVar15 = DAT_83c79098;
        uVar8 = game_83c682b0(uVar8,DAT_83c79098);
        uVar8 = game_83c681dc(uVar8,DAT_83c7909c);
        uVar9 = game_83c687c0(uVar7);
        uVar9 = game_83c682b0(uVar9,DAT_83c790a0);
        uVar15 = game_83c682b0(uVar9,uVar15);
        uVar15 = game_83c681dc(uVar8,uVar15);
        iVar12 = game_83c67f30(uVar15);
        uVar6 = (undefined2)iVar12;
        sVar11 = sVar5 * 2 + (short)((int)(uVar7 * 3) >> 1);
      }
      *(undefined1 *)(param_1 + 0x7f) = 1;
      *(undefined1 *)(param_1 + 0x7b) = 1;
      *(undefined1 *)(param_1 + 0x7c) = 1;
      *(undefined1 *)(param_1 + 0x7d) = 1;
      *(undefined1 *)(param_1 + 0x7e) = 1;
      *(undefined1 *)(param_1 + 0x7a) = 0;
      *(undefined2 *)(param_1 + 0x6c) = uVar6;
      *(short *)(param_1 + 0x6e) = sVar11 + 200;
      *(short *)(param_1 + 0x70) = (short)(uVar7 >> 1) + sVar2 + 200;
      game_83c05da4(param_1,'\0',param_2);
    }
    uVar7 = (*h1_gui->api_864)((uint)argument0);
  }
  return uVar7;
}
