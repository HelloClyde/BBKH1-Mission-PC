#include "recovered.h"

uint game_83c3144c(short param_1,short param_2,ushort param_3,ushort param_4)

{
  _Alignas(16) byte native_locals[96];
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  short *psVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  ulonglong uVar16;















  iVar15 = (int)param_1;
  iVar14 = (int)param_2;
  (*(ushort *)(native_locals+0)) = param_3;
  (*(ushort *)(native_locals+2)) = param_4;
  (*(ushort *)(native_locals+4)) = game_83c2ae5c(param_1,param_2,param_3,param_4);
  uVar2 = (*(ushort *)(native_locals+2));
  uVar1 = (*(ushort *)(native_locals+0));
  uVar9 = (uint)(*(ushort *)(native_locals+2));
  (*(uint *)(native_locals+24)) = (int)(((uint)(*(ushort *)(native_locals+0)) - iVar15) * 0x10000) >> 0x10;
  (*(uint *)(native_locals+32)) = game_83c30c24((*(ushort *)(native_locals+4)),'\x02');
  uVar11 = 1;
  if ((*(uint *)(native_locals+24)) != 0) {
    uVar9 = game_83c687c0((int)((iVar14 - uVar9) * 0x10000) >> 0x10);
    uVar4 = game_83c687c0((*(uint *)(native_locals+24)));
    (*(uint *)(native_locals+28)) = game_83c684a0(uVar9,uVar4);
  }
  game_83c2c240(uVar1,uVar2,&(*(ushort *)(native_locals+14)),&(*(ushort *)(native_locals+16)));
  iVar12 = iVar14;
  iVar13 = iVar15;
  do {
    iVar8 = (int)(uVar11 << 0x12) >> 0x10;
    iVar10 = (int)(uVar11 << 0x13) >> 0x10;
    if ((*(uint *)(native_locals+24)) == 0) {
      sVar3 = 0;
    }
    else {
      uVar9 = game_83c687c0(iVar10 * iVar8);
      uVar4 = game_83c687c0(iVar8 * iVar8);
      uVar5 = game_83c687c0(iVar10 * iVar10);
      uVar6 = game_83c682b0((*(uint *)(native_locals+28)),(*(uint *)(native_locals+28)));
      uVar5 = game_83c682b0(uVar5,uVar6);
      uVar4 = game_83c681dc(uVar4,uVar5);
      uVar16 = game_83c68920(uVar4);
      uVar16 = game_83c51ad0((uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar4 = game_83c69940((uint)uVar16,(uint)(uVar16 >> 0x20));
      uVar9 = game_83c684a0(uVar9,uVar4);
      uVar16 = game_83c68920(uVar9);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c79160,DAT_83c79164);
      uVar4 = game_83c697d0((uint)uVar16,(uint)(uVar16 >> 0x20));
      iVar8 = game_83c67de0((int)(short)uVar4);
      sVar3 = (short)iVar8;
      uVar9 = game_83c682b0((*(uint *)(native_locals+28)),uVar9);
      uVar16 = game_83c68920(uVar9);
      uVar16 = game_83c68ce0((uint)uVar16,(uint)(uVar16 >> 0x20),DAT_83c79160,DAT_83c79164);
      uVar9 = game_83c697d0((uint)uVar16,(uint)(uVar16 >> 0x20));
      iVar8 = game_83c67de0((int)(short)uVar9);
      iVar8 = (int)(short)iVar8;
    }
    game_83c30d54((uchar)(*(uint *)(native_locals+32)),sVar3,(short)iVar8,(short *)&(*(ushort *)(native_locals+18)),(short *)(*(ushort (*)[2])(native_locals+20)));
    uVar4 = (uint)(*(ushort *)(native_locals+18));
    uVar9 = (uint)(*(ushort (*)[2])(native_locals+20))[0];
    (*(ushort (*)[2])(native_locals+20))[0] = (ushort)(iVar14 + uVar9);
    (*(ushort *)(native_locals+18)) = (ushort)(iVar15 + uVar4);
    game_83c2c240((short)((iVar15 + uVar4) * 0x10000 >> 0x10),
                 (short)((iVar14 + uVar9) * 0x10000 >> 0x10),&(*(ushort *)(native_locals+6)),&(*(ushort *)(native_locals+8)));
    game_83c2c240((short)iVar13,(short)iVar12,&(*(ushort *)(native_locals+10)),&(*(ushort *)(native_locals+12)));
    if (((*(ushort *)(native_locals+10)) != (*(ushort *)(native_locals+6))) || ((*(ushort *)(native_locals+12)) != (*(ushort *)(native_locals+8)))) {
      if (((*(ushort *)(native_locals+14)) == (*(ushort *)(native_locals+6))) && ((*(ushort *)(native_locals+16)) == (*(ushort *)(native_locals+8)))) {
        return 1;
      }
      psVar7 = (short *)(((int)(short)(*(ushort *)(native_locals+8)) * (uint)FIELD2(DAT_83c79af4,2) + (int)(short)(*(ushort *)(native_locals+6))) *
                         4 + DAT_83c79b14);
      if (((*psVar7 < 0) || (psVar7[1] < 0)) || ((psVar7[1] & 0x6000U) != 0)) {
        return 0;
      }
    }
    uVar11 = uVar11 + 1 & 0xffff;
    uVar9 = game_83c30dc8(&(*(ushort *)(native_locals+4)),(short *)&(*(ushort *)(native_locals+0)),(short *)&(*(ushort *)(native_locals+2)),(short *)&(*(ushort *)(native_locals+18)),
                         (short *)(*(ushort (*)[2])(native_locals+20)));
    iVar13 = (int)(short)(*(ushort *)(native_locals+18));
    iVar12 = (int)(short)(*(ushort (*)[2])(native_locals+20))[0];
    if (uVar9 != 0) {
      return 1;
    }
  } while( true );
}
