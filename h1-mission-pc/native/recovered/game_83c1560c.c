#include "recovered.h"

uint game_83c1560c(void)

{
  _Alignas(16) byte native_locals[104];
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;





  uVar2 = (*h1_gui->api_898)();
  if (uVar2 == 0) {
    uVar2 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar2);
    bVar1 = true;
    (*h1_gui->api_8fc)(0,uVar2);
    (*h1_gui->api_908)(0,uVar2);
    (*h1_gui->api_8a0)(uVar2,0);
    game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
    audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
    game_83c37b40(99,'\x01',0x2e);
    uVar4 = (uint)DAT_83c793a8;
    resource_draw_blended(uVar4,0,0,0x1e0,0x110,0,0,uVar2,1,0x3c);
    game_83c37b40(99,'\x01',9);
    uVar3 = (uint)DAT_83c793a8;
    resource_draw(uVar3,DAT_83c6aae8,DAT_83c6aaea,0x1a,0x12,DAT_83c6ab08,DAT_83c6ab0a,uVar2,1);
    (*h1_gui->api_8a0)(0,uVar2);
    do {
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+0)) == 2) {
        if (((0x2f < (int)(short)(*(uint *)(native_locals+8)) - 0x1adU) || ((int)(*(uint *)(native_locals+8)) >> 0x10 < 3)) ||
           (0x1b < (int)(*(uint *)(native_locals+8)) >> 0x10)) goto LAB_83c158f4;
        (*(int *)(native_locals+0)) = 0x10;
        (*(uint *)(native_locals+4)) = 1;
        (*h1_gui->api_858)(0x10,1,(*(uint *)(native_locals+8)));
      }
      else if ((*(int *)(native_locals+0)) == 0x10) {
        if (((*(uint *)(native_locals+4)) == 1) || ((*(uint *)(native_locals+4)) == 0x1c)) {
          bVar1 = false;
        }
LAB_83c158f4:
        if (((*(int *)(native_locals+0)) == 0x10) && ((uint)DAT_83cc1050 == ((*(uint *)(native_locals+4)) & 0xffff))) {
          game_83c15970();
        }
      }
    } while (bVar1);
    (*h1_gui->api_89c)(uVar2);
    if ((&DAT_83cc1080)[uVar4] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar4 * 0xc));
      (&DAT_83cc1080)[uVar4] = '\0';
    }
    if ((&DAT_83cc1080)[uVar3] != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar3 * 0xc));
      (&DAT_83cc1080)[uVar3] = '\0';
    }
    audio_play_sample(4,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
    uVar2 = resource_release(0x2715);
  }
  return uVar2;
}
