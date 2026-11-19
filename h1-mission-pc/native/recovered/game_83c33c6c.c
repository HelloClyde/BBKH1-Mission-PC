#include "recovered.h"

int game_83c33c6c(uint param_1)

{
  _Alignas(16) byte native_locals[48];
  uchar *argument0;
  int iVar1;
  int iVar2;








  game_83c510ac(&(*(uchar *)(native_locals+0)),'\0',0x10);
  (*h1_gui->api_940)((uint)&(*(uchar *)(native_locals+0)),0x10,1,param_1);
  iVar2 = 0;
  if (((((*(uchar *)(native_locals+0)) == 'V') && ((*(char *)(native_locals+1)) == 'E')) && ((*(char *)(native_locals+2)) == 'R')) &&
     ((((*(char *)(native_locals+3)) == 'S' && ((*(char *)(native_locals+4)) == 'I')) && (((*(char *)(native_locals+5)) == 'O' && ((*(char *)(native_locals+6)) == 'N')))))) {
    iVar2 = game_83c676f0(&(*(uchar *)(native_locals+0)),(uchar *)s_VERSION_2_0_83c6be80);
    if (iVar2 == 0) {
      DAT_83c793dc = 2;
    }
    else {
      iVar2 = game_83c676f0(&(*(uchar *)(native_locals+0)),(uchar *)s_VERSION_1_0_83c6beb4);
      if (iVar2 != 0) {
        game_83c13910(0x83c6bec0,100,0);
        return -1;
      }
      DAT_83c793dc = 1;
    }
    iVar2 = 0x10;
  }
  else {
    game_83c13910(0x83c6be90,100,0);
    (*h1_gui->api_944)(param_1,0,0);
  }
  (*h1_gui->api_940)(0x83cc6620,0x7d8,5,param_1);
  game_83c349c0(-0x7c3399e0,0x2738);
  argument0 = (uchar *)(*h1_gui->api_860)(0x96);
  iVar1 = 0;
  if (argument0 != (uchar *)0x0) {
    game_83c510ac(argument0,'\0',0x96);
    (*h1_gui->api_940)((uint)argument0,0x96,1,param_1);
    game_83c349c0((int)argument0,0x96);
    game_83c510d4((uchar *)&DAT_83c793c4,argument0,2);
    game_83c510d4(&DAT_83c793fe,argument0 + 2,1);
    game_83c510d4((uchar *)&DAT_83c793e8,argument0 + 3,2);
    game_83c510d4((uchar *)&DAT_83c793da,argument0 + 5,2);
    game_83c510d4(&DAT_83c7e7b0,argument0 + 7,0x2a);
    game_83c510d4((uchar *)&DAT_83c793b0,argument0 + 0x31,4);
    game_83c510d4(&DAT_83c7943e,argument0 + 0x35,1);
    game_83c510d4((uchar *)&DAT_83c7941c,argument0 + 0x36,2);
    game_83c510d4((uchar *)&DAT_83c7946a,argument0 + 0x38,2);
    game_83c510d4((uchar *)&DAT_83c79408,argument0 + 0x3a,2);
    game_83c510d4((uchar *)&DAT_83c79450,argument0 + 0x3c,2);
    game_83c510d4((uchar *)&DAT_83c793e0,argument0 + 0x3e,2);
    game_83c510d4((uchar *)&DAT_83c7943a,argument0 + 0x40,2);
    (*h1_gui->api_864)((uint)argument0);
    iVar1 = iVar2 + 0x277a;
  }
  return iVar1;
}
