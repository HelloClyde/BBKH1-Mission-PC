#include "recovered.h"

uint game_83c38570(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[32];
  int iVar1;
  uint uVar2;
  byte *pbVar3;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  uVar2 = 1 << ((*(ushort (*)[4])(native_locals+0))[0] & 7);
  *param_2 = *param_2 + 2;
  if ((*(ushort (*)[4])(native_locals+0))[0] < 0xc80) {
    pbVar3 = (byte *)(DAT_83c793c0 + (uint)((*(ushort (*)[4])(native_locals+0))[0] >> 3));
    uVar2 = (uint)*pbVar3 & ~uVar2;
    *pbVar3 = (byte)uVar2;
  }
  return uVar2;
}
