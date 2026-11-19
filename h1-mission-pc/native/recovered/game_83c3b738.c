#include "recovered.h"

uint game_83c3b738(ushort param_1)

{
  _Alignas(16) byte native_locals[40];
  int iVar1;
  uint uVar2;
  uchar *puVar3;


  DAT_83c79480 = (uchar *)0x0;
  DAT_83c793b4 = 0;
  DAT_83c79480 = (uchar *)game_83c1d918((uint)param_1);
  if (DAT_83c79480 != (uchar *)0x0) {
    game_83c510d4((*(uchar (*)[16])(native_locals+0)),DAT_83c79480,10);
    iVar1 = game_83c67720((*(uchar (*)[16])(native_locals+0)),(uchar *)s_SCRIPT_83c6a940,6);
    if (iVar1 == 0) {
      puVar3 = DAT_83c79480 + 10;
      DAT_83c79424 = 1;
      DAT_83c793b4 = (uint)DAT_83c79480[10] * 4 + 1;
      DAT_83c79480 = puVar3;
      uVar2 = game_83c37c74(&DAT_83c79424,(int)puVar3,&DAT_83c793b4);
      return (uint)(uVar2 != 0);
    }
  }
  DAT_83c793ea = 3;
  return 0;
}
