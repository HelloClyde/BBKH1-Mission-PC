#include "recovered.h"

uint game_83c1ad88(void)

{
  _Alignas(16) byte native_locals[328];
  bool bVar1;
  uint uVar2;
  uint argument1;
  int iVar3;
  H1GuiApi_858 *pHVar4;
  uint uVar5;
  short sVar6;
  int *piVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  short sVar12;
  char *pcVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;























  uVar2 = (*h1_gui->api_898)();
  if (uVar2 == 0) {
    uVar2 = 0;
  }
  else {
    (*h1_gui->api_900)(0x15f9fc,uVar2);
    (*h1_gui->api_8fc)(0,uVar2);
    (*h1_gui->api_908)(0,uVar2);
    argument1 = (*h1_gui->api_898)();
    if (argument1 == 0) {
      uVar2 = (*h1_gui->api_89c)(uVar2);
    }
    else {
      bVar1 = true;
      (*h1_gui->api_900)(0x15f9fc,argument1);
      uVar17 = 0;
      (*h1_gui->api_8fc)(0,argument1);
      (*h1_gui->api_908)(0,argument1);
      game_83c3c1cc(0x2715,(*(int (*)[8])(native_locals+72)));
      game_83c3c1cc(0x2713,(*(int (*)[8])(native_locals+104)));
      game_83c3c1cc(0x2714,(*(int (*)[8])(native_locals+136)));
      game_83c3c1cc(0x2717,(*(int (*)[8])(native_locals+168)));
      game_83c3c1cc(0x2716,(*(int (*)[8])(native_locals+200)));
      audio_play_sample(4,(*(int (*)[8])(native_locals+72)),1,1);
      game_83c37b40(99,'\x01',0x30);
      (*(ushort (*)[4])(native_locals+16))[0] = DAT_83c793a8;
      game_83c37b40(99,'\x01',0x31);
      (*(ushort (*)[4])(native_locals+16))[1] = DAT_83c793a8;
      game_83c37b40(99,'\x01',0x2f);
      (*(ushort (*)[4])(native_locals+16))[2] = DAT_83c793a8;
      game_83c37b40(99,'\x01',0x32);
      uVar18 = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x14);
      (*(uint *)(native_locals+232)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0xf);
      (*(uint *)(native_locals+236)) = (uint)DAT_83c793a8;
      game_83c37b40(99,'\x01',0x35);
      (*(uint *)(native_locals+240)) = (uint)DAT_83c793a8;
      (*h1_gui->api_8a0)(argument1,0);
      resource_draw_blended((*(uint *)(native_locals+232)),0,0,0x1e0,0x110,0,0,argument1,0,0x28);
      (*(uint *)(native_locals+244)) = 0xff;
      (*h1_gui->api_8a0)(uVar2,argument1);
      (*(uint *)(native_locals+260)) = DAT_83c793e4;
      (*(uint *)(native_locals+268)) = (uint)DAT_83c79428;
      (*(uint *)(native_locals+264)) = DAT_83c79498;
      game_83c510d4((uchar *)(*(ushort (*)[20])(native_locals+32)),&DAT_83cc1030,0x22);
      (*(uint *)(native_locals+252)) = 0;
      (*(uint *)(native_locals+256)) = 0xff;
      (*(int *)(native_locals+248)) = 1;
      do {
        (*h1_gui->api_854)((uint)&(*(int *)(native_locals+0)));
        if ((*(int *)(native_locals+0)) == 2) {
          (*(int *)(native_locals+248)) = 1;
          iVar15 = (int)(short)(*(undefined4 *)(native_locals+8));
          iVar3 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
          (*(uint *)(native_locals+244)) = 0xff;
          if (uVar17 == 1) {
            uVar14 = 0;
            iVar16 = 0;
            do {
              if ((((*(short *)((int)&DAT_83c6b008 + iVar16) < iVar15) &&
                   (iVar15 < (int)*(short *)((int)&DAT_83c6b008 + iVar16) +
                             (int)*(short *)((int)&DAT_83c6b00c + iVar16))) &&
                  (*(short *)((int)&DAT_83c6b00a + iVar16) < iVar3)) &&
                 (iVar3 < (int)*(short *)((int)&DAT_83c6b00a + iVar16) +
                          (int)*(short *)((int)&DAT_83c6b00e + iVar16))) break;
              uVar14 = uVar14 + 1 & 0xff;
              iVar16 = uVar14 << 3;
            } while (uVar14 < 2);
            if (uVar14 == 1) {
              (*(uint *)(native_locals+264)) = DAT_83c6b7c8;
            }
LAB_83c1c13c:
            uVar14 = 3;
            iVar16 = 0x18;
          }
          else {
            if (1 < uVar17) {
              uVar14 = 0;
              if (uVar17 == 2) {
                iVar16 = 0;
                do {
                  if (((*(short *)((int)&DAT_83c6b018 + iVar16) < iVar15) &&
                      (iVar15 < (int)*(short *)((int)&DAT_83c6b018 + iVar16) +
                                (int)*(short *)((int)&DAT_83c6b01c + iVar16))) &&
                     ((*(short *)((int)&DAT_83c6b01a + iVar16) < iVar3 &&
                      (iVar3 < (int)*(short *)((int)&DAT_83c6b01a + iVar16) + (int)DAT_83c6b026))))
                  break;
                  uVar14 = uVar14 + 1 & 0xff;
                  iVar16 = uVar14 << 3;
                } while (uVar14 < 3);
                if (uVar14 == 1) {
                  if ((*(uint *)(native_locals+252)) < 0xb) {
                    uVar14 = (*(uint *)(native_locals+252)) + 1;
LAB_83c1c2c0:
                    (*(uint *)(native_locals+252)) = uVar14 & 0xff;
                  }
                }
                else if (uVar14 < 2) {
                  if ((uVar14 == 0) && (uVar14 = (*(uint *)(native_locals+252)) - 1, (*(uint *)(native_locals+252)) != 0)) goto LAB_83c1c2c0;
                }
                else if (uVar14 == 2) {
                  game_83c510d4((uchar *)(*(ushort (*)[20])(native_locals+32)),&DAT_83c6b7cc,0x22);
                }
              }
              goto LAB_83c1c13c;
            }
            uVar14 = 0;
            if (uVar17 != 0) goto LAB_83c1c13c;
            iVar16 = 0;
            do {
              if ((((*(short *)((int)&DAT_83c6afd0 + iVar16) < iVar15) &&
                   (iVar15 < (int)*(short *)((int)&DAT_83c6afd0 + iVar16) +
                             (int)*(short *)((int)&DAT_83c6afd4 + iVar16))) &&
                  (*(short *)((int)&DAT_83c6afd2 + iVar16) < iVar3)) &&
                 (iVar3 < (int)*(short *)((int)&DAT_83c6afd2 + iVar16) +
                          (int)*(short *)((int)&DAT_83c6afd6 + iVar16))) break;
              uVar14 = uVar14 + 1 & 0xff;
              iVar16 = uVar14 << 3;
            } while (uVar14 < 7);
            if (uVar14 != 6) goto LAB_83c1c13c;
            (*(uint *)(native_locals+268)) = (uint)DAT_83c6b7c4;
            (*(uint *)(native_locals+260)) = DAT_83c6b7c0;
            uVar5 = 0;
            if (DAT_83c6b7c0 != 0) {
              uVar5 = (*(uint *)(native_locals+268));
            }
            uVar14 = 3;
            game_83c3c664(uVar5);
            iVar16 = 0x18;
          }
          do {
            if (((*(short *)((int)&DAT_83c6afa8 + iVar16) < iVar15) &&
                (iVar15 < (int)*(short *)((int)&DAT_83c6afa8 + iVar16) +
                          (int)*(short *)((int)&DAT_83c6afac + iVar16))) &&
               ((*(short *)((int)&DAT_83c6afaa + iVar16) < iVar3 &&
                (iVar3 < (int)*(short *)((int)&DAT_83c6afaa + iVar16) +
                         (int)*(short *)((int)&DAT_83c6afae + iVar16))))) break;
            uVar14 = uVar14 + 1 & 0xff;
            iVar16 = uVar14 << 3;
          } while (uVar14 < 5);
          if (uVar14 == 3) {
            uVar5 = 0x12;
            pHVar4 = h1_gui->api_858;
            uVar14 = 1;
            (*(int *)(native_locals+0)) = 0x12;
            (*(int *)(native_locals+4)) = 1;
          }
          else {
            uVar5 = 0x10;
            if (uVar14 != 4) goto switchD_83c1bf34_caseD_1a;
            pHVar4 = h1_gui->api_858;
            (*(int *)(native_locals+0)) = 0x10;
            (*(int *)(native_locals+4)) = 0x1c;
            uVar14 = 0x1c;
          }
          (*pHVar4)(uVar5,uVar14,(*(undefined4 *)(native_locals+8)));
        }
        else {
          if ((*(int *)(native_locals+0)) < 3) {
            iVar15 = (int)(short)(*(undefined4 *)(native_locals+8));
            if ((*(int *)(native_locals+0)) == 1) {
              iVar16 = (int)FIELD2((*(undefined4 *)(native_locals+8)),2);
              uVar14 = 0;
              iVar3 = 0;
              do {
                if ((((*(short *)((int)&DAT_83c6afa8 + iVar3) < iVar15) &&
                     (iVar15 < (int)*(short *)((int)&DAT_83c6afa8 + iVar3) +
                               (int)*(short *)((int)&DAT_83c6afac + iVar3))) &&
                    (*(short *)((int)&DAT_83c6afaa + iVar3) < iVar16)) &&
                   (iVar16 < (int)*(short *)((int)&DAT_83c6afaa + iVar3) +
                             (int)*(short *)((int)&DAT_83c6afae + iVar3))) {
                  (*(int *)(native_locals+248)) = 1;
                  (*(uint *)(native_locals+244)) = 0xff;
                  audio_play_sample(4,(*(int (*)[8])(native_locals+72)),1,1);
                  break;
                }
                uVar14 = uVar14 + 1 & 0xff;
                iVar3 = uVar14 << 3;
              } while (uVar14 < 3);
              if (uVar14 == 1) {
                uVar17 = 1;
              }
              else if (uVar14 < 2) {
                if (uVar14 == 0) {
                  uVar17 = 0;
                }
              }
              else if (uVar14 == 2) {
                uVar17 = 2;
              }
              if (uVar17 == 1) {
                uVar14 = 0;
                iVar3 = 0;
                do {
                  if (((*(short *)((int)&DAT_83c6b008 + iVar3) < iVar15) &&
                      (iVar15 < (int)*(short *)((int)&DAT_83c6b008 + iVar3) +
                                (int)*(short *)((int)&DAT_83c6b00c + iVar3))) &&
                     ((*(short *)((int)&DAT_83c6b00a + iVar3) < iVar16 &&
                      (iVar16 < (int)*(short *)((int)&DAT_83c6b00a + iVar3) +
                                (int)*(short *)((int)&DAT_83c6b00e + iVar3))))) {
                    (*(int *)(native_locals+248)) = 1;
                    audio_play_sample(5,(*(int (*)[8])(native_locals+136)),1,1);
                    break;
                  }
                  uVar14 = uVar14 + 1 & 0xff;
                  iVar3 = uVar14 << 3;
                } while (uVar14 < 2);
                if (uVar14 == 0) {
                  (*(uint *)(native_locals+264)) = (uint)((*(uint *)(native_locals+264)) == 0);
                }
                else if (uVar14 == 1) {
                  (*(uint *)(native_locals+244)) = 5;
                }
              }
              else if (uVar17 < 2) {
                uVar14 = 0;
                if (uVar17 == 0) {
                  iVar3 = 0;
                  do {
                    if (((*(short *)((int)&DAT_83c6afd0 + iVar3) + -4 < iVar15) &&
                        (iVar15 < (int)*(short *)((int)&DAT_83c6afd0 + iVar3) +
                                  (int)*(short *)((int)&DAT_83c6afd4 + iVar3) + 4)) &&
                       ((*(short *)((int)&DAT_83c6afd2 + iVar3) + -4 < iVar16 &&
                        (iVar16 < (int)*(short *)((int)&DAT_83c6afd2 + iVar3) +
                                  (int)*(short *)((int)&DAT_83c6afd6 + iVar3) + 4)))) {
                      (*(int *)(native_locals+248)) = 1;
                      (*(uint *)(native_locals+244)) = 0xff;
                      if ((uVar14 == 0) || (uVar14 == 6)) {
                        uVar5 = 5;
                        piVar7 = (*(int (*)[8])(native_locals+136));
                      }
                      else {
                        uVar5 = 6;
                        piVar7 = (*(int (*)[8])(native_locals+168));
                      }
                      audio_play_sample(uVar5,piVar7,1,1);
                      switch(uVar14) {
                      case 0:
                        (*(uint *)(native_locals+260)) = (uint)((*(uint *)(native_locals+260)) == 0);
                        uVar14 = 0;
                        if ((*(uint *)(native_locals+260)) != 0) {
                          uVar14 = (*(uint *)(native_locals+268));
                        }
                        break;
                      case 1:
                        if ((*(uint *)(native_locals+260)) == 0) goto switchD_83c1bd1c_default;
                        (*(uint *)(native_locals+268)) = 0x14;
                        uVar14 = 0x14;
                        break;
                      case 2:
                        if ((*(uint *)(native_locals+260)) == 0) goto switchD_83c1bd1c_default;
                        (*(uint *)(native_locals+268)) = 0x28;
                        uVar14 = 0x28;
                        break;
                      case 3:
                        if ((*(uint *)(native_locals+260)) == 0) goto switchD_83c1bd1c_default;
                        (*(uint *)(native_locals+268)) = 0x3c;
                        uVar14 = 0x3c;
                        break;
                      case 4:
                        if ((*(uint *)(native_locals+260)) == 0) goto switchD_83c1bd1c_default;
                        (*(uint *)(native_locals+268)) = 0x50;
                        uVar14 = 0x50;
                        break;
                      case 5:
                        if ((*(uint *)(native_locals+260)) == 0) goto switchD_83c1bd1c_default;
                        (*(uint *)(native_locals+268)) = 99;
                        uVar14 = 99;
                        break;
                      case 6:
                        (*(uint *)(native_locals+244)) = 5;
                      default:
                        goto switchD_83c1bd1c_default;
                      }
                      uVar5 = 3;
                      game_83c3c664(uVar14);
                      iVar3 = 0x18;
                      goto LAB_83c1ba3c;
                    }
                    uVar14 = uVar14 + 1 & 0xff;
                    iVar3 = uVar14 << 3;
                  } while (uVar14 < 7);
                }
              }
              else if (uVar17 == 2) {
                (*(uint *)(native_locals+256)) = 0xff;
                uVar14 = 0;
                do {
                  if ((((0x76 < iVar15) && (iVar15 < 0x1ab)) &&
                      ((int)(uVar14 * 0x15 + 0x31) < iVar16)) &&
                     (iVar16 < (int)(uVar14 * 0x15 + 0x46))) {
                    (*(int *)(native_locals+248)) = 1;
                    (*(uint *)(native_locals+256)) = uVar14;
                    audio_play_sample(7,(*(int (*)[8])(native_locals+200)),1,1);
                    break;
                  }
                  uVar14 = uVar14 + 1 & 0xff;
                } while (uVar14 < 6);
                uVar14 = 0;
                do {
                  if ((((&DAT_83c6b018)[uVar14 * 4] < iVar15) &&
                      (iVar15 < (int)(&DAT_83c6b018)[uVar14 * 4] + (int)(&DAT_83c6b01c)[uVar14 * 4])
                      ) && (((&DAT_83c6b01a)[uVar14 * 4] < iVar16 &&
                            (iVar16 < (int)(&DAT_83c6b01a)[uVar14 * 4] +
                                      (int)(&DAT_83c6b01e)[uVar14 * 4])))) {
                    (*(int *)(native_locals+248)) = 1;
                    if (uVar14 < 2) {
                      uVar5 = 6;
                      piVar7 = (*(int (*)[8])(native_locals+168));
                    }
                    else {
                      uVar5 = 5;
                      piVar7 = (*(int (*)[8])(native_locals+136));
                    }
                    audio_play_sample(uVar5,piVar7,1,1);
                    break;
                  }
                  uVar14 = uVar14 + 1 & 0xff;
                } while (uVar14 < 3);
                if (uVar14 == 1) {
                  (*(uint *)(native_locals+244)) = 7;
                }
                else if (uVar14 < 2) {
                  if (uVar14 == 0) {
                    (*(uint *)(native_locals+244)) = 6;
                  }
                }
                else if (uVar14 == 2) {
                  (*(uint *)(native_locals+244)) = 8;
                }
              }
switchD_83c1bd1c_default:
              uVar5 = 3;
              iVar3 = 0x18;
LAB_83c1ba3c:
              do {
                if (((*(short *)((int)&DAT_83c6afa8 + iVar3) < iVar15) &&
                    (iVar15 < (int)*(short *)((int)&DAT_83c6afa8 + iVar3) +
                              (int)*(short *)((int)&DAT_83c6afac + iVar3))) &&
                   ((*(short *)((int)&DAT_83c6afaa + iVar3) < iVar16 &&
                    (iVar16 < (int)*(short *)((int)&DAT_83c6afaa + iVar3) +
                              (int)*(short *)((int)&DAT_83c6afae + iVar3))))) {
                  (*(int *)(native_locals+248)) = 1;
                  (*(uint *)(native_locals+244)) = uVar5;
                  goto LAB_83c1bacc;
                }
                uVar5 = uVar5 + 1 & 0xff;
                iVar3 = uVar5 << 3;
              } while (uVar5 < 5);
              if ((*(int *)(native_locals+248)) == 0) {
                (*(uint *)(native_locals+244)) = 0xff;
              }
            }
          }
          else if ((*(int *)(native_locals+0)) == 0x10) {
            if ((*(int *)(native_locals+4)) - 0x10U < 0x23) {
                    /* WARNING: Switch is manually overridden */
              switch((*(int *)(native_locals+4)) - 0x10U) {
              default:
                if (((uVar17 == 2) && ((*(uint *)(native_locals+256)) != 0xff)) &&
                   (uVar14 = game_83c1c53c((int)(*(ushort (*)[20])(native_locals+32)),(short)(*(int *)(native_locals+4))), uVar14 != 0)) {
                  (*(int *)(native_locals+248)) = 1;
                  (*(ushort (*)[20])(native_locals+32))[(*(uint *)(native_locals+252)) + (*(uint *)(native_locals+256))] = (ushort)(byte)(*(int *)(native_locals+4));
                }
                break;
              case 10:
              case 0xb:
                break;
              case 0xc:
                DAT_83c793e4 = (*(uint *)(native_locals+260));
                DAT_83c79498 = (*(uint *)(native_locals+264));
                DAT_83c79428 = (byte)(*(uint *)(native_locals+268));
                game_83c510d4(&DAT_83cc1030,(uchar *)(*(ushort (*)[20])(native_locals+32)),0x22);
                uVar14 = (*h1_gui->api_934)(0x83c6a948,0x83c6a730);
                if (uVar14 != 0) {
                  (*h1_gui->api_94c)(0x83c793e4,4,1,uVar14);
                  (*h1_gui->api_94c)(0x83c79428,1,1,uVar14);
                  (*h1_gui->api_94c)(0x83c6a734,1,1,uVar14);
                  (*h1_gui->api_94c)(0x83c79498,4,1,uVar14);
                  (*h1_gui->api_94c)(0x83c6a734,1,1,uVar14);
                  (*h1_gui->api_94c)(0x83cc1030,2,0x11,uVar14);
                  (*h1_gui->api_94c)(0x83c6a734,1,1,uVar14);
                }
                bVar1 = false;
                (*h1_gui->api_924)(uVar14);
              }
            }
          }
          else if ((*(int *)(native_locals+0)) == 0x12) {
            if ((*(int *)(native_locals+4)) == 1) {
              uVar14 = 0;
              if (DAT_83c793e4 != 0) {
                uVar14 = (uint)DAT_83c79428;
              }
              bVar1 = false;
              game_83c3c664(uVar14);
            }
LAB_83c1bacc:
            audio_play_sample(4,(*(int (*)[8])(native_locals+104)),1,1);
          }
switchD_83c1bf34_caseD_1a:
          game_83c15d58(&(*(int *)(native_locals+0)));
          if ((*(int *)(native_locals+248)) == 1) {
            (*(int *)(native_locals+248)) = 0;
            (*h1_gui->api_8a0)(argument1,uVar2);
            resource_draw((uint)(*(ushort (*)[4])(native_locals+16))[uVar17],0,0,0x1e0,0x110,0,0,argument1,0);
            uVar14 = uVar18;
            if (uVar17 == 1) {
              sVar10 = DAT_83c6b008;
              sVar9 = DAT_83c6b00a;
              sVar11 = DAT_83c6b00c;
              sVar6 = DAT_83c6b038;
              sVar8 = DAT_83c6b03a;
              sVar12 = DAT_83c6b00e;
              if ((*(uint *)(native_locals+264)) == 0) {
LAB_83c1b788:
                resource_draw(uVar14,sVar10,sVar9,sVar11,sVar12,sVar6,sVar8,argument1,0);
              }
            }
            else if (uVar17 < 2) {
              if (uVar17 == 0) {
                if ((*(uint *)(native_locals+260)) == 0) {
                  resource_draw(uVar18,DAT_83c6afd0,DAT_83c6afd2,DAT_83c6afd4,DAT_83c6afd6,
                               DAT_83c6b030,DAT_83c6b032,argument1,0);
                }
                iVar15 = (int)((*(uint *)(native_locals+268)) + 1) / 0x14;
                if (iVar15 - 1U < 5) {
                  sVar10 = (&DAT_83c6afd0)[iVar15 * 4];
                  sVar9 = (&DAT_83c6afd2)[iVar15 * 4];
                  sVar11 = (&DAT_83c6afd4)[iVar15 * 4];
                  sVar6 = DAT_83c6b034;
                  sVar8 = DAT_83c6b036;
                  sVar12 = (&DAT_83c6afd6)[iVar15 * 4];
                  goto LAB_83c1b788;
                }
              }
            }
            else {
              uVar14 = 0;
              if (uVar17 == 2) {
                do {
                  iVar15 = (*(uint *)(native_locals+252)) + uVar14;
                  if (iVar15 < 0x11) {
                    resource_draw((*(uint *)(native_locals+240)),0x76,(short)(uVar14 * 0x15) + 0x31,0x9c,0x15,0,
                                 (short)iVar15 * 0x15,argument1,0);
                    uVar5 = 0;
                    do {
                      if ((ushort)(byte)(&DAT_83c6b7f0)[uVar5] == (*(ushort (*)[20])(native_locals+32))[iVar15]) {
                        if (uVar5 < 0x1a) {
                          (*(undefined1 *)(native_locals+24)) = *(undefined1 *)(uVar5 + 0x83c6b80a);
                        }
                        break;
                      }
                      uVar5 = uVar5 + 1 & 0xff;
                    } while (uVar5 < 0x1a);
                    (*(undefined1 *)(native_locals+25)) = 0;
                    (*h1_gui->api_914)(0x15a,uVar14 * 0x15 + 0x36,(uint)&(*(undefined1 *)(native_locals+24)),argument1,1);
                  }
                  uVar14 = uVar14 + 1 & 0xff;
                } while (uVar14 < 6);
                if ((*(uint *)(native_locals+256)) != 0xff) {
                  (*h1_gui->api_8c0)(0x158,(int)(((*(uint *)(native_locals+256)) * 0x15 + 0x34) * 0x10000) >> 0x10,0x162,
                                     (int)(((*(uint *)(native_locals+256)) * 0x15 + 0x44) * 0x10000) >> 0x10,argument1);
                }
                uVar14 = (*(uint *)(native_locals+236));
                sVar10 = 0x1ae;
                sVar9 = (short)((uint)(((int)((*(uint *)(native_locals+252)) * 0x55) / 0xb + 0x42) * 0x10000) >> 0x10);
                sVar11 = 0xf;
                sVar6 = DAT_83c6ac24;
                sVar8 = DAT_83c6ac26;
                sVar12 = 8;
                goto LAB_83c1b788;
              }
            }
            if ((*(uint *)(native_locals+244)) == 0xff) goto LAB_83c1b4d8;
            if (((*(uint *)(native_locals+244)) - 3 & 0xff) < 2) {
              resource_draw(uVar18,(&DAT_83c6afa8)[(*(uint *)(native_locals+244)) * 4],(&DAT_83c6afaa)[(*(uint *)(native_locals+244)) * 4],
                           (&DAT_83c6afac)[(*(uint *)(native_locals+244)) * 4],(&DAT_83c6afae)[(*(uint *)(native_locals+244)) * 4],
                           (&DAT_83c6b034)[(*(uint *)(native_locals+244)) * 2],(&DAT_83c6b036)[(*(uint *)(native_locals+244)) * 2],argument1,0
                          );
            }
            sVar6 = DAT_83c6b010;
            sVar8 = DAT_83c6b012;
            sVar10 = DAT_83c6b014;
            sVar9 = DAT_83c6b016;
            if (uVar17 == 1) {
joined_r0x83c1b628:
              uVar14 = uVar18;
              sVar11 = DAT_83c6b03c;
              sVar12 = DAT_83c6b03e;
              if ((*(uint *)(native_locals+244)) == 5) {
LAB_83c1b54c:
                resource_draw(uVar14,sVar6,sVar8,sVar10,sVar9,sVar11,sVar12,argument1,0);
              }
            }
            else if (uVar17 < 2) {
              sVar6 = DAT_83c6b000;
              sVar8 = DAT_83c6b002;
              sVar10 = DAT_83c6b004;
              sVar9 = DAT_83c6b006;
              if (uVar17 == 0) goto joined_r0x83c1b628;
            }
            else if (uVar17 == 2) {
              uVar14 = (*(uint *)(native_locals+236));
              sVar6 = DAT_83c6b020;
              sVar8 = DAT_83c6b022;
              sVar10 = DAT_83c6b024;
              sVar9 = DAT_83c6b026;
              sVar11 = DAT_83c6ac1c;
              sVar12 = DAT_83c6ac1e;
              if ((*(uint *)(native_locals+244)) == 7) goto LAB_83c1b54c;
              if ((int)(*(uint *)(native_locals+244)) < 8) {
                sVar6 = DAT_83c6b018;
                sVar8 = DAT_83c6b01a;
                sVar10 = DAT_83c6b01c;
                sVar9 = DAT_83c6b01e;
                sVar11 = DAT_83c6ac0c;
                sVar12 = DAT_83c6ac0e;
                if ((*(uint *)(native_locals+244)) == 6) goto LAB_83c1b54c;
              }
              else {
                uVar14 = uVar18;
                sVar6 = DAT_83c6b028;
                sVar8 = DAT_83c6b02a;
                sVar10 = DAT_83c6b02c;
                sVar9 = DAT_83c6b02e;
                sVar11 = DAT_83c6b03c;
                sVar12 = DAT_83c6b03e;
                if ((*(uint *)(native_locals+244)) == 8) goto LAB_83c1b54c;
              }
            }
LAB_83c1b4d8:
            (*h1_gui->api_8a0)(0,argument1);
          }
        }
      } while (bVar1);
      (*h1_gui->api_89c)(uVar2);
      (*h1_gui->api_89c)(argument1);
      if ((&DAT_83cc1080)[(*(ushort (*)[4])(native_locals+16))[0]] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)(*(ushort (*)[4])(native_locals+16))[0] * 0xc));
        (&DAT_83cc1080)[(*(ushort (*)[4])(native_locals+16))[0]] = 0;
      }
      if ((&DAT_83cc1080)[(*(ushort (*)[4])(native_locals+16))[1]] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)(*(ushort (*)[4])(native_locals+16))[1] * 0xc));
        (&DAT_83cc1080)[(*(ushort (*)[4])(native_locals+16))[1]] = 0;
      }
      if ((&DAT_83cc1080)[(*(ushort (*)[4])(native_locals+16))[2]] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (uint)(*(ushort (*)[4])(native_locals+16))[2] * 0xc));
        (&DAT_83cc1080)[(*(ushort (*)[4])(native_locals+16))[2]] = 0;
      }
      if ((&DAT_83cc1080)[uVar18] != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + uVar18 * 0xc));
        (&DAT_83cc1080)[uVar18] = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+232));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+232)) * 0xc));
        *pcVar13 = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+236));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+236)) * 0xc));
        *pcVar13 = '\0';
      }
      pcVar13 = &DAT_83cc1080 + (*(uint *)(native_locals+240));
      if (*pcVar13 != '\0') {
        (*h1_gui->api_990)((uint)(&DAT_83c7e860 + (*(uint *)(native_locals+240)) * 0xc));
        *pcVar13 = '\0';
      }
      audio_play_sample(4,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+72)));
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+104)));
      resource_release(0x2715);
      resource_release(0x2713);
      audio_play_sample(5,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+136)));
      resource_release(0x2714);
      audio_play_sample(6,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+168)));
      resource_release(0x2717);
      audio_play_sample(7,(int *)0x0,0,0);
      (*h1_system->api_54)((uint)(*(int (*)[8])(native_locals+200)));
      uVar2 = resource_release(0x2716);
    }
  }
  return uVar2;
}
