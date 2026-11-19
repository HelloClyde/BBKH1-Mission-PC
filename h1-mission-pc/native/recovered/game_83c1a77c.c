#include "recovered.h"

uint game_83c1a77c(uint param_1)

{
  _Alignas(16) byte native_locals[160];
  uint uVar1;
  int iVar2;
  H1GuiApi_914 *pHVar3;
  uchar *argument2;
  uint uVar4;
  int iVar5;








  uVar4 = 1;
  do {
    game_83c15d9c(uVar4,(uint)(*(uchar (*)[56])(native_locals+32)));
    iVar5 = 0x2a;
    if ((uVar4 & 1) == 0) {
      iVar5 = 0xd0;
    }
    uVar1 = game_83c1a9d8((char *)(*(uchar (*)[56])(native_locals+32)),(uint)(*(undefined1 (*)[12])(native_locals+0)));
    if (uVar1 == 0) {
      iVar2 = game_83c50d94(&DAT_83c6a7cc);
      pHVar3 = h1_gui->api_914;
      argument2 = &DAT_83c6a7cc;
    }
    else {
      game_83c1abcc((uchar)uVar4,&(*(ushort *)(native_locals+96)),&(*(uchar *)(native_locals+98)),(*(uchar (*)[5])(native_locals+99)));
      game_83c510ac((*(uchar (*)[56])(native_locals+32)),'\0',0x32);
      game_83c510ac((*(uchar (*)[8])(native_locals+88)),'\0',5);
      game_83c51088((char *)(*(uchar (*)[56])(native_locals+32)),(*(char (*)[20])(native_locals+12)));
      game_83c676b0((char *)(*(uchar (*)[56])(native_locals+32)),&DAT_83c6a7d0);
      (*h1_gui->api_880)((uint)(*(ushort *)(native_locals+96)),(uint)(*(uchar (*)[8])(native_locals+88)),10);
      game_83c676b0((char *)(*(uchar (*)[56])(native_locals+32)),(char *)(*(uchar (*)[8])(native_locals+88)));
      game_83c676b0((char *)(*(uchar (*)[56])(native_locals+32)),&DAT_83c6a7d4);
      game_83c676b0((char *)(*(uchar (*)[56])(native_locals+32)),&DAT_83c6a7d8);
      iVar2 = game_83c50d94((char *)(*(uchar (*)[56])(native_locals+32)));
      pHVar3 = h1_gui->api_914;
      argument2 = (*(uchar (*)[56])(native_locals+32));
    }
    (*pHVar3)((int)((iVar5 + (iVar2 * -6 + 0x9bU >> 1)) * 0x10000) >> 0x10,
              ((int)(uVar4 - 1) >> 1) * 0x15 + 0x46,(uint)argument2,param_1,1);
    uVar1 = uVar4 + 1;
    uVar4 = uVar1 & 0xff;
  } while (uVar4 < 0xd);
  return uVar1;
}
