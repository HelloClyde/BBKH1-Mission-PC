#include "recovered.h"

uint game_83c39878(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;


  iVar4 = *param_2;
  iVar2 = iVar4 + 1;
  *param_2 = iVar2;
  bVar1 = *(byte *)(param_1 + iVar2);
  iVar4 = iVar4 + 2;
  *param_2 = iVar4;
  game_83c510d4((uchar *)(*(ushort (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar4),2);
  *param_2 = *param_2 + 2;
  uVar3 = game_83c263c4((int)(&DAT_83cc6620 + (uint)bVar1 * 0x3ec),(*(ushort (*)[4])(native_locals+0))[0],'\0');
  return uVar3;
}
