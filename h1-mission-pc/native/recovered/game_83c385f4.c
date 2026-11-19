#include "recovered.h"

uint game_83c385f4(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[72];
  uchar uVar1;
  uchar uVar2;
  byte bVar3;
  uchar uVar4;
  uchar uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;








  pcVar9 = (char *)(param_1 + *param_2 + 1);
  *param_2 = *param_2 + 1;
  iVar6 = game_83c50d94(pcVar9);
  iVar6 = *param_2 + iVar6 + 1;
  *param_2 = iVar6;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_1 + iVar6),2);
  iVar6 = *param_2 + 3;
  iVar8 = *param_2 + 2;
  *param_2 = iVar8;
  uVar1 = *(uchar *)(param_1 + iVar8);
  *param_2 = iVar6;
  game_83c510d4((uchar *)&(*(short *)(native_locals+6)),(uchar *)(param_1 + iVar6),2);
  iVar6 = *param_2;
  *param_2 = iVar6 + 2;
  game_83c510d4((uchar *)&(*(short *)(native_locals+8)),(uchar *)(param_1 + iVar6 + 2),2);
  iVar6 = *param_2;
  *param_2 = iVar6 + 2;
  uVar2 = *(uchar *)(param_1 + iVar6 + 2);
  *param_2 = iVar6 + 3;
  bVar3 = *(byte *)(param_1 + iVar6 + 3);
  *param_2 = iVar6 + 4;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+2)),(uchar *)(param_1 + iVar6 + 4),2);
  iVar6 = *param_2;
  *param_2 = iVar6 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+10)),(uchar *)(param_1 + iVar6 + 2),2);
  iVar6 = *param_2;
  *param_2 = iVar6 + 2;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+12)),(uchar *)(param_1 + iVar6 + 2),2);
  iVar6 = *param_2;
  *param_2 = iVar6 + 2;
  uVar4 = *(uchar *)(param_1 + iVar6 + 2);
  *param_2 = iVar6 + 3;
  uVar5 = *(uchar *)(param_1 + iVar6 + 3);
  *param_2 = iVar6 + 4;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+4)),(uchar *)(param_1 + iVar6 + 4),2);
  *param_2 = *param_2 + 2;
  uVar7 = game_83c0a8d4((uint)pcVar9,(*(ushort *)(native_locals+0)),uVar1,(*(short *)(native_locals+6)),(*(short *)(native_locals+8)),uVar2,(uint)bVar3,(*(ushort *)(native_locals+2)),
                       (uint)(*(ushort *)(native_locals+10)),(uint)(*(ushort (*)[2])(native_locals+12))[0],uVar4,uVar5,(*(ushort *)(native_locals+4)));
  return uVar7;
}
