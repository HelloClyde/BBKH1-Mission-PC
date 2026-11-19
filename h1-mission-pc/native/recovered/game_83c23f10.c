#include "recovered.h"

uint game_83c23f10(int param_1)

{
  _Alignas(16) byte native_locals[280];
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  H1GuiApi_858 *pHVar9;
  H1GuiApi_914 *pHVar10;
  short *psVar11;
  undefined *puVar12;
  short sVar13;
  int *piVar14;
  short sVar15;
  uchar *argument1;
  int iVar16;
  char *pcVar17;
  char *pcVar18;
  uint uVar19;
  ushort *puVar20;


























  uVar3 = (*h1_gui->api_898)();
  if (uVar3 == 0) {
    uVar3 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar3);
    (*h1_gui->api_8fc)(0,uVar3);
    (*h1_gui->api_908)(0,uVar3);
    uVar4 = (*h1_gui->api_898)();
    if (uVar4 == 0) {
      uVar3 = (*h1_gui->api_89c)(uVar3);
    }
    else {
      (*h1_gui->api_900)(0x15f9fc,uVar4);
      (*h1_gui->api_8fc)(0,uVar4);
      (*(int *)(native_locals+204)) = 1;
      (*h1_gui->api_908)(0,uVar4);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+24)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+56)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+88)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+120)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+24)),1,1);
      (*(int *)(native_locals+208)) = 1;
      (*(int *)(native_locals+192)) = 0;
      (*h1_gui->api_8a0)(uVar4,0);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+152)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',9);
      (*(uint *)(native_locals+172)) = (uint)DAT_83c793a8;
      (*(uint *)(native_locals+180)) = 0;
      (*h1_gui->api_8a0)(uVar3,uVar4);
      game_83c37b40(99,'\x01',0x3a);
      (*(uint *)(native_locals+156)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x3b);
      (*(uint *)(native_locals+160)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x3c);
      (*(uint *)(native_locals+164)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x10);
      (*(uint *)(native_locals+168)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xe);
      (*(uint *)(native_locals+176)) = (uint)DAT_83c793a8;
      (*(int *)(native_locals+0)) = 0x144;
      (*h1_gui->api_858)(0x144,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      (*(int *)(native_locals+184)) = 0xff;
      (*(int *)(native_locals+188)) = 0xff;
      (*(int *)(native_locals+196)) = 0;
      (*(uint *)(native_locals+200)) = 0xff;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) != 2) {
          if ((*(int *)(native_locals+0)) < 3) {
            iVar16 = (int)(short)(*(undefined4 *)(native_locals+8));
            if ((*(int *)(native_locals+0)) == 1) {
              iVar5 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              if ((short)DAT_83c6af00 + 0x12 < iVar16) {
                iVar6 = (uint)DAT_83c6af00 << 0x10;
                if (iVar16 < (short)DAT_83c6af00 + 0xe1) {
                  if (iVar5 <= (short)DAT_83c6af02 + 0x2f) goto LAB_83c256ac;
                  iVar6 = (uint)DAT_83c6af00 << 0x10;
                  if (iVar5 < (short)DAT_83c6af02 + 0x70) {
                    uVar19 = 0;
                    (*(int *)(native_locals+192)) = 0;
                    iVar6 = 0;
                    do {
                      iVar8 = (int)(short)DAT_83c6af00 + (int)*(short *)((int)&DAT_83c6af08 + iVar6)
                      ;
                      if ((((iVar8 < iVar16) && (iVar16 < iVar8 + 0x18)) &&
                          (iVar8 = (int)(short)DAT_83c6af02 +
                                   (int)*(short *)((int)&DAT_83c6af0a + iVar6), iVar8 < iVar5)) &&
                         ((iVar5 < iVar8 + 0x18 &&
                          ((*(int *)(native_locals+184)) = 0xff, (&DAT_83caa7f0)[iVar6 + uVar19] != 0)))) {
                        (*(int *)(native_locals+184)) = 1;
                        (*(int *)(native_locals+192)) = 1;
                        (*(int *)(native_locals+208)) = 1;
                        (*(uint *)(native_locals+180)) = uVar19;
                        audio_play_sample(7,(*(int (*)[8])(native_locals+120)),1,1);
                      }
                      uVar19 = uVar19 + 1 & 0xff;
                      iVar6 = uVar19 << 2;
                    } while (uVar19 < 0xc);
                    goto LAB_83c24214;
                  }
                }
              }
              else {
LAB_83c256ac:
                iVar6 = (uint)DAT_83c6af00 << 0x10;
              }
              if (((iVar16 <= (iVar6 >> 0x10) + 0x12) || ((iVar6 >> 0x10) + 0xbd <= iVar16)) ||
                 ((iVar5 <= (short)DAT_83c6af02 + 0xb5 ||
                  (uVar19 = 0, (short)DAT_83c6af02 + 0xd0 <= iVar5)))) {
                if (((((int)(short)DAT_83c6af00 + (int)DAT_83c6af38 < iVar16) &&
                     (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af38 + (int)DAT_83c6af3c)) &&
                    ((int)(short)DAT_83c6af02 + (int)DAT_83c6af3a < iVar5)) &&
                   (uVar19 = 5,
                   iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af3a + (int)DAT_83c6af3e)) {
                  piVar14 = (*(int (*)[8])(native_locals+56));
                  (*(int *)(native_locals+188)) = 0;
                }
                else if ((((int)(short)DAT_83c6af00 + (int)DAT_83c6af40 < iVar16) &&
                         (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af40 + (int)DAT_83c6af44)
                         ) && (((int)(short)DAT_83c6af02 + (int)DAT_83c6af42 < iVar5 &&
                               (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af42 +
                                        (int)DAT_83c6af46)))) {
                  uVar19 = 5;
                  piVar14 = (*(int (*)[8])(native_locals+56));
                  (*(int *)(native_locals+188)) = 1;
                }
                else if (((((int)(short)DAT_83c6af00 + (int)DAT_83c6af48 < iVar16) &&
                          (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af48 + (int)DAT_83c6af4c
                          )) && ((int)(short)DAT_83c6af02 + (int)DAT_83c6af4a < iVar5)) &&
                        (uVar19 = 5,
                        iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af4a + (int)DAT_83c6af4e)) {
                  piVar14 = (*(int (*)[8])(native_locals+56));
                  (*(int *)(native_locals+188)) = 2;
                }
                else if (((((int)(short)DAT_83c6af00 + (int)DAT_83c6af50 < iVar16) &&
                          (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af50 + (int)DAT_83c6af54
                          )) && ((int)(short)DAT_83c6af02 + (int)DAT_83c6af52 < iVar5)) &&
                        (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af52 + (int)DAT_83c6af56))
                {
                  uVar19 = 6;
                  piVar14 = (*(int (*)[8])(native_locals+88));
                  (*(int *)(native_locals+188)) = 3;
                }
                else {
                  if (((iVar16 <= (int)(short)DAT_83c6af00 + (int)DAT_83c6af58) ||
                      ((int)(short)DAT_83c6af00 + (int)DAT_83c6af58 + (int)DAT_83c6af5c <= iVar16))
                     || ((iVar5 <= (int)(short)DAT_83c6af02 + (int)DAT_83c6af5a ||
                         (piVar14 = (*(int (*)[8])(native_locals+88)),
                         (int)(short)DAT_83c6af02 + (int)DAT_83c6af5a + (int)DAT_83c6af5e <= iVar5))
                        )) {
                    (*(int *)(native_locals+184)) = 0xff;
                    (*(int *)(native_locals+188)) = 0xff;
                    goto LAB_83c24214;
                  }
                  uVar19 = 6;
                  (*(int *)(native_locals+188)) = 4;
                }
                (*(int *)(native_locals+208)) = 1;
                goto LAB_83c2594c;
              }
              iVar6 = 0;
              do {
                iVar6 = (int)(short)DAT_83c6af00 + (iVar6 + uVar19) * 4;
                if (((iVar6 + 0x12 < iVar16) && (iVar16 < iVar6 + 0x2e)) &&
                   (((short)DAT_83c6af02 + 0xb5 < iVar5 &&
                    ((iVar5 < (short)DAT_83c6af02 + 0xd0 &&
                     ((*(int *)(native_locals+184)) = 0xff, (&DAT_83cc52f0)[uVar19] != 0)))))) {
                  (*(int *)(native_locals+184)) = 2;
                  (*(int *)(native_locals+208)) = 1;
                  (*(uint *)(native_locals+180)) = uVar19;
                  audio_play_sample(7,(*(int (*)[8])(native_locals+120)),1,1);
                }
                uVar19 = uVar19 + 1 & 0xff;
                iVar6 = uVar19 << 3;
              } while (uVar19 < 5);
            }
          }
          else if ((*(int *)(native_locals+0)) == 0x10) {
            if (DAT_83cc1030 == (*(uint *)(native_locals+4))) {
              pHVar9 = h1_gui->api_858;
              goto LAB_83c25ad0;
            }
            piVar14 = (*(int (*)[8])(native_locals+24));
            if ((*(uint *)(native_locals+4)) == 1) {
              (*(int *)(native_locals+204)) = 0;
            }
            uVar19 = 4;
LAB_83c2594c:
            audio_play_sample(uVar19,piVar14,1,1);
          }
          goto LAB_83c24214;
        }
        iVar16 = (int)(short)(*(undefined4 *)(native_locals+8));
        (*(int *)(native_locals+208)) = 1;
        (*(int *)(native_locals+188)) = 0xff;
        (*(int *)(native_locals+192)) = 0;
        iVar5 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
        if (((((short)DAT_83c6af00 + 0x12e < iVar16) && (iVar16 < (short)DAT_83c6af00 + 0x14e)) &&
            ((short)DAT_83c6af02 + 3 < iVar5)) && (iVar5 < (short)DAT_83c6af02 + 0x18)) {
          (*(int *)(native_locals+0)) = 0x10;
          pHVar9 = h1_gui->api_858;
LAB_83c25ad0:
          (*(uint *)(native_locals+4)) = 1;
          (*pHVar9)(0x10,1,(*(undefined4 *)(native_locals+8)));
          goto LAB_83c2422c;
        }
        if ((((int)(short)DAT_83c6af00 + (int)DAT_83c6af38 < iVar16) &&
            (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af38 + (int)DAT_83c6af3c)) &&
           (((int)(short)DAT_83c6af02 + (int)DAT_83c6af3a < iVar5 &&
            (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af3a + (int)DAT_83c6af3e)))) {
          if ((*(int *)(native_locals+184)) != 1) goto LAB_83c24214;
          iVar16 = (*(uint *)(native_locals+180)) * 4;
          if (*(char *)(&DAT_83caa7f8 + (*(uint *)(native_locals+180)) * 5) == 0) {
            uVar19 = 0xffffffff;
          }
          else {
            uVar19 = (*(char *)(&DAT_83caa7f8 + (*(uint *)(native_locals+180)) * 5) + -1) * 0x1000000 >> 0x18;
          }
          puVar12 = &DAT_83c6ba44;
          if (uVar19 != 0xffffffff) {
            puVar12 = &DAT_83c6ba54;
          }
          iVar5 = game_83c11cf0((uint)puVar12);
          if (iVar5 != 0) {
            puVar12 = &DAT_83c6ba64;
            if (*(short *)(param_1 + 0x76) != 0) {
              if (uVar19 == 0xffffffff) {
                iVar16 = iVar16 + (*(uint *)(native_locals+180));
                iVar5 = game_83c26200(param_1,0,(&DAT_83caa7f0)[iVar16],'\x01');
                if (iVar5 != 1) goto LAB_83c2422c;
                *(short *)(param_1 + 0x76) = *(short *)(param_1 + 0x76) + -1;
                (&DAT_83caa7f8)[iVar16] = 1;
              }
              else if ((uVar19 & 0xff) < 3) {
                iVar16 = iVar16 + (*(uint *)(native_locals+180));
                iVar5 = iVar16 + uVar19;
                iVar5 = game_83c26200(param_1,(&DAT_83caa7f0)[iVar5],(&DAT_83caa7f2)[iVar5],'\x02');
                if (iVar5 != 1) goto LAB_83c2422c;
                *(short *)(param_1 + 0x76) = *(short *)(param_1 + 0x76) + -1;
                (&DAT_83caa7f8)[iVar16] = (short)uVar19 + 2;
              }
              else if (2 < (int)uVar19) {
                puVar12 = &DAT_83c6ba7c;
                goto LAB_83c25c50;
              }
              goto LAB_83c24214;
            }
LAB_83c25c50:
            game_83c13910((uint)puVar12,100,0);
          }
        }
        else {
          if ((((int)(short)DAT_83c6af00 + (int)DAT_83c6af40 < iVar16) &&
              (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af40 + (int)DAT_83c6af44)) &&
             (((int)(short)DAT_83c6af02 + (int)DAT_83c6af42 < iVar5 &&
              (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af42 + (int)DAT_83c6af46)))) {
            if ((*(int *)(native_locals+184)) == 1) {
              if (*(char *)(&DAT_83caa7f8 + (*(uint *)(native_locals+180)) * 5) == 0) {
                iVar16 = -1;
              }
              else {
                iVar16 = (*(char *)(&DAT_83caa7f8 + (*(uint *)(native_locals+180)) * 5) + -1) * 0x1000000 >> 0x18;
              }
              if (iVar16 == -1) goto LAB_83c2422c;
              uVar19 = 0;
              iVar5 = 0;
              do {
                if (*(short *)((int)&DAT_83cc52f0 + iVar5) == 0) {
                  (*(int *)(native_locals+212)) = 0;
                  goto LAB_83c25e24;
                }
                if ((&DAT_83caa7f0)[(*(uint *)(native_locals+180)) * 5 + iVar16] ==
                    *(short *)((int)&DAT_83cc52f0 + iVar5)) {
                  (*(int *)(native_locals+212)) = 1;
                  goto LAB_83c24214;
                }
                uVar19 = uVar19 + 1 & 0xff;
                iVar5 = uVar19 << 1;
              } while (uVar19 < 5);
              if ((*(int *)(native_locals+212)) == 0) {
LAB_83c25e24:
                if (uVar19 < 5) {
                  (&DAT_83cc52f0)[uVar19] = (&DAT_83caa7f0)[(*(uint *)(native_locals+180)) * 5 + iVar16];
                }
              }
            }
          }
          else if (((((int)(short)DAT_83c6af00 + (int)DAT_83c6af48 < iVar16) &&
                    (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af48 + (int)DAT_83c6af4c)) &&
                   ((int)(short)DAT_83c6af02 + (int)DAT_83c6af4a < iVar5)) &&
                  (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af4a + (int)DAT_83c6af4e)) {
            if ((*(int *)(native_locals+184)) == 2) {
              uVar19 = (*(uint *)(native_locals+180));
              if ((*(uint *)(native_locals+180)) != 4) {
                for (; uVar19 < 4; uVar19 = uVar19 + 1 & 0xff) {
                  (&DAT_83cc52f0)[uVar19] = (&DAT_83cc52f2)[uVar19];
                }
              }
              DAT_83cc52f8 = 0;
              uVar19 = game_83c2655c(DAT_83cc52f0,param_1 + 0x204,0x14);
              if (uVar19 == 0xffff) {
                *(undefined1 *)(param_1 + 0x81) = 0;
              }
              else {
                *(char *)(param_1 + 0x81) = (char)uVar19;
              }
            }
          }
          else if ((((int)(short)DAT_83c6af00 + (int)DAT_83c6af50 < iVar16) &&
                   (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af50 + (int)DAT_83c6af54)) &&
                  (((int)(short)DAT_83c6af02 + (int)DAT_83c6af52 < iVar5 &&
                   (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af52 + (int)DAT_83c6af56)))) {
            if ((*(int *)(native_locals+184)) == 2) {
              if ((*(uint *)(native_locals+180)) != 4) {
                psVar11 = &DAT_83cc52f0 + (*(uint *)(native_locals+180));
                if ((*psVar11 != 0) && (sVar13 = (&DAT_83cc52f2)[(*(uint *)(native_locals+180))], sVar13 != 0)) {
                  (&DAT_83cc52f2)[(*(uint *)(native_locals+180))] = *psVar11;
                  (*(uint *)(native_locals+180)) = (*(uint *)(native_locals+180)) + 1;
LAB_83c26038:
                  (*(uint *)(native_locals+180)) = (*(uint *)(native_locals+180)) & 0xff;
                  *psVar11 = sVar13;
                  goto LAB_83c24214;
                }
              }
              goto LAB_83c2422c;
            }
          }
          else if ((((int)(short)DAT_83c6af00 + (int)DAT_83c6af58 < iVar16) &&
                   (iVar16 < (int)(short)DAT_83c6af00 + (int)DAT_83c6af58 + (int)DAT_83c6af5c)) &&
                  (((int)(short)DAT_83c6af02 + (int)DAT_83c6af5a < iVar5 &&
                   (iVar5 < (int)(short)DAT_83c6af02 + (int)DAT_83c6af5a + (int)DAT_83c6af5e)))) {
            if ((*(int *)(native_locals+184)) == 2) {
              if ((*(uint *)(native_locals+180)) != 0) {
                psVar11 = &DAT_83cc52f0 + (*(uint *)(native_locals+180));
                if ((*psVar11 != 0) &&
                   (sVar13 = *(short *)(&DAT_83cc52ee + (*(uint *)(native_locals+180)) * 2), sVar13 != 0)) {
                  *(short *)(&DAT_83cc52ee + (*(uint *)(native_locals+180)) * 2) = *psVar11;
                  (*(uint *)(native_locals+180)) = (*(uint *)(native_locals+180)) - 1;
                  goto LAB_83c26038;
                }
              }
              goto LAB_83c2422c;
            }
          }
          else if (((iVar16 - 1U < 0x1df) && (0xfe < iVar5)) && (uVar19 = 1, iVar5 < 0x110)) {
            iVar6 = 4;
            do {
              if (((*(short *)(iVar6 + -0x7c39552c) < iVar16) &&
                  (iVar16 < *(short *)(iVar6 + -0x7c39552c) + 0x1a)) &&
                 ((*(short *)(iVar6 + -0x7c39552a) < iVar5 &&
                  (iVar5 < *(short *)(iVar6 + -0x7c39552a) + 0x12)))) break;
              uVar19 = uVar19 + 1 & 0xff;
              iVar6 = uVar19 << 2;
            } while (uVar19 < 8);
            if ((uVar19 - 1 & 0xff) < 7) {
              if ((uVar19 == 2) && ((*(int *)(native_locals+196)) == 0)) {
                (*(int *)(native_locals+196)) = 1;
                goto LAB_83c2422c;
              }
              (*(int *)(native_locals+0)) = 0x10;
              (*(uint *)(native_locals+4)) = 1;
              (*(uint *)(native_locals+200)) = uVar19;
              (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            }
          }
LAB_83c24214:
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+208)) == 1) {
            (*(int *)(native_locals+208)) = 0;
            (*(int *)(native_locals+216)) = (*(uint *)(native_locals+180)) * 4;
            if (*(char *)(&DAT_83caa7f8 + (*(uint *)(native_locals+180)) * 5) == 0) {
              iVar16 = -1;
            }
            else {
              iVar16 = (*(char *)(&DAT_83caa7f8 + (*(uint *)(native_locals+180)) * 5) + -1) * 0x1000000 >> 0x18;
            }
            uVar19 = 0;
            (*h1_gui->api_8a0)(uVar4,uVar3);
            resource_draw_blended((*(uint *)(native_locals+152)),0,0,0x1e0,0x110,0,0,uVar4,0,0x28);
            resource_draw((*(uint *)(native_locals+172)),DAT_83c6aadc,DAT_83c6aade,0x1a,0x12,DAT_83c6aafc,DAT_83c6aafe,
                         uVar4,1);
            resource_draw((*(uint *)(native_locals+156)),DAT_83c6af00,DAT_83c6af02,DAT_83c6af04,DAT_83c6af06,0,0,uVar4,1);
            do {
              iVar5 = 0;
              if (*(char *)(&DAT_83caa7f8 + uVar19 * 5) != 0) {
                iVar5 = (*(char *)(&DAT_83caa7f8 + uVar19 * 5) + -1) * 0x1000000 >> 0x18;
              }
              if (((ushort)(&DAT_83caa7f0)[uVar19 * 5 + iVar5] != 0) &&
                 (uVar7 = game_83c1d918((uint)(ushort)(&DAT_83caa7f0)[uVar19 * 5 + iVar5]),
                 uVar7 != 0)) {
                resource_draw((uint)*(ushort *)(uVar7 + 0x10),
                             DAT_83c6af00 + (&DAT_83c6af08)[uVar19 * 2],
                             DAT_83c6af02 + (&DAT_83c6af0a)[uVar19 * 2],0x18,0x18,0,0,uVar4,1);
                if ((&DAT_83caa7f8)[uVar19 * 5] == 0) {
                  resource_draw_blended((*(uint *)(native_locals+152)),DAT_83c6af00 + (&DAT_83c6af08)[uVar19 * 2],
                               DAT_83c6af02 + (&DAT_83c6af0a)[uVar19 * 2],0x18,0x18,0,0,uVar4,0,0x41
                              );
                }
              }
              uVar19 = uVar19 + 1 & 0xff;
            } while (uVar19 < 0xc);
            uVar19 = 0;
            iVar5 = 0;
            do {
              if ((*(ushort *)((int)&DAT_83cc52f0 + iVar5) != 0) &&
                 (uVar7 = game_83c1d918((uint)*(ushort *)((int)&DAT_83cc52f0 + iVar5)), uVar7 != 0))
              {
                resource_draw((uint)*(ushort *)(uVar7 + 0x10),
                             (short)(((uint)DAT_83c6af00 + uVar19 * 0x24 + 0x14) * 0x10000 >> 0x10),
                             DAT_83c6af02 + 0xb7,0x18,0x18,0,0,uVar4,1);
              }
              uVar19 = uVar19 + 1 & 0xff;
              iVar5 = uVar19 << 1;
            } while (uVar19 < 5);
            uVar19 = 0;
            iVar5 = 0;
            do {
              if ((&DAT_83caa7f8)[iVar5 + uVar19] != 0) {
                game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',5);
                (*h1_gui->api_880)((uint)(ushort)(&DAT_83caa7f8)[iVar5 + uVar19],(uint)(*(uchar (*)[8])(native_locals+16)),10
                                  );
                (*h1_gui->api_914)((int)(((uint)DAT_83c6af00 +
                                          (uint)*(ushort *)((int)&DAT_83c6af08 + iVar5) + 0x12) *
                                        0x10000) >> 0x10,
                                   (int)(((uint)DAT_83c6af02 +
                                          (uint)*(ushort *)((int)&DAT_83c6af0a + iVar5) + 0xc) *
                                        0x10000) >> 0x10,(uint)(*(uchar (*)[8])(native_locals+16)),uVar4,1);
              }
              uVar19 = uVar19 + 1 & 0xff;
              iVar5 = uVar19 << 2;
            } while (uVar19 < 0xc);
            game_83c16088(DAT_83c6af00 + DAT_83c6af74,DAT_83c6af02 + DAT_83c6af76,
                         (uint)*(ushort *)(param_1 + 0x76),(ushort)(*(uint *)(native_locals+168)),DAT_83c6ab1c,
                         (uint)DAT_83c6ab1e,'\x02','\0','\x01',uVar4);
            if ((*(int *)(native_locals+184)) == 1) {
              sVar13 = DAT_83c6af00 + *(short *)((int)&DAT_83c6af08 + (*(int *)(native_locals+216))) + -3;
              sVar15 = DAT_83c6af02 + *(short *)((int)&DAT_83c6af0a + (*(int *)(native_locals+216))) + -3;
LAB_83c2531c:
              resource_draw((*(uint *)(native_locals+164)),sVar13,sVar15,0x1e,0x1e,0,0,uVar4,1);
            }
            else if (((*(int *)(native_locals+184)) == 2) && ((&DAT_83cc52f0)[(*(uint *)(native_locals+180))] != 0)) {
              sVar13 = DAT_83c6af00 + (short)(*(uint *)(native_locals+180)) * 0x24 + 0x11;
              sVar15 = DAT_83c6af02 + 0xb4;
              goto LAB_83c2531c;
            }
            if ((*(int *)(native_locals+188)) != 0xff) {
              resource_draw((*(uint *)(native_locals+160)),DAT_83c6af00 + (&DAT_83c6af38)[(*(int *)(native_locals+188)) * 4],
                           DAT_83c6af02 + (&DAT_83c6af3a)[(*(int *)(native_locals+188)) * 4],
                           (&DAT_83c6af3c)[(*(int *)(native_locals+188)) * 4],(&DAT_83c6af3e)[(*(int *)(native_locals+188)) * 4],
                           *(short *)((*(int *)(native_locals+188)) * 4 + -0x7c3950a0),
                           *(short *)((*(int *)(native_locals+188)) * 4 + -0x7c39509e),uVar4,0);
            }
            if ((*(int *)(native_locals+192)) != 0) {
              if (iVar16 == -1) {
                iVar5 = (*(int *)(native_locals+216)) + (*(uint *)(native_locals+180));
              }
              else {
                iVar5 = (*(int *)(native_locals+216)) + (*(uint *)(native_locals+180)) + iVar16;
              }
              if (((ushort)(&DAT_83caa7f0)[iVar5] != 0) &&
                 (pcVar17 = (char *)game_83c1d918((uint)(ushort)(&DAT_83caa7f0)[iVar5]),
                 iVar5 = (*(int *)(native_locals+216)), pcVar17 != (char *)0x0)) {
                puVar20 = (ushort *)(&DAT_83c6af78 + (*(int *)(native_locals+216)));
                resource_draw_blended((*(uint *)(native_locals+176)),DAT_83c6af00 + *puVar20,
                             DAT_83c6af02 + *(short *)(&DAT_83c6af7a + (*(int *)(native_locals+216))),0x82,0xbe,0,0,
                             uVar4,0,0x50);
                uVar1 = *puVar20;
                uVar19 = (uint)DAT_83c6af00;
                iVar6 = game_83c50d94(pcVar17 + 0x3c);
                (*h1_gui->api_914)((int)((uVar19 + uVar1 + (iVar6 * -6 + 0x82U >> 1)) * 0x10000) >>
                                   0x10,(int)(((uint)DAT_83c6af02 +
                                               (uint)*(ushort *)(&DAT_83c6af7a + iVar5) + 0x10) *
                                             0x10000) >> 0x10,(uint)(pcVar17 + 0x3c),uVar4,1);
                (*h1_gui->api_914)((int)(((uint)DAT_83c6af00 + (uint)*puVar20 + 0x10) * 0x10000) >>
                                   0x10,(int)(((uint)DAT_83c6af02 +
                                               (uint)*(ushort *)(&DAT_83c6af7a + iVar5) + 0x28) *
                                             0x10000) >> 0x10,0x83c6b9d0,uVar4,1);
                iVar6 = (*(int *)(native_locals+216)) + (*(uint *)(native_locals+180));
                argument1 = (*(uchar (*)[8])(native_locals+16));
                if ((&DAT_83caa7f8)[iVar6] == 0) {
                  iVar6 = (uint)DAT_83c6af00 + (uint)*puVar20;
                  iVar5 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + iVar5);
                  pHVar10 = h1_gui->api_914;
                  argument1 = (uchar *)0x83c6ba3c;
                }
                else {
                  game_83c510ac(argument1,'\0',5);
                  (*h1_gui->api_880)((uint)(ushort)(&DAT_83caa7f8)[iVar6],(uint)argument1,10);
                  game_83c676b0((char *)argument1,&DAT_83c6b9dc);
                  iVar6 = (uint)DAT_83c6af00 + (uint)*puVar20;
                  iVar5 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + iVar5);
                  pHVar10 = h1_gui->api_914;
                }
                (*pHVar10)((iVar6 + 0x50) * 0x10000 >> 0x10,(iVar5 + 0x28) * 0x10000 >> 0x10,
                           (uint)argument1,uVar4,1);
                iVar5 = (*(int *)(native_locals+216));
                if ((&DAT_83caa7f8)[(*(int *)(native_locals+216)) + (*(uint *)(native_locals+180))] == 0) {
                  puVar20 = (ushort *)(&DAT_83c6af78 + (*(int *)(native_locals+216)));
                  (*h1_gui->api_914)((int)(((uint)DAT_83c6af00 + (uint)*puVar20 + 0x10) * 0x10000)
                                     >> 0x10,(int)(((uint)DAT_83c6af02 +
                                                    (uint)*(ushort *)(&DAT_83c6af7a + (*(int *)(native_locals+216))) +
                                                   0x38) * 0x10000) >> 0x10,0x83c6ba14,uVar4,1);
                  game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',5);
                  (*h1_gui->api_880)((uint)*(ushort *)(pcVar17 + 6),(uint)(*(uchar (*)[8])(native_locals+16)),10);
                  (*h1_gui->api_914)((int)(((uint)DAT_83c6af00 + (uint)*puVar20 + 0x58) * 0x10000)
                                     >> 0x10,(int)(((uint)DAT_83c6af02 +
                                                    (uint)*(ushort *)(&DAT_83c6af7a + iVar5) + 0x38)
                                                  * 0x10000) >> 0x10,(uint)(*(uchar (*)[8])(native_locals+16)),uVar4,1);
                  if (*pcVar17 == '\x01') {
                    iVar16 = (uint)DAT_83c6af00 + (uint)*puVar20;
                    iVar5 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + iVar5);
                    pHVar10 = h1_gui->api_914;
                    uVar19 = 0x83c6ba30;
                  }
                  else {
                    iVar16 = (uint)DAT_83c6af00 + (uint)*puVar20;
                    iVar5 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + iVar5);
                    pHVar10 = h1_gui->api_914;
                    uVar19 = 0x83c6ba24;
                  }
                  (*pHVar10)((iVar16 + 0x10) * 0x10000 >> 0x10,(iVar5 + 0x48) * 0x10000 >> 0x10,
                             uVar19,uVar4,1);
                  game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',5);
                  (*h1_gui->api_880)((uint)*(ushort *)(pcVar17 + 6),(uint)(*(uchar (*)[8])(native_locals+16)),10);
                  iVar5 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + (*(int *)(native_locals+216)));
                  iVar16 = (uint)DAT_83c6af00 + (uint)*(ushort *)(&DAT_83c6af78 + (*(int *)(native_locals+216))) + 0x4c;
                  pHVar10 = h1_gui->api_914;
LAB_83c24f6c:
                  (*pHVar10)(iVar16 * 0x10000 >> 0x10,(iVar5 + 0x48) * 0x10000 >> 0x10,
                             (uint)(*(uchar (*)[8])(native_locals+16)),uVar4,1);
                }
                else if ((ushort)(&DAT_83caa7f8)[(*(int *)(native_locals+216)) + (*(uint *)(native_locals+180))] < 4) {
                  pcVar18 = (char *)0x0;
                  if (((ushort)(&DAT_83caa7f2)[(*(int *)(native_locals+216)) + (*(uint *)(native_locals+180)) + iVar16] != 0) &&
                     (pcVar18 = (char *)game_83c1d918((uint)(ushort)(&DAT_83caa7f2)
                                                                   [(*(int *)(native_locals+216)) + (*(uint *)(native_locals+180)) + iVar16])
                     , pcVar18 == (char *)0x0)) goto LAB_83c2422c;
                  iVar16 = (*(int *)(native_locals+216));
                  puVar20 = (ushort *)(&DAT_83c6af78 + (*(int *)(native_locals+216)));
                  (*h1_gui->api_914)((int)(((uint)DAT_83c6af00 + (uint)*puVar20 + 0x10) * 0x10000)
                                     >> 0x10,(int)(((uint)DAT_83c6af02 +
                                                    (uint)*(ushort *)(&DAT_83c6af7a + (*(int *)(native_locals+216))) +
                                                   0x38) * 0x10000) >> 0x10,0x83c6b9e0,uVar4,1);
                  game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',5);
                  (*h1_gui->api_880)((uint)*(ushort *)(pcVar18 + 6),(uint)(*(uchar (*)[8])(native_locals+16)),10);
                  (*h1_gui->api_914)((int)(((uint)DAT_83c6af00 + (uint)*puVar20 + 0x70) * 0x10000)
                                     >> 0x10,(int)(((uint)DAT_83c6af02 +
                                                    (uint)*(ushort *)(&DAT_83c6af7a + iVar16) + 0x38
                                                   ) * 0x10000) >> 0x10,(uint)(*(uchar (*)[8])(native_locals+16)),uVar4,1);
                  if (*pcVar18 == '\x01') {
                    iVar5 = (uint)DAT_83c6af00 + (uint)*puVar20;
                    iVar16 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + iVar16);
                    pHVar10 = h1_gui->api_914;
                    uVar19 = 0x83c6ba04;
                  }
                  else {
                    iVar5 = (uint)DAT_83c6af00 + (uint)*puVar20;
                    iVar16 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + iVar16);
                    pHVar10 = h1_gui->api_914;
                    uVar19 = 0x83c6b9f4;
                  }
                  (*pHVar10)((iVar5 + 0x10) * 0x10000 >> 0x10,(iVar16 + 0x48) * 0x10000 >> 0x10,
                             uVar19,uVar4,1);
                  game_83c510ac((*(uchar (*)[8])(native_locals+16)),'\0',5);
                  (*h1_gui->api_880)((uint)*(ushort *)(pcVar18 + 6),(uint)(*(uchar (*)[8])(native_locals+16)),10);
                  iVar5 = (uint)DAT_83c6af02 + (uint)*(ushort *)(&DAT_83c6af7a + (*(int *)(native_locals+216)));
                  iVar16 = (uint)DAT_83c6af00 + (uint)*(ushort *)(&DAT_83c6af78 + (*(int *)(native_locals+216))) + 100;
                  pHVar10 = h1_gui->api_914;
                  goto LAB_83c24f6c;
                }
                game_83c12f20(DAT_83c6af00 + *(short *)(&DAT_83c6af78 + (*(int *)(native_locals+216))) + 4,
                             DAT_83c6af02 + *(short *)(&DAT_83c6af7a + (*(int *)(native_locals+216))) + 0x58,
                             DAT_83c6af00 + *(short *)(&DAT_83c6af78 + (*(int *)(native_locals+216))) + 0x7e,
                             DAT_83c6af02 + *(short *)(&DAT_83c6af7a + (*(int *)(native_locals+216))) + 0xaf,
                             (int)(pcVar17 + 0x4a),'\0',uVar4,'\0',1);
              }
            }
            (*h1_gui->api_8a0)(0,uVar4);
          }
        }
LAB_83c2422c:
      } while ((*(int *)(native_locals+204)) != 0);
      uVar19 = 0;
      (*h1_gui->api_8a0)(0,uVar3);
      (*h1_gui->api_89c)(uVar3);
      (*h1_gui->api_89c)(uVar4);
      do {
        uVar3 = 0;
        do {
          uVar4 = (uint)(ushort)(&DAT_83caa7f0)[uVar19 * 5 + uVar3];
          if ((uVar4 != 0) && (uVar4 = game_83c1d918(uVar4), uVar4 != 0)) {
            if ((&DAT_83cc1080)[*(ushort *)(uVar4 + 0x10)] != '\0') {
              (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar4 + 0x10) * 0xc));
              (&DAT_83cc1080)[*(ushort *)(uVar4 + 0x10)] = 0;
            }
            resource_release((uint)(ushort)(&DAT_83caa7f0)[uVar19 * 5 + uVar3]);
          }
          uVar3 = uVar3 + 1 & 0xff;
        } while (uVar3 < 4);
        uVar19 = uVar19 + 1 & 0xff;
      } while (uVar19 < 0xc);
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+152));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+152)) * 0xc));
        *pcVar17 = '\0';
      }
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+156));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+156)) * 0xc));
        *pcVar17 = '\0';
      }
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+160));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+160)) * 0xc));
        *pcVar17 = '\0';
      }
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+164));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+164)) * 0xc));
        *pcVar17 = '\0';
      }
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+168));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+168)) * 0xc));
        *pcVar17 = '\0';
      }
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+172));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+172)) * 0xc));
        *pcVar17 = '\0';
      }
      pcVar17 = &DAT_83cc1080 + (*(uint *)(native_locals+176));
      if (*pcVar17 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+176)) * 0xc));
        *pcVar17 = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+24)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+56)));
      resource_release(0x2714);
      audio_play_sample(6,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+88)));
      resource_release(0x2717);
      audio_play_sample(7,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+120)));
      uVar3 = resource_release(0x2716);
      if ((((*(uint *)(native_locals+200)) - 1 & 0xff) < 7) && (uVar3 = 0x10, (*(uint *)(native_locals+200)) != 2)) {
        bVar2 = (*(uint *)(native_locals+200)) < 8;
        (*(int *)(native_locals+0)) = 0x10;
        switch((*(uint *)(native_locals+200))) {
        case 1:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc1034;
          break;
        case 3:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc1032;
          break;
        case 4:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc103c;
          break;
        case 5:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc103a;
          break;
        case 6:
          (*(uint *)(native_locals+4)) = 1;
          break;
        case 7:
          (*(uint *)(native_locals+4)) = (uint)DAT_83cc1044;
        }
        (*h1_gui->api_858)(0x10,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
        (*(int *)(native_locals+0)) = 2;
        if (bVar2) {
                    /* WARNING: Switch is manually overridden */
          switch((*(uint *)(native_locals+200))) {
          case 1:
            (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x2a;
            break;
          case 3:
            (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 100;
            break;
          case 4:
            (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x17c;
            break;
          case 5:
            (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x19a;
            break;
          case 6:
            (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1b6;
            break;
          case 7:
            (*(undefined4 *)(native_locals+8)) = (DAT_83c6aace + 8) * 0x10000 + (int)DAT_83c6aacc + 0x1d1;
          }
        }
        uVar3 = (*h1_gui->api_858)(2,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      }
    }
  }
  return uVar3;
}
