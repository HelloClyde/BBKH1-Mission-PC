#include "recovered.h"

uint game_83c12610(uint param_1)

{
  _Alignas(16) byte native_locals[160];
  uint uVar1;
  uint argument1;
  uint uVar2;
  char *pcVar3;
  uint uVar4;
  uint argument0;
  uint argument0_00;
  uint argument1_00;












  uVar1 = (*h1_gui->api_898)();
  if ((uVar1 == 0) || (argument1 = (*h1_gui->api_898)(), argument1 == 0)) {
    uVar1 = 0;
  }
  else {
    (*h1_gui->api_900)(0xffffff,uVar1);
    (*(int *)(native_locals+80)) = 0xff;
    (*h1_gui->api_8fc)(0,uVar1);
    (*(int *)(native_locals+92)) = 1;
    (*(int *)(native_locals+96)) = 1;
    (*h1_gui->api_908)(0,uVar1);
    (*h1_gui->api_900)(0xffffff,argument1);
    (*h1_gui->api_8fc)(0,argument1);
    (*h1_gui->api_908)(0,argument1);
    (*h1_gui->api_8a0)(uVar1,0);
    (*h1_gui->api_8a0)(argument1,uVar1);
    game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
    game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+48)));
    audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
    uVar2 = game_83c50d94((char *)param_1);
    uVar2 = (int)(((uint)DAT_83c6b104 + ((int)((uVar2 & 0xff) * -6 + 200) >> 1) + 0xc) * 0x10000) >>
            0x10;
    argument1_00 = (int)((DAT_83c6b106 + 0x14) * 0x10000) >> 0x10;
    game_83c37b40(99,'\x01',0x3e);
    (*(uint *)(native_locals+84)) = (uint)DAT_83c793a8;
    game_83c37b40(99,'\x01',0x3f);
    (*(uint *)(native_locals+88)) = (uint)DAT_83c793a8;
    do {
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+0)) == 2) {
        (*(int *)(native_locals+96)) = 1;
        if (((((short)DAT_83c6b104 + 0x55 < (int)(*(short *)(native_locals+8))) &&
             ((int)(*(short *)(native_locals+8)) < (short)DAT_83c6b104 + 0x86)) &&
            ((short)DAT_83c6b106 + 0x2f < (int)(*(short *)(native_locals+10)))) &&
           ((int)(*(short *)(native_locals+10)) < (short)DAT_83c6b106 + 0x49)) break;
        (*(int *)(native_locals+80)) = 0xff;
      }
      else if ((*(int *)(native_locals+0)) < 3) {
        if ((*(int *)(native_locals+0)) == 1) {
          if ((((short)DAT_83c6b104 + 0x55 < (int)(*(short *)(native_locals+8))) &&
              ((int)(*(short *)(native_locals+8)) < (short)DAT_83c6b104 + 0x86)) &&
             (((short)DAT_83c6b106 + 0x2f < (int)(*(short *)(native_locals+10)) &&
              ((int)(*(short *)(native_locals+10)) < (short)DAT_83c6b106 + 0x49)))) {
            audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
            (*(int *)(native_locals+80)) = 0;
            (*(int *)(native_locals+96)) = 1;
          }
          else {
            (*(int *)(native_locals+80)) = 0xff;
          }
        }
      }
      else if ((*(int *)(native_locals+0)) == 0x12) {
        if (((*(uint *)(native_locals+4)) == 1) || ((*(uint *)(native_locals+4)) == 0x1c)) {
          (*(int *)(native_locals+92)) = 0;
        }
        audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
      }
      if (((*(int *)(native_locals+0)) == 0x10) && ((uint)DAT_83cc1050 == ((*(uint *)(native_locals+4)) & 0xffff))) {
        game_83c15970();
      }
      if ((*(int *)(native_locals+96)) == 1) {
        (*(int *)(native_locals+96)) = 0;
        (*h1_gui->api_8a0)(argument1,uVar1);
        resource_draw((*(uint *)(native_locals+84)),DAT_83c6b104,DAT_83c6b106,DAT_83c6b108,DAT_83c6b10a,0,0,argument1,0);
        resource_draw((*(uint *)(native_locals+88)),DAT_83c6b104 + 0x55,DAT_83c6b106 + 0x2f,0x32,0x1b,DAT_83c6b09c,
                     DAT_83c6b09e,argument1,1);
        (*h1_gui->api_900)(0,argument1);
        uVar4 = (int)((argument1_00 - 1) * 0x10000) >> 0x10;
        argument0_00 = (int)((uVar2 - 1) * 0x10000) >> 0x10;
        (*h1_gui->api_914)(argument0_00,uVar4,param_1,argument1,1);
        (*h1_gui->api_914)(uVar2,uVar4,param_1,argument1,1);
        argument0 = (int)((uVar2 + 1) * 0x10000) >> 0x10;
        (*h1_gui->api_914)(argument0,uVar4,param_1,argument1,1);
        (*h1_gui->api_914)(argument0_00,argument1_00,param_1,argument1,1);
        (*h1_gui->api_914)(argument0,argument1_00,param_1,argument1,1);
        uVar4 = (int)((argument1_00 + 1) * 0x10000) >> 0x10;
        (*h1_gui->api_914)(argument0_00,uVar4,param_1,argument1,1);
        (*h1_gui->api_914)(uVar2,uVar4,param_1,argument1,1);
        (*h1_gui->api_914)(argument0,uVar4,param_1,argument1,1);
        (*h1_gui->api_900)(0x16d0fe,argument1);
        (*h1_gui->api_914)(uVar2,argument1_00,param_1,argument1,1);
        if ((*(int *)(native_locals+80)) != 0xff) {
          resource_draw((*(uint *)(native_locals+88)),DAT_83c6b104 + 0x55,DAT_83c6b106 + 0x2f,0x32,0x1b,DAT_83c6b0a0,
                       DAT_83c6b0a2,argument1,1);
        }
        (*h1_gui->api_8a0)(0,argument1);
      }
    } while ((*(int *)(native_locals+92)) != 0);
    pcVar3 = &DAT_83cc1080 + (*(uint *)(native_locals+84));
    (*h1_gui->api_8a0)(0,uVar1);
    (*h1_gui->api_89c)(uVar1);
    (*h1_gui->api_89c)(argument1);
    if (*pcVar3 != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+84)) * 0xc));
      *pcVar3 = '\0';
    }
    pcVar3 = &DAT_83cc1080 + (*(uint *)(native_locals+88));
    if (*pcVar3 != '\0') {
      (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+88)) * 0xc));
      *pcVar3 = '\0';
    }
    audio_play_sample(4,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
    resource_release(0x2715);
    audio_play_sample(5,(int *)0x0,0,0);
    (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
    uVar1 = resource_release(0x2717);
  }
  return uVar1;
}
