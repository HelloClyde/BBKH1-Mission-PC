#include "recovered.h"

uint game_83c38c60(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;





  iVar4 = *param_2 + 2;
  iVar2 = *param_2 + 1;
  *param_2 = iVar2;
  bVar1 = *(byte *)(param_1 + iVar2);
  *param_2 = iVar4;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_1 + iVar4),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+2)),(uchar *)(param_1 + iVar2 + 2),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+4)),(uchar *)(param_1 + iVar2 + 2),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((*(uchar (*)[2])(native_locals+6)),(uchar *)(param_1 + iVar2 + 2),2);
  *param_2 = *param_2 + 2;
  uVar3 = game_83c07460((uint)bVar1,(*(ushort *)(native_locals+0)),(*(ushort *)(native_locals+2)),(*(ushort *)(native_locals+4)));
  if (uVar3 == 0) {
    uVar3 = 0xfffffffe;
    DAT_83c793ea = 0xfe;
  }
  return uVar3;
}
