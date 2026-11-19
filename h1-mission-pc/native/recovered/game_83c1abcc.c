#include "recovered.h"

uint game_83c1abcc(uchar param_1,ushort *param_2,uchar *param_3,uchar *param_4)

{
  _Alignas(16) byte native_locals[208];
  uint argument3;
  uint uVar1;
  H1GuiApi_924 *pHVar2;












  game_83c15d9c((uint)param_1,(uint)&(*(uchar *)(native_locals+0)));
  argument3 = (*h1_gui->api_934)((uint)&(*(uchar *)(native_locals+0)),0x83c6a72c);
  uVar1 = 0;
  if (argument3 != 0) {
    game_83c510ac(&(*(uchar *)(native_locals+0)),'\0',0x10);
    (*h1_gui->api_940)((uint)&(*(uchar *)(native_locals+0)),0x10,1,argument3);
    if (((*(uchar *)(native_locals+0)) != 'V') ||
       ((((uVar1 = 0x1c, (*(char *)(native_locals+1)) == 'E' && ((*(char *)(native_locals+2)) == 'R')) && ((*(char *)(native_locals+3)) == 'S')) &&
        ((((*(char *)(native_locals+4)) == 'I' && ((*(char *)(native_locals+5)) == 'O')) && (uVar1 = 0x2c, (*(char *)(native_locals+6)) != 'N')))))) {
      uVar1 = 0x1c;
    }
    (*h1_gui->api_944)(argument3,uVar1,0);
    (*h1_gui->api_940)((uint)(*(undefined1 (*)[25])(native_locals+56)),0x1c,1,argument3);
    game_83c349c0((int)(*(undefined1 (*)[25])(native_locals+56)),0x1c);
    *param_3 = (*(uchar *)(native_locals+83));
    *param_4 = (*(uchar *)(native_locals+81));
    (*h1_gui->api_940)((uint)(*(ushort (*)[40])(native_locals+88)),0x50,1,argument3);
    game_83c349c0((int)(*(ushort (*)[40])(native_locals+88)),0x50);
    pHVar2 = h1_gui->api_924;
    *param_2 = (*(ushort (*)[40])(native_locals+88))[0];
    (*pHVar2)(argument3);
    uVar1 = 1;
  }
  return uVar1;
}
