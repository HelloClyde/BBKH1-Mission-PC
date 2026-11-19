#include "recovered.h"

uint game_83c1ab24(uchar param_1)

{
  _Alignas(16) byte native_locals[96];
  int iVar1;







  (*(undefined4 *)(native_locals+56)) = DAT_83c6a7dc;
  (*(undefined4 *)(native_locals+60)) = DAT_83c6a7e0;
  (*(undefined4 *)(native_locals+64)) = DAT_83c6a7e4;
  (*(undefined2 *)(native_locals+68)) = DAT_83c6a7e8;
  (*(undefined1 *)(native_locals+70)) = DAT_83c6a7ea;
  iVar1 = game_83c11cf0((uint)&(*(undefined4 *)(native_locals+56)));
  if (iVar1 != 0) {
    game_83c15d9c((uint)param_1,(uint)(*(undefined1 (*)[56])(native_locals+0)));
    (*h1_gui->api_91c)((uint)(*(undefined1 (*)[56])(native_locals+0)));
    DAT_83c793ea = 0;
  }
  return (uint)(iVar1 != 0);
}
