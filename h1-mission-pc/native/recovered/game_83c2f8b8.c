#include "recovered.h"

uint game_83c2f8b8(void)

{
  _Alignas(16) byte native_locals[56];
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  short *psVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  ulonglong uVar9;







  if (DAT_83c79478 != 0) {
    DAT_83c79250 = 1;
    DAT_83c79478 = 0;
    DAT_83cc6dcb = '\0';
    game_83c2c240(DAT_83cc66b8,DAT_83cc66ba,(ushort *)&DAT_83c7950c,(ushort *)&DAT_83c7950e);
    uVar6 = game_83c3144c(DAT_83cc66b4,DAT_83cc66b6,DAT_83cc66b8,DAT_83cc66ba);
    if (uVar6 == 0) {
      DAT_83c79510 = 1;
    }
    else {
      DAT_83c79510 = 0;
    }
  }
  if (DAT_83c79510 == 0) {
    sVar1 = DAT_83c79508;
    if (DAT_83c79250 != 0) {
      DAT_83c79510 = 0;
      DAT_83c79250 = 0;
      DAT_83c79504 = game_83c2ae5c(DAT_83cc66b4,DAT_83cc66b6,DAT_83cc66b8,DAT_83cc66ba);
      uVar6 = game_83c30c24(DAT_83c79504,'\x01');
      DAT_83c79508 = DAT_83cc66b8 - DAT_83cc66b4;
      DAT_83c79506 = (char)uVar6;
      DAT_83c7950a = DAT_83cc66b6 - DAT_83cc66ba;
      uVar6 = game_83c30c24(DAT_83c79504,'\x02');
      sVar1 = DAT_83c79508;
      uVar2 = (uint)DAT_83c79508;
      DAT_83c79507 = (uchar)uVar6;
      if (uVar2 != 0) {
        uVar6 = game_83c687c0((int)DAT_83c7950a);
        uVar2 = game_83c687c0(uVar2);
        DAT_83c79500 = game_83c684a0(uVar6,uVar2);
      }
    }
    iVar7 = (uint)DAT_83cc66c0 * 4;
    iVar8 = (uint)DAT_83cc66c0 * 8;
    if (sVar1 == 0) {
      sVar1 = 0;
    }
    else {
      uVar6 = game_83c687c0(iVar8 * iVar7);
      uVar2 = game_83c687c0(iVar7 * iVar7);
      uVar3 = game_83c687c0(iVar8 * iVar8);
      uVar4 = game_83c682b0(DAT_83c79500,DAT_83c79500);
      uVar3 = game_83c682b0(uVar3,uVar4);
      uVar2 = game_83c681dc(uVar2,uVar3);
      uVar9 = game_83c68920(uVar2);
      uVar9 = game_83c51ad0((uint)uVar9,(uint)(uVar9 >> 0x20));
      uVar2 = game_83c69940((uint)uVar9,(uint)(uVar9 >> 0x20));
      uVar3 = game_83c684a0(uVar6,uVar2);
      uVar9 = game_83c68920(uVar3);
      uVar2 = DAT_83c79164;
      uVar6 = DAT_83c79160;
      uVar9 = game_83c68ce0((uint)uVar9,(uint)(uVar9 >> 0x20),DAT_83c79160,DAT_83c79164);
      uVar4 = game_83c697d0((uint)uVar9,(uint)(uVar9 >> 0x20));
      iVar7 = game_83c67de0((int)(short)uVar4);
      sVar1 = (short)iVar7;
      uVar3 = game_83c682b0(DAT_83c79500,uVar3);
      uVar9 = game_83c68920(uVar3);
      uVar9 = game_83c68ce0((uint)uVar9,(uint)(uVar9 >> 0x20),uVar6,uVar2);
      uVar6 = game_83c697d0((uint)uVar9,(uint)(uVar9 >> 0x20));
      iVar7 = game_83c67de0((int)(short)uVar6);
      iVar7 = (int)(short)iVar7;
    }
    game_83c30d54(DAT_83c79507,sVar1,(short)iVar7,&(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10)));
    (*(short *)(native_locals+8)) = (*(short *)(native_locals+8)) + DAT_83cc66b4;
    (*(short (*)[3])(native_locals+10))[0] = (*(short (*)[3])(native_locals+10))[0] + DAT_83cc66b6;
    game_83c2c240((*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
    game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    if ((((int)(short)(*(ushort *)(native_locals+4)) != (int)(short)(*(ushort *)(native_locals+0))) ||
        ((int)(short)(*(ushort *)(native_locals+6)) != (int)(short)(*(ushort *)(native_locals+2)))) &&
       ((psVar5 = (short *)(((int)(short)(*(ushort *)(native_locals+0)) +
                            (int)(short)(*(ushort *)(native_locals+2)) * (uint)FIELD2(DAT_83c79af4,2)) * 4 + DAT_83c79b14),
        *psVar5 < 0 || ((psVar5[1] < 0 || ((psVar5[1] & 0x6000U) != 0)))))) {
      DAT_83c79510 = 1;
    }
    if (DAT_83c79510 == 0) {
      game_83c3109c(0,DAT_83c79506,(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10))[0]);
      uVar6 = game_83c30dc8(&DAT_83c79504,(short *)&DAT_83cc66b8,(short *)&DAT_83cc66ba,&(*(short *)(native_locals+8)),
                           (*(short (*)[3])(native_locals+10)));
      if (uVar6 != 0) {
        DAT_83c79250 = 1;
        DAT_83c79500 = 0;
        DAT_83c79510 = 0;
        DAT_83cc66bc = 0;
        DAT_83cc66c0 = 1;
        DAT_83cc6dcb = 0;
        return 1;
      }
      return 1;
    }
  }
  if (DAT_83cc6dcb == '\0') {
    game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
    uVar6 = game_83c317f0((*(ushort *)(native_locals+4)),(*(ushort *)(native_locals+6)),DAT_83c7950c,DAT_83c7950e,0x83cc6dd0,0x83cc6dcd,'\n');
    if (uVar6 == 0) {
      DAT_83c79250 = 1;
      DAT_83c79500 = 0;
      DAT_83c79510 = 0;
      DAT_83cc66bc = 0;
      DAT_83cc66c0 = 1;
      return 1;
    }
    DAT_83cc6dcb = '\x01';
    DAT_83cc6dcc = 0;
  }
  uVar6 = (uint)DAT_83cc6dcc;
  iVar7 = uVar6 * 4;
  if (((&DAT_83cc6dd4)[uVar6 * 2] != -1) && (uVar6 < DAT_83cc6dcd)) {
    uVar6 = game_83c10f90(*(short *)(&DAT_83cc6dd0 + iVar7),*(short *)(&DAT_83cc6dd2 + iVar7),
                         (&DAT_83cc6dd4)[uVar6 * 2],*(short *)(&DAT_83cc6dd6 + iVar7));
    DAT_83c79506 = (char)uVar6;
  }
  uVar6 = game_83c2c5e0(0,DAT_83c79506);
  if (uVar6 == 0xff) {
    DAT_83cc66bc = 0;
    DAT_83c79500 = 0;
  }
  else {
    uVar6 = game_83c3144c(DAT_83cc66ce,DAT_83cc66d0,DAT_83cc66b8,DAT_83cc66ba);
    if (uVar6 == 0) {
      return 1;
    }
    DAT_83cc66b4 = DAT_83cc66ce;
    DAT_83cc66b6 = DAT_83cc66d0;
  }
  DAT_83cc6dcb = 0;
  DAT_83cc66c0 = 1;
  DAT_83c79510 = 0;
  DAT_83c79250 = 1;
  return 1;
}
