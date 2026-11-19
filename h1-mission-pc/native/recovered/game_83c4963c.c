#include "recovered.h"

uint game_83c4963c(void)

{
  _Alignas(16) byte native_locals[248];
  short sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  H1GuiApi_858 *pHVar7;
  short sVar8;
  int iVar9;
  short sVar10;
  int *piVar11;
  short sVar12;
  int iVar13;
  short sVar14;
  int iVar15;
  short sVar16;
  uint uVar17;
  char *pcVar18;
  uint uVar19;




























  uVar2 = (*h1_gui->api_898)();
  if (uVar2 != 0) {
    (*h1_gui->api_900)(0x15f9fc,uVar2);
    (*h1_gui->api_8fc)(0,uVar2);
    (*h1_gui->api_908)(0,uVar2);
    (*(uint *)(native_locals+184)) = (*h1_gui->api_898)();
    if ((*(uint *)(native_locals+184)) != 0) {
      (*h1_gui->api_900)(0x15f9fc,(*(uint *)(native_locals+184)));
      (*h1_gui->api_8fc)(0,(*(uint *)(native_locals+184)));
      (*(uint *)(native_locals+176)) = 1;
      (*(uint *)(native_locals+148)) = 0;
      (*h1_gui->api_908)(0,(*(uint *)(native_locals+184)));
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+24)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+56)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+88)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+24)),1,1);
      (*(uint *)(native_locals+164)) = 0;
      (*(uint *)(native_locals+156)) = 0;
      (*h1_gui->api_8a0)(uVar2,0);
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+128)) = (uint)DAT_83c793a8;
      resource_draw_blended((*(uint *)(native_locals+128)),0,0,0x1e0,0x110,0,0,uVar2,0,0x28);
      (*(undefined4 *)(native_locals+152)) = 0xff;
      (*h1_gui->api_8a0)((*(uint *)(native_locals+184)),uVar2);
      game_83c37b40(99,'\x01',9);
      (*(uint *)(native_locals+140)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xb);
      (*(uint *)(native_locals+132)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xe);
      (*(uint *)(native_locals+120)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xf);
      (*(uint *)(native_locals+124)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xc);
      (*(short *)(native_locals+16)) = DAT_83c6abc4 + 0x51;
      (*(ushort *)(native_locals+18)) = DAT_83c6abc6 + 0x15;
      (*(undefined2 *)(native_locals+22)) = 0x20;
      (*(uint *)(native_locals+136)) = (uint)DAT_83c793a8;
      (*(undefined2 *)(native_locals+20)) = 0xf;
      (*(int *)(native_locals+0)) = 0x144;
      (*h1_gui->api_858)(0x144,(*(uint *)(native_locals+4)),(*(undefined4 *)(native_locals+8)));
      do {
        (*(uint *)(native_locals+144)) = 1;
        (*(int *)(native_locals+180)) = 1;
        (*(int *)(native_locals+172)) = 1;
        uVar19 = 0;
        uVar17 = 0;
        do {
          if ((&DAT_83caa792)[uVar17 * 2] == 0) break;
          uVar17 = uVar17 + 1 & 0xff;
          uVar19 = uVar19 + 1 & 0xff;
        } while (uVar17 < 0x14);
        if (uVar19 == 0) {
          (*(uint *)(native_locals+176)) = 0;
        }
        else {
          do {
            (*(uint *)(native_locals+160)) = (*(uint *)(native_locals+156));
            (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
            if ((*(int *)(native_locals+0)) != 2) {
              if (2 < (*(int *)(native_locals+0))) {
                if ((*(int *)(native_locals+0)) == 0x10) {
                  if ((*(uint *)(native_locals+4)) == 0x68) {
                    if ((5 < uVar19) && ((*(uint *)(native_locals+164)) != 0)) {
                      (*(uint *)(native_locals+164)) = (*(uint *)(native_locals+164)) - 1 & 0xff;
                      (*(int *)(native_locals+180)) = 1;
                      goto LAB_83c4a6b4;
                    }
                  }
                  else {
                    if ((int)(*(uint *)(native_locals+4)) < 0x69) {
                      if ((*(uint *)(native_locals+4)) == 0x1c) {
                        (*(int *)(native_locals+168)) = 0;
LAB_83c4a728:
                        (*(int *)(native_locals+172)) = 0;
                      }
                      else if ((int)(*(uint *)(native_locals+4)) < 0x1d) {
                        if ((*(uint *)(native_locals+4)) == 1) {
                          (*(int *)(native_locals+172)) = 0;
                          (*(uint *)(native_locals+176)) = 0;
                        }
                      }
                      else if ((*(uint *)(native_locals+4)) == 0x67) {
                        if (uVar19 < 6) {
                          if ((*(uint *)(native_locals+156)) == 0) goto LAB_83c49e34;
LAB_83c4a6f0:
                          (*(uint *)(native_locals+156)) = (*(uint *)(native_locals+156)) - 1 & 0xff;
                        }
                        else {
                          if ((*(uint *)(native_locals+156)) != 0) goto LAB_83c4a6f0;
                          if ((*(uint *)(native_locals+164)) == 0) goto LAB_83c49e34;
                          (*(uint *)(native_locals+164)) = (*(uint *)(native_locals+164)) - 1 & 0xff;
                        }
                        (*(int *)(native_locals+180)) = 1;
                      }
LAB_83c4a6b4:
                      uVar17 = 6;
                      piVar11 = (*(int (*)[8])(native_locals+88));
                      goto LAB_83c4a42c;
                    }
                    if ((*(uint *)(native_locals+4)) != 0x6d) {
                      if ((int)(*(uint *)(native_locals+4)) < 0x6e) {
                        if ((*(uint *)(native_locals+4)) == 0x6c) {
                          if (uVar19 < 6) {
                            if ((int)(uVar19 - 1) <= (int)(*(uint *)(native_locals+156))) goto LAB_83c49e34;
                          }
                          else if (3 < (*(uint *)(native_locals+156))) goto LAB_83c4a790;
                          (*(uint *)(native_locals+156)) = (*(uint *)(native_locals+156)) + 1 & 0xff;
                          goto LAB_83c4a774;
                        }
                      }
                      else if ((*(uint *)(native_locals+4)) == 0x6f) {
                        (*(int *)(native_locals+168)) = 1;
                        goto LAB_83c4a728;
                      }
                      goto LAB_83c4a6b4;
                    }
                    if (5 < uVar19) {
LAB_83c4a790:
                      if ((int)((*(uint *)(native_locals+164)) + 5) < (int)uVar19) {
                        (*(uint *)(native_locals+164)) = (*(uint *)(native_locals+164)) + 1 & 0xff;
LAB_83c4a774:
                        (*(int *)(native_locals+180)) = 1;
                        goto LAB_83c4a6b4;
                      }
                    }
                  }
                }
                else if (((*(int *)(native_locals+0)) == 0x144) && (uVar19 != 0)) {
                  if (0x13 < (*(uint *)(native_locals+144))) {
                    (*(uint *)(native_locals+144)) = 0;
                    (*(uint *)(native_locals+148)) = (*(uint *)(native_locals+148)) + 1 & 0xff;
                    if (0xf9 < (*(uint *)(native_locals+148))) {
                      (*(uint *)(native_locals+148)) = 0;
                    }
                    (*(int *)(native_locals+180)) = 1;
                    goto LAB_83c49eec;
                  }
                  (*(uint *)(native_locals+144)) = (*(uint *)(native_locals+144)) + 1 & 0xff;
                }
                goto LAB_83c49e34;
              }
              iVar3 = (int)(short)(*(undefined4 *)(native_locals+8));
              if ((*(int *)(native_locals+0)) != 1) goto LAB_83c49e34;
              iVar9 = (int)(short)DAT_83c6abc4;
              iVar15 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              if ((iVar9 < iVar3) && (iVar3 < iVar9 + 0x50)) {
                iVar13 = (int)(short)DAT_83c6abc6;
                if ((iVar13 < iVar15) && (iVar15 < iVar13 + 0x4e)) {
                  uVar4 = 0;
                  do {
                    if ((((iVar9 + 4 < iVar3) && (iVar3 < iVar9 + 0x4f)) &&
                        (iVar6 = iVar13 + uVar4 * 0xf, iVar6 + 4 < iVar15)) &&
                       (iVar15 < iVar6 + 0x12)) {
                      uVar17 = 6;
                      if (uVar4 < 5) {
                        (*(uint *)(native_locals+156)) = uVar4 & 0xff;
                        piVar11 = (*(int (*)[8])(native_locals+88));
                        goto LAB_83c4a428;
                      }
                      break;
                    }
                    uVar4 = uVar4 + 1 & 0xffff;
                  } while (uVar4 < 5);
                  goto LAB_83c49eec;
                }
              }
              if ((((short)DAT_83c6abc4 + 0x51 < iVar3) && (iVar3 < (short)DAT_83c6abc4 + 0x60)) &&
                 (((short)DAT_83c6abc6 + 4 < iVar15 && (iVar15 < (short)DAT_83c6abc6 + 0x14)))) {
                uVar17 = 5;
                piVar11 = (*(int (*)[8])(native_locals+56));
                (*(undefined4 *)(native_locals+152)) = 1;
              }
              else if ((((short)DAT_83c6abc4 + 0x51 < iVar3) && (iVar3 < (short)DAT_83c6abc4 + 0x60)
                       ) && (((short)DAT_83c6abc6 + 0x3e < iVar15 &&
                             (iVar15 < (short)DAT_83c6abc6 + 0x4d)))) {
                (*(undefined4 *)(native_locals+152)) = 2;
LAB_83c4a5d8:
                piVar11 = (*(int (*)[8])(native_locals+56));
                uVar17 = 5;
              }
              else if (((((short)DAT_83c6abc4 + 6 < iVar3) && (iVar3 < (short)DAT_83c6abc4 + 0x1d))
                       && ((short)DAT_83c6abc6 + 0x50 < iVar15)) &&
                      (iVar15 < (short)DAT_83c6abc6 + 0x5c)) {
                uVar17 = 5;
                piVar11 = (*(int (*)[8])(native_locals+56));
                (*(undefined4 *)(native_locals+152)) = 3;
              }
              else {
                if ((((short)DAT_83c6abc4 + 0x26 < iVar3) && (iVar3 < (short)DAT_83c6abc4 + 0x3d))
                   && (((short)DAT_83c6abc6 + 0x50 < iVar15 && (iVar15 < (short)DAT_83c6abc6 + 0x5c)
                       ))) {
                  (*(undefined4 *)(native_locals+152)) = 4;
                  goto LAB_83c4a5d8;
                }
                if (((iVar3 <= (short)DAT_83c6abc4 + 0x46) || ((short)DAT_83c6abc4 + 0x5d <= iVar3))
                   || ((iVar15 <= (short)DAT_83c6abc6 + 0x50 ||
                       ((short)DAT_83c6abc6 + 0x5c <= iVar15)))) {
                  (*(undefined4 *)(native_locals+152)) = 0xff;
                  goto LAB_83c49e34;
                }
                uVar17 = 5;
                piVar11 = (*(int (*)[8])(native_locals+56));
                (*(undefined4 *)(native_locals+152)) = 5;
              }
LAB_83c4a428:
              (*(int *)(native_locals+180)) = 1;
LAB_83c4a42c:
              audio_play_sample(uVar17,piVar11,1,1);
LAB_83c49eec:
              game_83c15d58(&(*(int *)(native_locals+0)));
              uVar17 = (*(uint *)(native_locals+164));
              if ((*(int *)(native_locals+180)) != 1) goto LAB_83c49e34;
              (*(int *)(native_locals+180)) = 0;
              (*h1_gui->api_8a0)(uVar2,(*(uint *)(native_locals+184)));
              resource_draw((*(uint *)(native_locals+140)),DAT_83c6aaf0,DAT_83c6aaf2,0x1a,0x12,DAT_83c6ab14,DAT_83c6ab16,
                           uVar2,1);
              resource_draw((*(uint *)(native_locals+132)),DAT_83c6abc4,DAT_83c6abc6,DAT_83c6abc8,DAT_83c6abca,0,0,uVar2,1
                          );
              iVar3 = (*(uint *)(native_locals+164)) + 5;
              do {
                if ((&DAT_83caa792)[uVar17 * 2] == 0) break;
                uVar4 = game_83c484f4((&DAT_83caa792)[uVar17 * 2]);
                if (uVar4 != 0) {
                  (*h1_gui->api_914)((int)((DAT_83c6abc4 + 5) * 0x10000) >> 0x10,
                                     (int)(((uint)DAT_83c6abc6 + (uVar17 - (*(uint *)(native_locals+164))) * 0xf + 5) *
                                          0x10000) >> 0x10,uVar4,uVar2,1);
                }
                uVar17 = uVar17 + 1 & 0xff;
              } while ((int)uVar17 < iVar3);
              if (5 < uVar19) {
                if (uVar19 - 5 == 0) {
                  trap(7);
                }
                resource_draw((*(uint *)(native_locals+124)),(*(short *)(native_locals+16)),
                             (short)(((uint)(*(ushort *)(native_locals+18)) + (int)((*(uint *)(native_locals+164)) << 5) / (int)(uVar19 - 5)) *
                                     0x10000 >> 0x10),0xf,8,DAT_83c6ac24,DAT_83c6ac26,uVar2,0);
              }
              uVar17 = (*(uint *)(native_locals+136));
              switch((*(undefined4 *)(native_locals+152))) {
              case 0:
                goto switchD_83c4a06c_caseD_0;
              case 1:
                sVar12 = DAT_83c6abc6 + 4;
                sVar1 = DAT_83c6ac12;
                sVar8 = DAT_83c6ac0c;
                sVar14 = DAT_83c6ac10;
                sVar16 = DAT_83c6ac0e;
                goto LAB_83c4a0ac;
              case 2:
                sVar12 = DAT_83c6abc6 + 0x3e;
                sVar1 = DAT_83c6ac22;
                sVar8 = DAT_83c6ac1c;
                sVar14 = DAT_83c6ac20;
                sVar16 = DAT_83c6ac1e;
LAB_83c4a0ac:
                sVar10 = DAT_83c6abc4 + 0x51;
                uVar17 = (*(uint *)(native_locals+124));
                break;
              case 3:
                sVar14 = DAT_83c6abd0;
                sVar10 = DAT_83c6abcc;
                sVar12 = DAT_83c6abce;
                sVar1 = DAT_83c6abd2;
                sVar8 = DAT_83c6abec;
                sVar16 = DAT_83c6abee;
                break;
              case 4:
                sVar14 = DAT_83c6abd8;
                sVar10 = DAT_83c6abd4;
                sVar12 = DAT_83c6abd6;
                sVar1 = DAT_83c6abda;
                sVar8 = DAT_83c6abf4;
                sVar16 = DAT_83c6abf6;
                break;
              case 5:
                sVar14 = DAT_83c6abe0;
                sVar10 = DAT_83c6abdc;
                sVar12 = DAT_83c6abde;
                sVar1 = DAT_83c6abe2;
                sVar8 = DAT_83c6abfc;
                sVar16 = DAT_83c6abfe;
                break;
              default:
switchD_83c4a06c_default:
                iVar15 = (*(uint *)(native_locals+164)) + (*(uint *)(native_locals+156));
                iVar9 = (*(uint *)(native_locals+156)) * 4;
                sVar16 = *(short *)(iVar9 + -0x7c3953cc);
                uVar17 = game_83c4bc34('\0',(&DAT_83caa792)[iVar15 * 2],0,0,0,0,0,'\0','\0','\0');
                iVar3 = (int)((uVar17 * 0xd + 0x14) * 0x10000) >> 0x10;
                if (iVar3 < 0x78) {
                  iVar3 = 0x78;
                }
                iVar9 = (int)(((uint)*(ushort *)(&DAT_83c6ac36 + iVar9) - iVar3) * 0x10000) >> 0x10;
                if (iVar9 < 0) {
                  iVar9 = 0;
                }
                resource_draw_blended((*(uint *)(native_locals+120)),sVar16,(short)iVar9,0xfa,(short)iVar3,0,0,uVar2,0,0x50);
                game_83c48244(sVar16,(short)iVar9,0xfa,(short)iVar3,(&DAT_83caa792)[iVar15 * 2],uVar2
                             ,'\x02',(uchar)uVar17,(uint)(ushort)(&DAT_83caa790)[iVar15 * 2],'\x01')
                ;
                if (((*(uint *)(native_locals+148)) & 1) == 0) {
                  iVar3 = (uint)DAT_83c6abc6 + (*(uint *)(native_locals+156)) * 0xf;
                  uVar17 = 0xffffff;
                }
                else {
                  uVar17 = 0;
                  iVar3 = (uint)DAT_83c6abc6 + (*(uint *)(native_locals+160)) * 0xf;
                }
                (*h1_gui->api_8e0)((int)((DAT_83c6abc4 + 4) * 0x10000) >> 0x10,
                                   (iVar3 + 4) * 0x10000 >> 0x10,
                                   (int)((DAT_83c6abc4 + 0x4f) * 0x10000) >> 0x10,
                                   (iVar3 + 0x11) * 0x10000 >> 0x10,uVar17,0,uVar2);
                (*h1_gui->api_8a0)(0,uVar2);
                goto LAB_83c49e34;
              }
              resource_draw(uVar17,sVar10,sVar12,sVar14,sVar1,sVar8,sVar16,uVar2,0);
switchD_83c4a06c_caseD_0:
              goto switchD_83c4a06c_default;
            }
            iVar3 = (int)(short)(*(undefined4 *)(native_locals+8));
            (*(undefined4 *)(native_locals+152)) = 0xff;
            (*(int *)(native_locals+180)) = 1;
            iVar9 = (int)(*(undefined4 *)(native_locals+8)) >> 0x10;
            if (((((short)DAT_83c6abc4 + 0x51 < iVar3) && (iVar3 < (short)DAT_83c6abc4 + 0x60)) &&
                ((short)DAT_83c6abc6 + 4 < iVar9)) && (iVar9 < (short)DAT_83c6abc6 + 0x14)) {
              uVar17 = 0x68;
              pHVar7 = h1_gui->api_858;
              (*(uint *)(native_locals+4)) = 0x68;
            }
            else {
              if (((iVar3 <= (short)DAT_83c6abc4 + 0x51) || ((short)DAT_83c6abc4 + 0x60 <= iVar3))
                 || ((iVar9 <= (short)DAT_83c6abc6 + 0x3e || ((short)DAT_83c6abc6 + 0x4d <= iVar9)))
                 ) {
                if ((((short)DAT_83c6abc4 + 6 < iVar3) && (iVar3 < (short)DAT_83c6abc4 + 0x1d)) &&
                   (((short)DAT_83c6abc6 + 0x50 < iVar9 && (iVar9 < (short)DAT_83c6abc6 + 0x5c)))) {
                  (*(int *)(native_locals+168)) = 0;
                }
                else {
                  if ((((iVar3 <= (short)DAT_83c6abc4 + 0x26) ||
                       ((short)DAT_83c6abc4 + 0x3d <= iVar3)) ||
                      (iVar9 <= (short)DAT_83c6abc6 + 0x50)) ||
                     ((short)DAT_83c6abc6 + 0x5c <= iVar9)) {
                    if (((iVar3 <= (short)DAT_83c6abc4 + 0x46) ||
                        ((short)DAT_83c6abc4 + 0x5d <= iVar3)) ||
                       ((iVar9 <= (short)DAT_83c6abc6 + 0x50 ||
                        ((short)DAT_83c6abc6 + 0x5c <= iVar9)))) goto LAB_83c49eec;
                    pHVar7 = h1_gui->api_858;
                    (*(uint *)(native_locals+4)) = 1;
                    uVar17 = 1;
                    goto LAB_83c4a9c0;
                  }
                  (*(int *)(native_locals+168)) = 1;
                }
                (*(int *)(native_locals+172)) = 0;
                goto LAB_83c49eec;
              }
              pHVar7 = h1_gui->api_858;
              uVar17 = 0x6d;
              (*(uint *)(native_locals+4)) = 0x6d;
            }
LAB_83c4a9c0:
            (*(int *)(native_locals+0)) = 0x10;
            (*pHVar7)(0x10,uVar17,(*(undefined4 *)(native_locals+8)));
LAB_83c49e34:
          } while ((*(int *)(native_locals+172)) != 0);
        }
        if ((*(uint *)(native_locals+176)) == 1) {
          uVar17 = (uint)(ushort)(&DAT_83caa792)[((*(uint *)(native_locals+164)) + (*(uint *)(native_locals+156))) * 2];
          if (uVar17 != 0) {
            uVar4 = game_83c4aa14((*(uint *)(native_locals+164)) + (*(uint *)(native_locals+156)) & 0xff,(char)(*(int *)(native_locals+168)));
            uVar5 = game_83c1dff4(uVar17);
            if (uVar5 != 0) {
              if ((&DAT_83cc1080)[*(ushort *)(uVar5 + 0x12)] != '\0') {
                (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar5 + 0x12) * 0xc));
                (&DAT_83cc1080)[*(ushort *)(uVar5 + 0x12)] = 0;
              }
              game_83c1e104(uVar17);
              if ((((*(int *)(native_locals+168)) != 0xfe) && (uVar4 == (*(uint *)(native_locals+176)))) &&
                 ((int)(uVar19 - 1) < (int)((*(uint *)(native_locals+164)) + 5))) {
                if ((*(uint *)(native_locals+164)) == 0) {
                  if ((*(uint *)(native_locals+156)) != 0) {
                    (*(uint *)(native_locals+156)) = (*(uint *)(native_locals+156)) - 1 & 0xff;
                  }
                }
                else {
                  (*(uint *)(native_locals+164)) = (*(uint *)(native_locals+164)) - 1 & 0xff;
                }
              }
            }
          }
        }
        if ((*(uint *)(native_locals+176)) == 0) {
          pcVar18 = &DAT_83cc1080 + (*(uint *)(native_locals+120));
          (*h1_gui->api_89c)(uVar2);
          (*h1_gui->api_89c)((*(uint *)(native_locals+184)));
          if (*pcVar18 != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+120)) * 0xc));
            *pcVar18 = '\0';
          }
          pcVar18 = &DAT_83cc1080 + (*(uint *)(native_locals+128));
          if (*pcVar18 != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+128)) * 0xc));
            *pcVar18 = '\0';
          }
          pcVar18 = &DAT_83cc1080 + (*(uint *)(native_locals+132));
          if (*pcVar18 != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+132)) * 0xc));
            *pcVar18 = '\0';
          }
          pcVar18 = &DAT_83cc1080 + (*(uint *)(native_locals+124));
          if (*pcVar18 != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+124)) * 0xc));
            *pcVar18 = '\0';
          }
          pcVar18 = &DAT_83cc1080 + (*(uint *)(native_locals+136));
          if (*pcVar18 != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+136)) * 0xc));
            *pcVar18 = '\0';
          }
          pcVar18 = &DAT_83cc1080 + (*(uint *)(native_locals+140));
          if (*pcVar18 != '\0') {
            (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+140)) * 0xc));
            *pcVar18 = '\0';
          }
          uVar2 = 0;
          if (uVar19 != 0) {
            iVar3 = 0;
            do {
              if (((*(ushort *)((int)&DAT_83caa792 + iVar3) != 0) &&
                  (uVar17 = game_83c1dff4((uint)*(ushort *)((int)&DAT_83caa792 + iVar3)), uVar17 != 0
                  )) && ((&DAT_83cc1080)[*(ushort *)(uVar17 + 0x12)] != '\0')) {
                (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)*(ushort *)(uVar17 + 0x12) * 0xc));
                (&DAT_83cc1080)[*(ushort *)(uVar17 + 0x12)] = 0;
              }
              uVar2 = uVar2 + 1 & 0xffff;
              iVar3 = uVar2 << 2;
            } while (uVar2 < uVar19);
          }
          uVar2 = 0;
          if (uVar19 != 0) {
            iVar3 = 0;
            do {
              game_83c1e104((uint)*(ushort *)((int)&DAT_83caa792 + iVar3));
              uVar2 = uVar2 + 1 & 0xffff;
              iVar3 = uVar2 << 2;
            } while (uVar2 < uVar19);
          }
          audio_play_sample(4,(int *)0x0,0,0);
          (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+24)));
          resource_release(0x2715);
          audio_play_sample(5,(int *)0x0,0,0);
          (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+56)));
          resource_release(0x2717);
          audio_play_sample(6,(int *)0x0,0,0);
          (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+88)));
          uVar2 = resource_release(0x2716);
          DAT_83c79404 = 0;
          return uVar2;
        }
      } while( true );
    }
  }
  return 0;
}
