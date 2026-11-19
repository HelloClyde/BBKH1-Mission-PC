#include "recovered.h"

int game_83c11cf0(uint param_1)

{
  _Alignas(16) byte native_locals[160];
  uint argument1;
  uint argument1_00;
  uint uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  uint argument0;
  uint argument0_00;
  uint argument0_01;












  argument1 = (*h1_gui->api_898)();
  (*(int *)(native_locals+80)) = 0xff;
  if (argument1 != 0) {
    argument1_00 = (*h1_gui->api_898)();
    (*(int *)(native_locals+80)) = 0xff;
    if (argument1_00 != 0) {
      (*h1_gui->api_900)(0xffffff,argument1);
      (*(int *)(native_locals+80)) = 0xff;
      (*h1_gui->api_8fc)(0,argument1);
      (*(int *)(native_locals+92)) = 1;
      (*(int *)(native_locals+96)) = 1;
      (*h1_gui->api_908)(0,argument1);
      (*h1_gui->api_900)(0xffffff,argument1_00);
      (*h1_gui->api_8fc)(0,argument1_00);
      (*h1_gui->api_908)(0,argument1_00);
      (*h1_gui->api_8a0)(argument1,0);
      (*h1_gui->api_8a0)(argument1_00,argument1);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+48)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      uVar1 = game_83c50d94((char *)param_1);
      argument0_01 = (int)(((uint)DAT_83c6ad14 + ((int)((uVar1 & 0xff) * -6 + 0xc4) >> 1) + 0xc) *
                          0x10000) >> 0x10;
      uVar1 = (int)((DAT_83c6ad16 + 0xf) * 0x10000) >> 0x10;
      game_83c37b40(99,'\x01',0x17);
      (*(uint *)(native_locals+84)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x18);
      (*(uint *)(native_locals+88)) = (uint)DAT_83c793a8;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 2) {
          iVar2 = (int)(*(short *)(native_locals+8));
          iVar3 = (int)(*(short *)(native_locals+10));
          (*(int *)(native_locals+96)) = 1;
          if ((((((int)(short)DAT_83c6ad14 + (int)DAT_83c6ad24 < iVar2) &&
                (iVar2 < (int)(short)DAT_83c6ad14 + (int)DAT_83c6ad24 + (int)DAT_83c6ad28)) &&
               ((int)(short)DAT_83c6ad16 + (int)DAT_83c6ad26 < iVar3)) &&
              ((*(int *)(native_locals+80)) = 0,
              iVar3 < (int)(short)DAT_83c6ad16 + (int)DAT_83c6ad26 + (int)DAT_83c6ad2a)) ||
             ((((int)(short)DAT_83c6ad14 + (int)DAT_83c6ad2c < iVar2 &&
               (iVar2 < (int)(short)DAT_83c6ad14 + (int)DAT_83c6ad2c + (int)DAT_83c6ad30)) &&
              (((int)(short)DAT_83c6ad16 + (int)DAT_83c6ad2e < iVar3 &&
               ((*(int *)(native_locals+80)) = 1,
               iVar3 < (int)(short)DAT_83c6ad16 + (int)DAT_83c6ad2e + (int)DAT_83c6ad32)))))) break;
          (*(int *)(native_locals+80)) = 0xff;
        }
        else if ((*(int *)(native_locals+0)) < 3) {
          iVar2 = (int)(*(short *)(native_locals+8));
          if ((*(int *)(native_locals+0)) == 1) {
            iVar3 = (int)(*(short *)(native_locals+10));
            if ((((int)(short)DAT_83c6ad14 + (int)DAT_83c6ad24 < iVar2) &&
                (iVar2 < (int)(short)DAT_83c6ad14 + (int)DAT_83c6ad24 + (int)DAT_83c6ad28)) &&
               (((int)(short)DAT_83c6ad16 + (int)DAT_83c6ad26 < iVar3 &&
                (iVar3 < (int)(short)DAT_83c6ad16 + (int)DAT_83c6ad26 + (int)DAT_83c6ad2a)))) {
              audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
              (*(int *)(native_locals+80)) = 0;
              (*(int *)(native_locals+96)) = 1;
            }
            else if (((((int)(short)DAT_83c6ad14 + (int)DAT_83c6ad2c < iVar2) &&
                      (iVar2 < (int)(short)DAT_83c6ad14 + (int)DAT_83c6ad2c + (int)DAT_83c6ad30)) &&
                     ((int)(short)DAT_83c6ad16 + (int)DAT_83c6ad2e < iVar3)) &&
                    (iVar3 < (int)(short)DAT_83c6ad16 + (int)DAT_83c6ad2e + (int)DAT_83c6ad32)) {
              audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
              (*(int *)(native_locals+80)) = 1;
              (*(int *)(native_locals+96)) = 1;
            }
            else {
              (*(int *)(native_locals+80)) = 0xff;
            }
          }
        }
        else if ((*(int *)(native_locals+0)) == 0x12) {
          if ((*(uint *)(native_locals+4)) == 1) {
            (*(int *)(native_locals+80)) = 0;
LAB_83c124fc:
            (*(int *)(native_locals+92)) = 0;
          }
          else if ((*(uint *)(native_locals+4)) == 0x1c) {
            (*(int *)(native_locals+80)) = 1;
            goto LAB_83c124fc;
          }
          audio_play_sample(5,(*(int (*)[8])(native_locals+48)),1,1);
        }
        if (((*(int *)(native_locals+0)) == 0x10) && ((uint)DAT_83cc1050 == ((*(uint *)(native_locals+4)) & 0xffff))) {
          game_83c15970();
        }
        if ((*(int *)(native_locals+96)) == 1) {
          (*(int *)(native_locals+96)) = 0;
          (*h1_gui->api_8a0)(argument1_00,argument1);
          resource_draw((*(uint *)(native_locals+84)),DAT_83c6ad14,DAT_83c6ad16,DAT_83c6ad18,DAT_83c6ad1a,0,0,
                       argument1_00,0);
          (*h1_gui->api_900)(0,argument1_00);
          uVar5 = (int)((uVar1 - 1) * 0x10000) >> 0x10;
          argument0_00 = (int)((argument0_01 - 1) * 0x10000) >> 0x10;
          (*h1_gui->api_914)(argument0_00,uVar5,param_1,argument1_00,1);
          (*h1_gui->api_914)(argument0_01,uVar5,param_1,argument1_00,1);
          argument0 = (int)((argument0_01 + 1) * 0x10000) >> 0x10;
          (*h1_gui->api_914)(argument0,uVar5,param_1,argument1_00,1);
          (*h1_gui->api_914)(argument0_00,uVar1,param_1,argument1_00,1);
          (*h1_gui->api_914)(argument0,uVar1,param_1,argument1_00,1);
          uVar5 = (int)((uVar1 + 1) * 0x10000) >> 0x10;
          (*h1_gui->api_914)(argument0_00,uVar5,param_1,argument1_00,1);
          (*h1_gui->api_914)(argument0_01,uVar5,param_1,argument1_00,1);
          (*h1_gui->api_914)(argument0,uVar5,param_1,argument1_00,1);
          (*h1_gui->api_900)(0x16d0fe,argument1_00);
          (*h1_gui->api_914)(argument0_01,uVar1,param_1,argument1_00,1);
          if ((*(int *)(native_locals+80)) != 0xff) {
            resource_draw((*(uint *)(native_locals+88)),DAT_83c6ad14 + (&DAT_83c6ad24)[(*(int *)(native_locals+80)) * 4],
                         DAT_83c6ad16 + (&DAT_83c6ad26)[(*(int *)(native_locals+80)) * 4],
                         (&DAT_83c6ad28)[(*(int *)(native_locals+80)) * 4],(&DAT_83c6ad2a)[(*(int *)(native_locals+80)) * 4],0,
                         (short)(*(int *)(native_locals+80)) + (&DAT_83c6ad2a)[(*(int *)(native_locals+80)) * 4] * (short)(*(int *)(native_locals+80)),
                         argument1_00,0);
          }
          (*h1_gui->api_8a0)(0,argument1_00);
        }
      } while ((*(int *)(native_locals+92)) != 0);
      pcVar4 = &DAT_83cc1080 + (*(uint *)(native_locals+84));
      (*h1_gui->api_8a0)(0,argument1);
      (*h1_gui->api_89c)(argument1);
      (*h1_gui->api_89c)(argument1_00);
      if (*pcVar4 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+84)) * 0xc));
        *pcVar4 = '\0';
      }
      pcVar4 = &DAT_83cc1080 + (*(uint *)(native_locals+88));
      if (*pcVar4 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+88)) * 0xc));
        *pcVar4 = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
      resource_release(0x2717);
    }
  }
  return (*(int *)(native_locals+80));
}
