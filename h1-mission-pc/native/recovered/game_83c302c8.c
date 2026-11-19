#include "recovered.h"

uint game_83c302c8(char param_1)

{
  _Alignas(16) byte native_locals[72];
  short sVar1;
  H1GuiApi_858 *pHVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  short *psVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  ulonglong uVar10;










  if (param_1 == '\x03') {
    game_83c2c240(*(short *)(&DAT_83cdc92a + (uint)DAT_83cc66be * 0x5c),
                 *(short *)(&DAT_83cdc92c + (uint)DAT_83cc66be * 0x5c),&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    game_83c2c240(DAT_83cc66b8,DAT_83cc66ba,&DAT_83c79530,&DAT_83c79532);
    if (((*(ushort *)(native_locals+4)) != DAT_83c79530) || ((*(ushort *)(native_locals+6)) != DAT_83c79532)) {
      DAT_83cc66ba = *(ushort *)(&DAT_83cdc92c + (uint)DAT_83cc66be * 0x5c);
      DAT_83cc66b8 = *(ushort *)(&DAT_83cdc92a + (uint)DAT_83cc66be * 0x5c);
LAB_83c30b08:
      DAT_83cc66b6 = DAT_83cc66d0;
      DAT_83cc66b4 = DAT_83cc66ce;
      DAT_83cc66c0 = 1;
      DAT_83cc6dcb = '\0';
    }
  }
  else if (param_1 == '\x02') {
    uVar7 = (uint)DAT_83cc66be;
    if (((&DAT_83caa9b0)[uVar7 * 0xd4] == 0) || ((&DAT_83caa9c8)[uVar7 * 0xd4] == 0)) {
      DAT_83cc66c0 = 1;
      DAT_83c79254 = 1;
      DAT_83cc6dcb = '\0';
      DAT_83cc66bc = 0;
      DAT_83c79524 = 0;
      DAT_83c79534 = 0;
    }
    game_83c2c240((&DAT_83caa9f0)[uVar7 * 0xd4],(&DAT_83caa9f2)[uVar7 * 0xd4],&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    game_83c2c240(DAT_83cc66b8,DAT_83cc66ba,&DAT_83c79530,&DAT_83c79532);
    if (((*(ushort *)(native_locals+4)) != DAT_83c79530) || ((*(ushort *)(native_locals+6)) != DAT_83c79532)) {
      DAT_83cc66ba = (&DAT_83caa9f2)[(uint)DAT_83cc66be * 0xd4];
      DAT_83cc66b8 = (&DAT_83caa9f0)[(uint)DAT_83cc66be * 0xd4];
      goto LAB_83c30b08;
    }
  }
  if (DAT_83c79478 != 0) {
    DAT_83c79254 = 1;
    DAT_83c79478 = 0;
    DAT_83cc6dcb = '\0';
    game_83c2c240(DAT_83cc66b8,DAT_83cc66ba,&DAT_83c79530,&DAT_83c79532);
    uVar7 = game_83c3144c(DAT_83cc66b4,DAT_83cc66b6,DAT_83cc66b8,DAT_83cc66ba);
    if (uVar7 == 0) {
      DAT_83c79534 = 1;
    }
    else {
      DAT_83c79534 = 0;
    }
  }
  if (DAT_83c79534 == 0) {
    sVar1 = DAT_83c7952c;
    if (DAT_83c79254 != 0) {
      DAT_83c79534 = 0;
      DAT_83c79254 = 0;
      DAT_83c79528 = game_83c2ae5c(DAT_83cc66b4,DAT_83cc66b6,DAT_83cc66b8,DAT_83cc66ba);
      uVar7 = game_83c30c24(DAT_83c79528,'\x01');
      DAT_83c7952c = DAT_83cc66b8 - DAT_83cc66b4;
      DAT_83c7952a = (char)uVar7;
      DAT_83c7952e = DAT_83cc66b6 - DAT_83cc66ba;
      uVar7 = game_83c30c24(DAT_83c79528,'\x02');
      sVar1 = DAT_83c7952c;
      uVar3 = (uint)DAT_83c7952c;
      DAT_83c7952b = (uchar)uVar7;
      if (uVar3 != 0) {
        uVar7 = game_83c687c0((int)DAT_83c7952e);
        uVar3 = game_83c687c0(uVar3);
        DAT_83c79524 = game_83c684a0(uVar7,uVar3);
      }
    }
    iVar8 = (uint)DAT_83cc66c0 * 4;
    iVar9 = (uint)DAT_83cc66c0 * 8;
    if (sVar1 == 0) {
      sVar1 = 0;
    }
    else {
      uVar7 = game_83c687c0(iVar9 * iVar8);
      uVar3 = game_83c687c0(iVar8 * iVar8);
      uVar4 = game_83c687c0(iVar9 * iVar9);
      uVar5 = game_83c682b0(DAT_83c79524,DAT_83c79524);
      uVar4 = game_83c682b0(uVar4,uVar5);
      uVar3 = game_83c681dc(uVar3,uVar4);
      uVar10 = game_83c68920(uVar3);
      uVar10 = game_83c51ad0((uint)uVar10,(uint)(uVar10 >> 0x20));
      uVar3 = game_83c69940((uint)uVar10,(uint)(uVar10 >> 0x20));
      uVar4 = game_83c684a0(uVar7,uVar3);
      uVar10 = game_83c68920(uVar4);
      uVar3 = DAT_83c79164;
      uVar7 = DAT_83c79160;
      uVar10 = game_83c68ce0((uint)uVar10,(uint)(uVar10 >> 0x20),DAT_83c79160,DAT_83c79164);
      uVar5 = game_83c697d0((uint)uVar10,(uint)(uVar10 >> 0x20));
      iVar8 = game_83c67de0((int)(short)uVar5);
      sVar1 = (short)iVar8;
      uVar4 = game_83c682b0(DAT_83c79524,uVar4);
      uVar10 = game_83c68920(uVar4);
      uVar10 = game_83c68ce0((uint)uVar10,(uint)(uVar10 >> 0x20),uVar7,uVar3);
      uVar7 = game_83c697d0((uint)uVar10,(uint)(uVar10 >> 0x20));
      iVar8 = game_83c67de0((int)(short)uVar7);
      iVar8 = (int)(short)iVar8;
    }
    game_83c30d54(DAT_83c7952b,sVar1,(short)iVar8,&(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10)));
    (*(short *)(native_locals+8)) = (*(short *)(native_locals+8)) + DAT_83cc66b4;
    (*(short (*)[3])(native_locals+10))[0] = (*(short (*)[3])(native_locals+10))[0] + DAT_83cc66b6;
    game_83c2c240((*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    if ((((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+0))) ||
        ((int)(short)(*(ushort *)(native_locals+6)) != (int)(short)(*(ushort *)(native_locals+2)))) &&
       ((psVar6 = (short *)(((int)(short)(*(ushort *)(native_locals+0)) + (int)(short)(*(ushort *)(native_locals+2)) * (uint)FIELD2(DAT_83c79af4,2))
                            * 4 + DAT_83c79b14), *psVar6 < 0 ||
        ((psVar6[1] < 0 || ((psVar6[1] & 0x6000U) != 0)))))) {
      DAT_83c79534 = 1;
    }
    if (DAT_83c79534 == 0) {
      game_83c3109c(0,DAT_83c7952a,(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10))[0]);
      goto LAB_83c30514;
    }
  }
  if (DAT_83cc6dcb == '\0') {
    game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    uVar7 = game_83c317f0((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),DAT_83c79530,DAT_83c79532,0x83cc6dd0,0x83cc6dcd,'\n');
    if (uVar7 == 0) {
      DAT_83c79254 = 1;
      DAT_83c79524 = 0;
      DAT_83c79534 = 0;
      DAT_83cc66bc = 0;
      DAT_83cc66c0 = 1;
      return 1;
    }
    DAT_83cc6dcb = '\x01';
    DAT_83cc6dcc = 0;
  }
  uVar7 = (uint)DAT_83cc6dcc;
  iVar8 = uVar7 * 4;
  if (((&DAT_83cc6dd4)[uVar7 * 2] != -1) && (uVar7 < DAT_83cc6dcd)) {
    uVar7 = game_83c10f90(*(short *)(&DAT_83cc6dd0 + iVar8),*(short *)(&DAT_83cc6dd2 + iVar8),
                         (&DAT_83cc6dd4)[uVar7 * 2],*(short *)(&DAT_83cc6dd6 + iVar8));
    DAT_83c7952a = (char)uVar7;
  }
  uVar7 = game_83c2c5e0(0,DAT_83c7952a);
  if (uVar7 == 0xff) {
    DAT_83c79254 = 1;
    DAT_83c79524 = 0;
    DAT_83c79534 = 0;
    DAT_83cc66bc = 0;
    DAT_83cc66c0 = 1;
    DAT_83cc6dcb = 0;
    return 1;
  }
  uVar7 = game_83c3144c(DAT_83cc66ce,DAT_83cc66d0,DAT_83cc66b8,DAT_83cc66ba);
  if (uVar7 != 0) {
    DAT_83cc66c0 = 1;
    DAT_83cc66b4 = DAT_83cc66ce;
    DAT_83c79254 = 1;
    DAT_83cc66b6 = DAT_83cc66d0;
    DAT_83cc6dcb = '\0';
    DAT_83c79534 = 0;
  }
LAB_83c30514:
  uVar7 = game_83c30e6c(DAT_83cc66ce,DAT_83cc66d0,DAT_83cc66b8,DAT_83cc66ba);
  if (uVar7 == 0) {
    return 1;
  }
  if (param_1 == '\x03') {
    pHVar2 = h1_gui->api_858;
    (*(uint *)(native_locals+20)) = 0x1c;
  }
  else {
    if (param_1 != '\x02') {
      DAT_83c79254 = 1;
      DAT_83c79524 = 0;
      DAT_83c79534 = 0;
      DAT_83cc66bc = 0;
      DAT_83cc66c0 = 1;
      DAT_83cc6dcb = 0;
      return 1;
    }
    (*(uint *)(native_locals+20)) = (uint)DAT_83cc1036;
    pHVar2 = h1_gui->api_858;
  }
  (*(undefined4 *)(native_locals+16)) = 0x10;
  (*pHVar2)(0x10,(*(uint *)(native_locals+20)),(*(uint *)(native_locals+24)));
  DAT_83cc6dcb = 0;
  DAT_83cc66c0 = 1;
  DAT_83cc66bc = 0;
  DAT_83c79534 = 0;
  DAT_83c79524 = 0;
  DAT_83c79254 = 1;
  return 1;
}
