#include "recovered.h"

uint game_83c16cd0(void)

{
  _Alignas(16) byte native_locals[40];


  (*h1_gui->api_890)(1,0x1e);
  (*h1_gui->api_884)((uint)(*(ushort (*)[8])(native_locals+0)));
  (*h1_gui->api_888)((uint)(*(ushort (*)[8])(native_locals+0))[0]);
  DAT_83caa7e0 = 0x2b11;
  DAT_83c793c6 = 3;
  DAT_83caa7e8 = 0x1000;
  DAT_83caa7e4 = 1;
  game_83c510ac((uchar *)&DAT_83caa870,'\0',0x24);
  game_83c510ac((uchar *)&DAT_83cdf760,'\0',0x24);
  game_83c510ac((uchar *)&DAT_83cafc80,'\0',0xb4);
  game_83c510ac((uchar *)&DAT_83cc8d70,'\0',80000);
  (*h1_system->api_58)(0x83caa7e0);
  (*h1_system->api_60)();
  return 1;
}
