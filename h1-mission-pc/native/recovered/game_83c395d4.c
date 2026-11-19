#include "recovered.h"

uint game_83c395d4(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  short sVar1;
  int iVar2;
  undefined2 extraout_var;
  uint uVar3;




  iVar2 = *param_2;
  *param_2 = iVar2 + 1;
  game_83c510d4((uchar *)&(*(ushort *)(native_locals+0)),(uchar *)(param_1 + iVar2 + 1),2);
  iVar2 = *param_2;
  *param_2 = iVar2 + 2;
  game_83c510d4((uchar *)(*(ushort (*)[2])(native_locals+4)),(uchar *)(param_1 + iVar2 + 2),2);
  uVar3 = (uint)(*(ushort *)(native_locals+0));
  *param_2 = *param_2 + 2;
  if (uVar3 == 0) {
    if ((*(ushort (*)[2])(native_locals+4))[0] == 0) {
      return 0;
    }
    sVar1 = game_83c11bd8((*(ushort (*)[2])(native_locals+4))[0],&(*(ushort *)(native_locals+2)));
    uVar3 = CONCAT22(extraout_var,sVar1);
    if (uVar3 == 0) {
      return 0;
    }
    if (1 < uVar3) {
      return uVar3;
    }
    uVar3 = (uint)(*(ushort *)(native_locals+2));
  }
  else if ((*(ushort (*)[2])(native_locals+4))[0] != 0) {
    return (uint)(*(ushort (*)[2])(native_locals+4))[0];
  }
  uVar3 = game_83c11c3c(uVar3);
  return uVar3;
}
