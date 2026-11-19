#include "recovered.h"

uint game_83c38220(int param_1,int *param_2)

{
  _Alignas(16) byte native_locals[56];
  int iVar1;
  uint uVar2;
  uchar *puVar3;



  iVar1 = *param_2;
  *param_2 = iVar1 + 1;
  game_83c510d4((uchar *)(*(ushort (*)[4])(native_locals+0)),(uchar *)(param_1 + iVar1 + 1),2);
  *param_2 = *param_2 + 2;
  game_83c15bf8();
  (*h1_gui->api_85c)();
  game_83c15cd8();
  DAT_83c79480 = (uchar *)0x0;
  DAT_83c793b4 = 0;
  DAT_83c793e8 = (*(ushort (*)[4])(native_locals+0))[0];
  DAT_83c79480 = (uchar *)game_83c1d918((uint)(*(ushort (*)[4])(native_locals+0))[0]);
  if (DAT_83c79480 != (uchar *)0x0) {
    game_83c510d4((*(uchar (*)[16])(native_locals+8)),DAT_83c79480,10);
    iVar1 = game_83c67720((*(uchar (*)[16])(native_locals+8)),(uchar *)s_SCRIPT_83c6a940,6);
    if (iVar1 == 0) {
      puVar3 = DAT_83c79480 + 10;
      DAT_83c79424 = 1;
      DAT_83c793b4 = (uint)DAT_83c79480[10] * 4 + 1;
      DAT_83c79480 = puVar3;
      game_83c37c74(&DAT_83c79424,(int)puVar3,&DAT_83c793b4);
      goto LAB_83c382cc;
    }
  }
  DAT_83c793ea = 3;
LAB_83c382cc:
  uVar2 = (*h1_system->api_60)();
  return uVar2;
}
