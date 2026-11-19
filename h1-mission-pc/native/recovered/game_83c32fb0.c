#include "recovered.h"

uint game_83c32fb0(uint param_1)

{
  _Alignas(16) byte native_locals[64];
  uchar *argument0;
  int iVar1;
  uint uVar2;
  uint uVar3;
  short sVar4;
  short *argument0_00;
  uint uVar5;



  game_83c510ac((*(uchar (*)[16])(native_locals+0)),'\0',0x10);
  game_83c51088((char *)(*(uchar (*)[16])(native_locals+0)),s_VERSION_2_0_83c6be80);
  (*h1_gui->api_94c)((uint)(*(uchar (*)[16])(native_locals+0)),0x10,1,param_1);
  game_83c348dc(-0x7c3399e0,0x2738);
  (*h1_gui->api_94c)(0x83cc6620,0x7d8,5,param_1);
  argument0 = (uchar *)(*h1_gui->api_860)(0x96);
  uVar5 = 0;
  if (argument0 != (uchar *)0x0) {
    game_83c510ac(argument0,'\0',0x96);
    game_83c510d4(argument0,(uchar *)&DAT_83c793c4,2);
    game_83c510d4(argument0 + 2,&DAT_83c793fe,1);
    game_83c510d4(argument0 + 3,(uchar *)&DAT_83c793e8,2);
    game_83c510d4(argument0 + 5,(uchar *)&DAT_83c793da,2);
    game_83c510d4(argument0 + 7,&DAT_83c7e7b0,0x2a);
    game_83c510d4(argument0 + 0x31,(uchar *)&DAT_83c793b0,4);
    game_83c510d4(argument0 + 0x35,&DAT_83c7943e,1);
    game_83c510d4(argument0 + 0x36,(uchar *)&DAT_83c7941c,2);
    game_83c510d4(argument0 + 0x38,(uchar *)&DAT_83c7946a,2);
    game_83c510d4(argument0 + 0x3a,(uchar *)&DAT_83c79408,2);
    game_83c510d4(argument0 + 0x3c,(uchar *)&DAT_83c79450,2);
    game_83c510d4(argument0 + 0x3e,(uchar *)&DAT_83c793e0,2);
    game_83c510d4(argument0 + 0x40,(uchar *)&DAT_83c7943a,2);
    game_83c510d4(argument0 + 0x42,&DAT_83c79438,1);
    game_83c510d4(argument0 + 0x43,(uchar *)&DAT_83c79490,6);
    game_83c510d4(argument0 + 0x49,(uchar *)&DAT_83c793ac,4);
    game_83c510d4(argument0 + 0x4d,(uchar *)&DAT_83c7942c,4);
    game_83c510d4(argument0 + 0x51,(uchar *)&DAT_83c793f8,4);
    game_83c510d4(argument0 + 0x55,(uchar *)&DAT_83c79470,4);
    game_83c510d4(argument0 + 0x59,(uchar *)&DAT_83c79400,4);
    game_83c510d4(argument0 + 0x5d,(uchar *)&DAT_83c793d0,4);
    game_83c510d4(argument0 + 0x61,&DAT_83c793eb,1);
    game_83c510d4(argument0 + 0x62,&DAT_83c793e2,1);
    game_83c510d4(argument0 + 99,&DAT_83c793f4,1);
    game_83c510d4(argument0 + 100,(uchar *)&DAT_83c79404,4);
    game_83c510d4(argument0 + 0x68,&DAT_83c793f5,1);
    game_83c510d4(argument0 + 0x69,&DAT_83c79458,1);
    game_83c510d4(argument0 + 0x6a,(uchar *)&DAT_83c79422,2);
    game_83c510d4(argument0 + 0x6c,(uchar *)&DAT_83cc52f0,10);
    game_83c510d4(argument0 + 0x76,(uchar *)&DAT_83c793fc,2);
    game_83c510d4(argument0 + 0x78,(uchar *)&DAT_83c793a6,2);
    game_83c510d4(argument0 + 0x7a,(uchar *)&DAT_83c79456,2);
    game_83c510d4(argument0 + 0x7c,(uchar *)&DAT_83cc0ed8,0xe);
    game_83c510d4(argument0 + 0x8a,(uchar *)&DAT_83c793a4,2);
    game_83c348dc((int)argument0,0x96);
    (*h1_gui->api_94c)((uint)argument0,0x96,1,param_1);
    uVar5 = 1;
    (*h1_gui->api_864)((uint)argument0);
    game_83c348dc(-0x7c355870,0x50);
    (*h1_gui->api_94c)(0x83caa790,4,0x14,param_1);
    game_83c348dc(-0x7c33a960,0x280);
    (*h1_gui->api_94c)(0x83cc56a0,0x10,0x28,param_1);
    game_83c348dc(-0x7c3864e0,0x4b0);
    (*h1_gui->api_94c)(0x83c79b20,4,300,param_1);
    game_83c348dc(-0x7c323a10,800);
    (*h1_gui->api_94c)(0x83cdc5f0,0x14,0x28,param_1);
    game_83c348dc(-0x7c355810,0x78);
    (*h1_gui->api_94c)(0x83caa7f0,2,0x3c,param_1);
    game_83c348dc(DAT_83c793c0,400);
    (*h1_gui->api_94c)(DAT_83c793c0,1,400,param_1);
    game_83c348dc(-0x7c386a60,200);
    (*h1_gui->api_94c)(0x83c795a0,4,0x32,param_1);
    game_83c348dc(-0x7c3817d0,0x28);
    (*h1_gui->api_94c)(0x83c7e830,4,10,param_1);
    game_83c348dc(-0x7c3236f0,0x730);
    (*h1_gui->api_94c)(0x83cdc910,0x5c,0x14,param_1);
    game_83c348dc(-0x7c33acf0,0x38e);
    (*h1_gui->api_94c)(0x83cc5310,0xb6,5,param_1);
    game_83c348dc(-0x7c339a50,100);
    (*h1_gui->api_94c)(0x83cc65b0,2,0x32,param_1);
    game_83c348dc(-0x7c320870,0x50);
    (*h1_gui->api_94c)(0x83cdf790,2,0x28,param_1);
    game_83c348dc(-0x7c381820,0x4e);
    (*h1_gui->api_94c)(0x83c7e7e0,2,0x27,param_1);
    sVar4 = 0;
    do {
      uVar2 = uVar5 >> 3;
      uVar3 = uVar5 & 7;
      uVar5 = uVar5 + 1 & 0xffff;
      (*(short (*)[4])(native_locals+16))[0] = sVar4 + 1;
      if (((int)(uint)(byte)(&DAT_83cc0fc0)[uVar2] >> uVar3 & 1U) == 0) {
        (*(short (*)[4])(native_locals+16))[0] = sVar4;
      }
      sVar4 = (*(short (*)[4])(native_locals+16))[0];
    } while (uVar5 < 800);
    game_83c348dc((int)(*(short (*)[4])(native_locals+16)),2);
    (*h1_gui->api_94c)((uint)(*(short (*)[4])(native_locals+16)),2,1,param_1);
    game_83c348dc(-0x7c33f040,100);
    (*h1_gui->api_94c)(0x83cc0fc0,1,100,param_1);
    game_83c349c0(-0x7c33f040,100);
    uVar5 = 1;
    iVar1 = 4;
    do {
      if (((int)(uint)(byte)(&DAT_83cc0fc0)[uVar5 >> 3] >> (uVar5 & 7) & 1U) != 0) {
        game_83c348dc(*(uint *)((int)&DAT_83cc5920 + iVar1),0x4c);
        (*h1_gui->api_94c)(*(uint *)((int)&DAT_83cc5920 + iVar1),0x4c,1,param_1);
      }
      uVar5 = uVar5 + 1 & 0xffff;
      iVar1 = uVar5 << 2;
    } while (uVar5 < 800);
    uVar5 = 0;
    sVar4 = 0;
    do {
      iVar1 = uVar5 * 0xd4;
      uVar5 = uVar5 + 1 & 0xffff;
      (*(short (*)[4])(native_locals+16))[0] = sVar4 + 1;
      if ((&DAT_83caa9b0)[iVar1] == 0) {
        (*(short (*)[4])(native_locals+16))[0] = sVar4;
      }
      sVar4 = (*(short (*)[4])(native_locals+16))[0];
    } while (uVar5 < 0x32);
    game_83c348dc((int)(*(short (*)[4])(native_locals+16)),2);
    (*h1_gui->api_94c)((uint)(*(short (*)[4])(native_locals+16)),2,1,param_1);
    uVar2 = 0;
    do {
      argument0_00 = &DAT_83caa9b0 + uVar2 * 0xd4;
      if (*argument0_00 != 0) {
        game_83c348dc((int)argument0_00,0x1a8);
        (*h1_gui->api_94c)((uint)argument0_00,0x1a8,1,param_1);
      }
      uVar5 = uVar2 + 1;
      uVar2 = uVar5 & 0xffff;
    } while (uVar2 < 0x32);
  }
  return uVar5;
}
