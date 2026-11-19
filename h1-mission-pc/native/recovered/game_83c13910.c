#include "recovered.h"

uint game_83c13910(uint param_1,uint param_2,uint param_3)

{
  _Alignas(16) byte native_locals[80];
  uint uVar1;
  int iVar2;
  int iVar3;


  uVar1 = (*h1_gui->api_898)();
  if (uVar1 == 0) {
    uVar1 = 0;
  }
  else {
    (*h1_gui->api_908)(0,uVar1);
    (*h1_gui->api_900)(0x15f9fc,uVar1);
    (*h1_gui->api_8fc)(0,uVar1);
    (*h1_gui->api_8a0)(uVar1,param_3);
    game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+0)));
    audio_play_sample(1,(*(int (*)[8])(native_locals+0)),1,1);
    iVar2 = game_83c50d94((char *)param_1);
    iVar2 = iVar2 * 0x60000 + 0x100000 >> 0x10;
    iVar3 = 0x1e0 - iVar2 >> 1;
    resource_draw_blended((uint)DAT_83c79460,(short)((uint)((iVar3 + -1) * 0x10000) >> 0x10),0x4f,
                 (short)((uint)((iVar2 + 2) * 0x10000) >> 0x10),0x22,0,0,param_3,0,0x28);
    (*h1_gui->api_8e4)((iVar3 + 2) * 0x10000 >> 0x10,0x52,(iVar3 + iVar2 + -3) * 0x10000 >> 0x10,
                       0x6d,0,param_3);
    (*h1_gui->api_910)((iVar3 + 8) * 0x10000 >> 0x10,0x5a,param_1,param_3);
    if (param_3 != 0) {
      (*h1_gui->api_8a0)(0,param_3);
    }
    game_83c1382c(param_2);
    (*h1_gui->api_8a0)(param_3,uVar1);
    (*h1_gui->api_89c)(uVar1);
    audio_play_sample(1,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+0)));
    uVar1 = resource_release(0x2717);
  }
  return uVar1;
}
