#include "recovered.h"

uint game_83c3aa1c(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[48];
  int iVar1;
  uint uVar2;
  uint uVar3;



  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  *param_2 = *param_2 + 2;
  DAT_83cc0ed8 = (*(ushort (*)[2])(native_locals+0))[0];
  if ((*(ushort (*)[2])(native_locals+0))[0] != 0) {
    DAT_83caa870 = resource_load((uint)(*(ushort (*)[2])(native_locals+0))[0],&(*(int *)(native_locals+4)));
    if (DAT_83caa870 != 0) {
      DAT_83caa890 = 1;
      DAT_83caa874 = (*(int *)(native_locals+4));
      DAT_83caa891 = 0;
    }
  }
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+0)),(uchar *)(param_1 + *param_2),2);
  *param_2 = *param_2 + 2;
  DAT_83cc0eda = (*(ushort (*)[2])(native_locals+0))[0];
  if ((*(ushort (*)[2])(native_locals+0))[0] == 0) {
    uVar3 = 0;
  }
  else {
    DAT_83cdf760 = resource_load((uint)(*(ushort (*)[2])(native_locals+0))[0],&(*(int *)(native_locals+4)));
    uVar3 = 0;
    if (DAT_83cdf760 != 0) {
      DAT_83cdf780 = 1;
      DAT_83cdf764 = (*(int *)(native_locals+4));
      DAT_83cdf781 = 0;
    }
  }
  do {
    game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+0)),(uchar *)(param_1 + *param_2),2);
    iVar1 = uVar3 * 0x24;
    *param_2 = *param_2 + 2;
    (&DAT_83cc0edc)[uVar3] = (*(ushort (*)[2])(native_locals+0))[0];
    if ((*(ushort (*)[2])(native_locals+0))[0] == 0) {
      (&DAT_83cafca0)[iVar1] = 0xff;
      (&DAT_83cafca1)[iVar1] = 0;
      (&DAT_83cafc80)[uVar3 * 9] = 0;
      (&DAT_83cafc84)[uVar3 * 9] = 0;
    }
    else {
      uVar2 = resource_load((uint)(*(ushort (*)[2])(native_locals+0))[0],&(*(int *)(native_locals+4)));
      (&DAT_83cafc84)[uVar3 * 9] = (*(int *)(native_locals+4));
      (&DAT_83cafca0)[iVar1] = 1;
      (&DAT_83cafca1)[iVar1] = 0;
      (&DAT_83cafc80)[uVar3 * 9] = uVar2;
    }
    uVar2 = uVar3 + 1;
    uVar3 = uVar2 & 0xff;
  } while (uVar3 < 5);
  return uVar2;
}
