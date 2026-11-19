#include "recovered.h"

uint game_83c3a5ac(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[48];
  bool bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;


  uVar2 = DAT_83c793c4;
  iVar5 = *param_2;
  bVar1 = DAT_83c793c4 < DAT_83c79422;
  *param_2 = iVar5 + 1;
  if (bVar1) {
    uVar3 = iVar5 + 0x51;
    *param_2 = uVar3;
  }
  else {
    DAT_83c79422 = uVar2;
    uVar6 = 0;
    do {
      uVar3 = 0;
      do {
        game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + *param_2),2);
        iVar4 = *param_2;
        iVar5 = uVar6 * 4 + uVar3;
        uVar3 = uVar3 + 1 & 0xff;
        (&DAT_83cdf790)[iVar5] = (*(undefined2 (*)[4])(native_locals+0))[0];
        *param_2 = iVar4 + 2;
      } while (uVar3 < 4);
      uVar3 = uVar6 + 1;
      uVar6 = uVar3 & 0xff;
    } while (uVar6 < 10);
  }
  return uVar3;
}
