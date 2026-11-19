#include "recovered.h"

uint game_83c39274(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[56];
  uchar uVar1;
  uchar uVar2;
  uchar uVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  byte bVar7;








  iVar4 = *param_2;
  *param_2 = iVar4 + 1;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_1 + iVar4 + 1),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  game_83c510d4((uchar *)&(*(short *)(native_locals+2)),(uchar *)(param_1 + iVar4 + 2),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  game_83c510d4((uchar *)&(*(short *)(native_locals+4)),(uchar *)(param_1 + iVar4 + 2),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  uVar1 = *(uchar *)(param_1 + iVar4 + 2);
  *param_2 = iVar4 + 3;
  uVar2 = *(uchar *)(param_1 + iVar4 + 3);
  *param_2 = iVar4 + 4;
  uVar3 = *(uchar *)(param_1 + iVar4 + 4);
  *param_2 = iVar4 + 5;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+6)),(uchar *)(param_1 + iVar4 + 5),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+8)),(uchar *)(param_1 + iVar4 + 2),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+10)),(uchar *)(param_1 + iVar4 + 2),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+12)),(uchar *)(param_1 + iVar4 + 2),2);
  iVar4 = *param_2;
  *param_2 = iVar4 + 2;
  bVar7 = *(byte *)(param_1 + iVar4 + 2);
  *param_2 = iVar4 + 3;
  bVar6 = *(byte *)(param_1 + iVar4 + 3);
  *param_2 = iVar4 + 4;
  if (bVar6 < 0x14) {
    bVar6 = 10;
  }
  if (bVar7 < 0x14) {
    bVar7 = 10;
  }
  uVar5 = game_83c0d9d0((*(ushort *)(native_locals+0)),(*(short *)(native_locals+2)),(*(short *)(native_locals+4)),uVar1,uVar2,uVar3,(*(ushort *)(native_locals+6)),(*(ushort *)(native_locals+8)),(*(ushort *)(native_locals+10)),
                       (*(ushort (*)[2])(native_locals+12))[0],bVar7,bVar6);
  return uVar5;
}
