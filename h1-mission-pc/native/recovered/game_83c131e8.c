#include "recovered.h"

uint game_83c131e8(uint param_1)

{
  _Alignas(16) byte native_locals[72];
  bool bVar1;
  char cVar2;
  uint argument1;
  undefined3 extraout_var;
  uint uVar3;
  uint uVar4;
  ushort uVar5;
  uint uVar6;



  argument1 = (*h1_gui->api_898)();
  uVar4 = 0;
  if (argument1 != 0) {
    uVar6 = 0;
    (*h1_gui->api_8fc)(0xffffff,argument1);
    uVar5 = 0;
    uVar4 = 1;
    (*h1_gui->api_900)(0,argument1);
    bVar1 = true;
    (*h1_gui->api_908)(0,argument1);
    (*h1_gui->api_8a0)(argument1,0);
    game_83c37b40(99,'\x01',0x2b);
    uVar3 = (uint)DAT_83c793a8;
    resource_draw(uVar3,0,0,0x1e0,0x110,0,0,argument1,0);
    cVar2 = game_83c12e04(DAT_83c6aecc,(int)DAT_83c6aece,DAT_83c6aed0,(int)DAT_83c6aed2,param_1,'\0')
    ;
    do {
      (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+0)) == 0x10) break;
      if ((*(int *)(native_locals+0)) < 0x11) {
        if ((*(int *)(native_locals+0)) == 1) {
          bVar1 = false;
        }
      }
      else if ((*(int *)(native_locals+0)) == 0x144) {
        if (uVar4 % 10 == 0) {
          uVar5 = uVar5 + 1 & 0xff;
          uVar4 = 1;
          if (uVar5 == 0x10) {
            uVar6 = uVar6 + 1 & 0xff;
            uVar5 = 0;
          }
          resource_draw(uVar3,0,0,0x1e0,0x110,0,0,argument1,0);
          game_83c12f20(DAT_83c6aecc,DAT_83c6aece - uVar5,DAT_83c6aed0,DAT_83c6aed2,param_1,
                       (uchar)uVar6,argument1,'\x03',1);
          resource_draw(uVar3,0,0,0x1e0,DAT_83c6aece,0,0,argument1,0);
          resource_draw(uVar3,0,0xf8,0x1e0,0x18,0,0xf8,argument1,0);
          (*h1_gui->api_8a0)(0,argument1);
          if (CONCAT31(extraout_var,cVar2) <= uVar6) break;
        }
        else {
          uVar4 = uVar4 + 1 & 0xffff;
        }
      }
    } while (bVar1);
    if (((*(int *)(native_locals+0)) == 0x10) && (DAT_83cc1050 == (*(ushort *)(native_locals+4)))) {
      game_83c15970();
    }
    uVar4 = (*h1_gui->api_89c)(argument1);
    if ((&DAT_83cc1080)[uVar3] != '\0') {
      uVar4 = (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar3 * 0xc));
      (&DAT_83cc1080)[uVar3] = '\0';
    }
  }
  return uVar4;
}
