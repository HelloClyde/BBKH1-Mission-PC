#include "recovered.h"

uint game_83c165fc(void)

{
  uint uVar1;
  uint uVar2;

  DAT_83c793e8 = 100;
  DAT_83c79404 = 1;
  DAT_83c79400 = 1;
  DAT_83c793d0 = 1;
  DAT_83c79488 = 1;
  DAT_83c793ea = 0;
  DAT_83c793a8 = 0;
  DAT_83c793a4 = 0;
  DAT_83c79452 = 0;
  DAT_83c7946c = 0;
  DAT_83c7947c = 0;
  DAT_83c79480 = 0;
  DAT_83c793bc = 0;
  DAT_83c793b4 = 0;
  DAT_83c7945c = 0;
  DAT_83c79424 = 0;
  DAT_83c7940c = 0;
  DAT_83c79438 = 0;
  DAT_83c79440 = 0;
  DAT_83c7943e = 0;
  DAT_83c793b0 = 0;
  DAT_83c793ac = 0;
  DAT_83c79434 = 0;
  DAT_83c7942c = 0;
  DAT_83c793f8 = 0;
  DAT_83c79470 = 0;
  DAT_83c79478 = 0;
  DAT_83c7941c = 0;
  DAT_83c7946a = 0;
  DAT_83c79408 = 0;
  DAT_83c79450 = 0;
  DAT_83c793e0 = 0;
  DAT_83c7943a = 0;
  DAT_83c79484 = 0;
  DAT_83c79454 = 1;
  DAT_83c793c4 = 0;
  DAT_83c793fe = 0;
  DAT_83c79422 = 0;
  DAT_83c793eb = 0;
  DAT_83c793e2 = 0;
  DAT_83c793f4 = 0;
  DAT_83c793f5 = 0;
  DAT_83c79458 = 0;
  DAT_83c793b8 = 0;
  game_83c510ac(&DAT_83cc1080,'\0',15000);
  game_83c510ac(&DAT_83c7e860,'\0',180000);
  game_83c510ac((uchar *)&DAT_83cc6620,'\0',0x2738);
  game_83c510ac((uchar *)&DAT_83caa9b0,'\0',0x52d0);
  game_83c510ac((uchar *)&DAT_83cdc910,'\0',0x730);
  game_83c510ac(&DAT_83cc0ef0,'\0',200);
  game_83c510ac((uchar *)&DAT_83cc5920,'\0',800);
  game_83c510ac(&DAT_83cc0fc0,'\0',100);
  game_83c510ac((uchar *)&DAT_83c79af0,'\0',0x30);
  game_83c510ac((uchar *)&DAT_83c7ceb0,'\0',0x1900);
  game_83c510ac((uchar *)&DAT_83c79490,'\0',6);
  game_83c510ac((uchar *)&DAT_83cc56a0,'\0',0x280);
  game_83c510ac((uchar *)&DAT_83c79b20,'\0',0x4b0);
  game_83c510ac(&DAT_83cdc5f0,'\0',800);
  game_83c510ac((uchar *)&DAT_83cc52f0,'\0',10);
  game_83c510ac(&DAT_83c79fd0,'\0',12000);
  game_83c510ac((uchar *)&DAT_83caa790,'\0',0x50);
  game_83c510ac((uchar *)&DAT_83cc5310,'\0',0x38e);
  game_83c510ac((uchar *)&DAT_83cc65b0,'\0',0x32);
  game_83c510ac((uchar *)&DAT_83cdf790,'\0',0x28);
  game_83c510ac((uchar *)&DAT_83c7e7e0,'\0',0x27);
  game_83c510ac((uchar *)&DAT_83cafd40,'\0',15000);
  game_83c510ac(&DAT_83cdd040,'\0',0x2714);
  game_83c510ac(&DAT_83cbe7c0,'\0',0x2714);
  DAT_83c793c0 = (uchar *)0x0;
  uVar1 = game_83c3b6a8();
  uVar2 = 0;
  if (uVar1 != 0) {
    game_83c510ac(DAT_83c793c0,'\0',400);
    (*h1_gui->api_900)(0x15f9fc,0);
    (*h1_gui->api_8fc)(0,0);
    (*h1_gui->api_908)(0,0);
    DAT_83c7949c = (*h1_gui->api_898)();
    (*h1_gui->api_900)(0x15f9fc,DAT_83c7949c);
    (*h1_gui->api_8fc)(0,DAT_83c7949c);
    (*h1_gui->api_908)(0,DAT_83c7949c);
    DAT_83c79448 = (*h1_gui->api_898)();
    (*h1_gui->api_900)(0x15f9fc,DAT_83c79448);
    (*h1_gui->api_8fc)(0,DAT_83c79448);
    (*h1_gui->api_908)(0,DAT_83c79448);
    if ((DAT_83c7949c == 0) || (DAT_83c79448 == 0)) {
      DAT_83c793ea = 0x12;
      uVar2 = 0;
    }
    else {
      (*h1_gui->api_8bc)(DAT_83c7949c);
      (*h1_gui->api_8bc)(DAT_83c79448);
      uVar1 = game_83c1d718(0x83c6a6e0);
      uVar2 = 0;
      if (uVar1 != 0) {
        uVar1 = game_83c1d850(0x83c6a708);
        uVar2 = 0;
        if (uVar1 != 0) {
          if (DAT_83cc6654 == '\0') {
            uVar1 = 5;
          }
          else {
            uVar1 = 0x24;
          }
          game_83c37b40(99,'\x01',uVar1);
          DAT_83c7944c = DAT_83c793a8;
          game_83c37b40(99,'\x01',6);
          DAT_83c79444 = DAT_83c793a8;
          game_83c37b40(99,'\x01',7);
          DAT_83c79420 = DAT_83c793a8;
          game_83c37b40(99,'\x01',0x19);
          DAT_83c793ec = DAT_83c793a8;
          game_83c37b40(99,'\x01',8);
          DAT_83c79462 = DAT_83c793a8;
          game_83c37b40(99,'\x01',10);
          DAT_83c7943c = DAT_83c793a8;
          game_83c37b40(99,'\x01',0x1a);
          DAT_83c79474 = DAT_83c793a8;
          game_83c37b40(99,'\x01',0x39);
          DAT_83c7941e = DAT_83c793a8;
          game_83c37b40(99,'\x01',0x10);
          DAT_83c7940a = DAT_83c793a8;
          game_83c37b40(99,'\x01',0x29);
          DAT_83c7948c = DAT_83c793a8;
          game_83c37b40(99,'\x01',0x14);
          DAT_83c79460 = DAT_83c793a8;
          DAT_83c793aa = 0;
          DAT_83c79468 = 0;
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}
