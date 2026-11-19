#include "recovered.h"

uint game_83c4bc34(char param_1,ushort param_2,uint param_3,short param_4,short param_5,short param_6
                 ,short param_7,uchar param_8,char param_9,uchar param_10)

{
  _Alignas(16) byte native_locals[136];
  byte bVar1;
  ushort *argument0;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  uint uVar5;
  char cVar6;
  short sVar7;
  char *pcVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;










  (*(int *)(native_locals+56)) = (int)param_5;
  (*(int *)(native_locals+60)) = (int)param_6;
  uVar9 = (uint)(ushort)param_4 << 0x10;
  uVar13 = (uint)param_2;
  iVar11 = (int)uVar9 >> 0x10;
  uVar12 = (uint)param_8;
  uVar10 = (uint)param_10;
  if (param_2 == 0) {
    return 0;
  }
  argument0 = (ushort *)(*h1_gui->api_860)(0x6e);
  if (argument0 == (ushort *)0x0) {
    return 0;
  }
  game_83c510ac((uchar *)argument0,'\0',0x6e);
  uVar2 = game_83c1df28(argument0,uVar13);
  if (uVar2 == 0) {
    (*h1_gui->api_864)((uint)argument0);
    return 0;
  }
  (*(uint *)(native_locals+64)) = 0;
  if ((param_2 & 0xc000) != 0) {
    (*(uint *)(native_locals+64)) = game_83c1e098(uVar13 & 0x3fff);
  }
  (*(uint *)(native_locals+68)) = 0;
  if ((char)argument0[2] != '\x04') {
    if (param_9 == '\x01') {
      if (param_1 != '\0') {
        (*(uint *)(native_locals+72)) = 0 % uVar10;
        if (uVar10 == 0) {
          trap(7);
        }
        if (uVar12 == 0) {
          game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
          game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c9b0);
          game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x10] * 100,uVar9);
          game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
          uVar5 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          uVar2 = (*(uint *)(native_locals+72));
          goto LAB_83c507c8;
        }
      }
    }
    else if (param_1 != '\0') {
      (*(uint *)(native_locals+76)) = 0 % uVar10;
      if (uVar10 == 0) {
        trap(7);
      }
      if (uVar12 == 0) {
        game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
        game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c9a4);
        game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x10] * 0x32,uVar9);
        game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
        uVar5 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
        uVar2 = (*(uint *)(native_locals+76));
LAB_83c507c8:
        if (uVar10 == 0) {
          trap(7);
        }
        uVar9 = param_3;
        (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar5 & 0xff) * -6) >> 1)) *
                           0x10000 >> 0x10,
                           (int)(((*(int *)(native_locals+56)) + (uVar2 & 0xff) * 0xd) * 0x10000) >> 0x10,
                           (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
      }
    }
    (*(uint *)(native_locals+68)) = 1;
  }
  game_83c0086c(uVar13,(int)argument0);
  cVar6 = (char)argument0[2];
  if (cVar6 == '\x01') {
    if (param_1 == '\0') {
LAB_83c5010c:
      cVar6 = *(char *)((int)argument0 + 5);
    }
    else {
      if (uVar10 == 0) {
        trap(7);
      }
      uVar13 = (*(uint *)(native_locals+68)) % uVar10;
      if (uVar12 != ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) goto LAB_83c5010c;
      game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
      game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c994);
      game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0xc],uVar9);
      game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
      uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
      if (uVar10 == 0) {
        trap(7);
      }
      uVar9 = param_3;
      (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                         0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                         (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
      cVar6 = *(char *)((int)argument0 + 5);
    }
    (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
    if ((byte)(cVar6 - 1U) < 4) {
      if (param_1 != '\0') {
        uVar13 = (*(uint *)(native_locals+68)) % uVar10;
        if (uVar10 == 0) {
          trap(7);
        }
        if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
          game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
          game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c984);
          game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0xd],uVar9);
          game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
          uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          if (uVar10 == 0) {
            trap(7);
          }
          uVar9 = param_3;
          (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                             0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                             (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
        }
      }
      (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar10 == 0) {
            trap(7);
          }
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x23] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c850);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x25] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c974);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x25],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        cVar6 = (char)argument0[2];
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
        goto LAB_83c4bd94;
      }
    }
    cVar6 = (char)argument0[2];
  }
LAB_83c4bd94:
  uVar13 = (*(uint *)(native_locals+68));
  switch(cVar6) {
  default:
    goto switchD_83c4bdb4_caseD_0;
  case '\x01':
    switch(*(undefined1 *)((int)argument0 + 5)) {
    case 0:
      goto switchD_83c4bddc_caseD_0;
    case 1:
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6f0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x29] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6e0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x29],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6c0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2e],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2f] == 0) break;
      if (param_1 != '\0') {
        if (uVar10 == 0) {
          trap(7);
        }
        uVar13 = (*(uint *)(native_locals+68)) % uVar10;
        if (uVar12 != ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) goto LAB_83c4bf54;
        game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
        game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6ac);
        uVar2 = (uint)argument0[0x2f];
        goto LAB_83c4c1bc;
      }
      goto LAB_83c4bf54;
    case 2:
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c720);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x29] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c710);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x29],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] == 0) break;
      if (param_1 == '\0') goto LAB_83c4bf54;
      if (uVar10 == 0) {
        trap(7);
      }
      uVar13 = (*(uint *)(native_locals+68)) % uVar10;
      if (uVar12 != ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) goto LAB_83c4bf54;
      game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
      pcVar8 = &DAT_83c6c700;
      goto LAB_83c4c6d0;
    case 3:
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c740;
LAB_83c4cb20:
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),pcVar8);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,
                               (int)(((*(int *)(native_locals+56)) + (uVar13 % uVar10) * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
LAB_83c4c984:
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      goto LAB_83c4c990;
    case 4:
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c750;
            goto LAB_83c4cb20;
          }
        }
        goto LAB_83c4c984;
      }
LAB_83c4c990:
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c730;
LAB_83c4c6d0:
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),pcVar8);
            uVar2 = (uint)argument0[0x2e];
LAB_83c4c1bc:
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,uVar2,uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar9 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar9 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
LAB_83c4bf54:
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      break;
    case 5:
      if (param_1 != '\0') {
        if (uVar10 == 0) {
          trap(7);
        }
        uVar13 = (*(uint *)(native_locals+68)) % uVar10;
        if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
          game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
          game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7e4);
          game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0xe],uVar9);
          game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
          uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          if (uVar10 == 0) {
            trap(7);
          }
          uVar9 = param_3;
          (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                             0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                             (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
        }
      }
      (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      if (param_1 != '\0') {
        uVar13 = (*(uint *)(native_locals+68)) % uVar10;
        if (uVar10 == 0) {
          trap(7);
        }
        if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
          game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
          game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7d0);
          game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0xf],uVar9);
          game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
          uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          if (uVar10 == 0) {
            trap(7);
          }
          uVar9 = param_3;
          (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                             0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                             (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
        }
      }
      (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar10 == 0) {
            trap(7);
          }
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if ((argument0[0x23] != 0) || (argument0[0x24] != 0)) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7b0);
            game_83c510ac((*(uchar (*)[16])(native_locals+0)),'\0',0xf);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',6);
            game_83c66110((*(uchar (*)[8])(native_locals+16)),0x83c6c6bc,(uint)argument0[0x24],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c0);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[8])(native_locals+16)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x25] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7a0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x25],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c780);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x29] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c770);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x29],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == (*(uint *)(native_locals+68)) / uVar10) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c760;
            goto LAB_83c4c6d0;
          }
        }
        goto LAB_83c4bf54;
      }
      break;
    case 6:
      if (argument0[0x11] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c860);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x11],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x23] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7b0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x25] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c850);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x25],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c780);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x29] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c720);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x29],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2a] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c840);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2a],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2b] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6f0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2b],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2c] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6e0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2c],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c82c);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2e],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2f] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c81c);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2f],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x30] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c808);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x30],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x31] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7f8);
            uVar2 = (uint)argument0[0x31];
            goto LAB_83c4c1bc;
          }
        }
        goto LAB_83c4bf54;
      }
      break;
    case 7:
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x23] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c88c);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c87c);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x29] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c86c);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x29],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c81c;
            goto LAB_83c4c6d0;
          }
        }
        goto LAB_83c4bf54;
      }
      break;
    case 8:
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x23] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),(char *)&DAT_83c6c8b0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c840);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c8a0;
            goto LAB_83c4c6d0;
          }
        }
        goto LAB_83c4bf54;
      }
      break;
    case 9:
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x23] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7b0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c780);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c8c4;
            goto LAB_83c4c6d0;
          }
        }
        goto LAB_83c4bf54;
      }
      break;
    case 10:
      if (argument0[0x22] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c7c4);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x22],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x23] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c850);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x23],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x27] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c790);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x27],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x28] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c720);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x28],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2d] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c6d0);
            game_83c66110((*(uchar (*)[16])(native_locals+0)),0x83c6c6bc,(uint)argument0[0x2d],uVar9);
            game_83c676b0((char *)(*(uchar (*)[32])(native_locals+24)),(char *)(*(uchar (*)[16])(native_locals+0)));
            uVar2 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
            if (uVar10 == 0) {
              trap(7);
            }
            uVar9 = param_3;
            (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar2 & 0xff) * -6) >> 1)) *
                               0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                               (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
          }
        }
        (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
      }
      if (argument0[0x2e] != 0) {
        if (param_1 != '\0') {
          if (uVar10 == 0) {
            trap(7);
          }
          uVar13 = (*(uint *)(native_locals+68)) % uVar10;
          if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
            game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
            pcVar8 = &DAT_83c6c808;
            goto LAB_83c4c6d0;
          }
        }
        goto LAB_83c4bf54;
      }
      break;
    default:
      goto switchD_83c4bddc_default;
    }
    if (*(char *)((int)argument0 + 7) != '\0') {
      if (param_1 != '\0') {
        if (uVar10 == 0) {
          trap(7);
        }
        uVar13 = (*(uint *)(native_locals+68)) % uVar10;
        if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
          game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
          game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c698);
          uVar9 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          if (uVar10 == 0) {
            trap(7);
          }
          (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar9 & 0xff) * -6) >> 1)) *
                             0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                             (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
        }
      }
      (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
switchD_83c4bddc_caseD_0:
    }
switchD_83c4bddc_default:
    if (((*(uint *)(native_locals+64)) != 0) && (*(char *)((*(uint *)(native_locals+64)) + 0x40) != '\0')) {
      if (param_1 != '\0') {
        if (uVar10 == 0) {
          trap(7);
        }
        uVar13 = (*(uint *)(native_locals+68)) % uVar10;
        if (uVar12 == ((*(uint *)(native_locals+68)) / uVar10 & 0xff)) {
          game_83c510ac((*(uchar (*)[32])(native_locals+24)),'\0',0x1e);
          game_83c51088((char *)(*(uchar (*)[32])(native_locals+24)),&DAT_83c6c690);
          iVar3 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          game_83c510d4((*(uchar (*)[32])(native_locals+24)) + iVar3,(uchar *)((*(uint *)(native_locals+64)) + 0x40),0xc);
          uVar9 = game_83c50d94((char *)(*(uchar (*)[32])(native_locals+24)));
          if (uVar10 == 0) {
            trap(7);
          }
          (*h1_gui->api_914)((iVar11 + ((int)(((*(int *)(native_locals+60)) - iVar11) + (uVar9 & 0xff) * -6) >> 1)) *
                             0x10000 >> 0x10,(int)(((*(int *)(native_locals+56)) + uVar13 * 0xd) * 0x10000) >> 0x10,
                             (uint)(*(uchar (*)[32])(native_locals+24)),param_3,1);
        }
      }
      (*(uint *)(native_locals+68)) = (*(uint *)(native_locals+68)) + 1 & 0xff;
    }
    goto switchD_83c4bdb4_caseD_0;
  case '\x02':
    bVar1 = *(byte *)((int)argument0 + 5);
    if (bVar1 == 2) {
      sVar7 = (short)(((*(int *)(native_locals+56)) + (*(uint *)(native_locals+68)) * 0xd + 4) * 0x10000 >> 0x10);
      puVar4 = &DAT_83c6c900;
    }
    else if (bVar1 < 3) {
      if (bVar1 != 1) goto switchD_83c4bdb4_caseD_0;
      puVar4 = &DAT_83c6c8d8;
      sVar7 = (short)(((*(int *)(native_locals+56)) + (*(uint *)(native_locals+68)) * 0xd + 4) * 0x10000 >> 0x10);
    }
    else {
      if (bVar1 != 3) goto switchD_83c4bdb4_caseD_0;
      sVar7 = (short)(((*(int *)(native_locals+56)) + (*(uint *)(native_locals+68)) * 0xd + 4) * 0x10000 >> 0x10);
      puVar4 = &DAT_83c6c8ec;
    }
    break;
  case '\x04':
    sVar7 = (short)((uint)(((*(int *)(native_locals+56)) + 4) * 0x10000) >> 0x10);
    puVar4 = &DAT_83c6c914;
    break;
  case '\x05':
    switch(*(undefined1 *)((int)argument0 + 5)) {
    default:
      goto switchD_83c4bdb4_caseD_0;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
      sVar7 = (short)(((*(int *)(native_locals+56)) + (*(uint *)(native_locals+68)) * 0xd + 4) * 0x10000 >> 0x10);
      puVar4 = &DAT_83c6c924;
      break;
    case 6:
      sVar7 = (short)(((*(int *)(native_locals+56)) + (*(uint *)(native_locals+68)) * 0xd + 4) * 0x10000 >> 0x10);
      puVar4 = &DAT_83c6c93c;
      break;
    case 7:
      sVar7 = (short)(((*(int *)(native_locals+56)) + (*(uint *)(native_locals+68)) * 0xd + 4) * 0x10000 >> 0x10);
      puVar4 = &DAT_83c6c95c;
    }
  }
  game_83c12f20(param_4,sVar7,(short)(*(int *)(native_locals+60)),param_7,(int)puVar4,'\0',param_3,'\0',1);
switchD_83c4bdb4_caseD_0:
  (*h1_gui->api_864)((uint)argument0);
  if (param_1 != '\0') {
    (*(uint *)(native_locals+68)) = 0;
  }
  return (*(uint *)(native_locals+68));
}
