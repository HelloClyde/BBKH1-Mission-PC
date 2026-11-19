#include "recovered.h"

uint game_83c3b544(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  uint uVar2;


  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  DAT_83cc663c = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 2),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  DAT_83cc663e = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 2),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  DAT_83cc6640 = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 2),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  DAT_83cc6642 = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 2),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  DAT_83cc6644 = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 2),2);
  iVar1 = *param_2;
  *param_2 = iVar1 + 2;
  DAT_83cc6658 = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c510d4((uchar *)(*(undefined2 (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 2),2);
  *param_2 = *param_2 + 2;
  DAT_83cc665a = (*(undefined2 (*)[4])(native_locals+0))[0];
  game_83c06774(-0x7c3399e0);
  uVar2 = game_83c05da4(-0x7c3399e0,'\0','\x01');
  return uVar2;
}
