#include "recovered.h"

uint game_83c1ecc4(uint param_1,uint param_2,uint param_3,uint param_4,ushort param_5,int param_6,
                 uint param_7,uint param_8)

{
  _Alignas(16) byte native_locals[128];
  int iVar1;
  uint uVar2;
  H1GuiApi_858 *pHVar3;
  short sVar4;
  int iVar5;
  char *pcVar6;
  uint uVar7;















  (*(uint *)(native_locals+36)) = param_3 & 0xffff;
  (*(uint *)(native_locals+40)) = (uint)param_5;
  game_83c37b40(99,'\x01',0x14);
  uVar7 = (uint)DAT_83c793a8;
  game_83c37b40(99,'\x01',0x3e);
  (*(uint *)(native_locals+60)) = (uint)DAT_83c793a8;
  game_83c37b40(99,'\x01',0x3f);
  (*(uint *)(native_locals+64)) = (uint)DAT_83c793a8;
  game_83c37b40(99,'\x01',0xe);
  (*(uint *)(native_locals+68)) = (uint)DAT_83c793a8;
  (*(uint *)(native_locals+48)) = 0;
  (*(int *)(native_locals+56)) = 0;
  (*(int *)(native_locals+44)) = 1;
  (*(int *)(native_locals+52)) = 1;
  pcVar6 = (char *)(param_6 + 4);
  do {
    (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
    if ((*(int *)(native_locals+0)) == 2) {
      iVar1 = (int)(short)(*(undefined4 *)(native_locals+8));
      (*(int *)(native_locals+56)) = 0;
      (*(int *)(native_locals+52)) = 1;
      iVar5 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
      if (((((int)(short)DAT_83c6b104 + (int)DAT_83c6b134 < iVar1) &&
           (iVar1 < (int)(short)DAT_83c6b104 + (int)DAT_83c6b134 + (int)DAT_83c6b138)) &&
          ((int)(short)DAT_83c6b106 + (int)DAT_83c6b136 < iVar5)) &&
         (iVar5 < (int)(short)DAT_83c6b106 + (int)DAT_83c6b136 + (int)DAT_83c6b13a)) {
        uVar2 = 0x1c;
        pHVar3 = h1_gui->api_858;
        (*(int *)(native_locals+4)) = 0x1c;
      }
      else {
        if (((iVar1 <= (int)(short)DAT_83c6b104 + (int)DAT_83c6b12c) ||
            ((int)(short)DAT_83c6b104 + (int)DAT_83c6b12c + (int)DAT_83c6b130 <= iVar1)) ||
           ((iVar5 <= (int)(short)DAT_83c6b106 + (int)DAT_83c6b12e ||
            ((int)(short)DAT_83c6b106 + (int)DAT_83c6b12e + (int)DAT_83c6b132 <= iVar5))))
        goto LAB_83c1edd4;
        pHVar3 = h1_gui->api_858;
        (*(int *)(native_locals+4)) = 1;
        uVar2 = 1;
      }
      (*(int *)(native_locals+0)) = 0x10;
      (*pHVar3)(0x10,uVar2,(*(undefined4 *)(native_locals+8)));
LAB_83c1edd4:
      game_83c15d58(&(*(int *)(native_locals+0)));
      if ((*(int *)(native_locals+52)) != 0) {
        (*(int *)(native_locals+52)) = 0;
        (*h1_gui->api_8a0)(param_2,param_1);
        resource_draw_blended(uVar7,0,0,0x1e0,0x110,0,0,param_2,0,0x28);
        resource_draw((*(uint *)(native_locals+60)),DAT_83c6b104,DAT_83c6b106,DAT_83c6b108,DAT_83c6b10a,0,0,param_2,0);
        resource_draw((*(uint *)(native_locals+64)),DAT_83c6b104 + DAT_83c6b134,DAT_83c6b106 + DAT_83c6b136,DAT_83c6b138,
                     DAT_83c6b13a,DAT_83c6b0ac,DAT_83c6b0ae,param_2,1);
        resource_draw((*(uint *)(native_locals+64)),DAT_83c6b104 + DAT_83c6b12c,DAT_83c6b106 + DAT_83c6b12e,DAT_83c6b130,
                     DAT_83c6b132,DAT_83c6b0a4,DAT_83c6b0a6,param_2,1);
        resource_draw(uVar7,DAT_83c6b104 + DAT_83c6b10c,DAT_83c6b106 + DAT_83c6b10e,0x20,0x20,0,0,
                     param_2,0);
        resource_draw((uint)*(ushort *)(param_6 + 0x12),DAT_83c6b104 + DAT_83c6b10c,
                     DAT_83c6b106 + DAT_83c6b10e,0x20,0x20,0,0,param_2,1);
        iVar5 = (int)DAT_83c6b128;
        iVar1 = game_83c50d94((char *)param_8);
        iVar1 = (int)(((uint)DAT_83c6b124 + ((iVar5 + iVar1 * -6) - 0x24U >> 1)) * 0x10000) >> 0x10;
        (*h1_gui->api_900)(0,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 1) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b126 + 1) * 0x10000) >> 0x10,
                           0x83c6b940,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x25) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b126 + 1) * 0x10000) >> 0x10,
                           param_8,param_2,1);
        (*h1_gui->api_900)(0x16d0fe,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b126) * 0x10000) >> 0x10,
                           0x83c6b940,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x24) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b126) * 0x10000) >> 0x10,
                           param_8,param_2,1);
        iVar5 = (int)DAT_83c6b118;
        iVar1 = game_83c50d94(pcVar6);
        iVar1 = (int)(((uint)DAT_83c6b114 + ((iVar5 + iVar1 * -6) - 0x24U >> 1)) * 0x10000) >> 0x10;
        (*h1_gui->api_900)(0,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 1) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b116 + 1) * 0x10000) >> 0x10,
                           0x83c6b948,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x25) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b116 + 1) * 0x10000) >> 0x10,
                           (uint)pcVar6,param_2,1);
        (*h1_gui->api_900)(0x16d0fe,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b116) * 0x10000) >> 0x10,
                           0x83c6b948,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x24) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b116) * 0x10000) >> 0x10,
                           (uint)pcVar6,param_2,1);
        game_83c510ac((*(uchar (*)[16])(native_locals+16)),'\0',10);
        (*h1_gui->api_880)(param_7,(uint)(*(uchar (*)[16])(native_locals+16)),10);
        iVar5 = (int)DAT_83c6b120;
        iVar1 = game_83c50d94((char *)(*(uchar (*)[16])(native_locals+16)));
        iVar1 = (int)(((uint)DAT_83c6b11c + ((iVar5 + iVar1 * -6) - 0x24U >> 1)) * 0x10000) >> 0x10;
        (*h1_gui->api_900)(0,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 1) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b11e + 1) * 0x10000) >> 0x10,
                           0x83c6b950,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x25) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b11e + 1) * 0x10000) >> 0x10,
                           (uint)(*(uchar (*)[16])(native_locals+16)),param_2,1);
        (*h1_gui->api_900)(0x16d0fe,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b11e) * 0x10000) >> 0x10,
                           0x83c6b950,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x24) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b11e) * 0x10000) >> 0x10,
                           (uint)(*(uchar (*)[16])(native_locals+16)),param_2,1);
        game_83c510ac((*(uchar (*)[16])(native_locals+16)),'\0',10);
        (*h1_gui->api_880)(DAT_83cc6624,(uint)(*(uchar (*)[16])(native_locals+16)),10);
        iVar5 = (int)DAT_83c6b140;
        iVar1 = game_83c50d94((char *)(*(uchar (*)[16])(native_locals+16)));
        iVar1 = (int)(((uint)DAT_83c6b13c + ((iVar5 + iVar1 * -6) - 0x3cU >> 1)) * 0x10000) >> 0x10;
        (*h1_gui->api_900)(0,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 1) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b13e + 1) * 0x10000) >> 0x10,
                           0x83c6b958,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x3d) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b13e + 1) * 0x10000) >> 0x10,
                           (uint)(*(uchar (*)[16])(native_locals+16)),param_2,1);
        (*h1_gui->api_900)(0x16d0fe,param_2);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b13e) * 0x10000) >> 0x10,
                           0x83c6b958,param_2,1);
        (*h1_gui->api_914)((int)((iVar1 + (uint)DAT_83c6b104 + 0x3c) * 0x10000) >> 0x10,
                           (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b13e) * 0x10000) >> 0x10,
                           (uint)(*(uchar (*)[16])(native_locals+16)),param_2,1);
        if ((*(int *)(native_locals+56)) != 0) {
          uVar2 = game_83c4bc34('\0',(ushort)(*(uint *)(native_locals+40)),0,0,0,0,0,'\0','\0','\0');
          iVar1 = ((uint)DAT_83c6b104 + (uint)DAT_83c6b10c + 0x20) * 0x10000;
          sVar4 = (short)((uint)iVar1 >> 0x10);
          if (0x1e0 < (int)(short)DAT_83c6b104 + (int)(short)DAT_83c6b10c + 0x11a) {
            sVar4 = (short)((((iVar1 >> 0x10) - ((uint)DAT_83c6b104 + (uint)DAT_83c6b10c)) + 0xc6) *
                            0x10000 >> 0x10);
          }
          iVar1 = (int)((uVar2 * 0xd + 0x14) * 0x10000) >> 0x10;
          if (iVar1 < 0x78) {
            iVar1 = 0x78;
          }
          iVar5 = (int)(((uint)DAT_83c6b106 + (uint)DAT_83c6b10e) * 0x10000) >> 0x10;
          if (0x110 < iVar5 + iVar1) {
            iVar5 = ((iVar5 - (iVar5 + iVar1)) + 0x110) * 0x10000 >> 0x10;
          }
          resource_draw_blended((*(uint *)(native_locals+68)),sVar4,(short)iVar5,0xfa,(short)iVar1,0,0,param_2,0,0x50);
          game_83c48244(sVar4,(short)iVar5,0xfa,(short)iVar1,(short)(*(uint *)(native_locals+40)),param_2,'\x02',
                       (uchar)uVar2,0,'\0');
        }
        (*h1_gui->api_8a0)(0,param_2);
      }
    }
    else {
      if ((*(int *)(native_locals+0)) < 3) {
        if ((*(int *)(native_locals+0)) == 1) {
          if ((((int)(short)DAT_83c6b104 + (int)(short)DAT_83c6b10c < (int)(short)(*(undefined4 *)(native_locals+8))) &&
              ((int)(short)(*(undefined4 *)(native_locals+8)) <
               (int)(short)DAT_83c6b104 + (int)(short)DAT_83c6b10c + (int)DAT_83c6b110)) &&
             (((int)(short)DAT_83c6b106 + (int)(short)DAT_83c6b10e < (int)FIELD2((*(undefined4 *)(native_locals+8)),2) &&
              ((int)FIELD2((*(undefined4 *)(native_locals+8)),2) <
               (int)(short)DAT_83c6b106 + (int)(short)DAT_83c6b10e + (int)DAT_83c6b112)))) {
            (*(int *)(native_locals+56)) = 1;
            (*(int *)(native_locals+52)) = 1;
          }
        }
        goto LAB_83c1edd4;
      }
      if ((*(int *)(native_locals+0)) == 0x10) {
        if ((*(int *)(native_locals+4)) == 1) {
LAB_83c1fb28:
          (*(int *)(native_locals+44)) = 0;
          (*(uint *)(native_locals+48)) = 0;
        }
        else if ((*(int *)(native_locals+4)) == 0x1c) {
          (*(int *)(native_locals+44)) = 0;
          (*(uint *)(native_locals+48)) = 1;
        }
        goto LAB_83c1edd4;
      }
      if ((*(int *)(native_locals+0)) != 0x1a0) goto LAB_83c1edd4;
      game_83c510ac((uchar *)param_4,'\0',100);
      (*h1_gui->api_9c0)((uint)(*(ushort (*)[2])(native_locals+32)),param_4,100);
      if ((*(ushort (*)[2])(native_locals+32))[0] == (*(uint *)(native_locals+36))) {
        iVar1 = game_83c676f0((uchar *)param_4,(uchar *)s_GTSellerCancle_83c6b88c);
        if (iVar1 == 0) {
          game_83c13910(0x83c6b930,100,0);
          goto LAB_83c1fb28;
        }
        goto LAB_83c1edd4;
      }
    }
    if ((*(int *)(native_locals+44)) == 0) {
      pcVar6 = &DAT_83cc1080 + (*(uint *)(native_locals+60));
      if (*pcVar6 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+60)) * 0xc));
        *pcVar6 = '\0';
      }
      if ((&DAT_83cc1080)[uVar7] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar7 * 0xc));
        (&DAT_83cc1080)[uVar7] = '\0';
      }
      pcVar6 = &DAT_83cc1080 + (*(uint *)(native_locals+64));
      if (*pcVar6 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+64)) * 0xc));
        *pcVar6 = '\0';
      }
      pcVar6 = &DAT_83cc1080 + (*(uint *)(native_locals+68));
      if (*pcVar6 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+68)) * 0xc));
        *pcVar6 = '\0';
      }
      return (*(uint *)(native_locals+48));
    }
  } while( true );
}
