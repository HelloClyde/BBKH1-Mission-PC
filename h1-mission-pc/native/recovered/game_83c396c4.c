#include "recovered.h"

uint game_83c396c4(int param_1,int *param_2,char param_3)

{
  _Alignas(16) byte native_locals[40];
  char cVar1;
  int iVar2;
  uchar *puVar3;
  undefined3 extraout_var;
  int iVar4;
  uint uVar5;



  iVar4 = *param_2 + 2;
  iVar2 = *param_2 + 1;
  *param_2 = iVar2;
  uVar5 = (uint)*(byte *)(param_1 + iVar2);
  *param_2 = iVar4;
  puVar3 = game_83c510d4((uchar *)(*(short (*)[3])(native_locals+2)),(uchar *)(param_1 + iVar4),2);
  *param_2 = *param_2 + 2;
  if (uVar5 == 0) {
    if ((*(short (*)[3])(native_locals+2))[0] == 0) {
      return (uint)puVar3;
    }
    cVar1 = game_83c0bc24((*(short (*)[3])(native_locals+2))[0],(*(byte (*)[2])(native_locals+0)));
    if (CONCAT31(extraout_var,cVar1) == 0) {
      return 0;
    }
    uVar5 = (uint)(*(byte (*)[2])(native_locals+0))[0];
    if (1 < CONCAT31(extraout_var,cVar1)) {
      return 0;
    }
  }
  else if ((*(short (*)[3])(native_locals+2))[0] != 0) {
    return 1;
  }
  if (param_3 == '\x01') {
    uVar5 = game_83c0bb4c(uVar5);
  }
  else {
    uVar5 = game_83c0bb90(uVar5);
  }
  return uVar5;
}
