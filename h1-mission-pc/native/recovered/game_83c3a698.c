#include "recovered.h"

uint game_83c3a698(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[48];
  bool bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;


  uVar2 = DAT_83c793c4;
  iVar4 = *param_2;
  bVar1 = DAT_83c793c4 < DAT_83c79422;
  *param_2 = iVar4 + 1;
  if (bVar1) {
    uVar3 = iVar4 + 0x4f;
    *param_2 = uVar3;
  }
  else {
    DAT_83c79422 = uVar2;
    uVar7 = 0;
    uVar3 = 0;
    do {
      uVar5 = 0;
      do {
        game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + *param_2),2);
        iVar4 = *param_2;
        uVar6 = uVar5 + 1 & 0xff;
        (&DAT_83c7e7e0)[uVar5 + uVar3 * 4 + uVar7 * 5] = (*(undefined2 (*)[4])(native_locals+0))[0];
        *param_2 = iVar4 + 2;
        uVar5 = uVar6;
      } while (uVar6 < 0xd);
      uVar7 = uVar7 + 1 & 0xff;
      uVar3 = uVar7 << 1;
    } while (uVar7 < 3);
  }
  return uVar3;
}
