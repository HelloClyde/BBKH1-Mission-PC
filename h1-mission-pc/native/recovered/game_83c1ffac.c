#include "recovered.h"

uint game_83c1ffac(short *param_1,ushort *param_2,uint param_3,ushort *param_4,int param_5,
                 ushort param_6,uint *param_7)

{
  _Alignas(16) byte native_locals[184];
  uint argument0;
  uint argument1;
  uint argument1_00;
  H1GuiApi_858 *pHVar1;
  uchar *puVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  int iVar10;
  int *piVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  char *pcVar15;
  short sVar16;
  short sVar17;

























  (*(ushort (*)[4])(native_locals+0))[0] = param_6;
  argument0 = (*h1_gui->api_860)(400);
  (*(uint *)(native_locals+92)) = 0xff;
  if (argument0 != 0) {
    argument1 = (*h1_gui->api_898)();
    if (argument1 == 0) {
      (*h1_gui->api_864)(argument0);
      (*(uint *)(native_locals+92)) = 0xff;
    }
    else {
      (*h1_gui->api_900)(0x16d0fe,argument1);
      (*h1_gui->api_8fc)(0,argument1);
      (*h1_gui->api_908)(0,argument1);
      argument1_00 = (*h1_gui->api_898)();
      if (argument1_00 == 0) {
        (*h1_gui->api_864)(argument0);
        (*h1_gui->api_89c)(argument1);
        (*(uint *)(native_locals+92)) = 0xff;
      }
      else {
        uVar14 = 0;
        (*h1_gui->api_900)(0x16d0fe,argument1_00);
        (*h1_gui->api_8fc)(0,argument1_00);
        (*h1_gui->api_908)(0,argument1_00);
        (*h1_gui->api_8a0)(argument1,0);
        game_83c37b40(99,'\x01',0x14);
        (*(uint *)(native_locals+68)) = (uint)DAT_83c793a8;
        game_83c37b40(99,'\x01',0x3d);
        (*(uint *)(native_locals+64)) = (uint)DAT_83c793a8;
        game_83c37b40(99,'\x01',0xf);
        (*(uint *)(native_locals+72)) = (uint)DAT_83c793a8;
        game_83c37b40(99,'\x01',0x3f);
        (*(uint *)(native_locals+76)) = (uint)DAT_83c793a8;
        game_83c37b40(99,'\x01',0xe);
        (*(uint *)(native_locals+80)) = (uint)DAT_83c793a8;
        game_83c37b40(99,'\x01',0x10);
        (*(uint *)(native_locals+84)) = (uint)DAT_83c793a8;
        do {
          iVar4 = uVar14 * 4;
          uVar14 = uVar14 + 1 & 0xff;
          *(undefined4 *)(iVar4 + argument0) = 0;
        } while (uVar14 < 100);
        game_83c510ac((*(uchar (*)[17])(native_locals+47)) + 1,'\0',10);
        uVar14 = 0;
        (*(int *)(native_locals+100)) = 0;
        (*(int *)(native_locals+104)) = 1;
        *param_7 = (uint)*(ushort *)(param_5 + 0x1c) * 0x32;
        (*(int *)(native_locals+108)) = 0;
        (*(int *)(native_locals+112)) = 0;
        (*(uint *)(native_locals+92)) = 0;
        (*(uint *)(native_locals+96)) = 0;
        (*(uint *)(native_locals+120)) = 0;
        (*(uint *)(native_locals+116)) = 0;
        (*(int *)(native_locals+124)) = 0xff;
        (*(int *)(native_locals+88)) = 1;
        pcVar15 = (char *)(param_5 + 4);
        do {
          (*h1_gui->api_854)((uint)&(*(int *)(native_locals+8)));
          if ((*(int *)(native_locals+8)) == 0x10) {
            if ((*(int *)(native_locals+12)) == 0x69) {
LAB_83c21994:
              if ((*(uint *)(native_locals+116)) == 0) {
                uVar12 = (*(uint *)(native_locals+120)) - 1;
                if ((*(uint *)(native_locals+120)) == 0) goto LAB_83c2028c;
LAB_83c219bc:
                (*(uint *)(native_locals+120)) = uVar12 & 0xff;
                goto LAB_83c2138c;
              }
              (*(uint *)(native_locals+116)) = (*(uint *)(native_locals+116)) - 1;
            }
            else {
              if ((*(int *)(native_locals+12)) < 0x6a) {
                if ((*(int *)(native_locals+12)) == 0x1c) {
                  puVar3 = *(ushort **)(((*(uint *)(native_locals+120)) + (*(uint *)(native_locals+116))) * 4 + argument0);
                  if (puVar3 == (ushort *)0x0) goto LAB_83c2028c;
                  *param_4 = *puVar3;
                  *param_2 = 0xffff;
                  (*h1_gui->api_9bc)((uint)*param_4,0xc,(uint)param_2,100);
                }
                else if ((*(int *)(native_locals+12)) < 0x1d) {
                  if ((*(int *)(native_locals+12)) == 1) {
                    (*(int *)(native_locals+88)) = 0;
                    (*(uint *)(native_locals+92)) = 0xfe;
                  }
                }
                else if ((*(int *)(native_locals+12)) == 0x67) goto LAB_83c21994;
                goto LAB_83c20270;
              }
              if ((*(int *)(native_locals+12)) != 0x6c) {
                if ((*(int *)(native_locals+12)) < 0x6d) {
                  if ((*(int *)(native_locals+12)) == 0x6a) goto LAB_83c21a40;
                }
                else if ((*(int *)(native_locals+12)) == 0x6f) {
                  if ((*(int *)(native_locals+112)) != 0) {
                    game_83c510ac((*(uchar (*)[17])(native_locals+47)) + 1,'\0',10);
                    (*h1_gui->api_880)(*param_7,(uint)((*(uchar (*)[17])(native_locals+47)) + 1),10);
                    uVar12 = game_83c50d94((char *)((*(uchar (*)[17])(native_locals+47)) + 1));
                    if ((uVar12 & 0xff) != 0) {
                      (*(uchar (*)[17])(native_locals+47))[uVar12 & 0xff] = '\0';
                      uVar12 = game_83c51024((uint)((*(uchar (*)[17])(native_locals+47)) + 1));
                      (*(int *)(native_locals+104)) = 1;
                      *param_7 = uVar12;
                      goto LAB_83c20270;
                    }
                  }
                  goto LAB_83c2028c;
                }
                goto LAB_83c20270;
              }
LAB_83c21a40:
              if (3 < (*(uint *)(native_locals+116))) {
                uVar12 = (*(uint *)(native_locals+120)) + 1;
                if ((int)uVar14 <= (int)((*(uint *)(native_locals+120)) + 5)) goto LAB_83c2028c;
                goto LAB_83c219bc;
              }
              (*(uint *)(native_locals+116)) = (*(uint *)(native_locals+116)) + 1;
            }
            (*(uint *)(native_locals+116)) = (*(uint *)(native_locals+116)) & 0xff;
LAB_83c2138c:
            (*(int *)(native_locals+104)) = 1;
            goto LAB_83c20270;
          }
          if ((*(int *)(native_locals+8)) < 0x11) {
            if ((*(int *)(native_locals+8)) == 1) {
              iVar4 = (int)(short)(*(undefined4 *)(native_locals+16));
              iVar10 = (int)FIELD2((*(undefined4 *)(native_locals+16)),2);
              if (((((int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0bc < iVar4) &&
                   (iVar4 < (int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0bc + (int)DAT_83c6b0c0)
                   ) && ((int)(short)DAT_83c6b0b6 + (int)(short)DAT_83c6b0be < iVar10)) &&
                 (iVar10 < (int)(short)DAT_83c6b0b6 + (int)(short)DAT_83c6b0be + (int)DAT_83c6b0c2))
              {
                (*(int *)(native_locals+108)) = 1;
                (*(int *)(native_locals+124)) = 1;
                (*(int *)(native_locals+112)) = 0;
              }
              else {
                if ((((int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0cc < iVar4) &&
                    (iVar4 < (int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0cc +
                             (int)(short)DAT_83c6b0d0)) &&
                   (((int)(short)DAT_83c6b0b6 + (int)(short)DAT_83c6b0ce < iVar10 &&
                    (iVar10 < (int)(short)DAT_83c6b0b6 + (int)(short)DAT_83c6b0ce +
                              (int)DAT_83c6b0d2)))) {
                  (*(int *)(native_locals+112)) = 1;
                  (*(int *)(native_locals+124)) = 3;
                  (*(int *)(native_locals+104)) = 1;
                  goto LAB_83c20270;
                }
                if ((((int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0d4 < iVar4) &&
                    (iVar4 < (int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0d4 +
                             (int)(short)DAT_83c6b0d8)) &&
                   ((iVar5 = (int)(short)DAT_83c6b0b6 + (int)(short)DAT_83c6b0d6, iVar5 < iVar10 &&
                    (iVar10 < iVar5 + DAT_83c6b0da)))) {
                  uVar12 = 0;
                  do {
                    iVar4 = iVar5 + uVar12 * 0xf;
                    if (((iVar4 < iVar10) && (iVar10 < iVar4 + 0xf)) &&
                       (*(int *)(((*(uint *)(native_locals+120)) + uVar12) * 4 + argument0) != 0)) {
                      (*(int *)(native_locals+124)) = 4;
                      (*(uint *)(native_locals+116)) = uVar12;
                      iVar5 = (*(int *)(native_locals+124));
                      goto LAB_83c213a4;
                    }
                    uVar12 = uVar12 + 1 & 0xff;
                  } while (uVar12 < 5);
                  goto LAB_83c2138c;
                }
                if (((iVar4 <= (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0dc) ||
                    ((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0dc + (int)DAT_83c6b0e0 <= iVar4)) ||
                   ((iVar10 <= (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0de ||
                    (iVar5 = 5,
                    (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0de + (int)DAT_83c6b0e2 <= iVar10)))) {
                  if (((iVar4 <= (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0e4) ||
                      ((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0e4 + (int)DAT_83c6b0e8 <= iVar4))
                     || ((iVar10 <= (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0e6 ||
                         (iVar5 = 6,
                         (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0e6 + (int)DAT_83c6b0ea <= iVar10)
                         ))) {
                    if (((((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0ec < iVar4) &&
                         (iVar4 < (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0ec + (int)DAT_83c6b0f0))
                        && ((int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0ee < iVar10)) &&
                       (iVar5 = 7,
                       iVar10 < (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0ee + (int)DAT_83c6b0f2))
                    goto LAB_83c214fc;
                    if (((iVar4 <= (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0f4) ||
                        ((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0f4 + (int)DAT_83c6b0f8 <= iVar4))
                       || ((iVar10 <= (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0f6 ||
                           (iVar5 = 8,
                           (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0f6 + (int)DAT_83c6b0fa <=
                           iVar10)))) goto LAB_83c20270;
                  }
LAB_83c213a4:
                  (*(int *)(native_locals+124)) = iVar5;
                  (*(int *)(native_locals+112)) = 0;
                  goto LAB_83c2138c;
                }
LAB_83c214fc:
                (*(int *)(native_locals+112)) = 0;
                (*(int *)(native_locals+124)) = iVar5;
              }
LAB_83c2122c:
              (*(int *)(native_locals+104)) = 1;
              goto LAB_83c20270;
            }
            iVar4 = (int)(short)(*(undefined4 *)(native_locals+16));
            if ((*(int *)(native_locals+8)) != 2) goto LAB_83c20270;
            (*(int *)(native_locals+124)) = 0xff;
            (*(int *)(native_locals+108)) = 0;
            (*(int *)(native_locals+104)) = 1;
            iVar10 = (int)(*(undefined4 *)(native_locals+16)) >> 0x10;
            if ((((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0dc < iVar4) &&
                (iVar4 < (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0dc + (int)DAT_83c6b0e0)) &&
               (((int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0de < iVar10 &&
                (iVar10 < (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0de + (int)DAT_83c6b0e2)))) {
              (*(int *)(native_locals+12)) = 0x67;
              pHVar1 = h1_gui->api_858;
              uVar12 = 0x67;
            }
            else if (((((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0e4 < iVar4) &&
                      (iVar4 < (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0e4 + (int)DAT_83c6b0e8)) &&
                     ((int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0e6 < iVar10)) &&
                    (iVar10 < (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0e6 + (int)DAT_83c6b0ea)) {
              pHVar1 = h1_gui->api_858;
              (*(int *)(native_locals+12)) = 0x6c;
              uVar12 = 0x6c;
            }
            else {
              if ((((iVar4 <= (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0ec) ||
                   ((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0ec + (int)DAT_83c6b0f0 <= iVar4)) ||
                  (iVar10 <= (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0ee)) ||
                 ((int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0ee + (int)DAT_83c6b0f2 <= iVar10)) {
                if ((((int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0f4 < iVar4) &&
                    (iVar4 < (int)(short)DAT_83c6b0b4 + (int)DAT_83c6b0f4 + (int)DAT_83c6b0f8)) &&
                   (((int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0f6 < iVar10 &&
                    (iVar10 < (int)(short)DAT_83c6b0b6 + (int)DAT_83c6b0f6 + (int)DAT_83c6b0fa)))) {
                  pHVar1 = h1_gui->api_858;
                  (*(int *)(native_locals+12)) = 0x1c;
                  uVar12 = 0x1c;
                  goto LAB_83c21130;
                }
                if ((((iVar4 <= (short)DAT_83c6b0b4 + 0x89) || ((short)DAT_83c6b0b4 + 0xa3 <= iVar4)
                     ) || (iVar10 <= (short)DAT_83c6b0b6 + 2)) ||
                   ((short)DAT_83c6b0b6 + 0x14 <= iVar10)) goto LAB_83c20270;
              }
              pHVar1 = h1_gui->api_858;
              (*(int *)(native_locals+12)) = 1;
              uVar12 = 1;
            }
LAB_83c21130:
            (*(int *)(native_locals+8)) = 0x10;
            (*pHVar1)(0x10,uVar12,(*(undefined4 *)(native_locals+16)));
            goto LAB_83c2028c;
          }
          if ((*(int *)(native_locals+8)) == 0x144) {
            (*(uint *)(native_locals+96)) = (*(uint *)(native_locals+96)) + 1 & 0xff;
            if ((*(uint *)(native_locals+96)) == 0xf) goto LAB_83c2122c;
            if ((*(uint *)(native_locals+96)) != 0x1e) goto LAB_83c20270;
            (*(uint *)(native_locals+96)) = 0;
            goto LAB_83c2138c;
          }
          if ((*(int *)(native_locals+8)) < 0x145) {
            if ((*(int *)(native_locals+8)) != 0x11) goto LAB_83c20270;
            if ((*(int *)(native_locals+112)) != 0) {
              game_83c510ac((*(uchar (*)[17])(native_locals+47)) + 1,'\0',10);
              (*h1_gui->api_880)(*param_7,(uint)((*(uchar (*)[17])(native_locals+47)) + 1),10);
              uVar12 = game_83c50d94((char *)((*(uchar (*)[17])(native_locals+47)) + 1));
              if (((uVar12 & 0xff) < 9) && ((*(int *)(native_locals+12)) - 0x30U < 10)) {
                ((*(uchar (*)[17])(native_locals+47)) + 1)[uVar12 & 0xff] = (uchar)(*(int *)(native_locals+12));
                uVar12 = game_83c51024((uint)((*(uchar (*)[17])(native_locals+47)) + 1));
                (*(int *)(native_locals+104)) = 1;
                *param_7 = uVar12;
                goto LAB_83c20270;
              }
            }
          }
          else {
            if ((*(int *)(native_locals+8)) == 0x1a0) {
              game_83c510ac((uchar *)param_1,'\0',100);
              (*h1_gui->api_9c0)((uint)(*(ushort (*)[4])(native_locals+24)),(uint)param_1,100);
              game_83c510ac((uchar *)param_3,'\0',10);
              iVar4 = game_83c50d94(s_IamOnLine_83c6b870);
              game_83c510d4((uchar *)param_3,(uchar *)param_1,iVar4);
              iVar4 = game_83c676f0((uchar *)param_3,(uchar *)s_IamOnLine_83c6b870);
              if (iVar4 == 0) {
                uVar12 = 0;
                if (uVar14 != 0) {
                  iVar4 = 0;
                  do {
                    uVar12 = uVar12 + 1 & 0xff;
                    if ((*(ushort (*)[4])(native_locals+24))[0] == **(ushort **)(iVar4 + argument0)) {
                      (*(int *)(native_locals+100)) = 1;
                      break;
                    }
                    iVar4 = uVar12 << 2;
                  } while (uVar12 < uVar14);
                }
                if ((*(int *)(native_locals+100)) == 1) {
                  (*(int *)(native_locals+100)) = 0;
                }
                else {
                  piVar11 = (int *)(uVar14 * 4 + argument0);
                  puVar2 = (uchar *)(*h1_gui->api_860)(0xe);
                  *piVar11 = (int)puVar2;
                  if (puVar2 != (uchar *)0x0) {
                    game_83c510ac(puVar2,'\0',0xe);
                    game_83c510d4((uchar *)*piVar11,(uchar *)(*(ushort (*)[4])(native_locals+24)),2);
                    iVar4 = game_83c50d94(s_IamOnLine_83c6b870);
                    game_83c510d4((uchar *)(*piVar11 + 2),(uchar *)((int)param_1 + iVar4),0xc);
                    uVar14 = uVar14 + 1 & 0xff;
                    if (99 < uVar14) {
                      uVar14 = 99;
                    }
                    (*(int *)(native_locals+104)) = 1;
                    goto LAB_83c21778;
                  }
                }
                goto LAB_83c2028c;
              }
LAB_83c21778:
              if (*param_4 == (*(ushort (*)[4])(native_locals+24))[0]) {
                if (*param_1 == -2) {
                  game_83c510ac((uchar *)param_2,'\0',100);
                  game_83c51088((char *)param_2,s_GoodsTradRequMsg_83c6b89c);
                  iVar4 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                  game_83c510d4((uchar *)((int)param_2 + iVar4),&DAT_83cc6648,0xc);
                  iVar4 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                  game_83c510d4((uchar *)((int)param_2 + iVar4 + 0xc),(uchar *)(*(ushort (*)[4])(native_locals+0)),2);
                  iVar4 = game_83c50d94(s_GoodsTradRequMsg_83c6b89c);
                  game_83c510d4((uchar *)((int)param_2 + iVar4 + 0xe),(uchar *)param_7,4);
                  (*h1_gui->api_9bc)((uint)*param_4,0xc,(uint)param_2,100);
                }
                iVar4 = game_83c676f0((uchar *)param_1,(uchar *)s_GoodsTradRequMsgGet_83c6b91c);
                if (iVar4 == 0) {
                  game_83c510ac((uchar *)param_2,'\0',100);
                  game_83c51088((char *)param_2,s_GTRMD_83c6b8b0);
                  if ((*(ushort (*)[4])(native_locals+0))[0] < 15000) {
                    iVar4 = game_83c50d94(s_GTRMD_83c6b8b0);
                    iVar10 = 0x58;
                  }
                  else {
                    iVar4 = game_83c50d94(s_GTRMD_83c6b8b0);
                    iVar10 = 0x4c;
                  }
                  game_83c510d4((uchar *)((int)param_2 + iVar4),(uchar *)param_5,iVar10);
                  (*h1_gui->api_9bc)((uint)*param_4,0xc,(uint)param_2,100);
                  (*(int *)(native_locals+88)) = 0;
                }
              }
            }
LAB_83c20270:
            game_83c15d58(&(*(int *)(native_locals+8)));
            uVar12 = (*(uint *)(native_locals+120));
            if ((*(int *)(native_locals+104)) == 1) {
              (*(int *)(native_locals+104)) = 0;
              (*h1_gui->api_8a0)(argument1_00,argument1);
              resource_draw_blended((*(uint *)(native_locals+68)),0,0,0x1e0,0x110,0,0,argument1_00,0,0x28);
              resource_draw((*(uint *)(native_locals+64)),DAT_83c6b0b4,DAT_83c6b0b6,DAT_83c6b0b8,DAT_83c6b0ba,0,0,
                           argument1_00,1);
              resource_draw((uint)*(ushort *)(param_5 + 0x12),DAT_83c6b0b4 + DAT_83c6b0bc,
                           DAT_83c6b0b6 + DAT_83c6b0be,0x20,0x20,0,0,argument1_00,1);
              uVar13 = 0;
              (*h1_gui->api_900)(0,argument1_00);
              iVar10 = (int)DAT_83c6b0c8;
              iVar4 = game_83c50d94(pcVar15);
              iVar4 = (int)(((uint)DAT_83c6b0c4 + ((uint)(iVar10 + iVar4 * -6) >> 1)) * 0x10000) >>
                      0x10;
              (*h1_gui->api_914)((int)((iVar4 + (uint)DAT_83c6b0b4 + 1) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0c6 + 1) * 0x10000) >>
                                 0x10,(uint)pcVar15,argument1_00,1);
              (*h1_gui->api_900)(0x16d0fe,argument1_00);
              (*h1_gui->api_914)((int)((iVar4 + (uint)DAT_83c6b0b4) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0c6) * 0x10000) >> 0x10,
                                 (uint)pcVar15,argument1_00,1);
              if (uVar12 < uVar14) {
                do {
                  iVar4 = *(int *)(uVar12 * 4 + argument0);
                  if (iVar4 != 0) {
                    game_83c510d4((*(uchar (*)[12])(native_locals+32)),(uchar *)(iVar4 + 2),0xc);
                    iVar10 = (int)(short)DAT_83c6b0d8;
                    (*(undefined1 *)(native_locals+44)) = 0;
                    iVar4 = game_83c50d94((char *)(*(uchar (*)[12])(native_locals+32)));
                    (*h1_gui->api_914)((int)((((int)(((uint)DAT_83c6b0d4 +
                                                     ((uint)(iVar10 + iVar4 * -6) >> 1)) * 0x10000)
                                              >> 0x10) + (uint)DAT_83c6b0b4) * 0x10000) >> 0x10,
                                       (int)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0d6 + uVar13 * 0xf
                                             + 2) * 0x10000) >> 0x10,(uint)(*(uchar (*)[12])(native_locals+32)),argument1_00,1
                                      );
                  }
                  uVar12 = uVar12 + 1 & 0xff;
                  uVar13 = uVar13 + 1 & 0xff;
                } while ((uVar12 < uVar14) && (uVar13 < 5));
              }
              if (*(int *)(((*(uint *)(native_locals+120)) + (*(uint *)(native_locals+116))) * 4 + argument0) != 0) {
                iVar4 = (uint)DAT_83c6b0b6 + (uint)DAT_83c6b0d6 + (*(uint *)(native_locals+116)) * 0xf;
                (*h1_gui->api_8e0)((int)(((uint)DAT_83c6b0b4 + (uint)DAT_83c6b0d4) * 0x10000) >>
                                   0x10,iVar4 * 0x10000 >> 0x10,
                                   (int)(((uint)DAT_83c6b0d8 +
                                         (uint)DAT_83c6b0b4 + (uint)DAT_83c6b0d4) * 0x10000) >> 0x10
                                   ,(iVar4 + 0xf) * 0x10000 >> 0x10,0xffffff,0,argument1_00);
              }
              if (5 < uVar14) {
                if (uVar14 - 5 == 0) {
                  trap(7);
                }
                resource_draw((*(uint *)(native_locals+72)),DAT_83c6b0b4 + DAT_83c6b0fc,
                             (short)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0fe +
                                     (int)((*(uint *)(native_locals+120)) * 0x24) / (int)(uVar14 - 5)) * 0x10000 >> 0x10),
                             DAT_83c6b100,DAT_83c6b102,DAT_83c6ac24,DAT_83c6ac26,argument1_00,0);
              }
              sVar16 = DAT_83c6b0ea;
              sVar17 = DAT_83c6ac1c;
              sVar8 = DAT_83c6b0e8;
              sVar9 = DAT_83c6ac1e;
              sVar7 = DAT_83c6b0e6;
              sVar6 = DAT_83c6b0e4;
              if ((*(int *)(native_locals+124)) == 6) {
LAB_83c20b80:
                sVar6 = DAT_83c6b0b4 + sVar6;
                sVar7 = DAT_83c6b0b6 + sVar7;
                uVar13 = 0;
                uVar12 = (*(uint *)(native_locals+72));
LAB_83c20ba4:
                resource_draw(uVar12,sVar6,sVar7,sVar8,sVar16,sVar17,sVar9,argument1_00,uVar13);
              }
              else {
                if (6 < (*(int *)(native_locals+124))) {
                  uVar12 = (*(uint *)(native_locals+76));
                  if ((*(int *)(native_locals+124)) == 7) {
                    sVar6 = DAT_83c6b0b4 + DAT_83c6b0ec;
                    sVar7 = DAT_83c6b0b6 + DAT_83c6b0ee;
                    uVar13 = 1;
                    sVar8 = DAT_83c6b0f0;
                    sVar17 = DAT_83c6b0a8;
                    sVar9 = DAT_83c6b0aa;
                    sVar16 = DAT_83c6b0f2;
                  }
                  else {
                    if ((*(int *)(native_locals+124)) != 8) goto LAB_83c208a4;
                    sVar6 = DAT_83c6b0b4 + DAT_83c6b0f4;
                    sVar7 = DAT_83c6b0b6 + DAT_83c6b0f6;
                    uVar13 = 1;
                    sVar8 = DAT_83c6b0f8;
                    sVar17 = DAT_83c6b0b0;
                    sVar9 = DAT_83c6b0b2;
                    sVar16 = DAT_83c6b0fa;
                  }
                  goto LAB_83c20ba4;
                }
                sVar16 = DAT_83c6b0e2;
                sVar17 = DAT_83c6ac0c;
                sVar8 = DAT_83c6b0e0;
                sVar9 = DAT_83c6ac0e;
                sVar7 = DAT_83c6b0de;
                sVar6 = DAT_83c6b0dc;
                if ((*(int *)(native_locals+124)) == 5) goto LAB_83c20b80;
              }
LAB_83c208a4:
              game_83c16088(DAT_83c6b0b4 + DAT_83c6b0cc + 4,DAT_83c6b0b6 + DAT_83c6b0ce + -1,*param_7
                           ,(ushort)(*(uint *)(native_locals+84)),DAT_83c6ab24,(uint)DAT_83c6ab26,'\t','\x01','\0',
                           argument1_00);
              if (((*(int *)(native_locals+112)) != 0) && ((*(uint *)(native_locals+96)) == 0xf)) {
                iVar4 = (uint)DAT_83c6b0d0 + (uint)DAT_83c6b0b4 + (uint)DAT_83c6b0cc;
                (*h1_gui->api_8c0)((iVar4 + -4) * 0x10000 >> 0x10,
                                   (int)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0ce + 1) * 0x10000) >>
                                   0x10,(iVar4 + -3) * 0x10000 >> 0x10,
                                   (int)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0ce + 10) * 0x10000)
                                   >> 0x10,argument1_00);
              }
              if ((*(int *)(native_locals+108)) != 0) {
                uVar12 = game_83c4bc34('\0',(*(ushort (*)[4])(native_locals+0))[0],0,0,0,0,0,'\0','\0','\0');
                iVar4 = ((uint)DAT_83c6b0b4 + (uint)DAT_83c6b0bc + 0x20) * 0x10000;
                sVar9 = (short)((uint)iVar4 >> 0x10);
                if (0x1e0 < (int)(short)DAT_83c6b0b4 + (int)(short)DAT_83c6b0bc + 0x11a) {
                  sVar9 = (short)((((iVar4 >> 0x10) - ((uint)DAT_83c6b0b4 + (uint)DAT_83c6b0bc)) +
                                  0xc6) * 0x10000 >> 0x10);
                }
                iVar4 = (int)((uVar12 * 0xd + 0x14) * 0x10000) >> 0x10;
                if (iVar4 < 0x78) {
                  iVar4 = 0x78;
                }
                iVar10 = (int)(((uint)DAT_83c6b0b6 + (uint)DAT_83c6b0be) * 0x10000) >> 0x10;
                if (0x110 < iVar10 + iVar4) {
                  iVar10 = ((iVar10 - (iVar10 + iVar4)) + 0x110) * 0x10000 >> 0x10;
                }
                resource_draw_blended((*(uint *)(native_locals+80)),sVar9,(short)iVar10,0xfa,(short)iVar4,0,0,argument1_00,0,0x50)
                ;
                game_83c48244(sVar9,(short)iVar10,0xfa,(short)iVar4,(*(ushort (*)[4])(native_locals+0))[0],argument1_00,'\x02',
                             (uchar)uVar12,0,'\0');
              }
              (*h1_gui->api_8a0)(0,argument1_00);
            }
          }
LAB_83c2028c:
          uVar12 = 0;
        } while ((*(int *)(native_locals+88)) != 0);
        iVar4 = 0;
        do {
          if (*(uint *)(iVar4 + argument0) != 0) {
            (*h1_gui->api_864)(*(uint *)(iVar4 + argument0));
          }
          uVar12 = uVar12 + 1 & 0xff;
          iVar4 = uVar12 << 2;
        } while (uVar12 < 100);
        pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+68));
        (*h1_gui->api_864)(argument0);
        resource_draw_blended((*(uint *)(native_locals+68)),0,0,0x1e0,0x110,0,0,argument1_00,0,0x28);
        game_83c37b40(99,'\x01',0x2a);
        resource_draw((uint)DAT_83c793a8,DAT_83c6ad34,DAT_83c6ad36,DAT_83c6ad38,DAT_83c6ad3a,0,0,
                     argument1_00,0);
        (*h1_gui->api_914)((int)((DAT_83c6ad34 + 0x1e) * 0x10000) >> 0x10,
                           (int)((DAT_83c6ad36 + 10) * 0x10000) >> 0x10,0x83c6b980,argument1_00,1);
        (*h1_gui->api_8a0)(0,argument1_00);
        (*h1_gui->api_89c)(argument1);
        (*h1_gui->api_89c)(argument1_00);
        if (*pcVar15 != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+68)) * 0xc));
          *pcVar15 = '\0';
        }
        pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+64));
        if (*pcVar15 != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+64)) * 0xc));
          *pcVar15 = '\0';
        }
        pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+72));
        if (*pcVar15 != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+72)) * 0xc));
          *pcVar15 = '\0';
        }
        pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+76));
        if (*pcVar15 != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+76)) * 0xc));
          *pcVar15 = '\0';
        }
        pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+80));
        if (*pcVar15 != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+80)) * 0xc));
          *pcVar15 = '\0';
        }
        pcVar15 = &DAT_83cc1080 + (*(uint *)(native_locals+84));
        if (*pcVar15 != '\0') {
          (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+84)) * 0xc));
          *pcVar15 = '\0';
        }
      }
    }
  }
  return (*(uint *)(native_locals+92));
}
