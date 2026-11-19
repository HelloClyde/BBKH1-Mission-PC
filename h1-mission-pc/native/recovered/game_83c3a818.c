#include "recovered.h"

uint game_83c3a818(uchar *param_1,int *param_2)

{
  _Alignas(16) byte native_locals[48];
  byte bVar1;
  uchar uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;



  iVar3 = *param_2;
  *param_2 = iVar3 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+0)),param_1 + iVar3 + 1,2);
  iVar3 = *param_2;
  *param_2 = iVar3 + 2;
  bVar1 = param_1[iVar3 + 2];
  *param_2 = iVar3 + 3;
  uVar2 = param_1[iVar3 + 3];
  *param_2 = iVar3 + 4;
  game_83c510d4((uchar *)&(*(int *)(native_locals+4)),param_1 + iVar3 + 4,4);
  *param_2 = *param_2 + 4;
  uVar4 = game_83c4b0a4(0x83cc6620,(*(ushort (*)[2])(native_locals+0))[0],'\x01');
  uVar5 = (uint)((uVar4 + 2 & 0xffff) < 2);
  if ((uVar5 == 0) &&
     (uVar5 = (uint)(*(ushort *)(&DAT_83cc66d8 + uVar4 * 4) < (ushort)bVar1), uVar5 == 0)) {
    if (uVar2 == '\x01') {
      game_83c4ac74(-0x7c3399e0,(*(ushort (*)[2])(native_locals+0))[0],1,(ushort)bVar1);
      *param_2 = 1;
    }
    else {
      *param_2 = 1;
    }
    uVar5 = (uint)*param_1 * 4 + 1 + (*(int *)(native_locals+4));
    *param_2 = uVar5;
  }
  return uVar5;
}
