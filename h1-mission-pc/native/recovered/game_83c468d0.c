#include "recovered.h"

uint game_83c468d0(int param_1,uint param_2)

{
  _Alignas(16) byte native_locals[296];
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  bool bVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  ushort *puVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  short sVar15;
  int iVar16;
  short sVar17;
  ushort uVar18;
  char *pcVar19;
  uint uVar20;
  uint uVar21;
  int iVar22;
  uint uVar23;































  uVar23 = param_2 & 0xff;
  uVar6 = (*h1_gui->api_898)();
  if (uVar6 == 0) {
    uVar6 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar6);
    (*h1_gui->api_8fc)(0,uVar6);
    (*h1_gui->api_908)(0,uVar6);
    uVar7 = (*h1_gui->api_898)();
    if (uVar7 == 0) {
      uVar6 = (*h1_gui->api_89c)(uVar6);
    }
    else {
      (*h1_gui->api_900)(0x15f9fc,uVar7);
      (*h1_gui->api_8fc)(0,uVar7);
      (*(int *)(native_locals+180)) = 0xff;
      (*h1_gui->api_908)(0,uVar7);
      (*(uint *)(native_locals+176)) = 0xff;
      (*(uint *)(native_locals+204)) = 0;
      (*h1_gui->api_8a0)(uVar7,0);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+16)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+48)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+80)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+112)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+164)) = (uint)DAT_83c793a8;
      resource_draw_blended((*(uint *)(native_locals+164)),0,0,0x1e0,0x110,0,0,uVar7,0,0x28);
      game_83c37b40(99,'\x01',0x27);
      (*(uint *)(native_locals+148)) = (uint)DAT_83c793a8;
      resource_draw((*(uint *)(native_locals+148)),DAT_83c6ae10,DAT_83c6ae12,DAT_83c6ae14,DAT_83c6ae16,0,0,uVar7,1);
      (*(uint *)(native_locals+208)) = 0;
      (*(uint *)(native_locals+212)) = 0;
      (*h1_gui->api_8a0)(uVar6,uVar7);
      game_83c37b40(99,'\x01',0xe);
      (*(uint *)(native_locals+152)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x28);
      (*(uint *)(native_locals+156)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xf);
      (*(uint *)(native_locals+160)) = (uint)DAT_83c793a8;
      iVar16 = 0x10;
      game_83c37b40(99,'\x01',0x10);
      (*(uint *)(native_locals+168)) = (uint)DAT_83c793a8;
      uVar8 = game_83c42c30(param_1,(uchar)param_2,iVar16);
      iVar22 = uVar8 + 3;
      if ((int)(uVar8 + 3) < 0) {
        iVar22 = uVar8 + 6;
      }
      (*(uint *)(native_locals+192)) = iVar22 >> 2 & 0xffff;
      uVar9 = game_83c42c30(param_1,'\x01',iVar16);
      (*(int *)(native_locals+144)) = 1;
      (*(int *)(native_locals+216)) = 1;
      (*(int *)(native_locals+184)) = 0;
      (*(uint *)(native_locals+200)) = (int)(uVar9 + 2) / 3 & 0xffff;
      (*(uint *)(native_locals+188)) = uVar8;
      (*(uint *)(native_locals+196)) = uVar9;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 2) {
          iVar22 = (int)(short)(*(undefined4 *)(native_locals+8));
          (*(uint *)(native_locals+176)) = 0xff;
          iVar16 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
          (*(int *)(native_locals+216)) = 1;
          (*(int *)(native_locals+184)) = 0;
          if (((((short)DAT_83c6ae10 + 0x12e < iVar22) && (iVar22 < (short)DAT_83c6ae10 + 0x14e)) &&
              ((short)DAT_83c6ae12 + 3 < iVar16)) && (iVar16 < (short)DAT_83c6ae12 + 0x18)) {
            (*(int *)(native_locals+0)) = 0x10;
            (*(int *)(native_locals+4)) = 1;
            (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            audio_play_sample(4,(*(int (*)[8])(native_locals+16)),1,1);
          }
          else {
            uVar20 = 3;
            iVar11 = 0x18;
            do {
              iVar12 = (int)(short)DAT_83c6ae10 + (int)*(short *)((int)&DAT_83c6ae88 + iVar11);
              if (((iVar12 < iVar22) && (iVar22 < iVar12 + *(short *)((int)&DAT_83c6ae8c + iVar11)))
                 && ((iVar12 = (int)(short)DAT_83c6ae12 +
                               (int)*(short *)((int)&DAT_83c6ae8a + iVar11), iVar12 < iVar16 &&
                     (iVar16 < iVar12 + *(short *)((int)&DAT_83c6ae8e + iVar11))))) break;
              uVar20 = uVar20 + 1 & 0xff;
              iVar11 = uVar20 << 3;
            } while (uVar20 < 7);
            if (uVar20 == 4) {
              if ((int)((*(uint *)(native_locals+204)) >> 2) < (int)((*(uint *)(native_locals+192)) - 4)) {
                (*(uint *)(native_locals+204)) = (*(uint *)(native_locals+204)) + 4;
LAB_83c48174:
                (*(uint *)(native_locals+204)) = (*(uint *)(native_locals+204)) & 0xffff;
                goto LAB_83c47d8c;
              }
            }
            else if (uVar20 < 5) {
              if (uVar20 != 3) goto LAB_83c47d8c;
              if ((*(uint *)(native_locals+204)) != 0) {
                (*(uint *)(native_locals+204)) = (*(uint *)(native_locals+204)) - 4;
                goto LAB_83c48174;
              }
            }
            else if (uVar20 == 5) {
              if ((*(uint *)(native_locals+208)) != 0) {
                (*(uint *)(native_locals+208)) = (*(uint *)(native_locals+208)) - 3;
LAB_83c481c8:
                (*(uint *)(native_locals+208)) = (*(uint *)(native_locals+208)) & 0xffff;
                goto LAB_83c47d8c;
              }
            }
            else if (uVar20 == 6) {
              if ((int)((*(uint *)(native_locals+208)) / 3 & 0xffff) < (int)((*(uint *)(native_locals+200)) - 4)) {
                (*(uint *)(native_locals+208)) = (*(uint *)(native_locals+208)) + 3;
                goto LAB_83c481c8;
              }
            }
            else {
LAB_83c47d8c:
              if ((*(int *)(native_locals+180)) == 1) {
                iVar11 = ((*(uint *)(native_locals+204)) + (*(uint *)(native_locals+212))) * 4 + uVar23 * 0xb6;
                if (((*(ushort *)(&DAT_83cc4b40 + iVar11) != 0) &&
                    ((*(char * *)(native_locals+220)) = (char *)game_83c1dff4((uint)*(ushort *)(&DAT_83cc4b40 + iVar11)),
                    (*(char * *)(native_locals+220)) != (char *)0x0)) && (*(*(char * *)(native_locals+220)) != '\x04')) {
                  uVar18 = *(ushort *)(&DAT_83cc4b40 + iVar11);
                  (*(uint *)(native_locals+188)) = uVar8;
LAB_83c480e4:
                  (*(uint *)(native_locals+172)) = (uint)uVar18;
LAB_83c47da4:
                  uVar20 = 0;
                  iVar11 = 0;
                  do {
                    iVar12 = (int)(short)DAT_83c6ae10 + (int)*(short *)((int)&DAT_83c6ae88 + iVar11)
                    ;
                    uVar21 = uVar20 + 1;
                    if (((iVar12 < iVar22) &&
                        (iVar22 < iVar12 + *(short *)((int)&DAT_83c6ae8c + iVar11))) &&
                       ((iVar12 = (int)(short)DAT_83c6ae12 +
                                  (int)*(short *)((int)&DAT_83c6ae8a + iVar11), iVar12 < iVar16 &&
                        (iVar16 < iVar12 + *(short *)((int)&DAT_83c6ae8e + iVar11))))) break;
                    uVar20 = uVar21 & 0xff;
                    iVar11 = uVar20 << 3;
                  } while (uVar20 < 3);
                  sVar17 = (short)(*(uint *)(native_locals+172));
                  if (uVar20 == 1) {
                    if ((*(int *)(native_locals+180)) == 2) {
                      uVar21 = game_83c4b1ac(param_1 + 0xb8,uVar9,sVar17);
                      uVar21 = uVar21 & 0xff;
                      uVar8 = game_83c4bb58(param_1,(short)(*(uint *)(native_locals+172)),uVar21);
                      if (uVar8 != 0) {
                        game_83c3c3a8(0x2712);
                      }
                    }
                  }
                  else if (uVar20 < 2) {
                    if ((uVar20 == 0) && ((*(int *)(native_locals+180)) == 1)) {
                      uVar21 = game_83c4b1ac((int)(&UNK_83cc4b3e + uVar23 * 0xb6),uVar8,sVar17);
                      uVar21 = uVar21 & 0xff;
                      uVar8 = game_83c4b9ec(param_1,(short)(*(uint *)(native_locals+172)),uVar21,uVar23 - 0xb & 0xff);
                      if (uVar8 != 0) {
                        uVar21 = 0;
                        game_83c3c4e0((ushort)(*(uint *)(native_locals+172)),(int)(*(char * *)(native_locals+220)),0,&DAT_83c793c6);
                      }
                    }
                  }
                  else if (((uVar20 == 2) && ((*(int *)(native_locals+180)) != 1)) && ((*(int *)(native_locals+180)) == 2)) {
                    uVar21 = 1;
                    game_83c4ac74(param_1,sVar17,1,1);
                    if ((&DAT_83cc1080)[*(ushort *)((*(char * *)(native_locals+220)) + 0x12)] != '\0') {
                      (*h1_gui->api_990)((uint)(&DAT_83c7e860 +
                                               (uint)*(ushort *)((*(char * *)(native_locals+220)) + 0x12) * 0xc));
                      (&DAT_83cc1080)[*(ushort *)((*(char * *)(native_locals+220)) + 0x12)] = 0;
                    }
                    game_83c1e104((*(uint *)(native_locals+172)));
                  }
                  uVar8 = game_83c42c30(param_1,(uchar)param_2,uVar21);
                  iVar22 = uVar8 + 3;
                  if ((int)(uVar8 + 3) < 0) {
                    iVar22 = uVar8 + 6;
                  }
                  (*(uint *)(native_locals+192)) = iVar22 >> 2 & 0xffff;
                  if (((uVar8 < (*(uint *)(native_locals+188))) && ((uVar8 & 3) == 0)) && ((*(uint *)(native_locals+204)) != 0)) {
                    (*(uint *)(native_locals+204)) = (*(uint *)(native_locals+204)) - 4 & 0xffff;
                  }
                  uVar9 = game_83c42c30(param_1,'\x01',uVar21);
                  bVar5 = uVar9 < (*(uint *)(native_locals+196));
                  (*(uint *)(native_locals+200)) = (int)(uVar9 + 2) / 3 & 0xffff;
                  (*(uint *)(native_locals+188)) = uVar8;
                  (*(uint *)(native_locals+196)) = uVar9;
                  if (((bVar5) && (uVar9 % 3 == 0)) && ((*(uint *)(native_locals+208)) != 0)) {
                    (*(uint *)(native_locals+208)) = (*(uint *)(native_locals+208)) - 3 & 0xffff;
                  }
                  goto LAB_83c46c74;
                }
              }
              else {
                if ((*(int *)(native_locals+180)) != 2) goto LAB_83c47da4;
                iVar11 = ((*(uint *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1;
                uVar20 = (uint)*(ushort *)(iVar11 + 0xba);
                if (((uVar20 != 0) &&
                    ((*(char * *)(native_locals+220)) = (char *)game_83c1dff4(uVar20), (*(char * *)(native_locals+220)) != (char *)0x0)) &&
                   (*(*(char * *)(native_locals+220)) != '\x04')) {
                  uVar18 = *(ushort *)(iVar11 + 0xba);
                  (*(uint *)(native_locals+196)) = uVar9;
                  goto LAB_83c480e4;
                }
              }
            }
          }
        }
        else {
          if ((*(int *)(native_locals+0)) < 3) {
            iVar22 = (int)(short)(*(undefined4 *)(native_locals+8));
            if ((*(int *)(native_locals+0)) == 1) {
              iVar16 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              if (((((short)DAT_83c6ae10 + 0xc < iVar22) && (iVar22 < (short)DAT_83c6ae10 + 0x90))
                  && ((short)DAT_83c6ae12 + 0x26 < iVar16)) &&
                 (uVar20 = 0, iVar16 < (short)DAT_83c6ae12 + 0xaa)) {
                iVar11 = 0;
                uVar18 = DAT_83c6ae10;
                do {
                  iVar12 = (int)(short)uVar18 + (int)*(short *)((int)&DAT_83c6ae18 + iVar11);
                  if ((((iVar12 < iVar22) && (iVar22 < iVar12 + 0x20)) &&
                      (iVar11 = (int)(short)DAT_83c6ae12 +
                                (int)*(short *)((int)&DAT_83c6ae1a + iVar11), iVar11 < iVar16)) &&
                     (iVar16 < iVar11 + 0x20)) {
                    (*(int *)(native_locals+180)) = 1;
                    (*(int *)(native_locals+216)) = 1;
                    if (*(short *)(&DAT_83cc4b40 + ((*(uint *)(native_locals+204)) + uVar20) * 4 + uVar23 * 0xb6) == 0) {
                      (*(int *)(native_locals+180)) = 0xff;
                      (*(int *)(native_locals+216)) = 1;
                    }
                    else {
                      audio_play_sample(7,(*(int (*)[8])(native_locals+112)),1,1);
                      (*(int *)(native_locals+184)) = 1;
                      uVar18 = DAT_83c6ae10;
                      (*(uint *)(native_locals+212)) = uVar20;
                    }
                  }
                  uVar20 = uVar20 + 1 & 0xff;
                  iVar11 = uVar20 << 2;
                } while (uVar20 < 0x10);
                iVar11 = (uint)uVar18 << 0x10;
              }
              else {
                iVar11 = (uint)DAT_83c6ae10 << 0x10;
                if (((short)DAT_83c6ae10 + 0xd5 < iVar22) &&
                   (iVar11 = (uint)DAT_83c6ae10 << 0x10, iVar22 < (short)DAT_83c6ae10 + 0x138)) {
                  iVar11 = (uint)DAT_83c6ae10 << 0x10;
                  if (((short)DAT_83c6ae12 + 0x26 < iVar16) &&
                     (iVar11 = (uint)DAT_83c6ae10 << 0x10, iVar16 < (short)DAT_83c6ae12 + 0xaa)) {
                    uVar20 = 0;
                    uVar18 = DAT_83c6ae10;
                    do {
                      if ((((int)(short)uVar18 + (int)(short)(&DAT_83c6ae58)[uVar20 * 2] < iVar22)
                          && (iVar22 < (int)(short)uVar18 + (int)(short)(&DAT_83c6ae58)[uVar20 * 2]
                                       + 0x20)) &&
                         (((int)(short)DAT_83c6ae12 + (int)(short)(&DAT_83c6ae5a)[uVar20 * 2] <
                           iVar16 &&
                          (iVar16 < (int)(short)DAT_83c6ae12 +
                                    (int)(short)(&DAT_83c6ae5a)[uVar20 * 2] + 0x20)))) {
                        (*(int *)(native_locals+180)) = 2;
                        (*(int *)(native_locals+216)) = 1;
                        if (*(short *)(((*(uint *)(native_locals+208)) + uVar20) * 4 + param_1 + 0xba) == 0) {
                          (*(int *)(native_locals+180)) = 0xff;
                          (*(int *)(native_locals+216)) = 1;
                        }
                        else {
                          audio_play_sample(7,(*(int (*)[8])(native_locals+112)),1,1);
                          (*(int *)(native_locals+184)) = 1;
                          uVar18 = DAT_83c6ae10;
                          (*(uint *)(native_locals+212)) = uVar20;
                        }
                      }
                      uVar20 = uVar20 + 1 & 0xff;
                      iVar11 = (uint)uVar18 << 0x10;
                    } while (uVar20 < 0xc);
                  }
                }
              }
              uVar21 = 0;
              iVar12 = 0;
              do {
                iVar13 = (iVar11 >> 0x10) + (int)*(short *)((int)&DAT_83c6ae88 + iVar12);
                if (((iVar13 < iVar22) &&
                    (iVar22 < iVar13 + *(short *)((int)&DAT_83c6ae8c + iVar12))) &&
                   ((iVar13 = (int)(short)DAT_83c6ae12 +
                              (int)*(short *)((int)&DAT_83c6ae8a + iVar12), iVar13 < iVar16 &&
                    (iVar16 < iVar13 + *(short *)((int)&DAT_83c6ae8e + iVar12))))) {
                  (*(int *)(native_locals+216)) = 1;
                  (*(uint *)(native_locals+176)) = uVar21;
                  if (uVar21 == 2) {
                    uVar20 = 5;
                    piVar14 = (*(int (*)[8])(native_locals+48));
                  }
                  else {
                    uVar20 = 6;
                    if (uVar21 < 3) goto LAB_83c46c74;
                    piVar14 = (*(int (*)[8])(native_locals+80));
                  }
                  goto LAB_83c47ad8;
                }
                uVar21 = uVar21 + 1 & 0xff;
                iVar12 = uVar21 << 3;
              } while (uVar21 < 7);
              if ((*(int *)(native_locals+216)) == 0) {
                (*(uint *)(native_locals+176)) = 0xff;
                (*(int *)(native_locals+180)) = 0xff;
              }
            }
          }
          else if ((*(int *)(native_locals+0)) == 0x10) {
            uVar20 = 4;
            if ((*(int *)(native_locals+4)) == 1) {
              (*(int *)(native_locals+144)) = 0;
            }
            piVar14 = (*(int (*)[8])(native_locals+16));
LAB_83c47ad8:
            audio_play_sample(uVar20,piVar14,1,1);
          }
LAB_83c46c74:
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+216)) == 1) {
            (*(int *)(native_locals+216)) = 0;
            (*h1_gui->api_8a0)(uVar7,uVar6);
            game_83c48a90((int)(&UNK_83cc4b3e + uVar23 * 0xb6),uVar8,(*(uint *)(native_locals+204)),uVar7);
            game_83c48c5c(param_1 + 0xb8,uVar9,(*(uint *)(native_locals+208)),uVar7);
            game_83c16088(DAT_83c6ae10 + 0x85,DAT_83c6ae12 + 0xc6,*(uint *)(param_1 + 4),
                         (ushort)(*(uint *)(native_locals+168)),DAT_83c6ab24,(uint)DAT_83c6ab26,'\n','\x01','\0',uVar7);
            if (4 < (*(uint *)(native_locals+192))) {
              if ((*(uint *)(native_locals+192)) - 4 == 0) {
                trap(7);
              }
              resource_draw((*(uint *)(native_locals+160)),DAT_83c6ae10 + 0x91,
                           (short)(((uint)DAT_83c6ae12 +
                                    (int)(((*(uint *)(native_locals+204)) >> 2) * 0x5b) / (int)((*(uint *)(native_locals+192)) - 4) + 0x37) *
                                   0x10000 >> 0x10),DAT_83c6ac28,DAT_83c6ac2a,DAT_83c6ac24,
                           DAT_83c6ac26,uVar7,0);
            }
            if (4 < (*(uint *)(native_locals+200))) {
              if ((*(uint *)(native_locals+200)) - 4 == 0) {
                trap(7);
              }
              resource_draw((*(uint *)(native_locals+160)),DAT_83c6ae10 + 0x139,
                           (short)(((uint)DAT_83c6ae12 +
                                    (int)(((*(uint *)(native_locals+208)) / 3 & 0xffff) * 0x5b) / (int)((*(uint *)(native_locals+200)) - 4) +
                                   0x37) * 0x10000 >> 0x10),DAT_83c6ac28,DAT_83c6ac2a,DAT_83c6ac24,
                           DAT_83c6ac26,uVar7,0);
            }
            if ((*(uint *)(native_locals+176)) != 0xff) {
              if ((*(uint *)(native_locals+176)) < 3) {
                sVar3 = (&DAT_83c6ae88)[(*(uint *)(native_locals+176)) * 4];
                sVar4 = (&DAT_83c6ae8a)[(*(uint *)(native_locals+176)) * 4];
                sVar1 = (&DAT_83c6ae8e)[(*(uint *)(native_locals+176)) * 4];
                sVar15 = *(short *)((*(uint *)(native_locals+176)) * 4 + -0x7c39513e);
                sVar17 = (&DAT_83c6ae8c)[(*(uint *)(native_locals+176)) * 4];
                sVar2 = *(short *)((*(uint *)(native_locals+176)) * 4 + -0x7c395140);
                uVar20 = (*(uint *)(native_locals+156));
              }
              else {
                iVar22 = (int)((*(uint *)(native_locals+176)) + 1) % 2;
                sVar3 = (&DAT_83c6ae88)[(*(uint *)(native_locals+176)) * 4];
                sVar4 = (&DAT_83c6ae8a)[(*(uint *)(native_locals+176)) * 4];
                sVar15 = (&DAT_83c6ac0e)[iVar22 * 8];
                sVar2 = (&DAT_83c6ac0c)[iVar22 * 8];
                sVar1 = (&DAT_83c6ac12)[iVar22 * 8];
                sVar17 = (&DAT_83c6ac10)[iVar22 * 8];
                uVar20 = (*(uint *)(native_locals+160));
              }
              resource_draw(uVar20,DAT_83c6ae10 + sVar3,DAT_83c6ae12 + sVar4,sVar17,sVar1,sVar2,
                           sVar15,uVar7,0);
            }
            if ((*(int *)(native_locals+180)) == 1) {
              if (*(short *)(&DAT_83cc4b40 + ((*(uint *)(native_locals+204)) + (*(uint *)(native_locals+212))) * 4 + uVar23 * 0xb6) != 0) {
                puVar10 = &DAT_83c6ae18 + (*(uint *)(native_locals+212)) * 2;
                uVar18 = *puVar10;
                goto LAB_83c4762c;
              }
            }
            else if (((*(int *)(native_locals+180)) == 2) &&
                    (*(short *)(((*(uint *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1 + 0xba) != 0)) {
              puVar10 = &DAT_83c6ae58 + (*(uint *)(native_locals+212)) * 2;
              uVar18 = *puVar10;
LAB_83c4762c:
              (*h1_gui->api_8e0)((int)(((uint)DAT_83c6ae10 + (uint)uVar18 + -1) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6ae12 + (uint)puVar10[1] + -1) * 0x10000) >>
                                 0x10,(int)(((uint)DAT_83c6ae10 + (uint)uVar18 + 0x20) * 0x10000) >>
                                      0x10,
                                 (int)(((uint)DAT_83c6ae12 + (uint)puVar10[1] + 0x20) * 0x10000) >>
                                 0x10,0xffffff,0,uVar7);
            }
            if ((*(int *)(native_locals+184)) != 0) {
              if ((*(int *)(native_locals+180)) == 1) {
                (*(undefined2 * *)(native_locals+224)) = &DAT_83cc5312 + uVar23 * 0x5b + ((*(uint *)(native_locals+204)) + (*(uint *)(native_locals+212))) * 2;
                (*(uint *)(native_locals+232)) = game_83c4bc34('\0',*(ushort *)
                                               (&DAT_83cc4b40 +
                                               ((*(uint *)(native_locals+204)) + (*(uint *)(native_locals+212))) * 4 + uVar23 * 0xb6),0,0,0,0,
                                         0,'\0','\0','\0');
                iVar16 = (uint)DAT_83c6ae10 + (uint)(ushort)(&DAT_83c6ae18)[(*(uint *)(native_locals+212)) * 2];
                iVar22 = (iVar16 + 0x20) * 0x10000;
                sVar17 = (short)((uint)iVar22 >> 0x10);
                if (0x1e0 < (int)(short)DAT_83c6ae10 + (int)(short)(&DAT_83c6ae18)[(*(uint *)(native_locals+212)) * 2] +
                            0x11a) {
                  sVar17 = (short)((uint)((((iVar22 >> 0x10) - iVar16) + 0xc6) * 0x10000) >> 0x10);
                }
                iVar22 = (int)(((*(uint *)(native_locals+232)) * 0xd + 0x14) * 0x10000) >> 0x10;
                if (iVar22 < 0x78) {
                  iVar22 = 0x78;
                }
                iVar16 = (int)(((uint)DAT_83c6ae12 + (uint)(ushort)(&DAT_83c6ae1a)[(*(uint *)(native_locals+212)) * 2]) *
                              0x10000) >> 0x10;
                if (0x110 < iVar16 + iVar22) {
                  iVar16 = ((iVar16 - (iVar16 + iVar22)) + 0x110) * 0x10000 >> 0x10;
                }
                sVar15 = (short)iVar16;
                resource_draw_blended((*(uint *)(native_locals+152)),sVar17,sVar15,0xfa,(short)iVar22,0,0,uVar7,0,0x50);
                sVar1 = (*(undefined2 * *)(native_locals+224))[-0x3e9];
              }
              else {
                if ((*(int *)(native_locals+180)) != 2) goto LAB_83c472fc;
                iVar22 = ((*(uint *)(native_locals+208)) + (*(uint *)(native_locals+212))) * 4 + param_1;
                (*(int *)(native_locals+228)) = iVar22 + 0xb8;
                (*(uint *)(native_locals+232)) = game_83c4bc34('\0',*(ushort *)(iVar22 + 0xba),0,0,0,0,0,'\0','\0','\0');
                iVar16 = (uint)DAT_83c6ae10 + (uint)(ushort)(&DAT_83c6ae58)[(*(uint *)(native_locals+212)) * 2];
                iVar22 = (iVar16 + 0x20) * 0x10000;
                sVar17 = (short)((uint)iVar22 >> 0x10);
                if (0x1e0 < (int)(short)DAT_83c6ae10 + (int)(short)(&DAT_83c6ae58)[(*(uint *)(native_locals+212)) * 2] +
                            0x11a) {
                  sVar17 = (short)((uint)((((iVar22 >> 0x10) - iVar16) + 0xc6) * 0x10000) >> 0x10);
                }
                iVar22 = (int)(((*(uint *)(native_locals+232)) * 0xd + 0x14) * 0x10000) >> 0x10;
                if (iVar22 < 0x78) {
                  iVar22 = 0x78;
                }
                iVar16 = (int)(((uint)DAT_83c6ae12 + (uint)(ushort)(&DAT_83c6ae5a)[(*(uint *)(native_locals+212)) * 2]) *
                              0x10000) >> 0x10;
                if (0x110 < iVar16 + iVar22) {
                  iVar16 = ((iVar16 - (iVar16 + iVar22)) + 0x110) * 0x10000 >> 0x10;
                }
                sVar15 = (short)iVar16;
                resource_draw_blended((*(uint *)(native_locals+152)),sVar17,sVar15,0xfa,(short)iVar22,0,0,uVar7,0,0x50);
                sVar1 = *(short *)((*(int *)(native_locals+228)) + 2);
              }
              game_83c48244(sVar17,sVar15,0xfa,(short)iVar22,sVar1,uVar7,(uchar)(*(int *)(native_locals+180)),
                           (uchar)(*(uint *)(native_locals+232)),0,'\0');
            }
LAB_83c472fc:
            (*h1_gui->api_8a0)(0,uVar7);
          }
        }
      } while ((*(int *)(native_locals+144)) != 0);
      pcVar19 = &DAT_83cc1080 + (*(uint *)(native_locals+148));
      (*h1_gui->api_89c)(uVar6);
      (*h1_gui->api_89c)(uVar7);
      if (*pcVar19 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+148)) * 0xc));
        *pcVar19 = '\0';
      }
      pcVar19 = &DAT_83cc1080 + (*(uint *)(native_locals+164));
      if (*pcVar19 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+164)) * 0xc));
        *pcVar19 = '\0';
      }
      pcVar19 = &DAT_83cc1080 + (*(uint *)(native_locals+152));
      if (*pcVar19 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+152)) * 0xc));
        *pcVar19 = '\0';
      }
      pcVar19 = &DAT_83cc1080 + (*(uint *)(native_locals+156));
      if (*pcVar19 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+156)) * 0xc));
        *pcVar19 = '\0';
      }
      pcVar19 = &DAT_83cc1080 + (*(uint *)(native_locals+160));
      if (*pcVar19 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+160)) * 0xc));
        *pcVar19 = '\0';
      }
      pcVar19 = &DAT_83cc1080 + (*(uint *)(native_locals+168));
      if (*pcVar19 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+168)) * 0xc));
        *pcVar19 = '\0';
      }
      uVar6 = 0;
      if (uVar8 != 0) {
        iVar22 = 0;
        do {
          if (((*(ushort *)(&DAT_83cc4b40 + iVar22 + uVar23 * 0xb6) != 0) &&
              ((*(char * *)(native_locals+220)) = (char *)game_83c1dff4((uint)*(ushort *)
                                                        (&DAT_83cc4b40 + iVar22 + uVar23 * 0xb6)),
              (*(char * *)(native_locals+220)) != (char *)0x0)) &&
             ((&DAT_83cc1080)[*(ushort *)((*(char * *)(native_locals+220)) + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)((*(char * *)(native_locals+220)) + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)((*(char * *)(native_locals+220)) + 0x12)] = 0;
          }
          uVar6 = uVar6 + 1 & 0xff;
          iVar22 = uVar6 << 2;
        } while (uVar6 < uVar8);
      }
      uVar6 = 0;
      if (uVar9 != 0) {
        iVar22 = 0;
        do {
          uVar7 = (uint)*(ushort *)(iVar22 + param_1 + 0xba);
          if (((uVar7 != 0) && ((*(char * *)(native_locals+220)) = (char *)game_83c1dff4(uVar7), (*(char * *)(native_locals+220)) != (char *)0x0)
              ) && ((&DAT_83cc1080)[*(ushort *)((*(char * *)(native_locals+220)) + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)((*(char * *)(native_locals+220)) + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)((*(char * *)(native_locals+220)) + 0x12)] = 0;
          }
          uVar6 = uVar6 + 1 & 0xff;
          iVar22 = uVar6 << 2;
        } while (uVar6 < uVar9);
      }
      uVar6 = 0;
      if (uVar8 != 0) {
        iVar22 = 0;
        do {
          game_83c1e104((uint)*(ushort *)(&DAT_83cc4b40 + iVar22 + uVar23 * 0xb6));
          uVar6 = uVar6 + 1 & 0xff;
          iVar22 = uVar6 << 2;
        } while (uVar6 < uVar8);
      }
      uVar6 = 0;
      if (uVar9 != 0) {
        iVar22 = 0;
        do {
          game_83c1e104((uint)*(ushort *)(iVar22 + param_1 + 0xba));
          uVar6 = uVar6 + 1 & 0xff;
          iVar22 = uVar6 << 2;
        } while (uVar6 < uVar9);
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+16)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+48)));
      resource_release(0x2714);
      audio_play_sample(6,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+80)));
      resource_release(0x2717);
      audio_play_sample(7,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+112)));
      uVar6 = resource_release(0x2716);
    }
  }
  return uVar6;
}
