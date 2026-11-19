#include "recovered.h"

uint game_83c15d9c(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[40];
  char *pcVar1;


  game_83c510ac((*(uchar (*)[8])(native_locals+0)),'\0',3);
  (*h1_gui->api_880)(param_1 & 0xff,(uint)(*(uchar (*)[8])(native_locals+0)),10);
  game_83c51088((char *)param_2,&DAT_83c6a974);
  game_83c676b0((char *)param_2,&DAT_83c6a98c);
  game_83c676b0((char *)param_2,(char *)(*(uchar (*)[8])(native_locals+0)));
  game_83c676b0((char *)param_2,s__lysav_83c6a994);
  pcVar1 = game_83c676b0((char *)param_2,&DAT_83c6a6d0);
  return (uint)pcVar1;
}
