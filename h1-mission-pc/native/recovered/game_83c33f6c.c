#include "recovered.h"

uint game_83c33f6c(uint param_1,uint param_2)

{
  _Alignas(16) byte native_locals[40];
  char cVar1;
  uchar *argument0;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;


  (*h1_gui->api_944)(param_1,param_2,0);
  argument0 = (uchar *)(*h1_gui->api_860)(0x96);
  uVar2 = 0;
  if (argument0 != (uchar *)0x0) {
    game_83c510ac(argument0,'\0',0x96);
    (*h1_gui->api_940)((uint)argument0,0x96,1,param_1);
    game_83c349c0((int)argument0,0x96);
    game_83c510d4(&DAT_83c79438,argument0,1);
    game_83c510d4((uchar *)&DAT_83c79490,argument0 + 1,6);
    game_83c510d4((uchar *)&DAT_83c793ac,argument0 + 7,4);
    game_83c510d4((uchar *)&DAT_83c7942c,argument0 + 0xb,4);
    game_83c510d4((uchar *)&DAT_83c793f8,argument0 + 0xf,4);
    game_83c510d4((uchar *)&DAT_83c79470,argument0 + 0x13,4);
    game_83c510d4((uchar *)&DAT_83c79400,argument0 + 0x17,4);
    game_83c510d4((uchar *)&DAT_83c793d0,argument0 + 0x1b,4);
    game_83c510d4(&DAT_83c793eb,argument0 + 0x1f,1);
    game_83c510d4(&DAT_83c793e2,argument0 + 0x20,1);
    game_83c510d4(&DAT_83c793f4,argument0 + 0x21,1);
    game_83c510d4((uchar *)&DAT_83c79404,argument0 + 0x22,4);
    game_83c510d4(&DAT_83c793f5,argument0 + 0x26,1);
    game_83c510d4(&DAT_83c79458,argument0 + 0x27,1);
    game_83c510d4((uchar *)&DAT_83c79422,argument0 + 0x28,2);
    game_83c510d4((uchar *)&DAT_83cc52f0,argument0 + 0x2a,10);
    game_83c510d4((uchar *)&DAT_83c793fc,argument0 + 0x34,2);
    game_83c510d4((uchar *)&DAT_83c793a6,argument0 + 0x36,2);
    game_83c510d4((uchar *)&DAT_83c79456,argument0 + 0x38,2);
    game_83c510d4((uchar *)&DAT_83cc0ed8,argument0 + 0x3a,0xe);
    game_83c510d4((uchar *)&DAT_83c793a4,argument0 + 0x48,2);
    uVar6 = 1;
    (*h1_gui->api_864)((uint)argument0);
    (*h1_gui->api_944)(param_1,0x27de,0);
    (*h1_gui->api_940)(0x83caa790,4,0x14,param_1);
    game_83c349c0(-0x7c355870,0x50);
    (*h1_gui->api_940)(0x83cc56a0,0x10,0x28,param_1);
    game_83c349c0(-0x7c33a960,0x280);
    (*h1_gui->api_940)(0x83c79b20,4,300,param_1);
    game_83c349c0(-0x7c3864e0,0x4b0);
    (*h1_gui->api_940)(0x83cdc5f0,0x14,0x28,param_1);
    game_83c349c0(-0x7c323a10,800);
    (*h1_gui->api_940)(0x83caa7f0,2,0x3c,param_1);
    game_83c349c0(-0x7c355810,0x78);
    (*h1_gui->api_940)(DAT_83c793c0,400,1,param_1);
    game_83c349c0(DAT_83c793c0,400);
    (*h1_gui->api_940)(0x83c795a0,4,0x32,param_1);
    game_83c349c0(-0x7c386a60,200);
    (*h1_gui->api_940)(0x83c7e830,4,10,param_1);
    game_83c349c0(-0x7c3817d0,0x28);
    (*h1_gui->api_940)(0x83cdc910,0x5c,0x14,param_1);
    game_83c349c0(-0x7c3236f0,0x730);
    (*h1_gui->api_940)(0x83cc5310,0xb6,5,param_1);
    game_83c349c0(-0x7c33acf0,0x38e);
    (*h1_gui->api_940)(0x83cc65b0,2,0x32,param_1);
    game_83c349c0(-0x7c339a50,100);
    (*h1_gui->api_940)(0x83cdf790,2,0x28,param_1);
    game_83c349c0(-0x7c320870,0x50);
    (*h1_gui->api_940)(0x83c7e7e0,2,0x27,param_1);
    game_83c349c0(-0x7c381820,0x4e);
    (*h1_gui->api_940)((uint)(*(ushort (*)[4])(native_locals+0)),2,1,param_1);
    game_83c349c0((int)(*(ushort (*)[4])(native_locals+0)),2);
    (*h1_gui->api_940)(0x83cc0fc0,1,100,param_1);
    game_83c349c0(-0x7c33f040,100);
    uVar2 = 0;
    do {
      puVar4 = &DAT_83cc5920 + uVar6;
      if (((int)(uint)(byte)(&DAT_83cc0fc0)[uVar2] >> (uVar6 & 7) & 1U) != 0) {
        uVar2 = game_83c1e0b0();
        cVar1 = DAT_83c793dc;
        *puVar4 = uVar2;
        if (cVar1 == '\x01') {
          (*h1_gui->api_940)(uVar2,0x14,1,param_1);
          game_83c349c0(*puVar4,0x14);
          (*h1_gui->api_940)(*puVar4 + 0x14,0x2c,1,param_1);
          uVar3 = 0x2c;
          uVar2 = *puVar4 + 0x14;
        }
        else {
          if (cVar1 != '\x02') goto LAB_83c34504;
          (*h1_gui->api_940)(uVar2,0x4c,1,param_1);
          uVar2 = *puVar4;
          uVar3 = 0x4c;
        }
        game_83c349c0(uVar2,uVar3);
      }
LAB_83c34504:
      uVar6 = uVar6 + 1 & 0xffff;
      uVar2 = uVar6 >> 3;
    } while (uVar6 < 800);
    (*h1_gui->api_940)((uint)(*(ushort (*)[4])(native_locals+0)),2,1,param_1);
    game_83c349c0((int)(*(ushort (*)[4])(native_locals+0)),2);
    uVar2 = 0;
    if ((*(ushort (*)[4])(native_locals+0))[0] == 0) {
LAB_83c3454c:
      uVar2 = 1;
    }
    else {
      iVar5 = 0;
      do {
        (*h1_gui->api_940)((uint)(&DAT_83caa9b0 + uVar2 * 0x54 + iVar5 * 0x40),0x1a8,1,param_1);
        game_83c349c0((int)(&DAT_83caa9b0 + uVar2 * 0x54 + iVar5 * 0x40),0x1a8);
        uVar2 = uVar2 + 1 & 0xffff;
        if ((*(ushort (*)[4])(native_locals+0))[0] <= uVar2) goto LAB_83c3454c;
        iVar5 = uVar2 << 1;
      } while (uVar2 < 0x32);
      uVar2 = 1;
    }
  }
  return uVar2;
}
