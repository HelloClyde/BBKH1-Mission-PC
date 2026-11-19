#include "recovered.h"

uint game_83c44cd0(int param_1)

{
  _Alignas(16) byte native_locals[320];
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
  char cVar13;
  ushort uVar14;
  uint uVar15;
  int *piVar16;
  short sVar17;
  int iVar18;
  short sVar19;
  char *pcVar20;
  uint uVar21;
  uchar *puVar22;
  int iVar23;
  char *unaff_s8;


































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
      (*(int *)(native_locals+200)) = 0xff;
      (*h1_gui->api_908)(0,uVar7);
      (*(uint *)(native_locals+196)) = 0xff;
      (*(uint *)(native_locals+232)) = 0;
      (*h1_gui->api_8a0)(uVar7,0);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+32)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+64)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+96)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+128)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+32)),1,1);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+184)) = (uint)DAT_83c793a8;
      resource_draw_blended((*(uint *)(native_locals+184)),0,0,0x1e0,0x110,0,0,uVar7,0,0x28);
      game_83c37b40(99,'\x01',0x33);
      (*(uint *)(native_locals+168)) = (uint)DAT_83c793a8;
      resource_draw((*(uint *)(native_locals+168)),DAT_83c6ad3c,DAT_83c6ad3e,DAT_83c6ad40,DAT_83c6ad42,0,0,uVar7,1);
      (*(uint *)(native_locals+236)) = 0;
      (*(uint *)(native_locals+240)) = 0;
      (*h1_gui->api_8a0)(uVar6,uVar7);
      game_83c37b40(99,'\x01',0xe);
      (*(uint *)(native_locals+172)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x34);
      (*(uint *)(native_locals+176)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xf);
      (*(uint *)(native_locals+180)) = (uint)DAT_83c793a8;
      iVar18 = 0x10;
      game_83c37b40(99,'\x01',0x10);
      (*(uint *)(native_locals+188)) = (uint)DAT_83c793a8;
      uVar8 = game_83c42c30(param_1,'\x02',iVar18);
      iVar23 = uVar8 + 3;
      if ((int)(uVar8 + 3) < 0) {
        iVar23 = uVar8 + 6;
      }
      (*(uint *)(native_locals+228)) = iVar23 >> 2 & 0xffff;
      uVar9 = game_83c42c30(param_1,'\x01',iVar18);
      (*(uint *)(native_locals+164)) = 1000;
      (*(int *)(native_locals+208)) = 0;
      (*(uint *)(native_locals+212)) = 0;
      (*(int *)(native_locals+160)) = 1;
      (*(int *)(native_locals+244)) = 1;
      (*(int *)(native_locals+204)) = 0;
      (*(uint *)(native_locals+220)) = (int)(uVar9 + 2) / 3 & 0xffff;
      (*(uint *)(native_locals+216)) = uVar9;
      (*(uint *)(native_locals+224)) = uVar8;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 0x10) {
          if ((*(int *)(native_locals+4)) == 1) {
            (*(int *)(native_locals+160)) = 0;
            audio_play_sample(4,(*(int (*)[8])(native_locals+32)),1,1);
          }
          else if ((*(int *)(native_locals+4)) == 0x6f) {
            if ((*(int *)(native_locals+208)) != 0) {
              puVar22 = (*(uchar (*)[17])(native_locals+15)) + 1;
              game_83c510ac(puVar22,'\0',10);
              (*h1_gui->api_880)((*(uint *)(native_locals+164)),(uint)puVar22,10);
              uVar21 = game_83c50d94((char *)puVar22);
              if ((uVar21 & 0xff) != 0) {
                (*(uchar (*)[17])(native_locals+15))[uVar21 & 0xff] = '\0';
                (*(uint *)(native_locals+164)) = game_83c51024((uint)puVar22);
                goto LAB_83c467a8;
              }
            }
            goto LAB_83c450a4;
          }
LAB_83c45088:
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+244)) == 1) {
            (*(int *)(native_locals+244)) = 0;
            (*h1_gui->api_8a0)(uVar7,uVar6);
            game_83c486f8(param_1 + 0x184,uVar8,(*(uint *)(native_locals+236)),uVar7);
            game_83c488c4(param_1 + 0xb8,uVar9,(*(uint *)(native_locals+232)),uVar7);
            game_83c16088(DAT_83c6ad3c + 0xc,DAT_83c6ad3e + 0xc6,*(uint *)(param_1 + 0x7a4),
                         (ushort)(*(uint *)(native_locals+188)),DAT_83c6ab24,(uint)DAT_83c6ab26,'\n','\x01','\0',uVar7);
            game_83c16088(DAT_83c6ad3c + 0xf5,DAT_83c6ad3e + 0xc6,*(uint *)(param_1 + 4),
                         (ushort)(*(uint *)(native_locals+188)),DAT_83c6ab24,(uint)DAT_83c6ab26,'\n','\x01','\0',uVar7);
            game_83c16088(DAT_83c6ad3c + 0x91,DAT_83c6ad3e + 0xc6,(*(uint *)(native_locals+164)),(ushort)(*(uint *)(native_locals+188)),
                         DAT_83c6ab24,(uint)DAT_83c6ab26,'\x06','\x01','\0',uVar7);
            if (((*(int *)(native_locals+208)) != 0) && ((*(uint *)(native_locals+212)) == 0xf)) {
              (*h1_gui->api_8c0)((int)((DAT_83c6ad3c + 0xc2) * 0x10000) >> 0x10,
                                 (int)((DAT_83c6ad3e + 199) * 0x10000) >> 0x10,
                                 (int)((DAT_83c6ad3c + 0xc3) * 0x10000) >> 0x10,
                                 (int)((DAT_83c6ad3e + 0xd1) * 0x10000) >> 0x10,uVar7);
            }
            if (4 < (*(uint *)(native_locals+228))) {
              if ((*(uint *)(native_locals+228)) - 4 == 0) {
                trap(7);
              }
              resource_draw((*(uint *)(native_locals+180)),DAT_83c6ad3c + 0x90,
                           (short)(((uint)DAT_83c6ad3e +
                                    (int)(((*(uint *)(native_locals+236)) >> 2) * 0x59) / (int)((*(uint *)(native_locals+228)) - 4) + 0x37) *
                                   0x10000 >> 0x10),DAT_83c6ac28,DAT_83c6ac2a,DAT_83c6ac24,
                           DAT_83c6ac26,uVar7,0);
            }
            if (4 < (*(uint *)(native_locals+220))) {
              if ((*(uint *)(native_locals+220)) - 4 == 0) {
                trap(7);
              }
              resource_draw((*(uint *)(native_locals+180)),DAT_83c6ad3c + 0x138,
                           (short)(((uint)DAT_83c6ad3e +
                                    (int)(((*(uint *)(native_locals+232)) / 3 & 0xffff) * 0x59) / (int)((*(uint *)(native_locals+220)) - 4) +
                                   0x37) * 0x10000 >> 0x10),DAT_83c6ac28,DAT_83c6ac2a,DAT_83c6ac24,
                           DAT_83c6ac26,uVar7,0);
            }
            if ((*(uint *)(native_locals+196)) != 0xff) {
              if ((*(uint *)(native_locals+196)) < 5) {
                sVar3 = (&DAT_83c6adb4)[(*(uint *)(native_locals+196)) * 4];
                sVar4 = (&DAT_83c6adb6)[(*(uint *)(native_locals+196)) * 4];
                sVar1 = (&DAT_83c6adba)[(*(uint *)(native_locals+196)) * 4];
                sVar17 = *(short *)((*(uint *)(native_locals+196)) * 4 + -0x7c395202);
                sVar19 = (&DAT_83c6adb8)[(*(uint *)(native_locals+196)) * 4];
                sVar2 = *(short *)((*(uint *)(native_locals+196)) * 4 + -0x7c395204);
                uVar21 = (*(uint *)(native_locals+176));
              }
              else {
                iVar23 = (int)((*(uint *)(native_locals+196)) + 1) % 2;
                sVar3 = (&DAT_83c6adb4)[(*(uint *)(native_locals+196)) * 4];
                sVar4 = (&DAT_83c6adb6)[(*(uint *)(native_locals+196)) * 4];
                sVar17 = (&DAT_83c6ac0e)[iVar23 * 8];
                sVar2 = (&DAT_83c6ac0c)[iVar23 * 8];
                sVar1 = (&DAT_83c6ac12)[iVar23 * 8];
                sVar19 = (&DAT_83c6ac10)[iVar23 * 8];
                uVar21 = (*(uint *)(native_locals+180));
              }
              resource_draw(uVar21,DAT_83c6ad3c + sVar3,DAT_83c6ad3e + sVar4,sVar19,sVar1,sVar2,
                           sVar17,uVar7,0);
            }
            if ((*(int *)(native_locals+200)) == 1) {
              if (*(short *)(((*(uint *)(native_locals+236)) + (*(uint *)(native_locals+240))) * 4 + param_1 + 0x186) != 0) {
                puVar10 = &DAT_83c6ad44 + (*(uint *)(native_locals+240)) * 2;
                uVar14 = *puVar10;
                goto LAB_83c45aa0;
              }
            }
            else if (((*(int *)(native_locals+200)) == 2) &&
                    (*(short *)(((*(uint *)(native_locals+232)) + (*(uint *)(native_locals+240))) * 4 + param_1 + 0xba) != 0)) {
              puVar10 = &DAT_83c6ad84 + (*(uint *)(native_locals+240)) * 2;
              uVar14 = *puVar10;
LAB_83c45aa0:
              (*h1_gui->api_8e0)((int)(((uint)DAT_83c6ad3c + (uint)uVar14 + -1) * 0x10000) >> 0x10,
                                 (int)(((uint)DAT_83c6ad3e + (uint)puVar10[1] + -1) * 0x10000) >>
                                 0x10,(int)(((uint)DAT_83c6ad3c + (uint)uVar14 + 0x20) * 0x10000) >>
                                      0x10,
                                 (int)(((uint)DAT_83c6ad3e + (uint)puVar10[1] + 0x20) * 0x10000) >>
                                 0x10,0xffffff,0,uVar7);
            }
            if ((*(int *)(native_locals+204)) != 0) {
              if ((*(int *)(native_locals+200)) == 1) {
                iVar23 = ((*(uint *)(native_locals+236)) + (*(uint *)(native_locals+240))) * 4 + param_1;
                (*(int *)(native_locals+248)) = iVar23 + 0x180;
                (*(uint *)(native_locals+256)) = game_83c4bc34('\0',*(ushort *)(iVar23 + 0x186),0,0,0,0,0,'\0','\0','\0');
                iVar18 = (uint)DAT_83c6ad3c + (uint)(ushort)(&DAT_83c6ad44)[(*(uint *)(native_locals+240)) * 2];
                iVar23 = (iVar18 + 0x20) * 0x10000;
                sVar19 = (short)((uint)iVar23 >> 0x10);
                if (0x1e0 < (int)(short)DAT_83c6ad3c + (int)(short)(&DAT_83c6ad44)[(*(uint *)(native_locals+240)) * 2] +
                            0x11a) {
                  sVar19 = (short)((uint)((((iVar23 >> 0x10) - iVar18) + 0xc6) * 0x10000) >> 0x10);
                }
                iVar23 = (int)(((*(uint *)(native_locals+256)) * 0xd + 0x14) * 0x10000) >> 0x10;
                if (iVar23 < 0x78) {
                  iVar23 = 0x78;
                }
                iVar18 = (int)(((uint)DAT_83c6ad3e + (uint)(ushort)(&DAT_83c6ad46)[(*(uint *)(native_locals+240)) * 2]) *
                              0x10000) >> 0x10;
                if (0x110 < iVar18 + iVar23) {
                  iVar18 = ((iVar18 - (iVar18 + iVar23)) + 0x110) * 0x10000 >> 0x10;
                }
                sVar17 = (short)iVar18;
                resource_draw_blended((*(uint *)(native_locals+172)),sVar19,sVar17,0xfa,(short)iVar23,0,0,uVar7,0,0x50);
                sVar1 = *(short *)((*(int *)(native_locals+248)) + 6);
                iVar18 = 2;
              }
              else {
                if ((*(int *)(native_locals+200)) != 2) goto LAB_83c45774;
                iVar23 = ((*(uint *)(native_locals+232)) + (*(uint *)(native_locals+240))) * 4 + param_1;
                (*(int *)(native_locals+252)) = iVar23 + 0xb8;
                (*(uint *)(native_locals+256)) = game_83c4bc34('\0',*(ushort *)(iVar23 + 0xba),0,0,0,0,0,'\0','\0','\0');
                iVar18 = (uint)DAT_83c6ad3c + (uint)(ushort)(&DAT_83c6ad84)[(*(uint *)(native_locals+240)) * 2];
                iVar23 = (iVar18 + 0x20) * 0x10000;
                sVar19 = (short)((uint)iVar23 >> 0x10);
                if (0x1e0 < (int)(short)DAT_83c6ad3c + (int)(short)(&DAT_83c6ad84)[(*(uint *)(native_locals+240)) * 2] +
                            0x11a) {
                  sVar19 = (short)((uint)((((iVar23 >> 0x10) - iVar18) + 0xc6) * 0x10000) >> 0x10);
                }
                iVar23 = (int)(((*(uint *)(native_locals+256)) * 0xd + 0x14) * 0x10000) >> 0x10;
                if (iVar23 < 0x78) {
                  iVar23 = 0x78;
                }
                iVar18 = (int)(((uint)DAT_83c6ad3e + (uint)(ushort)(&DAT_83c6ad86)[(*(uint *)(native_locals+240)) * 2]) *
                              0x10000) >> 0x10;
                if (0x110 < iVar18 + iVar23) {
                  iVar18 = ((iVar18 - (iVar18 + iVar23)) + 0x110) * 0x10000 >> 0x10;
                }
                sVar17 = (short)iVar18;
                resource_draw_blended((*(uint *)(native_locals+172)),sVar19,sVar17,0xfa,(short)iVar23,0,0,uVar7,0,0x50);
                sVar1 = *(short *)((*(int *)(native_locals+252)) + 2);
                iVar18 = (*(int *)(native_locals+200));
              }
              game_83c48244(sVar19,sVar17,0xfa,(short)iVar23,sVar1,uVar7,(uchar)iVar18,
                           (uchar)(*(uint *)(native_locals+256)),0,'\0');
            }
LAB_83c45774:
            (*h1_gui->api_8a0)(0,uVar7);
          }
        }
        else {
          if (0x10 < (*(int *)(native_locals+0))) {
            if ((*(int *)(native_locals+0)) == 0x11) {
              if ((*(int *)(native_locals+208)) == 0) goto LAB_83c450a4;
              puVar22 = (*(uchar (*)[17])(native_locals+15)) + 1;
              game_83c510ac(puVar22,'\0',10);
              (*h1_gui->api_880)((*(uint *)(native_locals+164)),(uint)puVar22,10);
              uVar21 = game_83c50d94((char *)puVar22);
              if ((((uVar21 & 0xff) < 6) && ((*(int *)(native_locals+4)) < 0x80)) && ((*(int *)(native_locals+4)) - 0x30U < 10)) {
                puVar22[uVar21 & 0xff] = (uchar)(*(int *)(native_locals+4));
                (*(uint *)(native_locals+164)) = game_83c51024((uint)puVar22);
LAB_83c4679c:
                (*(int *)(native_locals+244)) = 1;
              }
            }
            else if ((*(int *)(native_locals+0)) == 0x144) {
              (*(uint *)(native_locals+212)) = (*(uint *)(native_locals+212)) + 1 & 0xff;
              if ((*(uint *)(native_locals+212)) == 0xf) {
LAB_83c467a8:
                (*(int *)(native_locals+244)) = 1;
              }
              else if ((*(uint *)(native_locals+212)) == 0x1e) {
                (*(uint *)(native_locals+212)) = 0;
                goto LAB_83c4679c;
              }
            }
            goto LAB_83c45088;
          }
          if ((*(int *)(native_locals+0)) == 1) {
            iVar23 = (int)(short)(*(undefined4 *)(native_locals+8));
            iVar18 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
            uVar14 = DAT_83c6ad3c;
            if ((((short)DAT_83c6ad3c + 0xb < iVar23) && (iVar23 < (short)DAT_83c6ad3c + 0x8f)) &&
               (((short)DAT_83c6ad3e + 0x25 < iVar18 &&
                (uVar21 = 0, iVar18 < (short)DAT_83c6ad3e + 0xa9)))) {
              iVar11 = 0;
              do {
                iVar12 = (int)(short)uVar14 + (int)*(short *)((int)&DAT_83c6ad44 + iVar11);
                if (((iVar12 < iVar23) && (iVar23 < iVar12 + 0x20)) &&
                   ((iVar11 = (int)(short)DAT_83c6ad3e +
                              (int)*(short *)((int)&DAT_83c6ad46 + iVar11), iVar11 < iVar18 &&
                    (iVar18 < iVar11 + 0x20)))) {
                  (*(int *)(native_locals+200)) = 1;
                  (*(int *)(native_locals+244)) = 1;
                  if (*(short *)(((*(uint *)(native_locals+236)) + uVar21) * 4 + param_1 + 0x186) == 0) {
                    (*(int *)(native_locals+200)) = 0xff;
                    (*(int *)(native_locals+244)) = 1;
                  }
                  else {
                    audio_play_sample(7,(*(int (*)[8])(native_locals+128)),1,1);
                    (*(int *)(native_locals+204)) = 1;
                    uVar14 = DAT_83c6ad3c;
                    (*(uint *)(native_locals+240)) = uVar21;
                  }
                }
                uVar21 = uVar21 + 1 & 0xff;
                iVar11 = uVar21 << 2;
              } while (uVar21 < 0x10);
LAB_83c464c8:
              uVar21 = 0;
              iVar11 = 0;
            }
            else {
              uVar21 = 0;
              if (iVar23 <= (short)DAT_83c6ad3c + 0xd4) goto LAB_83c464c8;
              iVar11 = 0;
              if (iVar23 < (short)DAT_83c6ad3c + 0x137) {
                iVar11 = 0;
                if (((short)DAT_83c6ad3e + 0x25 < iVar18) &&
                   (iVar11 = 0, iVar18 < (short)DAT_83c6ad3e + 0xa9)) {
                  uVar21 = 0;
                  iVar11 = 0;
                  do {
                    iVar12 = (int)(short)uVar14 + (int)*(short *)((int)&DAT_83c6ad84 + iVar11);
                    if ((((iVar12 < iVar23) && (iVar23 < iVar12 + 0x20)) &&
                        (iVar11 = (int)(short)DAT_83c6ad3e +
                                  (int)*(short *)((int)&DAT_83c6ad86 + iVar11), iVar11 < iVar18)) &&
                       (iVar18 < iVar11 + 0x20)) {
                      (*(int *)(native_locals+200)) = 2;
                      (*(int *)(native_locals+244)) = 1;
                      if (*(short *)(((*(uint *)(native_locals+232)) + uVar21) * 4 + param_1 + 0xba) == 0) {
                        (*(int *)(native_locals+200)) = 0xff;
                        (*(int *)(native_locals+244)) = 1;
                      }
                      else {
                        audio_play_sample(7,(*(int (*)[8])(native_locals+128)),1,1);
                        (*(int *)(native_locals+204)) = 1;
                        uVar14 = DAT_83c6ad3c;
                        (*(uint *)(native_locals+240)) = uVar21;
                      }
                    }
                    uVar21 = uVar21 + 1 & 0xff;
                    iVar11 = uVar21 << 2;
                  } while (uVar21 < 0xc);
                  goto LAB_83c464c8;
                }
              }
            }
            do {
              iVar12 = (int)(short)uVar14 + (int)*(short *)((int)&DAT_83c6adb4 + iVar11);
              if (((iVar12 < iVar23) && (iVar23 < iVar12 + *(short *)((int)&DAT_83c6adb8 + iVar11)))
                 && ((iVar12 = (int)(short)DAT_83c6ad3e +
                               (int)*(short *)((int)&DAT_83c6adb6 + iVar11), iVar12 < iVar18 &&
                     (iVar18 < iVar12 + *(short *)((int)&DAT_83c6adba + iVar11))))) {
                (*(int *)(native_locals+244)) = 1;
                (*(uint *)(native_locals+196)) = uVar21;
                if (uVar21 == 2) {
                  uVar15 = 5;
                  piVar16 = (*(int (*)[8])(native_locals+64));
                }
                else {
                  uVar15 = 6;
                  if (uVar21 < 5) break;
                  piVar16 = (*(int (*)[8])(native_locals+96));
                }
                audio_play_sample(uVar15,piVar16,1,1);
                uVar14 = DAT_83c6ad3c;
                break;
              }
              uVar21 = uVar21 + 1 & 0xff;
              iVar11 = uVar21 << 3;
            } while (uVar21 < 9);
            (*(int *)(native_locals+208)) = 0;
            if (((((short)uVar14 + 0x8d < iVar23) && (iVar23 < (short)uVar14 + 0xc4)) &&
                ((short)DAT_83c6ad3e + 0xc5 < iVar18)) && (iVar18 < (short)DAT_83c6ad3e + 0xd3)) {
              (*(int *)(native_locals+208)) = 1;
              (*(int *)(native_locals+244)) = 1;
              audio_play_sample(5,(*(int (*)[8])(native_locals+64)),1,1);
            }
            if ((*(int *)(native_locals+244)) == 0) {
              (*(uint *)(native_locals+196)) = 0xff;
              (*(int *)(native_locals+200)) = 0xff;
            }
            goto LAB_83c45088;
          }
          iVar23 = (int)(short)(*(undefined4 *)(native_locals+8));
          if ((*(int *)(native_locals+0)) != 2) goto LAB_83c45088;
          iVar18 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
          (*(uint *)(native_locals+196)) = 0xff;
          (*(int *)(native_locals+244)) = 1;
          (*(int *)(native_locals+204)) = 0;
          if ((((short)DAT_83c6ad3c + 0x12e < iVar23) && (iVar23 < (short)DAT_83c6ad3c + 0x14e)) &&
             (((short)DAT_83c6ad3e + 3 < iVar18 && (iVar18 < (short)DAT_83c6ad3e + 0x18)))) {
            (*(int *)(native_locals+0)) = 0x10;
            (*(int *)(native_locals+4)) = 1;
            (*h1_gui->api_858)(0x10,1,(*(undefined4 *)(native_locals+8)));
            audio_play_sample(4,(*(int (*)[8])(native_locals+32)),1,1);
          }
          else {
            uVar21 = 5;
            iVar11 = 0x28;
            do {
              iVar12 = (int)(short)DAT_83c6ad3c + (int)*(short *)((int)&DAT_83c6adb4 + iVar11);
              if (((iVar12 < iVar23) && (iVar23 < iVar12 + *(short *)((int)&DAT_83c6adb8 + iVar11)))
                 && ((iVar12 = (int)(short)DAT_83c6ad3e +
                               (int)*(short *)((int)&DAT_83c6adb6 + iVar11), iVar12 < iVar18 &&
                     (iVar18 < iVar12 + *(short *)((int)&DAT_83c6adba + iVar11))))) break;
              uVar21 = uVar21 + 1 & 0xff;
              iVar11 = uVar21 << 3;
            } while (uVar21 < 9);
            if (uVar21 == 6) {
              if ((int)((*(uint *)(native_locals+236)) >> 2) < (int)((*(uint *)(native_locals+228)) - 4)) {
                uVar21 = (*(uint *)(native_locals+236)) + 4;
LAB_83c462ec:
                (*(uint *)(native_locals+236)) = uVar21 & 0xffff;
                goto LAB_83c45eac;
              }
            }
            else if (uVar21 < 7) {
              if (uVar21 != 5) goto LAB_83c45eac;
              uVar21 = (*(uint *)(native_locals+236)) - 4;
              if ((*(uint *)(native_locals+236)) != 0) goto LAB_83c462ec;
            }
            else if (uVar21 == 7) {
              if ((*(uint *)(native_locals+232)) != 0) {
                (*(uint *)(native_locals+232)) = (*(uint *)(native_locals+232)) - 3;
LAB_83c4633c:
                (*(uint *)(native_locals+232)) = (*(uint *)(native_locals+232)) & 0xffff;
                goto LAB_83c45eac;
              }
            }
            else if (uVar21 == 8) {
              if ((int)((*(uint *)(native_locals+232)) / 3 & 0xffff) < (int)((*(uint *)(native_locals+220)) - 4)) {
                (*(uint *)(native_locals+232)) = (*(uint *)(native_locals+232)) + 3;
                goto LAB_83c4633c;
              }
            }
            else {
LAB_83c45eac:
              uVar21 = 3;
              iVar11 = 0x18;
              do {
                iVar12 = (int)(short)DAT_83c6ad3c + (int)*(short *)((int)&DAT_83c6adb4 + iVar11);
                if ((((iVar12 < iVar23) &&
                     (iVar23 < iVar12 + *(short *)((int)&DAT_83c6adb8 + iVar11))) &&
                    (iVar12 = (int)(short)DAT_83c6ad3e +
                              (int)*(short *)((int)&DAT_83c6adb6 + iVar11), iVar12 < iVar18)) &&
                   (iVar18 < iVar12 + *(short *)((int)&DAT_83c6adba + iVar11))) break;
                uVar21 = uVar21 + 1 & 0xff;
                iVar11 = uVar21 << 3;
              } while (uVar21 < 5);
              if (uVar21 == 3) {
                cVar13 = '\b';
LAB_83c462cc:
                game_83c3796c(cVar13,(*(uint *)(native_locals+164)));
              }
              else {
                cVar13 = '\a';
                if (uVar21 == 4) goto LAB_83c462cc;
              }
              if ((*(int *)(native_locals+200)) == 1) {
                iVar11 = ((*(uint *)(native_locals+236)) + (*(uint *)(native_locals+240))) * 4 + param_1;
                uVar21 = (uint)*(ushort *)(iVar11 + 0x186);
                if (((uVar21 != 0) &&
                    (unaff_s8 = (char *)game_83c1dff4(uVar21), unaff_s8 != (char *)0x0)) &&
                   (*unaff_s8 != '\x04')) {
                  uVar14 = *(ushort *)(iVar11 + 0x186);
                  (*(uint *)(native_locals+224)) = uVar8;
LAB_83c46274:
                  (*(uint *)(native_locals+192)) = (uint)uVar14;
LAB_83c45f60:
                  uVar8 = 0;
                  iVar11 = 0;
                  do {
                    iVar12 = (int)(short)DAT_83c6ad3c + (int)*(short *)((int)&DAT_83c6adb4 + iVar11)
                    ;
                    uVar9 = uVar8 + 1;
                    if ((((iVar12 < iVar23) &&
                         (iVar23 < iVar12 + *(short *)((int)&DAT_83c6adb8 + iVar11))) &&
                        (iVar12 = (int)(short)DAT_83c6ad3e +
                                  (int)*(short *)((int)&DAT_83c6adb6 + iVar11), iVar12 < iVar18)) &&
                       (iVar18 < iVar12 + *(short *)((int)&DAT_83c6adba + iVar11))) break;
                    uVar8 = uVar9 & 0xff;
                    iVar11 = uVar8 << 3;
                  } while (uVar8 < 3);
                  uVar14 = (ushort)(*(uint *)(native_locals+192));
                  if (uVar8 == 1) {
                    if ((*(int *)(native_locals+200)) == 2) {
                      uVar9 = 2;
                      uVar8 = game_83c49000(param_1,uVar14,'\x02');
                      if (uVar8 != 0) {
                        game_83c4ac74(param_1,(short)(*(uint *)(native_locals+192)),1,1);
                        uVar14 = (ushort)(*(uint *)(native_locals+192));
LAB_83c461cc:
                        uVar9 = 0;
                        game_83c3c4e0(uVar14,(int)unaff_s8,0,&DAT_83c793c6);
                      }
                    }
                  }
                  else if (uVar8 < 2) {
                    if ((uVar8 == 0) && ((*(int *)(native_locals+200)) == 1)) {
                      uVar9 = 1;
                      uVar8 = game_83c49000(param_1,uVar14,'\x01');
                      if (uVar8 != 0) {
                        game_83c4ac74(param_1,(short)(*(uint *)(native_locals+192)),2,1);
                        uVar14 = (ushort)(*(uint *)(native_locals+192));
                        goto LAB_83c461cc;
                      }
                    }
                  }
                  else if (uVar8 == 2) {
                    if ((*(int *)(native_locals+200)) == 1) {
                      uVar9 = 2;
                    }
                    else {
                      if ((*(int *)(native_locals+200)) != 2) goto LAB_83c46004;
                      uVar9 = 1;
                    }
                    game_83c4ac74(param_1,uVar14,uVar9,1);
                    if ((&DAT_83cc1080)[*(ushort *)(unaff_s8 + 0x12)] != '\0') {
                      (*h1_gui->api_990)((uint)(&DAT_83c7e860 +
                                               (uint)*(ushort *)(unaff_s8 + 0x12) * 0xc));
                      (&DAT_83cc1080)[*(ushort *)(unaff_s8 + 0x12)] = 0;
                    }
                    game_83c1e104((*(uint *)(native_locals+192)));
                  }
LAB_83c46004:
                  uVar8 = game_83c42c30(param_1,'\x02',uVar9);
                  iVar23 = uVar8 + 3;
                  if ((int)(uVar8 + 3) < 0) {
                    iVar23 = uVar8 + 6;
                  }
                  (*(uint *)(native_locals+228)) = iVar23 >> 2 & 0xffff;
                  if (((uVar8 < (*(uint *)(native_locals+224))) && ((uVar8 & 3) == 0)) && ((*(uint *)(native_locals+236)) != 0)) {
                    (*(uint *)(native_locals+236)) = (*(uint *)(native_locals+236)) - 4 & 0xffff;
                  }
                  uVar9 = game_83c42c30(param_1,'\x01',uVar9);
                  bVar5 = uVar9 < (*(uint *)(native_locals+216));
                  (*(uint *)(native_locals+220)) = (int)(uVar9 + 2) / 3 & 0xffff;
                  (*(uint *)(native_locals+216)) = uVar9;
                  (*(uint *)(native_locals+224)) = uVar8;
                  if (((bVar5) && (uVar9 % 3 == 0)) && ((*(uint *)(native_locals+232)) != 0)) {
                    (*(uint *)(native_locals+232)) = (*(uint *)(native_locals+232)) - 3 & 0xffff;
                  }
                  goto LAB_83c45088;
                }
              }
              else {
                if ((*(int *)(native_locals+200)) != 2) goto LAB_83c45f60;
                iVar11 = ((*(uint *)(native_locals+232)) + (*(uint *)(native_locals+240))) * 4 + param_1;
                uVar21 = (uint)*(ushort *)(iVar11 + 0xba);
                if (((uVar21 != 0) &&
                    (unaff_s8 = (char *)game_83c1dff4(uVar21), unaff_s8 != (char *)0x0)) &&
                   (*unaff_s8 != '\x04')) {
                  uVar14 = *(ushort *)(iVar11 + 0xba);
                  (*(uint *)(native_locals+216)) = uVar9;
                  goto LAB_83c46274;
                }
              }
            }
          }
        }
LAB_83c450a4:
      } while ((*(int *)(native_locals+160)) != 0);
      pcVar20 = &DAT_83cc1080 + (*(uint *)(native_locals+168));
      (*h1_gui->api_89c)(uVar6);
      (*h1_gui->api_89c)(uVar7);
      if (*pcVar20 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+168)) * 0xc));
        *pcVar20 = '\0';
      }
      pcVar20 = &DAT_83cc1080 + (*(uint *)(native_locals+184));
      if (*pcVar20 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+184)) * 0xc));
        *pcVar20 = '\0';
      }
      pcVar20 = &DAT_83cc1080 + (*(uint *)(native_locals+172));
      if (*pcVar20 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+172)) * 0xc));
        *pcVar20 = '\0';
      }
      pcVar20 = &DAT_83cc1080 + (*(uint *)(native_locals+176));
      if (*pcVar20 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+176)) * 0xc));
        *pcVar20 = '\0';
      }
      pcVar20 = &DAT_83cc1080 + (*(uint *)(native_locals+180));
      if (*pcVar20 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+180)) * 0xc));
        *pcVar20 = '\0';
      }
      pcVar20 = &DAT_83cc1080 + (*(uint *)(native_locals+188));
      if (*pcVar20 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+188)) * 0xc));
        *pcVar20 = '\0';
      }
      uVar6 = 0;
      if (uVar8 != 0) {
        iVar23 = 0;
        do {
          uVar7 = (uint)*(ushort *)(iVar23 + param_1 + 0x186);
          if (((uVar7 != 0) && (uVar7 = game_83c1dff4(uVar7), uVar7 != 0)) &&
             ((&DAT_83cc1080)[*(ushort *)(uVar7 + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar7 + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)(uVar7 + 0x12)] = 0;
          }
          uVar6 = uVar6 + 1 & 0xff;
          iVar23 = uVar6 << 2;
        } while (uVar6 < uVar8);
      }
      uVar6 = 0;
      if (uVar9 != 0) {
        iVar23 = 0;
        do {
          uVar7 = (uint)*(ushort *)(iVar23 + param_1 + 0xba);
          if (((uVar7 != 0) && (uVar7 = game_83c1dff4(uVar7), uVar7 != 0)) &&
             ((&DAT_83cc1080)[*(ushort *)(uVar7 + 0x12)] != '\0')) {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar7 + 0x12) * 0xc));
            (&DAT_83cc1080)[*(ushort *)(uVar7 + 0x12)] = 0;
          }
          uVar6 = uVar6 + 1 & 0xff;
          iVar23 = uVar6 << 2;
        } while (uVar6 < uVar9);
      }
      uVar6 = 0;
      if (uVar8 != 0) {
        iVar23 = 0;
        do {
          game_83c1e104((uint)*(ushort *)(iVar23 + param_1 + 0x186));
          uVar6 = uVar6 + 1 & 0xff;
          iVar23 = uVar6 << 2;
        } while (uVar6 < uVar8);
      }
      uVar6 = 0;
      if (uVar9 != 0) {
        iVar23 = 0;
        do {
          game_83c1e104((uint)*(ushort *)(iVar23 + param_1 + 0xba));
          uVar6 = uVar6 + 1 & 0xff;
          iVar23 = uVar6 << 2;
        } while (uVar6 < uVar9);
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+32)));
      resource_release(0x2715);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+64)));
      resource_release(0x2714);
      audio_play_sample(6,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+96)));
      resource_release(0x2717);
      audio_play_sample(7,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+128)));
      uVar6 = resource_release(0x2716);
    }
  }
  return uVar6;
}
