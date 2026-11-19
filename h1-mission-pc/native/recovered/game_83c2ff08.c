#include "recovered.h"

uint game_83c2ff08(void)

{
  _Alignas(16) byte native_locals[56];
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  ulonglong uVar9;







  sVar1 = DAT_83c7951c;
  if (DAT_83c79478 != 0) {
    DAT_83c79478 = 0;
    DAT_83c79518 = game_83c2ae5c(DAT_83cc66b4,DAT_83cc66b6,DAT_83cc66b8,DAT_83cc66ba);
    uVar2 = game_83c30c24(DAT_83c79518,'\x01');
    DAT_83c7951c = DAT_83cc66b8 - DAT_83cc66b4;
    DAT_83c7951a = (char)uVar2;
    DAT_83c7951e = DAT_83cc66b6 - DAT_83cc66ba;
    uVar2 = game_83c30c24(DAT_83c79518,'\x02');
    sVar1 = DAT_83c7951c;
    uVar3 = (uint)DAT_83c7951c;
    DAT_83c79520 = (uchar)uVar2;
    if (uVar3 != 0) {
      uVar2 = game_83c687c0((int)DAT_83c7951e);
      uVar3 = game_83c687c0(uVar3);
      DAT_83c79514 = game_83c684a0(uVar2,uVar3);
    }
  }
  iVar7 = (uint)DAT_83cc66c0 * 4;
  iVar8 = (uint)DAT_83cc66c0 * 8;
  if (sVar1 == 0) {
    sVar1 = 0;
  }
  else {
    uVar2 = game_83c687c0(iVar8 * iVar7);
    uVar3 = game_83c687c0(iVar7 * iVar7);
    uVar4 = game_83c687c0(iVar8 * iVar8);
    uVar5 = game_83c682b0(DAT_83c79514,DAT_83c79514);
    uVar4 = game_83c682b0(uVar4,uVar5);
    uVar3 = game_83c681dc(uVar3,uVar4);
    uVar9 = game_83c68920(uVar3);
    uVar9 = game_83c51ad0((uint)uVar9,(uint)(uVar9 >> 0x20));
    uVar3 = game_83c69940((uint)uVar9,(uint)(uVar9 >> 0x20));
    uVar4 = game_83c684a0(uVar2,uVar3);
    uVar9 = game_83c68920(uVar4);
    uVar3 = DAT_83c79164;
    uVar2 = DAT_83c79160;
    uVar9 = game_83c68ce0((uint)uVar9,(uint)(uVar9 >> 0x20),DAT_83c79160,DAT_83c79164);
    uVar5 = game_83c697d0((uint)uVar9,(uint)(uVar9 >> 0x20));
    iVar7 = game_83c67de0((int)(short)uVar5);
    sVar1 = (short)iVar7;
    uVar4 = game_83c682b0(DAT_83c79514,uVar4);
    uVar9 = game_83c68920(uVar4);
    uVar9 = game_83c68ce0((uint)uVar9,(uint)(uVar9 >> 0x20),uVar2,uVar3);
    uVar2 = game_83c697d0((uint)uVar9,(uint)(uVar9 >> 0x20));
    iVar7 = game_83c67de0((int)(short)uVar2);
    iVar7 = (int)(short)iVar7;
  }
  game_83c30d54(DAT_83c79520,sVar1,(short)iVar7,&(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10)));
  (*(short *)(native_locals+8)) = (*(short *)(native_locals+8)) + DAT_83cc66b4;
  (*(short (*)[3])(native_locals+10))[0] = (*(short (*)[3])(native_locals+10))[0] + DAT_83cc66b6;
  game_83c2c240((*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10))[0],&(*(ushort *)(native_locals+0)),&(*(ushort *)(native_locals+2)));
  game_83c2c240(DAT_83cc66ce,DAT_83cc66d0,&(*(ushort *)(native_locals+4)),&(*(ushort *)(native_locals+6)));
  if ((((int)(short)(*(ushort *)(native_locals+4)) == (int)(short)(*(ushort *)(native_locals+0))) &&
      ((int)(short)(*(ushort *)(native_locals+6)) == (int)(short)(*(ushort *)(native_locals+2)))) ||
     ((psVar6 = (short *)(((int)(short)(*(ushort *)(native_locals+0)) + (int)(short)(*(ushort *)(native_locals+2)) * (uint)FIELD2(DAT_83c79af4,2))
                          * 4 + DAT_83c79b14), -1 < *psVar6 &&
      ((-1 < psVar6[1] && ((psVar6[1] & 0x6000U) == 0)))))) {
    game_83c3109c(0,DAT_83c7951a,(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10))[0]);
    uVar2 = game_83c30dc8(&DAT_83c79518,&DAT_83cc66b8,&DAT_83cc66ba,&(*(short *)(native_locals+8)),(*(short (*)[3])(native_locals+10)));
    if (uVar2 != 0) {
      DAT_83cc66c0 = 1;
      DAT_83cc66bc = 0;
    }
  }
  else {
    DAT_83cc66c0 = 1;
    DAT_83cc66bc = 0;
  }
  return 1;
}
